#ifndef RING_BUFFER_PRIVATE_H
#define RING_BUFFER_PRIVATE_H
/**
 * @file ring_buffer.h
 * @brief Private interface for the fixed-size ring buffer module.
 *
 * This module provides a statically allocated FIFO ring buffer for embedded use.
 * It does not use dynamic memory allocation and is intended for deterministic
 * runtime behavior.
 *
 * @note This module is not thread-safe unless protected by the caller.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Ring buffer typedef
 */
typedef struct
{
    void *storage;       /**< Pointer to the storage created by the caller.*/
    size_t capacity;     /**< Total capacity of the buffer.*/
    size_t element_size; /**< Buffer element size.*/
    size_t read_index;   /**< Read index of the buffer.*/
    size_t write_index;  /**< Write index of the buffer.*/
    size_t count;        /**< Number of the stored element.*/
} ring_buffer;

/**
 * @brief Check ring buffer health.
 *
 * The following conditons whould be always checked before any ring buffer 
 * operations except initialization:
 *  - storage != NULL
 *  - capacity > 0
 *  - element_size > 0
 *  - read_index < capacity
 *  - write_index < capacity
 *  - count <= capacity
 */
bool rb_is_buffer_healthy(const ring_buffer *rb);

#endif // RING_BUFFER_PRIVATE_H