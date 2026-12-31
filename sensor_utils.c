#include "sensor_utils.h"
#include <stdlib.h>
#include <errno.h>

int is_valid_sample_count(int count, int capacity) {
    if (count < 0 || count > capacity) {
        return 0;
    }
    return 1;
}

double calculate_average(int sum, int count) {
    // Convert before division to preserve fractional averages.
    return (double)sum / count;
}

void add_sample(int value, int *sum, int *count) {
    *sum += value;
    *count += 1;
}

int parse_heart_rate(const char *input, int *bpm) {
    if (input == NULL || bpm == NULL) {
        return 0;
    }

    char *end;
    errno = 0;
    long value = strtol(input, &end, 10);
    if (end == input) {
        return 0;
    }
    if (*end != '\n' && *end != '\0') {
        return 0;
    }
    if (errno == ERANGE || value < 1 || value > 250) {
        return 0;
    }
    *bpm = (int)value;
    return 1;
}