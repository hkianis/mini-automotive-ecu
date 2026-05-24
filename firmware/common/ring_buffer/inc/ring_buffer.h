#ifndef RING_BUFFER_H
#define RING_BUFFER_H
/**
 * @file ring_buffer.h
 * @brief Public interface for the fixed-size ring buffer module.
 *
 * This module provides a statically allocated FIFO ring buffer for embedded use.
 * It does not use dynamic memory allocation and is intended for deterministic
 * runtime behavior.
 *
 * @note This module is not thread-safe unless protected by the caller.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>


/**
 * @brief Aligned size of the internal ring_buffer structure.
 *
 * @details Computes sizeof(void*) + 5*sizeof(size_t) and rounds up to
 *          sizeof(max_align_t). The public ring_buffer_t handle uses this
 *          size together with max_align_t to keep the private object properly
 *          aligned while hiding internal attributes from the caller.
 */
#define RB_ALIGN_UP(value, alignment) \
    ((((value) + ((alignment) - 1u)) / (alignment)) * (alignment))

#define RING_BUFFER_STRUCT_SIZE \
    RB_ALIGN_UP((sizeof(void *) + (5u * sizeof(size_t))), sizeof(max_align_t))

/**
 * @brief Ring buffer status codes
 */
typedef enum
{
    RB_OK = 0,
    RB_ERROR_CORRUPTED,
    RB_ERROR_NULL_POINTER,
    RB_ERROR_INVALID_ARGUMENT,
    RB_ERROR_FULL,
    RB_ERROR_EMPTY
} rb_status_t;

/**
 * @brief Ring buffer typedef
 */
typedef union
{
    max_align_t align;
    uint8_t storage[RING_BUFFER_STRUCT_SIZE];
} ring_buffer_t;

/**
 * @brief Validates arguments and initializes an empty ring buffer instance.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @param[in]   storage Pointer to the storage allocated by caller.
 * @param[in]   capacity Total capacity of the buffer
 * @param[in]   element_size Size of each buffer element.
 * @return RB_OK if initilizes successfully.
 * @return RB_ERROR_NULL_POINTER if either rb or storage pointers are null.
 * @return RB_ERROR_INVALID_ARGUMENT if either capacity or element_size are 0.
 */
rb_status_t rb_init(
    ring_buffer_t *rb,
    void *storage,
    size_t capacity,
    size_t element_size);

/**
 * @brief Copies one configured-size element into the buffer if space exists.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @param[in]   data Pointer to source data to be stored in the buffer.
 * @return Buffer status code.
 *
 * @note The ring buffer does not copy or lock the source data to prevent
 *       changes during writing to buffer. If the caller modifies the memory
 *       pointed to by data while rb_write is executing, the behavior is
 *       undefined. The caller must guarantee that the data remains constant
 *       until the write completes.
 */
rb_status_t rb_write(
    ring_buffer_t *rb,
    const void *data);

/**
 * @brief Copies the oldest unread element out of the buffer if data exists.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @param[in]   data Pointer to destination data to be written.
 * @return Buffer status code.
 *
 * @note The ring buffer does not lock the destination data to prevent
 *       changes during writing. If the caller modifies the memory pointed to
 *       by data while rb_read is executing, the behavior is undefined.
 */
rb_status_t rb_read(
    ring_buffer_t *rb,
    void *data);

/**
 * @brief Returns whether the current stored element count is zero.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return true if buffer is empty or rb is NULL.
 * @return false if buffer is not empty .
 */
bool rb_is_empty(
    const ring_buffer_t *rb);

/**
 * @brief Returns whether the current stored element count equals capacity.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return true if buffer is full.
 * @return false if buffer is not full or rb is NULL.
 */
bool rb_is_full(
    const ring_buffer_t *rb);

/**
 * @brief Returns the number of currently stored elements.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return The number of currently stored elements or bytes.
 * @return 0 if rb is NULL.
 */
size_t rb_size(
    const ring_buffer_t *rb);

/**
 * @brief Returns the total configured element capacity.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return The total capacity of the ring buffer.
 * @return 0 if rb is NULL.
 */
size_t rb_capacity(
    const ring_buffer_t *rb);

/**
 * @brief Returns the number of additional elements that can be written.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return The remaining writable space in the buffer.
 * @return 0 if rb is NULL.
 */
size_t rb_free_space(
    const ring_buffer_t *rb);

/**
 * @brief Restores the empty state without erasing storage memory.
 *
 * @param[in]   rb Pointer to the ring buffer instance provided by caller.
 * @return The reset operation status
 */
rb_status_t rb_reset(
    ring_buffer_t *rb);

#endif // RING_BUFFER_H