
#include "com-someip/runtime_manager.h"

// Mock implememtation
#include "ApplicationImpl.hpp"
#include "MessageImpl.hpp"

#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * @brief Mock implementation of someip runtime_manager::create_application.
 */
std::shared_ptr<application> runtime_manager::create_application(const ara::core::String&)
{
    std::cout << ">>>>> USING MOCK SOMEIP LIB" << std::endl;
    return std::make_shared<ApplicationImpl>();
}

/**
 * @brief Mock implementation of someip runtime_manager::create_message.
 */
std::shared_ptr<message> runtime_manager::create_message()
{
    return std::make_shared<MessageImpl>();
}

/**
 * @brief Mock implementation of someip runtime_manager::delete_application.
 */
void runtime_manager::delete_application(const ara::core::String&)
{
}

} // namespace someip
} // namespace com
} // namespace ara
