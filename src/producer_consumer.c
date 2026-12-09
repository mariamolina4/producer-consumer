#include "producer_consumer.h"

/**
 * Initializes the producer-consumer structure with the provided
 * data array and buffer size.
 *
 * @param pc Pointer to the producer-consumer structure to initialize.
 * @param data Pointer to the data array to use as the buffer.
 * @param buffer_size Size of the data array (must be at least 2).
 * @return true if initialization is successful, false otherwise.
 */
bool producer_consumer_init(producer_consumer_t *pc, uint8_t *data, size_t buffer_size)
{
    if (pc == NULL) {
        return false;
    }

    if (!ring_buffer_init(&pc->buffer, data, buffer_size)) {
        return false;
    }

    if (pthread_mutex_init(&pc->mutex, NULL) != 0) {
        return false;
    }

    if (pthread_cond_init(&pc->not_empty, NULL) != 0) {
        pthread_mutex_destroy(&pc->mutex);
        return false;
    }

    if (pthread_cond_init(&pc->not_full, NULL) != 0) {
        pthread_cond_destroy(&pc->not_empty);
        pthread_mutex_destroy(&pc->mutex);
        return false;
    }

    return true;
}

/**
 * Destroys the producer-consumer structure and cleans up any resources.
 * The function must only be called when no threads are using the structure.
 * If destruction fails, the structure may remain partially destroyed.
 *
 * @param pc Pointer to the producer-consumer structure to destroy.
 * @return true if destruction is successful, false otherwise.
 */
bool producer_consumer_destroy(producer_consumer_t *pc)
{
    if (pc == NULL) {
        return false;
    }

    if (pthread_cond_destroy(&pc->not_full) != 0) {
        return false;
    }

    if (pthread_cond_destroy(&pc->not_empty) != 0) {
        return false;
    }

    if (pthread_mutex_destroy(&pc->mutex) != 0) {
        return false;
    }

    return true;
}

/**
 * Produces a byte and adds it to the ring buffer.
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
bool producer_consumer_produce(producer_consumer_t *pc, uint8_t value)
{
    if (pc == NULL) {
        return false;
    }

    if (pthread_mutex_lock(&pc->mutex) != 0) {
        return false;
    }

    while (ring_buffer_is_full(&pc->buffer)) {
        if (pthread_cond_wait(&pc->not_full, &pc->mutex) != 0) {
            pthread_mutex_unlock(&pc->mutex);
            return false;
        }
    }

    if (!ring_buffer_write(&pc->buffer, value)) {
        pthread_mutex_unlock(&pc->mutex);
        return false;
    }

    if (pthread_cond_signal(&pc->not_empty) != 0) {
        pthread_mutex_unlock(&pc->mutex);
        return false;
    }

    if (pthread_mutex_unlock(&pc->mutex) != 0) {
        return false;
    }

    return true;
}

/**
 * Consumes a byte from the ring buffer.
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
bool producer_consumer_consume(producer_consumer_t *pc, uint8_t *value)
{
    if (pc == NULL || value == NULL) {
        return false;
    }

    if (pthread_mutex_lock(&pc->mutex) != 0) {
        return false;
    }

    while (ring_buffer_is_empty(&pc->buffer)) {
        if (pthread_cond_wait(&pc->not_empty, &pc->mutex) != 0) {
            pthread_mutex_unlock(&pc->mutex);
            return false;
        }
    }

    if (!ring_buffer_read(&pc->buffer, value)) {
        pthread_mutex_unlock(&pc->mutex);
        return false;
    }

    if (pthread_cond_signal(&pc->not_full) != 0) {
        pthread_mutex_unlock(&pc->mutex);
        return false;
    }

    if (pthread_mutex_unlock(&pc->mutex) != 0) {
        return false;
    }

    return true;
}