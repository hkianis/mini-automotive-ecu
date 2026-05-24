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
#include "ring_buffer_private.h"
#include "ring_buffer.h"

bool rb_is_buffer_healthy(const ring_buffer *rb)
{
    if (rb == NULL)
    {
        return false;
    }

    return (rb->storage != NULL) &&
           (rb->capacity > 0u) &&
           (rb->element_size > 0u) &&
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

    ring_buffer *rb1 = (ring_buffer *)rb;

    rb1->storage = storage;
    rb1->capacity = capacity;
    rb1->element_size = element_size;
    rb1->write_index = 0;
    rb1->read_index = 0;
    rb1->count = 0;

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

    if (!rb_is_buffer_healthy((ring_buffer *)rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    if (rb_is_full(rb))
    {
        return RB_ERROR_FULL;
    }

    ring_buffer *rb1 = (ring_buffer *)rb;

    uint8_t *destination = (uint8_t *)rb1->storage + (rb1->write_index * rb1->element_size);
    const uint8_t *source = (const uint8_t *)data;

    for (size_t i = 0; i < rb1->element_size; i++)
    {
        destination[i] = source[i];
    }

    rb1->write_index = (rb1->write_index + 1) % rb1->capacity;
    rb1->count++;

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

    if (!rb_is_buffer_healthy((ring_buffer *)rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    if (rb_is_empty(rb))
    {
        return RB_ERROR_EMPTY;
    }
    ring_buffer *rb1 = (ring_buffer *)rb;

    uint8_t *source = (uint8_t *)rb1->storage + (rb1->read_index * rb1->element_size);
    uint8_t *destination = (uint8_t *)data;

    for (size_t i = 0; i < rb1->element_size; i++)
    {
        destination[i] = source[i];
    }

    rb1->read_index = (rb1->read_index + 1) % rb1->capacity;
    rb1->count--;

    return RB_OK;
}

bool rb_is_empty(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return true;
    }

    const ring_buffer *rb1 = (const ring_buffer *)rb;

    if (!rb_is_buffer_healthy(rb1))
    {
        return true;
    }

    return (bool)(rb1->count == 0);
}

bool rb_is_full(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return false;
    }

    const ring_buffer *rb1 = (const ring_buffer *)rb;

    if (!rb_is_buffer_healthy(rb1))
    {
        return false;
    }

    return (bool)(rb1->count == rb1->capacity);
}

size_t rb_size(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0;
    }

    const ring_buffer *rb1 = (const ring_buffer *)rb;

    if (!rb_is_buffer_healthy(rb1))
    {
        return 0u;
    }


    return rb1->count;
}

size_t rb_capacity(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0u;
    }

    const ring_buffer *rb1 = (const ring_buffer *)rb;

    if (!rb_is_buffer_healthy(rb1))
    {
        return 0u;
    }


    return rb1->capacity;
}

size_t rb_free_space(
    const ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return 0u;
    }

    const ring_buffer *rb1 = (const ring_buffer *)rb;

    if (!rb_is_buffer_healthy(rb1))
    {
        return 0u;
    }

    return (size_t)(rb1->capacity - rb1->count);
}

rb_status_t rb_reset(
    ring_buffer_t *rb)
{
    if (rb == NULL)
    {
        return RB_ERROR_NULL_POINTER;
    }

    if (!rb_is_buffer_healthy((ring_buffer *)rb))
    {
        return RB_ERROR_CORRUPTED;
    }

    ring_buffer *rb1 = (ring_buffer *)rb;

    rb1->read_index = 0;
    rb1->write_index = 0;
    rb1->count = 0;

    return RB_OK;
}
/* Implementation here */