/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_H
#define FLATCFG_H

#include "mocks/flatcfg/Mock_flatcfg.h"

#include <iostream>
#include <string>

namespace flatcfg
{
class FlatCfg
{
public:
    FlatCfg(std::string fcName)
    {
        (void)fcName;
    }
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList()
    {
        return global_mockFlatcfg->getSwClusterList();
    }
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& SwClusterName)
    {
        return global_mockFlatcfg->load(SwClusterName);
    }

    static testing::Mock_Flatcfg* global_mockFlatcfg;
};

} // namespace flatcfg

#endif /* FLATCFG_H */