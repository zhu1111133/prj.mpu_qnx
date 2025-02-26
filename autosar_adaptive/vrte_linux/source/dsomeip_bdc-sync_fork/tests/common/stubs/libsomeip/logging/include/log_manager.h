#pragma once

#include <string.h>
#include <sstream>
#include <memory>
#include <unistd.h>

#include "ara/log/log_stream.h"

namespace ara
{
namespace com
{
namespace someip
{

class log_manager
{
public:
    void init();
    void stop();
};

extern log_manager m_log_mgr;

} // namespace someip
} // namespace com
} // namespace ara

#define HEX_FORMAT(value) ""
#define LOG_FATAL(fmt)
#define LOG_ERROR(fmt)
#define LOG_WARN(fmt)
#define LOG_INFO(fmt)
#define LOG_DEBUG(fmt)
#define LOG_TRACE(fmt)