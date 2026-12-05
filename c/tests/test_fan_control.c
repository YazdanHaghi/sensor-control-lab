#include "fan_control.h"
#include <stdio.h>

typedef struct {
    const char *name;
    fan_state_t current;
    uint8_t temperature;
    uint8_t low;
    uint8_t high;
    bool valid;
    fan_state_t expected;
} test_case_t;

int main(void)
{
    const test_case_t cases[] = {
        {"below lower threshold", FAN_ON, 19, 20, 25, true, FAN_OFF},
        {"at lower threshold", FAN_ON, 20, 20, 25, true, FAN_OFF},
        {"deadband keeps OFF", FAN_OFF, 23, 20, 25, true, FAN_OFF},
        {"deadband keeps ON", FAN_ON, 23, 20, 25, true, FAN_ON},
        {"at upper threshold", FAN_OFF, 25, 20, 25, true, FAN_ON},
        {"above upper threshold", FAN_OFF, 26, 20, 25, true, FAN_ON},
        {"invalid sample keeps ON", FAN_ON, 0, 20, 25, false, FAN_ON},
        {"invalid sample keeps OFF", FAN_OFF, 255, 20, 25, false, FAN_OFF},
        {"reversed thresholds hold state", FAN_ON, 0, 25, 20, true, FAN_ON},
        {"equal thresholds hold state", FAN_OFF, 30, 25, 25, true, FAN_OFF},
        {"minimum input value", FAN_ON, 0, 1, 254, true, FAN_OFF},
        {"invalid sample at upper threshold", FAN_OFF, 25, 20, 25, false, FAN_OFF},
        {"maximum input value", FAN_OFF, 255, 1, 254, true, FAN_ON}
    };
    const size_t count = sizeof cases / sizeof cases[0];
    size_t failed = 0;
    for (size_t i = 0; i < count; ++i) {
        const test_case_t *c = &cases[i];
        const fan_state_t actual = fan_next_state(c->current, c->temperature,
                                                 c->low, c->high, c->valid);
        if (actual != c->expected) {
            fprintf(stderr, "FAIL: %s (expected %d, got %d)\n",
                    c->name, (int)c->expected, (int)actual);
            ++failed;
        }
    }
    printf("%zu/%zu behavior checks passed\n", count - failed, count);
    return failed == 0 ? 0 : 1;
}
