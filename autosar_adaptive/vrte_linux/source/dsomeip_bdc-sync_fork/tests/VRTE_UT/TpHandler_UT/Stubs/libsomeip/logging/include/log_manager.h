#ifndef SOMEIP_LIB_LOG_MANAGER_H
#define SOMEIP_LIB_LOG_MANAGER_H

#include "ara/core/string.h"
#include "ara/log/log_stream.h"
#include "ara/log/logger.h"

#include <cstring>
#include <iomanip>
#include <sstream>

namespace ara
{
namespace com
{
namespace someip
{

class log_manager
{
};

extern log_manager m_log_mgr;

} // namespace someip
} // namespace com
} // namespace ara

#define HEX_FORMAT(value) std::to_string(value)
#define LOG_FATAL(fmt)
#define LOG_ERROR(fmt)
#define LOG_WARN(fmt)
#define LOG_INFO(fmt)
#define LOG_DEBUG(fmt)
#define LOG_TRACE(fmt)

#endif
