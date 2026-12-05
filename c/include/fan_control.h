#ifndef FAN_CONTROL_H
#define FAN_CONTROL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    FAN_OFF = 0,
    FAN_ON = 1
} fan_state_t;

/* Invalid samples/configurations hold the previous state. */
fan_state_t fan_next_state(fan_state_t current, uint8_t temperature,
                          uint8_t low, uint8_t high, bool sample_valid);

#endif
