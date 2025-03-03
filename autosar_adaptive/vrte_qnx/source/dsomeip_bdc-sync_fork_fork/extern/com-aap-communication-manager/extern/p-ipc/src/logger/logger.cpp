//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/logger/Logger.hpp"

#if defined(PIPC_USE_ARA_DEPS)
namespace pipc
{
namespace logger
{
ara::log::Logger& GetLogger()
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "Static initialization of object is needed.", true) */
    // clang-format on
    static ara::log::Logger& pipcLogger = ara::log::CreateLogger("PIPC", "Logger for PIPC");
    return pipcLogger;
}
} // namespace logger
} // namespace pipc
#endif