// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef MOCK_FLATCFG_H_INCLUDED
#define MOCK_FLATCFG_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "flatcfg/flatcfg.h"
#include "iam_flatcfg_generated.h"

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    MockFlatCfg() : flatcfg::FlatCfg(flatbuffers::vrte::IAM{})
    {
    }

    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String &), (noexcept));
};

// Pointer needs to be created and deleted like this:
// static void SetUpTestCase()    { mockFlatCfgPtr = new MockFlatCfg(); }
// static void TearDownTestCase() { delete mockFlatCfgPtr; }
// void TearDown() override       { Mock::VerifyAndClearExpectations(mockFlatCfgPtr); }
static MockFlatCfg *mockFlatCfgPtr = nullptr;

namespace flatcfg
{
    ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept
    {
        return mockFlatCfgPtr->getSwClusterList();
    }

    ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String &SwClusterName) noexcept
    {
        return mockFlatCfgPtr->load(SwClusterName);
    }
} // namespace flatcfg

#endif /* MOCK_FLATCFG_H_INCLUDED */
