#include "ring_buffer.h"
#include <stdlib.h>
int rb_init(RingBuffer *rb, size_t capacity) {
    if (!rb || capacity == 0) return -1;
    rb->data = (float *)malloc(capacity * sizeof(float));
    if (!rb->data) return -1;
    rb->capacity = capacity; rb->head = 0; rb->count = 0;
    return 0;
}
void rb_free(RingBuffer *rb) { if (rb) { free(rb->data); rb->data = NULL; } }
void rb_push(RingBuffer *rb, float value) {
    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % rb->capacity;   /* wrap around */
    if (rb->count < rb->capacity) rb->count++;
}
float rb_average(const RingBuffer *rb) {
    if (!rb || rb->count == 0) return 0.0f;
    float sum = 0.0f;
    for (size_t i = 0; i < rb->count; i++) sum += rb->data[i];
    return sum / (float)rb->count;
}
float rb_latest(const RingBuffer *rb) {
    if (!rb || rb->count == 0) return 0.0f;
    return rb->data[(rb->head + rb->capacity - 1) % rb->capacity];
}
