#include <stdio.h>
#include <assert.h>
#define BUFFER_CAPACITY 10


typedef struct {
    int data[BUFFER_CAPACITY];
    int write_index;
    int count;
    int sum;
} RingBuffer;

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

void ring_buffer_push(RingBuffer *buffer, int value) {
    if (buffer->count == BUFFER_CAPACITY) {
        buffer->sum -= buffer->data[buffer->write_index];
    } else {
        buffer->count += 1;
    }

    buffer->data[buffer->write_index] = value;
    buffer->sum += value;
    buffer->write_index = (buffer->write_index + 1) % BUFFER_CAPACITY;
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
    // Test cumulative sample updates.
    int sum = 0;
    int count = 0;
    add_sample(72, &sum, &count);
    assert(sum == 72);
    assert(count == 1);
    add_sample(75, &sum, &count);
    assert(sum == 147);
    assert(count == 2);
    // Test ring buffer initialization and first insertion.
    RingBuffer buffer = {0};
    assert(buffer.count == 0);
    assert(buffer.sum == 0);
    assert(buffer.write_index == 0);

    ring_buffer_push(&buffer, 72);
    assert(buffer.data[0] == 72);
    assert(buffer.count == 1);
    assert(buffer.sum == 72);
    assert(buffer.write_index == 1);
    // Fill the remaining nine slots.
    for (int v = 73; v <= 81; v++) {
        ring_buffer_push(&buffer, v);
    }
    assert(buffer.count == 10);
    assert(buffer.write_index == 0);
    assert(buffer.sum == 765);
    ring_buffer_push(&buffer, 82);
    assert(buffer.data[0] == 82);
    assert(buffer.count == 10);
    assert(buffer.write_index == 1);
    assert(buffer.sum == 775);
    assert(calculate_average(buffer.sum, buffer.count) == 77.5);
    printf("All tests passed!\n");
}

//Main Function
int main(void) {
    printf("Sensor system started!\n");
    run_tests();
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