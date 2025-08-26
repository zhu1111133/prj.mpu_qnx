//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LOGSEMAPHORE_MOCK_H
#define LOGSEMAPHORE_MOCK_H

#include <dlt/dlt.h>
#include <dlt/dlt_version.h>
#include <gmock/gmock.h>

#include "ara/log/common.h"
#include "core/log_semaphore.h"

namespace bosch {
namespace vrte {
namespace log {

class LogSemaphoreMock;

class LogSemaphoreMockWrapper {
   public:
    LogSemaphoreMockWrapper();
    virtual ~LogSemaphoreMockWrapper();

    LogSemaphoreMock& get();

   private:
};

class LogSemaphoreMock {
   public:
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(unlock, void());
    MOCK_METHOD0(get_value, int());
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // LOGSEMAPHORE_MOCK_H
