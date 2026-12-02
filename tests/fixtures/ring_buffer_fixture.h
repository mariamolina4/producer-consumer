
#ifndef RING_BUFFER_FIXTURE_H
#define RING_BUFFER_FIXTURE_H

#include <gtest/gtest.h>
#include "ring_buffer.h"

class RingBufferTest : public ::testing::Test
{
protected:
    ring_buffer_t rb;
    uint8_t data[8];

    void SetUp() override;
    void TearDown() override;
};

#endif
