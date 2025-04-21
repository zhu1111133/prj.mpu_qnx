/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef INC_LOGGER_IMPL_H
#define INC_LOGGER_IMPL_H

#include "inc_protocol/inc_logger.h"
#include "einc_log.h"

namespace wave3 {
namespace einc {

class IncLoggerImpl : public platform::inc::inc_logger
{
    public:
    IncLoggerImpl()=default;
    ~IncLoggerImpl() override = default;
    virtual void logout(platform::inc::LogLevel level, std::string logstr)
    {
        switch (level)
        {
            case platform::inc::LogLevel::LDebug:
            {
                LOGD << logstr;
                break;
            }
            case platform::inc::LogLevel::LInfo:
            {
                LOGI << logstr;
                break;
            }
            case platform::inc::LogLevel::LWarn:
            {
                LOGW << logstr;
                break;
            }
            case platform::inc::LogLevel::LError:
            {
                LOGE << logstr;
                break;
            }
            default:
            {
                break;
            }   
        }
    }
};
}

}


#endif
