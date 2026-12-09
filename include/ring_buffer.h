
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Ring buffer structure */
typedef struct
{
    uint8_t *data;
    size_t head;
    size_t tail;
    size_t buffer_size;

} ring_buffer_t;

/**
 * Initializes the ring buffer with the provided data array and buffer size.
 *
 * @param rb Pointer to the ring buffer structure to initialize.
 * @param data Pointer to the data array to use as the buffer.
 * @param buffer_size Size of the data array (must be at least 2).
 * @return true if initialization is successful, false otherwise.
 */
bool ring_buffer_init(ring_buffer_t *rb, uint8_t *data, size_t buffer_size);

/**
 * Writes a byte to the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @param value The byte value to write to the buffer.
 * @return true if the write operation is successful, false if the buffer is full or invalid.
 */
bool ring_buffer_write(ring_buffer_t *rb, uint8_t value);

/**
 * Reads a byte from the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @param value Pointer to the variable where the read byte will be stored.
 * @return true if the read operation is successful, false if the buffer is empty or invalid.
 */
bool ring_buffer_read(ring_buffer_t *rb, uint8_t *value);

/**
 * Checks if the ring buffer is empty.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return true if the buffer is empty, false otherwise.
 */
bool ring_buffer_is_empty(const ring_buffer_t *rb);

/**
 * Checks if the ring buffer is full.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return true if the buffer is full, false otherwise.
 */
bool ring_buffer_is_full(const ring_buffer_t *rb);

/**
 * Returns the current number of elements in the ring buffer.
 *
 * @param rb Pointer to the ring buffer structure.
 * @return The number of elements in the buffer, or 0 if the buffer is invalid.
 */
size_t ring_buffer_size(const ring_buffer_t *rb);

/**
 * Returns the capacity of the ring buffer (maximum number of elements it can hold).
 *
 * @param rb Pointer to the ring buffer structure.
 * @return The capacity of the buffer, or 0 if the buffer is invalid.
 */
size_t ring_buffer_capacity(const ring_buffer_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* RING_BUFFER_H */
