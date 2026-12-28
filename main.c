#include <stdio.h>
#include "ring_buffer.h"
#include "sensor_utils.h"






//Main Function
int main(void) {
    printf("Sensor system started!\n");
    int heart_rate[] = {72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83};
    RingBuffer buffer = {0};
    int samples_to_process = 12;
    //Guard Clause
    int capacity = sizeof(heart_rate) / sizeof(heart_rate[0]);
    if (is_valid_sample_count(samples_to_process, capacity) == 0) {
        printf("Invalid sample count.\n");
        return 1;
    }

    for (int i = 0; i < samples_to_process; i++) {
        ring_buffer_push(&buffer, heart_rate[i]);
        double avg = calculate_average(buffer.sum, buffer.count);
        printf("Sample %d: %d bpm | Moving average: %.1f bpm\n", i + 1, heart_rate[i], avg);
    }


    if (buffer.count > 0) {
        double avg = calculate_average(buffer.sum, buffer.count);
        printf("Stored Samples: %d\n", buffer.count);
        printf("\nStored Total: %d\nStored Average: %.1f bpm\n", buffer.sum, avg);
    }
    else printf("No samples collected.");

    return 0;
}