#ifndef PRODUCER_CONSUMER_FIXTURE_H
#define PRODUCER_CONSUMER_FIXTURE_H

#include <gtest/gtest.h>
#include "producer_consumer.h"

/**
 * Test fixture for producer-consumer tests.
 */
class ProducerConsumerInitTest : public ::testing::Test
{
protected:
    producer_consumer_t pc;
    uint8_t data[8];
};

/**
 * Test fixture for producer-consumer tests that require setup and teardown.
 */
class ProducerConsumerTest : public ::testing::Test
{
protected:
    producer_consumer_t pc;
    uint8_t data[8];

    void SetUp() override;
    void TearDown() override;
};

#endif