//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#ifndef SOMEIP_LIB_APL_MGR_IMPL_H
#define SOMEIP_LIB_APL_MGR_IMPL_H

#include "mocks/ara/com/someip/Mock_runtime_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
Mock_runtime_manager* MockRuntimeManager;
}

class runtime_manager
{
public:
    std::shared_ptr<application> create_application(ara::core::String apl_name = "")
    {
        return testing::MockRuntimeManager->create_application(apl_name);
    }

    std::shared_ptr<message> create_message()
    {
        return testing::MockRuntimeManager->create_message();
    }

    void delete_application(ara::core::String apl_name)
    {
        testing::MockRuntimeManager->delete_application(apl_name);
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_APL_MGR_IMPL_H
