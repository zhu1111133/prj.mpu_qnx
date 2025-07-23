/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "flatcfg/flatcfg.h"

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    MockFlatCfg() : flatcfg::FlatCfg("x") {}
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept));
};

// Pointer needs to be created and deleted like this:
// static void SetUpTestCase()    { mockFlatCfgPtr = new MockFlatCfg(); }
// static void TearDownTestCase() { delete mockFlatCfgPtr; }
// void TearDown() override       { Mock::VerifyAndClearExpectations(mockFlatCfgPtr); }
static MockFlatCfg* mockFlatCfgPtr = nullptr;

namespace flatcfg
{
FlatCfg::FlatCfg(ara::core::String) {}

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
