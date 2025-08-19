//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     i_log_factory_mock.h
/// @brief    Log factory mock
//=============================================================================

#ifndef BOSCH_VRTE_LOG_I_LOG_FACTORY_MOCK_H_
#define BOSCH_VRTE_LOG_I_LOG_FACTORY_MOCK_H_

#include <gmock/gmock.h>

#include <memory>

#include "i_log_factory.h"

namespace bosch {
namespace vrte {
namespace log {

class LogFactoryMock : public ILogFactory {
   public:
    MOCK_METHOD1(CreateLogger, std::unique_ptr<ILogger>(ILogChannel *logger_impl));

    MOCK_METHOD2(CreateLogStream, ara::log::LogStream(ILogChannel *logger_impl, ara::log::LogLevel log_level));

    MOCK_METHOD3(CreateLogChannel,
                 std::unique_ptr<ILogChannel>(ara::core::StringView id, ara::core::StringView description,
                                              const ara::log::LogChannelLevel channel_levels));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_FACTORY_MOCK_H_
