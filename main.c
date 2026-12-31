#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "ring_buffer.h"
#include "sensor_utils.h"

int main(void) {
    printf("Sensor system started!\n");
    //
    RingBuffer buffer = {0};
    char input[32];
    while (1) {
        printf("Enter heart rate (or q to quit): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        if (strcmp(input, "q\n") == 0 || strcmp(input, "q") == 0) {
            break;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Discard the rest of the input line.
            }
            printf("\nInput too long.\n");
            continue;
        }

        int bpm = 0;
        int result = parse_heart_rate(input, &bpm);

        if (result == 0) {
            printf("Invalid heart rate.\n");
            continue;
        }

        // Simulated sensor readings; no physical heart-rate sensor is connected.
        ring_buffer_push(&buffer, bpm);
        double avg = calculate_average(buffer.sum, buffer.count);
        printf("Sample: %d bpm | Moving average: %.1f bpm\n", bpm, avg);
    }

    if (ferror(stdin)) {
        fprintf(stderr, "Input read error.\n");
        return 1;
    }
    //
    if (buffer.count > 0) {
        double avg = calculate_average(buffer.sum, buffer.count);
        printf("Stored Samples: %d\n", buffer.count);
        printf("\nStored Total: %d\nStored Average: %.1f bpm\n", buffer.sum, avg);
    } else {
        printf("No samples collected.");
    }
    return 0;
}
