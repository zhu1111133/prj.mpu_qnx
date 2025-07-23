//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_MOCK_H_

#include <gmock/gmock.h>

#include <memory>

#include "./i_log_manager.h"
#include "core/i_log_consumer.h"

namespace bosch {
namespace vrte {
namespace log {

class LogConsumerMock : public ILogConsumer {
   public:
    MOCK_METHOD1(Start, void(ILogManager *lm));
    MOCK_METHOD0(DrainLogBufferAndStop, void());
    MOCK_METHOD1(SetLogBuffer, void(std::shared_ptr<ILogBuffer> buffer));
    MOCK_METHOD1(SetLogSink, void(std::shared_ptr<ILogSink> buffer));
    MOCK_METHOD1(SetLogMsgTransport, void(std::shared_ptr<dlt::ILogTransportLogMsg> transport));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_MOCK_H_
