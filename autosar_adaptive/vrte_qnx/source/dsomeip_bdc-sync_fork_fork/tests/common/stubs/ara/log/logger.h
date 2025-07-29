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

    inline Logger& LogVerbose()
    {
        return *this;
    }

    inline Logger& LogDebug()
    {
        return *this;
    }
    
    inline Logger& LogInfo()
    {
        return *this;
    }

    inline Logger& LogError()
    {
        return *this;
    }

    inline Logger& LogWarn()
    {
        return *this;
    }

    template<typename T>
    constexpr Logger& operator<<(const T&)
    {
        return *this;
    }
};

inline Logger& CreateLogger(std::string, std::string)
{
    static Logger instance;
    return instance;
}

class LogStream {

};

} // namespace log
} // namespace ara

#endif
