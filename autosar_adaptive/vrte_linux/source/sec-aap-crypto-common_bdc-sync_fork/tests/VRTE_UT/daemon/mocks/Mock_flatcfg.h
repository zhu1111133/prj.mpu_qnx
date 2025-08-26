/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_FLATCFG
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_FLATCFG


#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "gmock/gmock.h"

#include <iostream>

namespace flatcfg
{
namespace testing
{
class Mock_Flatcfg
{
public:
    static Mock_Flatcfg* s_pFlatCfgMock;
    Mock_Flatcfg()
    {
        s_pFlatCfgMock = this;
    };
    virtual ~Mock_Flatcfg()
    {
        s_pFlatCfgMock = nullptr;
    };
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());

    MOCK_METHOD1(load,
                 ara::core::Result<std::shared_ptr<void>>(const ara::core::String& SwClusterName));
    
};

} // testing
} // namespace flatcfg


#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCK_FLATCFG */
