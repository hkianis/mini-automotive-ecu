#include <stdint.h>
#include <assert.h>
#include "ring_buffer.h"

static void test_rb_init(void)
{
    size_t capacity = 5u;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    rb_status_t status;
    status = rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* rb-init returns RB_OK if buffer is initialized successfully. */
    assert(status == RB_OK);

    /* Init should return RB_ERROR_INVALID_ARGUMENT if capacity or element size is zero. */
    status = rb_init(&rb, storage, 0, sizeof(uint8_t));
    assert(status == RB_ERROR_INVALID_ARGUMENT);

    status = rb_init(&rb, storage, capacity, 0);
    assert(status == RB_ERROR_INVALID_ARGUMENT);
}
static void test_rb_write_single_data()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data = 25;

    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* rb_write returns RB_OK after writing only one value.*/
    assert(rb_write(&rb, &data) == RB_OK);
}
static void test_rb_read_single_data()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data_in = 25;
    uint8_t read_data;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Write 1 value into buffer. */
    rb_write(&rb, &data_in);

    /* rb_read returns RB_OK and the correct data in case of successful read.*/
    assert(rb_read(&rb, &read_data) == RB_OK && read_data == data_in);
}
static void test_rb_fifo_ordering()
{
    size_t capacity = 5u;
    int8_t storage[capacity];
    ring_buffer_t rb;
    int8_t data_in[10] = {56, -34, INT8_MAX, INT8_MIN, -25, 90, 84, 0, 12, -89};
    int8_t data_out[10];

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(int8_t));

    /* Multiple values will be written into buffer and they will be readout from 
       buffer. No values should be missed and they have to be read in the FIFO
       order.*/
    rb_write(&rb, &data_in[0]);
    rb_write(&rb, &data_in[1]);
    rb_write(&rb, &data_in[2]);
    rb_write(&rb, &data_in[3]);

    rb_read(&rb, &data_out[0]);

    rb_write(&rb, &data_in[4]);
    rb_write(&rb, &data_in[5]);

    rb_read(&rb, &data_out[1]);
    rb_read(&rb, &data_out[2]);
    rb_read(&rb, &data_out[3]);

    rb_write(&rb, &data_in[6]);
    rb_write(&rb, &data_in[7]);
    rb_write(&rb, &data_in[8]);

    rb_read(&rb, &data_out[4]);
    rb_read(&rb, &data_out[5]);
    rb_read(&rb, &data_out[6]);
    rb_read(&rb, &data_out[7]);

    rb_write(&rb, &data_in[9]);

    rb_read(&rb, &data_out[8]);
    rb_read(&rb, &data_out[9]);

    for (size_t i = 0; i < 10; i++)
    {
        assert(data_in[i] == data_out[i]);
    }
}
static void test_rb_reset_behavior()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data_in = 25;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Write 2 values into buffer. */
    rb_write(&rb, &data_in);
    rb_write(&rb, &data_in);

    /* rb_reset will reset the buffer and returns RB_OK. */
    assert(rb_reset(&rb) == RB_OK && rb_size(&rb) == 0);

    /* rb_reset returns RB_ERROR_NULL_POINTER if rb is NULL. */
    assert(rb_reset((ring_buffer_t *)NULL) == RB_ERROR_NULL_POINTER);
}
static void test_rb_empty_detection()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* rb_is_empty returns true if the buffer is empty. */
    assert(rb_is_empty(&rb) == true);
}
static void test_rb_read_empty_does_not_modify_output(void)
{
    uint8_t storage[2];
    ring_buffer_t rb;
    uint8_t output = 0xAA;

    assert(rb_init(&rb, storage, 2u, sizeof(uint8_t)) == RB_OK);
    assert(rb_read(&rb, &output) == RB_ERROR_EMPTY);
    assert(output == 0xAA);
}
static void test_rb_full_detection()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data = 25;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Write data into the buffer until it reaches full capacity. */
    for (size_t i = 0; i < capacity; i++)
    {
        rb_write(&rb, &data);
    }

    /* rb_is_full returns true if the buffer is full. */
    assert(rb_is_full(&rb) == true);
}
static void test_rb_free_space()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data = 25;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Write two values into buffer. */
    rb_write(&rb, &data);
    rb_write(&rb, &data);

    /* rb_free_space returns the current free space left in buffer. */

    assert(rb_free_space(&rb) == 8);

    /* rb_free_space returns 0 if rb pointer is NULL. */
    assert(rb_free_space((ring_buffer_t *)NULL) == 0);
}
static void test_rb_size()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data = 25;

    /* Initialize the buffer. */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Write two values into buffer. */
    rb_write(&rb, &data);
    rb_write(&rb, &data);

    /* rb_size returns the size of data stored in buffer. */
    assert(rb_size(&rb) == 2);

    /* rb_size returns 0 if rb pointer is NULL. */
    assert(rb_size((ring_buffer_t *)NULL) == 0);
}
static void test_rb_capacity_size_queries()
{
    size_t capacity = 10;
    uint8_t storage[capacity];
    ring_buffer_t rb;

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* rb_capacity returns the capacity of buffer. */
    assert(rb_capacity(&rb) == 10);

    /* rb_capacity returns 0 if rb pointer is NULL. */
    assert(rb_capacity((ring_buffer_t *)NULL) == 0);
}
static void test_rb_wrap_around_behavior()
{
    /* This behavior has been automatically tested in fifo ordering. */
    test_rb_fifo_ordering();
}
static void test_rb_invalid_argument_handling()
{
    size_t capacity = 5u;
    uint8_t storage[capacity];
    ring_buffer_t rb;

    /* rb_init returns RB_INVALID_ARGUMENT if
      - capacity = 0 or
      - element_size = 0 */
    assert(rb_init(&rb, storage, 0, sizeof(uint8_t)) == RB_ERROR_INVALID_ARGUMENT);
    assert(rb_init(&rb, storage, capacity, 0) == RB_ERROR_INVALID_ARGUMENT);
}
static void test_rb_capacity_equal_to_one()
{
    size_t capacity = 1u;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data_in = 42u;
    uint8_t data_out = 0u;

    /* rb_init returns RB_OK if initialization is successful for the capacity = 1. */
    assert(rb_init(&rb, storage, 1u, sizeof(uint8_t)) == RB_OK);
    assert(rb_is_empty(&rb) == true);

    assert(rb_write(&rb, &data_in) == RB_OK);
    assert(rb_is_full(&rb) == true);
    assert(rb_write(&rb, &data_in) == RB_ERROR_FULL);

    assert(rb_read(&rb, &data_out) == RB_OK);
    assert(data_out == 42u);
    assert(rb_is_empty(&rb) == true);
}
static void test_rb_null_pointers()
{
    size_t capacity = 5u;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    rb_status_t status;
    uint8_t data = 25;

    /* rb_init RB_ERROR_NULL_POINTER if buffer or storage pointers are NULL.*/
    assert(rb_init((ring_buffer_t *)NULL, storage, capacity, sizeof(uint8_t)) == RB_ERROR_NULL_POINTER);
    assert(rb_init(&rb, NULL, capacity, sizeof(uint8_t)) == RB_ERROR_NULL_POINTER);

    /* rb_write returns RB_ERROR_NULL_POINTER if rb or data pointers is NULL. */
    status = rb_write((ring_buffer_t *)NULL, &data);
    assert(status == RB_ERROR_NULL_POINTER);

    status = rb_write(&rb, NULL);
    assert(status == RB_ERROR_NULL_POINTER);

    /* rb_read returns RB_ERROR_NULL_POINTER if rb or data pointers is NULL. */
    status = rb_read((ring_buffer_t *)NULL, &data);
    assert(status == RB_ERROR_NULL_POINTER);

    status = rb_read(&rb, NULL);
    assert(status == RB_ERROR_NULL_POINTER);

    /* rb_is_full returns false if rb pointer is NULL. */
    assert(rb_is_full((ring_buffer_t *)NULL) == false);

    /* rb_is_empty returns true if rb pointer is NULL. */
    assert(rb_is_empty((ring_buffer_t *)NULL) == true);
}
static void test_rb_zero_capacity()
{
    size_t capacity = 5u;
    uint8_t storage[capacity];
    ring_buffer_t rb;

    /* rb_init returns RB_INVALID_ARGUMENT if the capacity = 0. */
    assert(rb_init(&rb, storage, 0, sizeof(uint8_t)) == RB_ERROR_INVALID_ARGUMENT);
}
static void test_rb_reading_from_empty_buffer()
{
    size_t capacity = 5u;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data;

    /* Initialize the buffer. */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* rb_read returns RB_ERROR_EMPTY if buffer is empty. */
    assert(rb_read(&rb, &data) == RB_ERROR_EMPTY);
}
static void test_rb_writing_to_full_buffer()
{
    size_t capacity = 1u;
    uint8_t storage[capacity];
    ring_buffer_t rb;
    uint8_t data = 24;

    /* Initialize the buffer. */
    rb_init(&rb, storage, capacity, sizeof(uint8_t));

    /* Fill buffer with value. */
    rb_write(&rb, &data);

    /* rb_write returns RB_ERROR_FULL when the buffer is full. */
    assert(rb_write(&rb, &data) == RB_ERROR_FULL);
}
static void test_rb_repeated_wrap_around_operations()
{
    size_t capacity = 5u;
    int8_t storage[capacity];
    ring_buffer_t rb;
    int8_t data_in[11] = {56, -34, INT8_MAX, INT8_MIN, -25, 90, 84, 0, 12, -89, 22};
    int8_t data_out[11];

    /* Initialize the buffer.   */
    rb_init(&rb, storage, capacity, sizeof(int8_t));

    /* Multiple values will be written into buffer and they will or readout from
       buffer. No values should be missed and they have to be read in the FIFO
       order. */
    rb_write(&rb, &data_in[0]);
    rb_write(&rb, &data_in[1]);
    rb_write(&rb, &data_in[2]);
    rb_write(&rb, &data_in[3]);
    rb_write(&rb, &data_in[4]);

    rb_read(&rb, &data_out[0]);

    /* First wrap around. */
    rb_write(&rb, &data_in[5]);

    rb_read(&rb, &data_out[1]);
    rb_read(&rb, &data_out[2]);
    rb_read(&rb, &data_out[3]);
    rb_read(&rb, &data_out[4]);
    rb_read(&rb, &data_out[5]);

    rb_write(&rb, &data_in[6]);
    rb_write(&rb, &data_in[7]);
    rb_write(&rb, &data_in[8]);
    rb_write(&rb, &data_in[9]);

    rb_read(&rb, &data_out[6]);
    rb_read(&rb, &data_out[7]);

    /* Second wrap around. */
    rb_write(&rb, &data_in[10]);

    rb_read(&rb, &data_out[8]);
    rb_read(&rb, &data_out[9]);
    rb_read(&rb, &data_out[10]);

    for (size_t i = 0; i < 11; i++)
    {
        assert(data_in[i] == data_out[i]);
    }
}
static void test_rb_fifo_ordering_with_custom_struct()
{
    struct message
    {
        uint8_t data[4];
        uint32_t id;
    };

    size_t capacity = 5;
    struct message storage[capacity];
    ring_buffer_t rb;

    struct message messages[10] =
        {
            {{0x4b, 0x7c, 0x23, 0x25}, 0x234578cd},
            {{0x1d, 0xa7, 0x99, 0xf0}, 0x0a1b2c3d},
            {{0x89, 0x32, 0x5e, 0x41}, 0xdeadbeef},
            {{0xb2, 0x14, 0xc7, 0x8f}, 0x7f8e9d0c},
            {{0x2a, 0x66, 0x10, 0x4d}, 0x12345678},
            {{0x5f, 0x0b, 0xe2, 0x99}, 0x87654321},
            {{0xd3, 0x41, 0x7a, 0x6c}, 0xa1b2c3d4},
            {{0x08, 0x9f, 0x3d, 0xbe}, 0x55aa55aa},
            {{0x74, 0x21, 0xad, 0x63}, 0xc0ffee00},
            {{0xf1, 0x2e, 0x47, 0x38}, 0x0f1e2d3c},
        };

    struct message msg;

    assert(rb_init(&rb, storage, capacity, sizeof(struct message)) == RB_OK);

    assert(rb_write(&rb, &messages[0]) == RB_OK);

    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[0].id);

    assert(rb_write(&rb, &messages[1]) == RB_OK);
    assert(rb_write(&rb, &messages[2]) == RB_OK);
    assert(rb_write(&rb, &messages[3]) == RB_OK);
    assert(rb_write(&rb, &messages[4]) == RB_OK);

    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[1].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[2].id);

    assert(rb_write(&rb, &messages[5]) == RB_OK);
    assert(rb_write(&rb, &messages[6]) == RB_OK);
    assert(rb_write(&rb, &messages[7]) == RB_OK);

    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[3].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[4].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[5].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[6].id);

    assert(rb_write(&rb, &messages[8]) == RB_OK);
    assert(rb_write(&rb, &messages[9]) == RB_OK);

    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[7].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[8].id);
    assert(rb_read(&rb, &msg) == RB_OK);
    assert(msg.id == messages[9].id);
}
static void test_rb_write_full_does_not_overwrite_old_data(void)
{
    uint8_t storage[2];
    ring_buffer_t rb;
    uint8_t a = 1u;
    uint8_t b = 2u;
    uint8_t c = 3u;
    uint8_t out = 0u;

    assert(rb_init(&rb, storage, 2u, sizeof(uint8_t)) == RB_OK);

    assert(rb_write(&rb, &a) == RB_OK);
    assert(rb_write(&rb, &b) == RB_OK);
    assert(rb_write(&rb, &c) == RB_ERROR_FULL);

    assert(rb_read(&rb, &out) == RB_OK);
    assert(out == a);

    assert(rb_read(&rb, &out) == RB_OK);
    assert(out == b);
}

int main(void)
{
    test_rb_init();
    test_rb_write_single_data();
    test_rb_read_single_data();
    test_rb_fifo_ordering();
    test_rb_fifo_ordering_with_custom_struct();
    test_rb_reset_behavior();
    test_rb_empty_detection();
    test_rb_full_detection();
    test_rb_free_space();
    test_rb_size();
    test_rb_capacity_size_queries();
    test_rb_wrap_around_behavior();
    test_rb_invalid_argument_handling();
    test_rb_capacity_equal_to_one();
    test_rb_null_pointers();
    test_rb_zero_capacity();
    test_rb_reading_from_empty_buffer();
    test_rb_writing_to_full_buffer();
    test_rb_repeated_wrap_around_operations();
    test_rb_read_empty_does_not_modify_output();
    test_rb_write_full_does_not_overwrite_old_data();
    return 0;
}
