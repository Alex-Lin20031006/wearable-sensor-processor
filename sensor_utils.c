#include "sensor_utils.h"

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
