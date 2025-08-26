//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "RingBufferMock.h"

#include "dlt/dlt_types.h"

namespace bosch {
namespace vrte {
namespace log {

namespace {
RingBufferMock* g_mock_ring_buffer = nullptr;
}

RingBufferMockWrapper::RingBufferMockWrapper() {
    if (g_mock_ring_buffer == nullptr) g_mock_ring_buffer = new RingBufferMock();
}

RingBufferMockWrapper::~RingBufferMockWrapper() {
    ::testing::Mock::VerifyAndClearExpectations(g_mock_ring_buffer);
    delete g_mock_ring_buffer;
    g_mock_ring_buffer = nullptr;
}

RingBufferMock& RingBufferMockWrapper::get() {
    return *g_mock_ring_buffer;
}

RingBuffer::RingBuffer() = default;

void RingBuffer::EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                   std::uint8_t argsNum) {
    g_mock_ring_buffer->EnqueueLogMessage(logger, logLevel, buffer, bufSize, argsNum);
}

void RingBuffer::EnqueueSyncMessage() {
    g_mock_ring_buffer->EnqueueSyncMessage();
}

LogMessageData RingBuffer::Dequeue() {
    return g_mock_ring_buffer->Dequeue();
}

bool RingBuffer::WaitForNewLogMessageData() {
    return g_mock_ring_buffer->WaitForNewLogMessageData();
}

bool RingBuffer::IsLogMessageAvailable() {
    return g_mock_ring_buffer->IsLogMessageAvailable();
}

void RingBuffer::NotifyNewLogMessageData() noexcept {
    return g_mock_ring_buffer->NotifyNewLogMessageData();
}

bool RingBuffer::Resize(const size_t lib_queue_size) {
    return g_mock_ring_buffer->Resize(lib_queue_size);
}

void RingBuffer::NotifyBufferIsDrained() noexcept {
    return g_mock_ring_buffer->NotifyBufferIsDrained();
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
