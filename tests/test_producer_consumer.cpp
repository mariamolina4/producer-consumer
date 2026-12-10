#include "producer_consumer_fixture.h"
#include <thread>
#include <mutex>
#include <vector>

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

/**
 * Tests that the consumer waits for data when the buffer is empty.
 */
TEST_F(ProducerConsumerTest, ConsumerConsumesDataAfterBufferWasEmpty)
{
    uint8_t consumed_value = 0;
    bool consume_result = false;

    std::thread consumer_thread([&]() {
        consume_result = producer_consumer_consume(&pc, &consumed_value);
    });

    EXPECT_TRUE(producer_consumer_produce(&pc, 42));

    consumer_thread.join();

    EXPECT_TRUE(consume_result);
    EXPECT_EQ(consumed_value, 42);
    EXPECT_TRUE(ring_buffer_is_empty(&pc.buffer));
}

/**
 * Tests that the producer waits for space when the buffer is full.
 */
TEST_F(ProducerConsumerTest, ProducerProducesDataAfterBufferWasFull)
{
    size_t capacity = ring_buffer_capacity(&pc.buffer);

    for (size_t i = 0; i < capacity; ++i)
    {
        ASSERT_TRUE(producer_consumer_produce(&pc, static_cast<uint8_t>(i)));
    }

    bool produce_result = false;

    std::thread producer_thread([&]() {
        produce_result = producer_consumer_produce(&pc, 42);
    });

    uint8_t consumed_value = 0;
    bool consume_result = producer_consumer_consume(&pc, &consumed_value);

    producer_thread.join();

    ASSERT_TRUE(consume_result);
    EXPECT_EQ(consumed_value, 0);
    EXPECT_TRUE(produce_result);
    EXPECT_TRUE(ring_buffer_is_full(&pc.buffer));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), capacity);
}

/**
 * Tests that multiple items can be produced and consumed correctly.
 */
TEST_F(ProducerConsumerTest, ProducerConsumerTransfersMultipleItems)
{
    size_t item_count = 1000;
    ASSERT_EQ(ring_buffer_capacity(&pc.buffer), 7);

    std::vector<uint8_t> consumed_values;
    consumed_values.reserve(item_count);
    bool produce_result = true;
    bool consume_result = true;

    std::thread producer_thread([&]() {
        for (size_t i = 0; i < item_count; ++i)
        {
            if (!producer_consumer_produce(&pc, static_cast<uint8_t>(i % 256)))
            {
                produce_result = false;
                return;
            }
        }
    });

    std::thread consumer_thread([&]() {
        for (size_t i = 0; i < item_count; ++i)
        {
            uint8_t value = 0;
            if (!producer_consumer_consume(&pc, &value))
            {
                consume_result = false;
                return;
            }
            consumed_values.push_back(value);
        }
    });

    producer_thread.join();
    consumer_thread.join();

    EXPECT_TRUE(produce_result);
    EXPECT_TRUE(consume_result);
    ASSERT_EQ(consumed_values.size(), item_count);
    for (size_t i = 0; i < item_count; ++i)
    {
        EXPECT_EQ(consumed_values[i], static_cast<uint8_t>(i % 256));
    }
}


/**
 * Tests that two producers and two consumers transfer all items without loss or duplication.
 */
TEST_F(ProducerConsumerTest, MultipleProducersAndConsumersTransferItems)
{
    size_t items_per_thread = 1000;
    size_t value_range = 128;

    ASSERT_EQ(ring_buffer_capacity(&pc.buffer), 7);

    std::vector<uint8_t> consumed_values;
    consumed_values.reserve(items_per_thread * 2);

    std::mutex consumed_values_mutex;

    bool producer_results[2] = {true, true};
    bool consumer_results[2] = {true, true};

    std::thread producers[2] = {
        std::thread([&]() {
            for (size_t i = 0; i < items_per_thread; ++i)
            {
                if (!producer_consumer_produce(&pc, static_cast<uint8_t>(i % value_range)))
                {
                    producer_results[0] = false;
                    return;
                }
            }
        }),
        std::thread([&]() {
            for (size_t i = 0; i < items_per_thread; ++i)
            {
                if (!producer_consumer_produce(&pc, static_cast<uint8_t>(value_range + (i % value_range))))
                {
                    producer_results[1] = false;
                    return;
                }
            }
        })
    };

    std::thread consumers[2] = {
        std::thread([&]() {
            for (size_t i = 0; i < items_per_thread; ++i)
            {
                uint8_t value = 0;

                if (!producer_consumer_consume(&pc, &value))
                {
                    consumer_results[0] = false;
                    return;
                }

                std::lock_guard<std::mutex> lock(consumed_values_mutex);
                consumed_values.push_back(value);
            }
        }),
        std::thread([&]() {
            for (size_t i = 0; i < items_per_thread; ++i)
            {
                uint8_t value = 0;

                if (!producer_consumer_consume(&pc, &value))
                {
                    consumer_results[1] = false;
                    return;
                }

                std::lock_guard<std::mutex> lock(consumed_values_mutex);
                consumed_values.push_back(value);
            }
        })
    };

    for (std::thread& producer : producers)
    {
        producer.join();
    }

    for (std::thread& consumer : consumers)
    {
        consumer.join();
    }

    EXPECT_TRUE(producer_results[0]);
    EXPECT_TRUE(producer_results[1]);
    EXPECT_TRUE(consumer_results[0]);
    EXPECT_TRUE(consumer_results[1]);

    ASSERT_EQ(consumed_values.size(), items_per_thread * 2);

    size_t value_counts[256] = {};

    for (uint8_t value : consumed_values)
    {
        ++value_counts[value];
    }

    for (size_t value = 0; value < 256; ++value)
    {
        size_t offset = value % value_range;
        size_t expected_count = offset < items_per_thread % value_range
            ? items_per_thread / value_range + 1
            : items_per_thread / value_range;

        EXPECT_EQ(value_counts[value], expected_count);
    }

    EXPECT_TRUE(ring_buffer_is_empty(&pc.buffer));
    EXPECT_EQ(ring_buffer_size(&pc.buffer), 0);
}



