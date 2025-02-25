#ifndef _HWMON_LOG_H_
#define _HWMON_LOG_H_/*PRQA S 5003 EOF*/

#include "ara/log/logger.h"

//using ara::log::logger
#define LogV(...) _logger.LogVerbose()<<__func__<<"<"<<__LINE__<<">:"
#define LogD(...) _logger.LogDebug()<<__func__<<"<"<<__LINE__<<">:"
#define LogI(...) _logger.LogInfo()<<__func__<<"<"<<__LINE__<<">:"
#define LogW(...) _logger.LogWarn()<<__func__<<"<"<<__LINE__<<">:"
#define LogE(...) _logger.LogError()<<__func__<<"<"<<__LINE__<<">:"
#define LogF(...) _logger.LogFatal()<<__func__<<"<"<<__LINE__<<">:"

#endif // _HWMON_LOG_H_
