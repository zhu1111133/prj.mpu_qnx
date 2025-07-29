/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include <memory>
#include <gmock/gmock.h>

#include "flatcfg/flatcfg.h"

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept, override));
};

// Pointer needs to be created and deleted like this:
// static void SetUpTestCase()    { mockFlatCfgPtr = new MockFlatCfg(); }
// static void TearDownTestCase() { delete mockFlatCfgPtr; }
// void TearDown() override       { Mock::VerifyAndClearExpectations(mockFlatCfgPtr); }
static unique_ptr<MockFlatCfg> mockFlatCfgPtr = nullptr;

namespace flatcfg
{
ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept
{
    return mockFlatCfgPtr->getSwClusterList();
}

ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String& SwClusterName) noexcept
{
    return mockFlatCfgPtr->load(SwClusterName);
}
}

#endif /* MOCK_FLATCFG_H */
