#ifndef INC_LOGGER_H
#define INC_LOGGER_H

#include <cstdint>
#include <string>

namespace platform {
namespace inc {

enum class LogLevel : uint8_t
{
    LDebug = 0,
    LInfo,
    LWarn,
    LError
};

class inc_logger
{   public:
    virtual ~inc_logger()=default;
    virtual void logout(LogLevel level, std::string logstr) = 0;
};

}
}
#endif
