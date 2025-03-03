#ifndef LOG_LOG_HPP_
#define LOG_LOG_HPP_

#include "logger/include/logger.hpp"
#include "log_context/include/logcontextcapturer.hpp"

namespace wdg
{

class Logger
{
public:
    Logger();
    static generic::log::Logger& log();

private:
    generic::log::Logger logger_;
};

} // namespace wdg

#endif /* LOG_LOG_HPP_ */