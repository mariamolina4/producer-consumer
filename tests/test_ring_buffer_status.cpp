#include "ring_buffer_fixture.h"

/**
 * Tests the initial state of the ring buffer.
 */
TEST_F(RingBufferTest, InitiallyEmpty)
{
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(ring_buffer_size(&rb), 0);
    EXPECT_EQ(ring_buffer_capacity(&rb), sizeof(data) - 1);
}

/**
 * Tests the ring buffer when it is partially filled.
 */
TEST_F(RingBufferTest, PartiallyFilled)
{
    // Fill the buffer with 3 bytes.
    for (uint8_t i = 0; i < 3; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(ring_buffer_size(&rb), 3);
    EXPECT_EQ(ring_buffer_capacity(&rb), sizeof(data) - 1);
}

/**
 * Tests the ring buffer when it is full.
 */
TEST_F(RingBufferTest, FullBuffer)
{
    size_t capacity = ring_buffer_capacity(&rb);
    // Fill the buffer to capacity.
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_TRUE(ring_buffer_is_full(&rb));
    EXPECT_EQ(ring_buffer_capacity(&rb), capacity);
    EXPECT_EQ(ring_buffer_size(&rb), capacity);
}

/**
 * Tests the ring buffer after reading all elements.
 */
TEST_F(RingBufferTest, EmptyAfterReadingAll)
{
    size_t capacity = ring_buffer_capacity(&rb);

    // Fill the buffer to capacity.
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read all available elements.
    uint8_t value = 0;
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    // Verify the final buffer state.
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
    EXPECT_EQ(rb.head, rb.tail);
    EXPECT_EQ(ring_buffer_size(&rb), 0);
    EXPECT_EQ(ring_buffer_capacity(&rb), capacity);
}

/**
 * Tests the ring buffer's state after wrap-around operations.
 */
TEST_F(RingBufferTest, WrapAroundState)
{
    size_t capacity = ring_buffer_capacity(&rb);

    // Fill the buffer to capacity.
    for (uint8_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i));
    }

    // Read a few elements to create a wrap-around condition.
    uint8_t value = 0;
    for (uint8_t i = 0; i < 3; ++i)
    {
        ASSERT_TRUE(ring_buffer_read(&rb, &value));
        EXPECT_EQ(value, i);
    }

    // Write additional elements to wrap around the head index.
    for (uint8_t i = 0; i < 3; ++i)
    {
        ASSERT_TRUE(ring_buffer_write(&rb, i + capacity));
    }

    // Verify the final buffer state.
    EXPECT_FALSE(ring_buffer_is_empty(&rb));
    EXPECT_TRUE(ring_buffer_is_full(&rb));
    EXPECT_EQ(ring_buffer_size(&rb), capacity);
    EXPECT_EQ(rb.head, 2);
    EXPECT_EQ(rb.tail, 3);
    EXPECT_EQ(ring_buffer_capacity(&rb), capacity);
}

/**
 * Tests checking whether a null ring buffer is empty.
 */
TEST_F(RingBufferTest, NullRingBufferIsEmpty)
{
    EXPECT_FALSE(ring_buffer_is_empty(nullptr));
}

/**
 * Tests checking whether a null ring buffer is full.
 */
TEST_F(RingBufferTest, NullRingBufferIsFull)
{
    EXPECT_FALSE(ring_buffer_is_full(nullptr));
}

/**
 * Tests the size of a null ring buffer, which should return 0.
 */
TEST_F(RingBufferTest, SizeWithNullRingBuffer)
{
    EXPECT_EQ(ring_buffer_size(nullptr), 0);
}

/**
 * Tests the capacity of a null ring buffer, which should return 0.
 */
TEST_F(RingBufferTest, CapacityWithNullRingBuffer)
{
    EXPECT_EQ(ring_buffer_capacity(nullptr), 0);
}

/**
 * Tests status functions with a zero buffer size.
 */
TEST_F(RingBufferTest, ZeroBufferSizeState)
{
    ring_buffer_t invalid_rb;
    invalid_rb.data = data;
    invalid_rb.head = 0;
    invalid_rb.tail = 0;
    invalid_rb.buffer_size = 0;

    EXPECT_FALSE(ring_buffer_is_empty(&invalid_rb));
    EXPECT_FALSE(ring_buffer_is_full(&invalid_rb));
    EXPECT_EQ(ring_buffer_size(&invalid_rb), 0);
    EXPECT_EQ(ring_buffer_capacity(&invalid_rb), 0);
}

/**
 * Tests status functions with a buffer size of one.
 */
TEST_F(RingBufferTest, BufferSizeOneState)
{
    ring_buffer_t invalid_rb;
    invalid_rb.data = data;
    invalid_rb.head = 0;
    invalid_rb.tail = 0;
    invalid_rb.buffer_size = 1;

    EXPECT_FALSE(ring_buffer_is_empty(&invalid_rb));
    EXPECT_FALSE(ring_buffer_is_full(&invalid_rb));
    EXPECT_EQ(ring_buffer_size(&invalid_rb), 0);
    EXPECT_EQ(ring_buffer_capacity(&invalid_rb), 0);
}

/**
 * Tests status functions with a null data pointer.
 */
TEST_F(RingBufferTest, NullDataState)
{
    ring_buffer_t invalid_rb;
    invalid_rb.data = nullptr;
    invalid_rb.head = 0;
    invalid_rb.tail = 0;
    invalid_rb.buffer_size = 8;

    EXPECT_FALSE(ring_buffer_is_empty(&invalid_rb));
    EXPECT_FALSE(ring_buffer_is_full(&invalid_rb));
    EXPECT_EQ(ring_buffer_size(&invalid_rb), 0);
    EXPECT_EQ(ring_buffer_capacity(&invalid_rb), 0);
}