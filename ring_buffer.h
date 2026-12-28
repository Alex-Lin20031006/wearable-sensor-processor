#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#define BUFFER_CAPACITY 10

// Initialize every member to zero before the first insertion.
typedef struct {
    int data[BUFFER_CAPACITY];
    int write_index; // Index of the next slot to replace.
    int count;       // Number of stored samples, from 0 to BUFFER_CAPACITY.
    int sum;         // Running sum of the currently stored samples.
} RingBuffer;

// Insert a sample in O(1) time, overwriting the oldest if the buffer is full.
// Requires a non-null, initialized buffer and updates whose intermediate and final sums fit int.
void ring_buffer_push(RingBuffer *buffer, int value);

#endif
