#include "ring_buffer_fixture.h"

/**
 * Tests reading from an empty ring buffer.
 * The read operation should fail without modifying the buffer or output value.
 */
TEST_F(RingBufferTest, ReadFromEmptyBuffer)
{
    uint8_t value = 42;

    size_t original_head = rb.head;
    size_t original_tail = rb.tail;
    size_t original_size = ring_buffer_size(&rb);

    EXPECT_FALSE(ring_buffer_read(&rb, &value));

    EXPECT_EQ(rb.head, original_head);
    EXPECT_EQ(rb.tail, original_tail);
    EXPECT_EQ(ring_buffer_size(&rb), original_size);
    EXPECT_EQ(value, 42);

    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
}

/**
 * Tests reading a single byte from the ring buffer.
 */
TEST_F(RingBufferTest, ReadOneByte)
{
    size_t original_head = rb.head;
    size_t original_tail = rb.tail;
    uint8_t value = 42;
    ASSERT_TRUE(ring_buffer_write(&rb, value));

    uint8_t read_value = 0;
    ASSERT_TRUE(ring_buffer_read(&rb, &read_value));
    EXPECT_EQ(read_value, value);
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(rb.head, (original_head + 1) % rb.buffer_size);
    EXPECT_EQ(rb.tail, (original_tail + 1) % rb.buffer_size);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
}

/**
 * Tests reading all available data from the ring buffer.
 */
TEST_F(RingBufferTest, ReadAllAvailableData)
{
    size_t capacity = ring_buffer_capacity(&rb);

    // Fill the buffer with values from 0 to 6.
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read all available values.
    uint8_t value;
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(rb.head, rb.tail);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
}

/**
 * Tests reading from the ring buffer after consuming all data.
 * The read operation should fail without modifying the buffer or output value.
 */
TEST_F(RingBufferTest, ReadWhenEmptyAfterConsumingAllData)
{
    size_t capacity = ring_buffer_capacity(&rb);

    // Fill the buffer with values from 0 to 6.
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read all available values.
    uint8_t value = 0;
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    uint8_t original_value = value;

    // Attempt to read from the empty buffer.
    EXPECT_FALSE(ring_buffer_read(&rb, &value));
    EXPECT_EQ(value, original_value);
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(rb.head, rb.tail);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
}

/**
 * Tests reading from the ring buffer with a null output pointer.
 */
TEST_F(RingBufferTest, NullOutput)
{
    // Fill the buffer with a single value.
    ASSERT_TRUE(ring_buffer_write(&rb, 42));

    // Attempt to read with a null output pointer.
    EXPECT_FALSE(ring_buffer_read(&rb, nullptr));

    // Ensure the buffer state remains unchanged.
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_EQ(ring_buffer_size(&rb), 1);
    EXPECT_EQ(rb.head, 1);
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(data[0], 42);
    EXPECT_EQ(ring_buffer_size(&rb), 1);
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
}

/**
 * Tests reading from a null ring buffer.
 */
TEST_F(RingBufferTest, NullRingBuffer)
{
    uint8_t value = 0;
    EXPECT_FALSE(ring_buffer_read(nullptr, &value));
    EXPECT_EQ(value, 0);
}

/**
 * Tests reading from a ring buffer with a null data pointer.
 */
TEST_F(RingBufferTest, NullData)
{
    ring_buffer_t rb_with_null_data;
    rb_with_null_data.data = nullptr;
    rb_with_null_data.head = 0;
    rb_with_null_data.tail = 0;
    rb_with_null_data.buffer_size = 8;

    uint8_t value = 42;
    uint8_t original_value = value;
    size_t original_head = rb_with_null_data.head;
    size_t original_tail = rb_with_null_data.tail;

    EXPECT_FALSE(ring_buffer_read(&rb_with_null_data, &value));
    EXPECT_EQ(value, original_value);
    EXPECT_EQ(rb_with_null_data.head, original_head);
    EXPECT_EQ(rb_with_null_data.tail, original_tail);
}

/**
 * Tests reading from a ring buffer with a zero buffer size. The read operation should fail without modifying the buffer or output value.
 */
TEST_F(RingBufferTest, ZeroBufferSize)
{
    ring_buffer_t rb;
    rb.data = data;
    rb.head = 0;
    rb.tail = 0;
    rb.buffer_size = 0;

    uint8_t value = 42;
    uint8_t original_value = value;
    size_t original_head = rb.head;
    size_t original_tail = rb.tail;
    EXPECT_FALSE(ring_buffer_read(&rb, &value));
    EXPECT_EQ(value, original_value);
    EXPECT_EQ(rb.head, original_head);
    EXPECT_EQ(rb.tail, original_tail);
    EXPECT_EQ(rb.buffer_size, 0);
    EXPECT_EQ(rb.data, data);
}

/**
 * Tests reading from a ring buffer with a buffer size of one. The read operation should fail without modifying the buffer or output value.
 */
TEST_F(RingBufferTest, BufferSizeOne)
{
    ring_buffer_t rb;
    rb.data = data;
    rb.head = 0;
    rb.tail = 0;
    rb.buffer_size = 1;

    uint8_t value = 42;
    uint8_t original_value = value;
    size_t original_head = rb.head;
    size_t original_tail = rb.tail;

    EXPECT_FALSE(ring_buffer_read(&rb, &value));
    EXPECT_EQ(value, original_value);
    EXPECT_EQ(rb.head, original_head);
    EXPECT_EQ(rb.tail, original_tail);
    EXPECT_EQ(rb.buffer_size, 1);
    EXPECT_EQ(rb.data, data);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
}