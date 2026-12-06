#include "traffic_lights.h"

const pin_t pins[] = {
  { .n = CLEAR, .direction = GPIO_OUT, .init = ON},
  { .n = CLOCK, .direction = GPIO_OUT},
  { .n = PICO_DEFAULT_LED_PIN, .direction = GPIO_OUT},
  { .n = S0_DETECTED, .direction = GPIO_OUT},
  { .n = TIMER, .direction = GPIO_OUT},
  { .n = TIMER_NOT, .direction = GPIO_OUT, .init = ON},
  { .n = DETECTOR, .direction = GPIO_IN, .pull = PULL_DOWN},
  { .n = S0, .direction = GPIO_IN, .pull = PULL_UP},
  { .n = S1, .direction = GPIO_IN, .pull = PULL_DOWN},
  { .n = S2, .direction = GPIO_IN, .pull = PULL_DOWN},
  { .n = S3, .direction = GPIO_IN, .pull = PULL_DOWN},
};

volatile bool detected = false;

void program_loop(void) {
    initialize_pins();
    clear_memory();

  if (!initialize_clock()) {
    return;
  }

  for (;;) {
    sample_detection();
  }
}

void clear_memory(void) {
  gpio_put(CLEAR, OFF);
  sleep_us(CLEAR_PULSE_US);
  gpio_put(CLEAR, ON);

  detected = false;
}

bool clock_callback(repeating_timer_t *rt) {
  clock_state_t *state = (clock_state_t *)rt->user_data;

  if (state->ticks % 2 == 1) {
    update_timer(state);
    update_s0_detection();
  }

  gpio_xor_mask(1u << state->pin);
  state->ticks++;
  return true;
}

bool initialize_clock(void) {
  static clock_state_t clock_state = { .pin = CLOCK, .ticks = 0, .end_ticks = UINT32_MAX };
  static repeating_timer_t timer;

  return add_repeating_timer_ms(
    -(CLOCK_PERIOD_MS / 2),
    clock_callback,
    &clock_state,
    &timer
  );
}

static void initialize_pin(const pin_t *pin) {
  gpio_init(pin->n);
  gpio_put(pin->n, pin->init);
  gpio_set_dir(pin->n, pin->direction);

  if (pin->pull) {
    bool up = pin->pull == PULL_UP;
    gpio_set_pulls(pin->n, up, !up);
  }
}

void initialize_pins(void) {
  size_t npins = sizeof(pins) / sizeof(pins[0]);

  for (size_t i = 0; i < npins; i++) {
    initialize_pin(&pins[i]);
  }
}

bool get_s0_detection(void) {
  return gpio_get(S0) && detected;
}

bool check_timer_activation(clock_state_t *clock_state) {
  bool y_l  = get_s0_detection();
  bool y_60 = gpio_get(S3);
  bool g_60 = gpio_get(S2);

  if (y_l || y_60) {
    clock_state->end_ticks = clock_state->ticks + 2 * (YELLOW_LIGHT_CYCLES - 1);
    return true;
  }
  if (g_60) {
    clock_state->end_ticks = clock_state->ticks + 2 * (GREEN_LIGHT_CYCLES - 1);
    return true;
  }

  return false;
}

static void timer_off(void) {
  gpio_put(PICO_DEFAULT_LED_PIN, OFF);
  gpio_put(TIMER, OFF);
  gpio_put(TIMER_NOT, ON);
}

static void timer_on(void) {
  gpio_put(PICO_DEFAULT_LED_PIN, ON);
  gpio_put(TIMER, ON);
  gpio_put(TIMER_NOT, OFF);
}

void update_timer(clock_state_t *clock_state) {
  bool t = gpio_get_out_level(TIMER);

  if (t && clock_state->ticks >= clock_state->end_ticks) {
    timer_off();
  }
  else if (!t && check_timer_activation(clock_state)) {
    timer_on();
  }
}

void sample_detection(void) {
  if (gpio_get(DETECTOR)) {
    detected = true;
  }
}

void update_s0_detection(void) {
  gpio_put(S0_DETECTED, get_s0_detection());
  detected = false;
}


