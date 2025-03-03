/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/runtime.h"

#include "pipc/sd/Runtime.hpp"

namespace ara
{
Runtime& Runtime::GetInstance(const std::string& name)
{
    if (name.empty())
    {
        static_cast<void>(::pipc::sd::Runtime::GetInstance());
    }
    else
    {
        static_cast<void>(::pipc::sd::Runtime::GetInstance(name.c_str()));
    }

    // The old ara::Runtime is legacy code to be removed and shall not have any callable methods
    ara::Runtime* runtime = nullptr;
    return (*runtime);
}

} // namespace ara
