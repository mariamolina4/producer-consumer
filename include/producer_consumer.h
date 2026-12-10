
#ifndef PRODUCER_CONSUMER_H
#define PRODUCER_CONSUMER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <pthread.h>
#include "ring_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Producer-consumer structure that encapsulates a ring buffer
 * along with synchronization primitives.
 */
typedef struct
{
    ring_buffer_t buffer;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} producer_consumer_t;

/**
 * Initializes the producer-consumer structure with the provided
 * data array and buffer size.
 *
 * @pre pc must point to a valid structure that is not being used
 *      by other threads.
 * @pre data must point to a valid array containing at least
 *      buffer_size bytes.
 *
 * @param pc Pointer to the producer-consumer structure to initialize.
 * @param data Pointer to the data array to use as the buffer.
 * @param buffer_size Size of the data array (must be at least 2).
 * @return true if initialization is successful, false otherwise.
 *
 * @note If initialization fails, the structure must not be used.
 */
bool producer_consumer_init(producer_consumer_t *pc, uint8_t *data, size_t buffer_size);

/**
 * Destroys the producer-consumer structure and releases
 * its synchronization resources.
 *
 * @pre The structure must have been successfully initialized.
 * @pre No threads may be using the structure or waiting on its
 *      condition variables.
 *
 * @param pc Pointer to the producer-consumer structure to destroy.
 * @return true if destruction is successful, false otherwise.
 *
 * @note If destruction fails, the structure may remain partially
 *       destroyed and must not be used.
 * @note After successful destruction, the structure must be
 *       initialized again before being used.
 */
bool producer_consumer_destroy(producer_consumer_t *pc);

/**
 * Produces a byte and adds it to the ring buffer.
 *
 * @pre The structure must have been successfully initialized
 *      and not yet destroyed.
 *
 * Blocks while the buffer is full until space becomes available.
 *
 * @note If a synchronization error occurs after the byte has been
 * written, the function may return false even though the byte
 * has already been stored in the buffer.
 *
 * @param pc Pointer to the producer-consumer structure.
 * @param value The byte value to produce.
 * @return true if the operation is successful, false if an error occurs.
 */
bool producer_consumer_produce(producer_consumer_t *pc, uint8_t value);

/**
 * Consumes a byte from the ring buffer.
 *
 * @pre The structure must have been successfully initialized
 *      and not yet destroyed.
 *
 * Blocks while the buffer is empty until data becomes available.
 *
 * @note If a synchronization error occurs after the byte has been
 * read, the function may return false even though the byte
 * has already been retrieved from the buffer.
 *
 * @param pc Pointer to the producer-consumer structure.
 * @param value Pointer to the variable where the consumed byte will be stored.
 * @return true if the operation is successful, false if an error occurs.
 */
bool producer_consumer_consume(producer_consumer_t *pc, uint8_t *value);

#ifdef __cplusplus
}
#endif

#endif /* PRODUCER_CONSUMER_H */
