// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#include "utils/Logger.hpp"

namespace com
{
namespace utils
{
Logger::Logger(ara::core::StringView ctxId, ara::core::StringView ctxDescription)
    : comLogger_(ara::log::CreateLogger(ctxId, ctxDescription))
{
}

ara::log::Logger& Logger::get()
{
    return comLogger_;
}

ara::log::Logger& Logger::GetInstance(ara::core::StringView ctxId, ara::core::StringView ctxDescription)
{
    // the singleton is created with default parameters or those provided by the previous init call
    /* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */ 
    static Logger instance(ctxId, ctxDescription);
    return instance.get();
}

} // namespace utils
} // namespace com
