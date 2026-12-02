
#include "ring_buffer_fixture.h"

void RingBufferTest::SetUp()
{
    ASSERT_TRUE(ring_buffer_init(&rb, data, sizeof(data)));
}

void RingBufferTest::TearDown()
{
    // No dynamic memory to release.
}
