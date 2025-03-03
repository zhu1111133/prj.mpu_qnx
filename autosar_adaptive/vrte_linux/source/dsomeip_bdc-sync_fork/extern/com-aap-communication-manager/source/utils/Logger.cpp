/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/Logger.hpp"

namespace com
{
namespace utils
{
ara::log::Logger& Logger::GetInstance(ara::core::StringView ctxId, ara::core::StringView ctxDescription)
{
    // the singleton is created with default parameters or those provided by the previous init call
    static ara::log::Logger& comLogger = ara::log::CreateLogger(ctxId, ctxDescription);

    return comLogger;
}

} // namespace utils
} // namespace com
