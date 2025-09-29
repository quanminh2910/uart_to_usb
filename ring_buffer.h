/* ring_buffer.h */
#pragma once
#include <stdint.h>
#include <stdbool.h>

// Must be a power of 2 for efficient bitwise-AND wrapping
#define RING_BUFFER_SIZE 256

typedef struct {
    uint8_t buffer[RING_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} ring_buffer_t;

void rb_init(ring_buffer_t *rb);
bool rb_put(ring_buffer_t *rb, uint8_t data);
bool rb_get(ring_buffer_t *rb, uint8_t *data);
bool rb_is_empty(ring_buffer_t *rb);
// Returns true if the buffer is full
bool rb_is_full(ring_buffer_t *rb);