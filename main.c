#include <stdio.h>
#include <assert.h>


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
// Test valid and invalid sample counts.
// Test integer and fractional averages.
void run_tests(void) {
    assert(is_valid_sample_count(-1, 5) == 0);
    assert(is_valid_sample_count(0, 5) == 1);
    assert(is_valid_sample_count(1, 5) == 1);
    assert(is_valid_sample_count(5, 5) == 1);
    assert(is_valid_sample_count(6, 5) == 0);
    assert(calculate_average(10, 2) == 5.0);
    assert(calculate_average(72, 1) == 72.0);
    assert(calculate_average(7, 2) == 3.5);
    printf("All tests passed!\n");
}

//Main Function
int main(void) {
    printf("Sensor system started!\n");
    run_tests();
    int heart_rate[5] = {72, 75, 71, 80, 78};
    int sample_count = 0, sum = 0;
    int samples_to_process = 5;

    //Guard Clause
    int capacity = sizeof(heart_rate) / sizeof(heart_rate[0]);
    if (is_valid_sample_count(samples_to_process, capacity) == 0) {
        printf("Invalid sample count.\n");
        return 1;
    }

    for(int i=0;i < samples_to_process;i++){
        sample_count = sample_count+1;
        printf("Sample %d: %d bpm\n", sample_count, heart_rate[i]);
        sum+= heart_rate[i];
    }


    if (sample_count > 0) {
        double avg = calculate_average(sum, sample_count);
        printf("Total Samples: %d\n", sample_count);
        printf("\nTotal: %d\nAverage: %.1f bpm\n", sum, avg);
    }
    else printf("No samples collected.");

    return 0;
}