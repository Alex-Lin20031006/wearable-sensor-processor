#ifndef SENSOR_UTILS_H
#define SENSOR_UTILS_H

// Return 1 when count is in [0, capacity]; otherwise return 0.
int is_valid_sample_count(int count, int capacity);

// Compute a floating-point mean. Requires count > 0.
double calculate_average(int sum, int count);

// Update caller-owned accumulators. Requires valid, non-null pointers
// and an updated sum and sample count that fit in int.
void add_sample(int value, int *sum, int *count);

#endif
int parse_heart_rate(const char *input, int *bpm);
