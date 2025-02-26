/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "Mock_flatcfg.h"
#include "flatcfg/flatcfg.h"

#include <iostream>

namespace flatcfg
{
ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList() noexcept
{
    return testing::Mock_Flatcfg::s_pFlatCfgMock->getSwClusterList();
}
ara::core::Result<std::shared_ptr<void>>
FlatCfg::load(const ara::core::String& SwClusterName) noexcept
{
    return testing::Mock_Flatcfg::s_pFlatCfgMock->load(SwClusterName);
}

} // namespace flatcfg
