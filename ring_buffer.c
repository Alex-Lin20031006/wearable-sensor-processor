#include "ring_buffer.h"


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