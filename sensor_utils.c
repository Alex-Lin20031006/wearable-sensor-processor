#include "sensor_utils.h"

//Input validation
int is_valid_sample_count(int count, int capacity) {
    if (count < 0 || count > capacity) {
        return 0;
    }
    return 1;
}

// Calculate the average; requires count > 0.
double calculate_average(int sum, int count) {
    double avg = (double)sum / count;
    return avg;
}

// Update the running sum and sample count.
void add_sample(int value, int *sum, int *count) {
    *sum += value;
    *count += 1;
}
