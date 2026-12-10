#include "ring_buffer_fixture.h"
#include <cstring>
#include <vector>

/**
 * Tests writing a single byte to the ring buffer.
 */
TEST_F(RingBufferTest, WriteOneByte)
{
    uint8_t value = 42;
    EXPECT_TRUE(ring_buffer_write(&rb, value));
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_EQ(rb.head, 1);
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(rb.data[0], value);
    EXPECT_EQ(ring_buffer_size(&rb), 1);
}

/**
 * Tests writing zero value to the ring buffer.
 */
TEST_F(RingBufferTest, WriteZeroValue)
{
    uint8_t value = 0;
    EXPECT_TRUE(ring_buffer_write(&rb, value));
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_EQ(rb.head, 1);
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(rb.data[0], value);
    EXPECT_EQ(ring_buffer_size(&rb), 1);
}

/**
 * Tests writing the maximum value (255) to the ring buffer.
 */
TEST_F(RingBufferTest, WriteMaxValue)
{
    uint8_t value = UINT8_MAX;
    EXPECT_TRUE(ring_buffer_write(&rb, value));
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_EQ(rb.head, 1);
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(rb.data[0], value);
    EXPECT_EQ(ring_buffer_size(&rb), 1);
}

/**
 * Tests writing bytes to the ring buffer until it is full.
 */
TEST_F(RingBufferTest, WriteUntilFull)
{
    for (uint8_t i = 0; i < ring_buffer_capacity(&rb); ++i)
    {
        EXPECT_TRUE(ring_buffer_write(&rb, i));
    }
    EXPECT_TRUE(ring_buffer_is_full(&rb));
    EXPECT_EQ(rb.head, ring_buffer_capacity(&rb));
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(ring_buffer_size(&rb), ring_buffer_capacity(&rb));
}

/**
 * Tests writing to the ring buffer when it is already full. The write operation should fail, and the state of the ring buffer should remain unchanged.
 */
TEST_F(RingBufferTest, WriteWhenFull)
{
    size_t capacity = ring_buffer_capacity(&rb);
    std::vector<uint8_t> original_data(capacity);

    for (uint8_t i = 0; i < ring_buffer_capacity(&rb); ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    std::memcpy(original_data.data(), rb.data, capacity);
    
    EXPECT_FALSE(ring_buffer_write(&rb, 42));
    EXPECT_EQ(std::memcmp(rb.data, original_data.data(), capacity), 0);
    EXPECT_EQ(rb.head, ring_buffer_capacity(&rb));
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(ring_buffer_size(&rb), ring_buffer_capacity(&rb));
}

/**
 * Tests writing to the ring buffer with wrap-around behavior.
 */
TEST_F(RingBufferTest, WrapAroundWrite)
{
    for (uint8_t i = 0; i < ring_buffer_capacity(&rb); ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    uint8_t value;
    ASSERT_TRUE(ring_buffer_read(&rb, &value));
    EXPECT_EQ(value, 0);

    ASSERT_TRUE(ring_buffer_write(&rb, 42));
    EXPECT_EQ(rb.head, 0);
    EXPECT_EQ(rb.tail, 1);
    EXPECT_EQ(ring_buffer_size(&rb), ring_buffer_capacity(&rb));
    EXPECT_EQ(rb.data[7], 42);
}

/**
 * Tests reading data when the tail index wraps around the end of the buffer.
 */
TEST_F(RingBufferTest, WrapAroundRead)
{
    // Fill the buffer with values from 0 to 6.
    for (uint8_t i = 0; i < ring_buffer_capacity(&rb); ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read the first five values.
    uint8_t value;
    for (uint8_t i = 0; i < 5; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    // Write five additional values, forcing head to wrap around.
    for (uint8_t i = 7; i < 12; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read the remaining values in FIFO order.
    for (uint8_t i = 5; i < 12; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    // Verify the final buffer state.
    EXPECT_EQ(rb.head, 4);
    EXPECT_EQ(rb.tail, 4);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
}
