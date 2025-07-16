#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_

#include <string>

namespace ara
{
namespace log
{
class Logger
{
public:
    Logger()
    {
    }
};

inline Logger& CreateLogger(std::string, std::string)
{
    static Logger instance;
    return instance;
}

} // namespace log
} // namespace ara

#endif