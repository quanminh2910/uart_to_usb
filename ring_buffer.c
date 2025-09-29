/* ring_buffer.c */
#include "ring_buffer.h"

void rb_init(ring_buffer_t *rb) {
    rb->head = 0;
    rb->tail = 0;
}

bool rb_is_empty(ring_buffer_t *rb) {
    return (rb->head == rb->tail);
}

// Returns true on success, false if buffer is full
bool rb_put(ring_buffer_t *rb, uint8_t data) {
    uint16_t next_head = (rb->head + 1) & (RING_BUFFER_SIZE - 1);

    if (next_head == rb->tail) {
        return false; // Buffer is full
    }

    rb->buffer[rb->head] = data;
    rb->head = next_head;
    return true;
}

// Returns true on success, false if buffer is empty
bool rb_get(ring_buffer_t *rb, uint8_t *data) {
    if (rb_is_empty(rb)) {
        return false; // Buffer is empty
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & (RING_BUFFER_SIZE - 1);
    return true;
}
// Returns true if the buffer is full
bool rb_is_full(ring_buffer_t *rb) {
    return ((rb->head + 1) & (RING_BUFFER_SIZE - 1)) == rb->tail;
}


