#include "s2s/logger/s2s_log.hpp"

namespace com
{
namespace s2s
{
ara::log::Logger& Logger::GetInstance(std::string ctxId, std::string ctxDescription)
{
    // the singleton is created with default parameters or those provided by the previous init call
    static ara::log::Logger& s2s_gw_logger = ara::log::CreateLogger(ctxId, ctxDescription);

    return s2s_gw_logger;
}

} // namespace s2s
} // namespace com
