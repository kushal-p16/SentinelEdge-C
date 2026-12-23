#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include <stddef.h>
/* Fixed-capacity circular buffer: the classic embedded pattern for
   streaming sensor samples without shifting array elements. */
typedef struct {
    float *data;      /* dynamically allocated storage */
    size_t capacity;
    size_t head;      /* next write position */
    size_t count;     /* valid samples stored */
} RingBuffer;
int  rb_init(RingBuffer *rb, size_t capacity);
void rb_free(RingBuffer *rb);
void rb_push(RingBuffer *rb, float value);
float rb_average(const RingBuffer *rb);
float rb_latest(const RingBuffer *rb);
#endif
