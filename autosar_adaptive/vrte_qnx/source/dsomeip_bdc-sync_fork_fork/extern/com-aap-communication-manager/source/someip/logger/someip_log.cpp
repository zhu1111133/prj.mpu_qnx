/******************************************************************************
   @copyright 2019 by Robert Bosch GmbH. All rights reserved. This
   file is property of Robert Bosch GmbH. Any unauthorized copy, use
   or distribution is an offensive act against international law and
   may be prosecuted under federal law. Its content is company
   confidential.
*****************************************************************************/

/**
 * \\file   someip_log.cpp
 *
 * \\authors  Thomas Mikhael
 *
 * \\brief   Get Logger Instance from ara::log
 *
 */

#include "someip/logger/someip_log.hpp"

/*****************COMMON SERVICE GATEWAY******************/
namespace com
{
namespace someip
{
ara::log::Logger& Logger::GetInstance(const std::string ctxId, const std::string ctxDescription)
{
    // the singleton is created with default parameters or those provided by the previous init call
    /* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */ 
    static ara::log::Logger& someip_gw_logger = ara::log::CreateLogger(ara::core::StringView(ctxId),
                                                                       ara::core::StringView(ctxDescription));

    return someip_gw_logger;
}

} // namespace someip
} // namespace com
