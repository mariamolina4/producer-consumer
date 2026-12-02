
#include "ring_buffer.h"

/**
 * Validates the ring buffer structure.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return true if the ring buffer is valid, false otherwise.
 */
static bool ring_buffer_is_valid(const ring_buffer_t *rb)
{
    return rb != NULL &&
           rb->data != NULL &&
           rb->buffer_size >= 2 &&
           rb->head < rb->buffer_size &&
           rb->tail < rb->buffer_size;
}

/**
 * Initializes the ring buffer with the provided data array and buffer size.
 *
 * @param rb Pointer to the ring buffer structure to initialize.
 * @param data Pointer to the data array to use as the buffer.
 * @param buffer_size Size of the data array (must be at least 2).
 * @return true if initialization is successful, false otherwise.
 */
bool ring_buffer_init(ring_buffer_t *rb, uint8_t *data, size_t buffer_size)
{
    if (rb == NULL) {
        return false;
    }

    if (data == NULL || buffer_size < 2) {
        return false;
    }

    rb->data = data;
    rb->head = 0;
    rb->tail = 0;
    rb->buffer_size = buffer_size;

    return true;
}

/**
 * Writes a byte to the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @param value The byte value to write to the buffer.
 * @return true if the write operation is successful, false if the buffer is full or invalid.
 */
bool ring_buffer_write(ring_buffer_t *rb, uint8_t value)
{
    if (rb == NULL) {
        return false;
    }

    if (rb->data == NULL || rb->buffer_size == 0) {
        return false;
    }

    if (ring_buffer_is_full(rb)) {
        return false;
    }

    rb->data[rb->head] = value;
    rb->head = (rb->head + 1) % rb->buffer_size;

    return true;
}

/**
 * Reads a byte from the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @param value Pointer to the variable where the read byte will be stored.
 * @return true if the read operation is successful, false if the buffer is empty or invalid.
 */
bool ring_buffer_read(ring_buffer_t *rb, uint8_t *value)
{
    if (rb == NULL) {
        return false;
    }

    if (rb->data == NULL || rb->buffer_size < 2 || value == NULL) {
        return false;
    }

    if (ring_buffer_is_empty(rb)) {
        return false;
    }

    *value = rb->data[rb->tail];
    rb->tail = (rb->tail + 1) % rb->buffer_size;

    return true;
}

/**
 * Checks if the ring buffer is empty.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return true if the buffer is empty, false otherwise.
 */
bool ring_buffer_is_empty(const ring_buffer_t *rb)
{
    if (!ring_buffer_is_valid(rb)) {
        return false;
    }

    return rb->head == rb->tail;
}

/**
 * Checks if the ring buffer is full.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return true if the buffer is full, false otherwise.
 */
bool ring_buffer_is_full(const ring_buffer_t *rb)
{
    if (!ring_buffer_is_valid(rb)) {
        return false;
    }

    return (rb->head + 1) % rb->buffer_size == rb->tail;
}

/**
 * Returns the current number of elements in the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return The number of elements in the buffer, or 0 if the buffer is invalid.
 */
size_t ring_buffer_size(const ring_buffer_t *rb)
{
    if (!ring_buffer_is_valid(rb)) {
        return false;
    }

    return (rb->head - rb->tail + rb->buffer_size) % rb->buffer_size;
}

/**
 * Returns the capacity of the ring buffer (maximum number of elements it can hold).
 *
 * @param rb Pointer to the ring buffer structure.
 * @return The capacity of the buffer, or 0 if the buffer is invalid.
 */
size_t ring_buffer_capacity(const ring_buffer_t *rb)
{
    if (!ring_buffer_is_valid(rb)) {
        return false;
    }

    return rb->buffer_size - 1;
}
