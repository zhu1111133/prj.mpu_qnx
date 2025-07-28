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

    MOCK_METHOD(void, mreset, ());
    MOCK_METHOD(int, Sync, ());
    MOCK_METHOD(bool, HasWriteDataInBuffer, (), (const, noexcept));
    MOCK_METHOD(size_t, GetBufferLength, (), (const, noexcept));
    MOCK_METHOD(uint32_t, GetCurrentBlockId, (), (const, noexcept));

    void
    reset() noexcept
    {
        mockStreamBufferPtr->mreset();
    }

    int
    sync()
    {
        return mockStreamBufferPtr->Sync();
    }

    bool
    hasWriteDataInBuffer() const noexcept
    {
        return mockStreamBufferPtr->HasWriteDataInBuffer();
    }

    size_t
    getBufferLength() const noexcept
    {
        return mockStreamBufferPtr->GetBufferLength();
    }

    uint64_t
    getCurrentBlockId() const noexcept
    {
        return mockStreamBufferPtr->GetCurrentBlockId();
    }
};

#define cstreambuffer MockStreamBuffer

#endif /* MOCK_CSTREAM_BUFFER_H */
