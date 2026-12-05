#include "fan_control.h"

fan_state_t fan_next_state(fan_state_t current, uint8_t temperature,
                          uint8_t low, uint8_t high, bool sample_valid)
{
    if (!sample_valid || low >= high) {
        return current;
    }

    if (temperature >= high) {
        return FAN_ON;
    }

    if (temperature <= low) {
        return FAN_OFF;
    }

    return current;
}
