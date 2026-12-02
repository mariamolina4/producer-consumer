#include "ring_buffer_fixture.h"

/**
 * Tests the initial state of the ring buffer.
 */
TEST_F(RingBufferTest, InitialState)
{
    EXPECT_EQ(rb.head, 0);
    EXPECT_EQ(rb.tail, 0);
    EXPECT_EQ(rb.buffer_size, 8);
    EXPECT_EQ(rb.data, data);
}

/**
 * Tests that the ring buffer is empty after initialization.
 */
TEST_F(RingBufferTest, InitialBufferIsEmpty)
{
    EXPECT_TRUE(ring_buffer_is_empty(&rb));
    EXPECT_FALSE(ring_buffer_is_full(&rb));
}

/**
 * Tests that the ring buffer handles a null pointer correctly.
 */
TEST_F(RingBufferTest, InitNullRingBuffer)
{
    ring_buffer_t original = rb;

    EXPECT_FALSE(ring_buffer_init(nullptr, data, sizeof(data)));
    EXPECT_EQ(rb.data, original.data);
    EXPECT_EQ(rb.head, original.head);
    EXPECT_EQ(rb.tail, original.tail);
    EXPECT_EQ(rb.buffer_size, original.buffer_size);
}

/**
 * Tests that the ring buffer handles a null data pointer correctly.
 */
TEST_F(RingBufferTest, InitNullData)
{
    ring_buffer_t original = rb;

    EXPECT_FALSE(ring_buffer_init(&rb, nullptr, sizeof(data)));
    EXPECT_EQ(rb.data, original.data);
    EXPECT_EQ(rb.head, original.head);
    EXPECT_EQ(rb.tail, original.tail);
    EXPECT_EQ(rb.buffer_size, original.buffer_size);
}

/**
 * Tests that the ring buffer handles a zero buffer size correctly.
 */
TEST_F(RingBufferTest, InitZeroBufferSize)
{
    ring_buffer_t original = rb;

    EXPECT_FALSE(ring_buffer_init(&rb, data, 0));
    EXPECT_EQ(rb.data, original.data);
    EXPECT_EQ(rb.head, original.head);
    EXPECT_EQ(rb.tail, original.tail);
    EXPECT_EQ(rb.buffer_size, original.buffer_size);
}

/**
 * Tests that the ring buffer handles a buffer size of one correctly.
 */
TEST_F(RingBufferTest, InitBufferSizeOne)
{
    ring_buffer_t original = rb;

    EXPECT_FALSE(ring_buffer_init(&rb, data, 1));
    EXPECT_EQ(rb.data, original.data);
    EXPECT_EQ(rb.head, original.head);
    EXPECT_EQ(rb.tail, original.tail);
    EXPECT_EQ(rb.buffer_size, original.buffer_size);
}