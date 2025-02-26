//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2020-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SOMEIP_LOG_HPP
#define SOMEIP_LOG_HPP

#include "ara/log/logger.h"

namespace com
{
namespace someip
{
///
/// @brief Simple support class to get a logging instance
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] Defined here for better readability and maintainability, simple support class to get logging instance
class Logger
// clang-format on
{
public:
    /// @brief Static call to get a single static logger instance, which is instantiated once.
    /// @param ctxId            Context ID
    /// @param ctxDescription   Context description
    /// @return A usable Logger instance.
    static ara::log::Logger& GetInstance(std::string ctxId          = "SOIP",
                                         std::string ctxDescription = "Logger for SomeIP Libraries");
};

} // namespace someip
} // namespace com
#endif
