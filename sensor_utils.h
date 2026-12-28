#ifndef SENSOR_UTILS_H
#define SENSOR_UTILS_H

int is_valid_sample_count(int count, int capacity);
double calculate_average(int sum, int count);
void add_sample(int value, int *sum, int *count);

#endif