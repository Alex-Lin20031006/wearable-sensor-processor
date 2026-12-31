#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>

#include "ring_buffer.h"
#include "sensor_utils.h"

static void test_sample_count(void) {
    assert(is_valid_sample_count(-1, 5) == 0);
    assert(is_valid_sample_count(0, 5) == 1);
    assert(is_valid_sample_count(1, 5) == 1);
    assert(is_valid_sample_count(5, 5) == 1);
    assert(is_valid_sample_count(6, 5) == 0);
}

static void test_average(void) {
    assert(calculate_average(10, 2) == 5.0);
    assert(calculate_average(72, 1) == 72.0);
    assert(calculate_average(7, 2) == 3.5);
}

static void test_add_sample(void) {
    int sum = 0;
    int count = 0;
    add_sample(72, &sum, &count);
    assert(sum == 72);
    assert(count == 1);
    add_sample(75, &sum, &count);
    assert(sum == 147);
    assert(count == 2);
}

static void test_ring_buffer(void) {
    // Check the empty buffer before inserting samples.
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

    // The 12-sample demo should retain exactly samples 74–83.
    ring_buffer_push(&buffer, 83);
    assert(buffer.data[1] == 83);
    assert(buffer.count == 10);
    assert(buffer.write_index == 2);
    assert(buffer.sum == 785);
    assert(calculate_average(buffer.sum, buffer.count) == 78.5);
    for (int i = 2; i < BUFFER_CAPACITY; i++) {
        assert(buffer.data[i] == 72 + i);
    }
    ring_buffer_push(&buffer, 90);
    ring_buffer_push(&buffer, 65);
    assert(buffer.data[3] == 65);
    assert(buffer.count == 10);
    assert(buffer.write_index == 4);
    assert(buffer.sum == 791);
}

static void test_multiple_wraparounds(void) {
    RingBuffer buffer = {0};

    for (int i = 1; i <= 35; i++) {
        ring_buffer_push(&buffer, i);
    }
    assert(buffer.count == 10);
    assert(buffer.write_index == 5);
    assert(buffer.sum == 305);
}

static void test_parse_heart_rate(void) {
    //test 1
    int bpm = 50;
    int result = parse_heart_rate("78\n", &bpm);
    assert(result == 1);
    assert(bpm == 78);
    //test 2
    bpm = 50;
    result = parse_heart_rate("78abc\n", &bpm);
    assert(result == 0);
    assert(bpm == 50);
    //Boundary Value Test 1
    bpm = 50;
    result = parse_heart_rate("0\n", &bpm);
    assert(result == 0);
    assert(bpm == 50);
    //Boundary Value Test 2
    bpm = 50;
    result = parse_heart_rate("1\n", &bpm);
    assert(result == 1);
    assert(bpm == 1);
    //Boundary Value Test 3
    bpm = 50;
    result = parse_heart_rate("250\n", &bpm);
    assert(result == 1);
    assert(bpm == 250);
    //Boundary Value Test 4
    bpm = 50;
    result = parse_heart_rate("251\n", &bpm);
    assert(result == 0);
    assert(bpm == 50);

    bpm = 50;
    result = parse_heart_rate("abc\n", &bpm);
    assert(result == 0);
    assert(bpm == 50);
    //Integer Overflow
    bpm = 50;
    result = parse_heart_rate("9999999999999999999999\n", &bpm);
    assert(result == 0);
    assert(bpm == 50);

    result = parse_heart_rate(NULL, &bpm);
    assert(result == 0);
    assert(bpm == 50);
    result = parse_heart_rate("78", NULL);
    assert(result == 0);
}

int main(void) {
    test_sample_count();
    test_average();
    test_add_sample();
    test_ring_buffer();
    test_multiple_wraparounds();
    test_parse_heart_rate();
    printf("All tests passed!\n");
    return 0;
}
