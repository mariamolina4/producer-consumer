#include "producer_consumer_fixture.h"

/**
 * Sets up the test fixture before each test.
 */
void ProducerConsumerTest::SetUp()
{
    ASSERT_TRUE(producer_consumer_init(&pc, data, sizeof(data)));
}

/**
 * Tears down the test fixture after each test.
 */
void ProducerConsumerTest::TearDown()
{
    EXPECT_TRUE(producer_consumer_destroy(&pc));
}