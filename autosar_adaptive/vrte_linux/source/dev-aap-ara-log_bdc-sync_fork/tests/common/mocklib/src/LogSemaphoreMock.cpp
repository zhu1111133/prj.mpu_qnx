//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "LogSemaphoreMock.h"

#include "dlt/dlt_types.h"

using namespace ara::log;

namespace bosch {
namespace vrte {
namespace log {

namespace {
LogSemaphoreMock* g_mock_log_semaphore = nullptr;
}

LogSemaphoreMockWrapper::LogSemaphoreMockWrapper() {
    g_mock_log_semaphore = new LogSemaphoreMock();
}

LogSemaphoreMockWrapper::~LogSemaphoreMockWrapper() {
    ::testing::Mock::VerifyAndClearExpectations(g_mock_log_semaphore);
    delete g_mock_log_semaphore;
    g_mock_log_semaphore = nullptr;
}

LogSemaphoreMock& LogSemaphoreMockWrapper::get() {
    return *g_mock_log_semaphore;
}

LogSemaphore::LogSemaphore() {
}
LogSemaphore::~LogSemaphore() {
}

void LogSemaphore::lock() noexcept {
    g_mock_log_semaphore->lock();
}

void LogSemaphore::unlock() noexcept {
    g_mock_log_semaphore->unlock();
}

int LogSemaphore::get_value() noexcept {
    return g_mock_log_semaphore->get_value();
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
