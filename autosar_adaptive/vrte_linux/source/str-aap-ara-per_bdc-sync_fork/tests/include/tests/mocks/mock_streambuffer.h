/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CSTREAM_BUFFER_H
#define MOCK_CSTREAM_BUFFER_H

#include "pipeline/ipipe_mediator.h"

#include <gmock/gmock.h>

#include <streambuf>

using pipeline::IPipeMediator;

class MockStreamBuffer;

static MockStreamBuffer* mockStreamBufferPtr = nullptr;

class MockStreamBuffer final : public std::streambuf
{
public:
    MockStreamBuffer(IPipeMediator*, std::size_t)
    { }

    MockStreamBuffer(IPipeMediator*)
    { }

    MOCK_METHOD0(mreset, void());

    void
    reset() noexcept
    {
        mockStreamBufferPtr->mreset();
    }

    MOCK_METHOD0(Sync, int());

    int
    sync()
    {
        return mockStreamBufferPtr->Sync();
    }
};

#define cstreambuffer MockStreamBuffer

#endif /* MOCK_CSTREAM_BUFFER_H */
