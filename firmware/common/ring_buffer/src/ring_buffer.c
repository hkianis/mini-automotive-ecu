/**
 * @file ring_buffer.c
 * @brief Implementation of the fixed-size ring buffer module.
 *
 * This file contains the internal implementation of the ring buffer API declared
 * in ring_buffer.h.
 *
 * @note Internal helper functions and private state shall not be used outside
 * this module.
 */

#include "ring_buffer.h"

/**
 * @brief Ring buffer typedef
 */
struct ring_buffer
{
    void *storage;       /**< Pointer to the storage created by the caller.*/
    size_t capacity;     /**< Total capacity of the buffer.*/
    size_t element_size; /**< Buffer element size.*/
    size_t read_index;   /**< Read index of the buffer.*/
    size_t write_index;  /**< Write index of the buffer.*/
    size_t count;        /**< Number of the stored element.*/
};

/**
 * @brief Check ring buffer health.
 *
 * @details The following conditons whould be laways checked before any
 *          ring buffer operations excet initialization.
 *          - storage != NULL
 *          - capacity > 0
 *          - element_size > 0
 *          - read_index < capacity
 *          - write_index < capacity
 *          - count <= capacity
 */
bool rb_is_buffer_healthy(ring_buffer_t *rb)
{
    return (rb->storage != NULL) &&
           rb->capacity &&
           rb->element_size &&
           (rb->read_index < rb->capacity) &&
           (rb->write_index < rb->capacity) &&
           (rb->count <= rb->capacity);
}

rb_status_t rb_init(
    ring_buffer_t *rb,
    void *storage,
    size_t capacity,
    size_t element_size)
{
    if (rb == NULL || storage == NULL)
    {
        return RB_ERROR_NULL_POINTER;
    }

    if (capacity == 0 || element_size == 0)
    {
        return RB_ERROR_INVALID_ARGUMENT;
    }

    rb->storage = storage;
    rb->capacity = capacity;
    rb->element_size = element_size;
    rb->write_index = 0;
    rb->read_index = 0;
    rb->count = 0;

    return RB_OK;
}

rb_status_t rb_write(
    ring_buffer_t *rb,
    const void *data)
{

    if (rb == NULL || data == NULL)
    {
        return RB_ERROR_NULL_POINTER;
    }

    if (!rb_is_buffer_healthy(rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    if (rb_is_full(rb))
    {
        return RB_ERROR_FULL;
    }

    uint8_t *destination = (uint8_t *)rb->storage + (uint8_t)(rb->write_index * rb->element_size);
    const uint8_t *source = (const uint8_t *)data;

    for (size_t i = 0; i < rb->element_size; i++)
    {
        destination[i] = source[i];
    }

    rb->write_index = (rb->write_index + 1) % rb->capacity;
    rb->count++;

    return RB_OK;
}

rb_status_t rb_read(
    ring_buffer_t *rb,
    void *data)
{

    if (rb == NULL || data == NULL)
    {
        return RB_ERROR_NULL_POINTER;
    }

    if (!rb_is_buffer_healthy(rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    if (rb_is_empty(rb))
    {
        return RB_ERROR_EMPTY;
    }

    uint8_t *source = (uint8_t *)rb->storage + (uint8_t)(rb->read_index * rb->element_size);
    uint8_t *destination = (uint8_t *)data;

    for (size_t i = 0; i < rb->element_size; i++)
    {
        destination[i] = source[i];
    }

    rb->read_index = (rb->read_index + 1) % rb->capacity;
    rb->count--;

    return RB_OK;
}

bool rb_is_empty(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return true;
    }

    return (bool)(rb->count == 0);
}

bool rb_is_full(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return false;
    }

    return (bool)(rb->count == rb->capacity);
}

size_t rb_size(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0;
    }

    return rb->count;
}

size_t rb_capacity(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0;
    }

    return rb->capacity;
}

size_t rb_free_space(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0;
    }

    return (size_t)(rb->capacity - rb->count);
}

rb_status_t rb_reset(
    ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return RB_ERROR_NULL_POINTER;
    }

    if (!rb_is_buffer_healthy(rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    rb->read_index = 0;
    rb->write_index = 0;
    rb->count = 0;

    return RB_OK;
}
/* Implementation here */