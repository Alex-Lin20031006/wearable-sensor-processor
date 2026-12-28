#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#define BUFFER_CAPACITY 10

typedef struct {
    int data[BUFFER_CAPACITY];
    int write_index;
    int count;
    int sum;
} RingBuffer;

void ring_buffer_push(RingBuffer *buffer, int value);

#endif