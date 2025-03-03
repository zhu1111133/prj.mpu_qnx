// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH, ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
