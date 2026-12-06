#ifndef TRAFFIC_LIGHTS_H
#define TRAFFIC_LIGHTS_H

#include "hardware/gpio.h"
#include <boards/pico.h>
#include <pico/platform/common.h>
#include <pico/time.h>

// Timing constants
static const int32_t CLOCK_PERIOD_MS = 500;
static const uint32_t GREEN_LIGHT_MS = 6000;
static const uint32_t YELLOW_LIGHT_MS = 3000;
static const uint32_t CLEAR_PULSE_US = 1;

#define GREEN_LIGHT_CYCLES (GREEN_LIGHT_MS / CLOCK_PERIOD_MS)
#define YELLOW_LIGHT_CYCLES (YELLOW_LIGHT_MS / CLOCK_PERIOD_MS)

enum { OFF, ON };
enum pull {
  PULL_OFF = 0, PULL_DOWN = 1, PULL_UP = 2
};

typedef struct {
  uint n;
  bool init;
  enum gpio_dir direction;
  enum pull pull;
} pin_t;

#define CLEAR 17
#define CLOCK 16
#define S0_DETECTED 13
#define TIMER 14
#define TIMER_NOT 15
#define DETECTOR 4
#define S0 8
#define S1 7
#define S2 22
#define S3 19

extern const pin_t pins[];
extern volatile bool detected;

typedef struct {
  uint pin;
  volatile uint32_t ticks; 
  volatile uint32_t end_ticks;
} clock_state_t;

// Check whether the timer should be active during this clock cycle
bool check_timer_activation(clock_state_t *clock_state);

// Clear the memory of the flip flops. Set detected = false
void clear_memory(void);

// The clock callback to be called every half clock cycle
// Implements updates on falling edge of clock cycle
bool clock_callback(repeating_timer_t *rt);

// Initialize the clock with its callback and state variables
bool initialize_clock(void);

// Initialize the pins with their specifications defined in 
// traffic_lights.c
void initialize_pins(void);

// Main program loop to be called by main
void program_loop(void);

// Sample the detected car. Updates global 'detected'
void sample_detection(void);

// Update the timer output based on the clock state
void update_timer(clock_state_t *clock_state);

// Update the output of s0 && detected
void update_s0_detection(void);

#endif
