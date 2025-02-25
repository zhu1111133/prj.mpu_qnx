/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef _EINC_LOG_H_
#define _EINC_LOG_H_ /*PRQA S 5003 ++*/

#include <cstdio> /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <cstdlib>
#include <string>
#include <cstdarg>
#include <iostream>
#include <vector>
#include <unistd.h>

#ifdef LINUX
#include <sys/syscall.h>
#endif

#ifdef QNX
#include <process.h>
#endif

#include "ara/log/logger.h"
#include "ara/core/string_view.h"

/*PRQA S 1034, 2635 EOF*/

namespace wave3 {
namespace einc {

const uint8_t LOG_LEVEL_DEBUG = 1; 
const uint8_t LOG_LEVEL_INFO  = 2;
const uint8_t LOG_LEVEL_WARN  = 3;
const uint8_t LOG_LEVEL_ERROR = 4;

class EincAraLogger {
public:
    EincAraLogger(const ara::core::StringView& ctxId, const ara::core::StringView& ctxDescription)
    : _logger(ara::log::CreateLogger(ctxId, ctxDescription, ara::log::LogLevel::kVerbose))
    {
        _output_level = LOG_LEVEL_DEBUG;
    }

    ~EincAraLogger() = default;

    inline void setLogLevel(uint8_t level) 
    {
        _output_level = level;
    }

    /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    inline ara::log::Logger& getLogger()
    {
        return _logger;
    }
private:
    EincAraLogger(const EincAraLogger&);
    EincAraLogger& operator=(const EincAraLogger&);

    ara::log::Logger &_logger;
    uint8_t _output_level;
};

class EincLoggerContext {
public:
    static EincLoggerContext& getInstance()
    {
        static EincLoggerContext _instance;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
        return _instance;
    }

    void createLogger(const std::shared_ptr<EincAraLogger>& logger, uint8_t output_level)
    {
        _einc_logger = logger;

        logger->setLogLevel(output_level);
    }

    std::shared_ptr<EincAraLogger> _einc_logger;
private:
    EincLoggerContext() = default;
    ~EincLoggerContext() = default;

    EincLoggerContext(const EincLoggerContext&);
    EincLoggerContext& operator=(const EincLoggerContext&);
};

#ifndef _UT_
#ifdef LINUX
#define LOGD   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogDebug() )
#define LOGI   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogInfo() << "[T" << syscall(SYS_gettid) << "]")
#define LOGW   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogWarn() << "[T" << syscall(SYS_gettid) << "]" )
#define LOGE   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogError() << "[T" << syscall(SYS_gettid) << "][EincError]" )
#endif

#ifdef QNX
#define LOGD   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogDebug() )
#define LOGI   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogInfo() << "[T" << gettid() << "]")
#define LOGW   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogWarn() << "[T" << gettid() << "]" )
#define LOGE   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogError() << "[T" << gettid() << "][EincError]" )
#endif
#else
#define LOGD   (EincLoggerContext::getInstance()._einc_logger->getLogger().LogDebug() )
#define LOGI   (std::cout << std::endl << "[EUT][Info] ")
#define LOGW   (std::cout << std::endl << "[ET][Warn] ")
#define LOGE   (std::cout << std::endl << "[EUT][Error] ")
#endif

#define C_LOG_INFO(format, ...) static_cast<void>(printf("[ETest][I]" format, ##__VA_ARGS__))
#define C_LOG_ERR(format, ...) static_cast<void>(printf("[ETest][E]" format, ##__VA_ARGS__))

class EincLogUtil {
public:
    static EincLogUtil& getInstance()
    {
        static EincLogUtil _instance;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
        return _instance;
    }
    void traceMsgData(const uint8_t* msg_buf, uint32_t msg_len);
    void traceMsgData(const std::vector<uint8_t>& msg_data);
private:
    EincLogUtil() = default;
    ~EincLogUtil() = default;

    EincLogUtil(const EincLogUtil&);
    EincLogUtil& operator=(const EincLogUtil&);
};

}
}

#endif
