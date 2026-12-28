#ifdef NDEBUG
#undef NDEBUG
#endif

#include <stdio.h>
#include <assert.h>
#include "ring_buffer.h"
#include "sensor_utils.h"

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

int main(void) {
    run_tests();
    return 0;
}