#include "producer_consumer_fixture.h"

/**
 * Tests that the producer-consumer initialization function handles a null pointer correctly.
 */
TEST_F(ProducerConsumerInitTest, InitNullPointer)
{
    EXPECT_FALSE(producer_consumer_init(nullptr, data, sizeof(data)));
}

/**
 * Tests that the producer-consumer initialization function handles a null data pointer correctly.
 */
TEST_F(ProducerConsumerInitTest, InitNullData)
{
    EXPECT_FALSE(producer_consumer_init(&pc, nullptr, sizeof(data)));
}

/**
 * Tests that the producer-consumer initialization function handles a zero buffer size correctly.
 */
TEST_F(ProducerConsumerInitTest, InitZeroBufferSize)
{
    EXPECT_FALSE(producer_consumer_init(&pc, data, 0));
}

/**
 * Tests that the producer-consumer initialization function handles a buffer size of one correctly.
 */
TEST_F(ProducerConsumerInitTest, InitBufferSizeOne)
{
    EXPECT_FALSE(producer_consumer_init(&pc, data, 1));
}

/**
 * Tests that the producer-consumer initialization function works with a valid buffer.
 */
TEST_F(ProducerConsumerInitTest, InitValidBuffer)
{
    ASSERT_TRUE(producer_consumer_init(&pc, data, sizeof(data)));
    EXPECT_TRUE(ring_buffer_is_empty(&pc.buffer));
    EXPECT_FALSE(ring_buffer_is_full(&pc.buffer));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), 0);
    EXPECT_EQ(ring_buffer_capacity(&pc.buffer), sizeof(data) - 1);
    EXPECT_TRUE(producer_consumer_destroy(&pc));
}

/**
 * Tests that the producer-consumer destroy function handles a null pointer correctly.
 */
TEST_F(ProducerConsumerInitTest, DestroyNullPointer)
{
    EXPECT_FALSE(producer_consumer_destroy(nullptr));
}

/**
 * Tests that the producer-consumer destroy function works with a valid structure.
 */
TEST_F(ProducerConsumerInitTest, DestroyValidStructure)
{
    ASSERT_TRUE(producer_consumer_init(&pc, data, sizeof(data)));
    EXPECT_TRUE(producer_consumer_destroy(&pc));
}

/**
 *  Tests that one byte can be produced and remains in the buffer. 
 */
TEST_F(ProducerConsumerTest, ProduceOneByte)
{
    ASSERT_TRUE(producer_consumer_produce(&pc, 42));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), 1);
    EXPECT_FALSE(ring_buffer_is_empty(&pc.buffer));
}

/** 
 * Tests that zero can be produced. 
 */
TEST_F(ProducerConsumerTest, ProduceZeroValue)
{
    EXPECT_TRUE(producer_consumer_produce(&pc, 0));
}

/** 
 * Tests that the maximum byte value can be produced. 
 */
TEST_F(ProducerConsumerTest, ProduceMaxValue)
{
    EXPECT_TRUE(producer_consumer_produce(&pc, 255));
}

/**
 * Tests that production fills the buffer.
 */
TEST_F(ProducerConsumerTest, ProduceUntilFull)
{
    size_t capacity = ring_buffer_capacity(&pc.buffer);

    for (size_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(producer_consumer_produce(&pc, 42));
    }

    EXPECT_TRUE(ring_buffer_is_full(&pc.buffer));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), capacity);
}

/** 
 * Tests that production rejects a null structure pointer. 
 */
TEST_F(ProducerConsumerTest, ProduceNullPointer)
{
    EXPECT_FALSE(producer_consumer_produce(nullptr, 42));
}

/** 
 * Tests that one byte can be produced and consumed. 
 */
TEST_F(ProducerConsumerTest, ConsumeOneByte)
{
    ASSERT_TRUE(producer_consumer_produce(&pc, 42));
    uint8_t value = 0;
    ASSERT_TRUE(producer_consumer_consume(&pc, &value));
    EXPECT_EQ(value, 42);
    EXPECT_TRUE(ring_buffer_is_empty(&pc.buffer));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), 0);
}

/** 
 * Tests that zero can be consumed correctly. 
 */
TEST_F(ProducerConsumerTest, ConsumeZeroValue)
{
    ASSERT_TRUE(producer_consumer_produce(&pc, 0));
    uint8_t value = 1;
    ASSERT_TRUE(producer_consumer_consume(&pc, &value));
    EXPECT_EQ(value, 0);
}

/** 
 * Tests that the maximum byte value can be consumed correctly. 
 */
TEST_F(ProducerConsumerTest, ConsumeMaxValue)
{
    ASSERT_TRUE(producer_consumer_produce(&pc, 255));
    uint8_t value = 0;
    ASSERT_TRUE(producer_consumer_consume(&pc, &value));
    EXPECT_EQ(value, 255);
}

/** 
 * Tests that consumption rejects a null structure pointer. 
 */
TEST_F(ProducerConsumerTest, ConsumeNullPointer)
{
    uint8_t value = 0;
    EXPECT_FALSE(producer_consumer_consume(nullptr, &value));
}

/** 
 * Tests that consumption rejects a null output pointer. 
 */
TEST_F(ProducerConsumerTest, ConsumeNullOutput)
{
    EXPECT_FALSE(producer_consumer_consume(&pc, nullptr));
}

