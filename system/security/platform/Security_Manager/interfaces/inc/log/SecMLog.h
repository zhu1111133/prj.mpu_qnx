#ifndef SECLMLOG_H
#define SECLMLOG_H

#include "ara/log/logger.h"
#include <string.h>

extern void SecMLogInit(void);

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern ara::log::Logger *secmLogger;
#define FILENAME                                                               \
    ((strrchr(__FILE__, '/') != nullptr) ? strrchr(__FILE__, '/') + 1          \
                                         : __FILE__)

#define SECM_LOG_V(...)                                                        \
    (secmLogger->LogVerbose() << FILENAME << "<" << __LINE__ << ">:")
#define SECM_LOG_D(...)                                                        \
    (secmLogger->LogDebug() << FILENAME << "<" << __LINE__ << ">:")
#define SECM_LOG_I(...)                                                        \
    (secmLogger->LogInfo() << FILENAME << "<" << __LINE__ << ">:")
#define SECM_LOG_W(...)                                                        \
    (secmLogger->LogWarn() << FILENAME << "<" << __LINE__ << ">:")
#define SECM_LOG_E(...)                                                        \
    (secmLogger->LogError() << FILENAME << "<" << __LINE__ << ">:")

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif
