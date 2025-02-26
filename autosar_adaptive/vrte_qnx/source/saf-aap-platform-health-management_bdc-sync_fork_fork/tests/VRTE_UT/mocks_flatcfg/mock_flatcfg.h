//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    MockFlatCfg() : flatcfg::FlatCfg(flatbuffers::vrte::PHM{})
    {
    }
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept));
};

static MockFlatCfg* mockFlatCfgPtr = nullptr;

namespace flatcfg
{

ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept
{
    if (mockFlatCfgPtr)
    {
        return mockFlatCfgPtr->getSwClusterList();
    }
    return {};
}

ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String& SwClusterName) noexcept
{
    if (mockFlatCfgPtr)
    {
        return mockFlatCfgPtr->load(SwClusterName);
    }
    return {};
}

}  // namespace flatcfg

#endif /* MOCK_FLATCFG_H */