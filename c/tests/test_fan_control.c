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

static int check_behavior(void)
{
    const test_case_t cases[] = {
        {"below lower threshold", FAN_ON, 19, 20, 25, true, FAN_OFF},
        {"at lower threshold", FAN_ON, 20, 20, 25, true, FAN_OFF},
        {"just above lower threshold keeps OFF", FAN_OFF, 21, 20, 25, true, FAN_OFF},
        {"just above lower threshold keeps ON", FAN_ON, 21, 20, 25, true, FAN_ON},
        {"deadband keeps OFF", FAN_OFF, 23, 20, 25, true, FAN_OFF},
        {"deadband keeps ON", FAN_ON, 23, 20, 25, true, FAN_ON},
        {"just below upper threshold keeps OFF", FAN_OFF, 24, 20, 25, true, FAN_OFF},
        {"just below upper threshold keeps ON", FAN_ON, 24, 20, 25, true, FAN_ON},
        {"at upper threshold", FAN_OFF, 25, 20, 25, true, FAN_ON},
        {"above upper threshold", FAN_OFF, 26, 20, 25, true, FAN_ON},
        {"invalid sample keeps ON", FAN_ON, 0, 20, 25, false, FAN_ON},
        {"invalid sample keeps OFF", FAN_OFF, 255, 20, 25, false, FAN_OFF},
        {"invalid sample at lower threshold", FAN_ON, 20, 20, 25, false, FAN_ON},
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

static int check_sequence(const char *path)
{
    FILE *vectors = fopen(path, "r");
    if (vectors == NULL) {
        perror(path);
        return 1;
    }

    fan_state_t state = FAN_OFF;
    char line[64];
    size_t count = 0;
    size_t failed = 0;
    while (fgets(line, sizeof line, vectors) != NULL) {
        unsigned int temperature, valid, expected;
        char extra;
        ++count;
        if (sscanf(line, "%3u%*[ \t]%1u%*[ \t]%1u %c",
                   &temperature, &valid, &expected, &extra) != 3 ||
            temperature > UINT8_MAX || valid > 1 || expected > 1) {
            fprintf(stderr, "%s:%zu: expected temperature, valid flag, and fan state\n",
                    path, count);
            fclose(vectors);
            return 1;
        }

        state = fan_next_state(state, (uint8_t)temperature, 20, 25, valid == 1);
        if (state != (fan_state_t)expected) {
            fprintf(stderr, "%s:%zu: sample %u (valid %u) expected %u, got %d\n",
                    path, count, temperature, valid, expected, (int)state);
            ++failed;
        }
    }

    const int read_error = ferror(vectors);
    fclose(vectors);
    if (read_error || count == 0) {
        fprintf(stderr, "%s: could not read the sample sequence or it is empty\n", path);
        return 1;
    }

    printf("%zu/%zu sequence samples matched\n", count - failed, count);
    return failed == 0 ? 0 : 1;
}

int main(int argc, char *argv[])
{
    if (argc == 1) {
        return check_behavior();
    }
    if (argc == 2) {
        return check_sequence(argv[1]);
    }
    fprintf(stderr, "Usage: %s [vector-file]\n", argv[0]);
    return 1;
}
