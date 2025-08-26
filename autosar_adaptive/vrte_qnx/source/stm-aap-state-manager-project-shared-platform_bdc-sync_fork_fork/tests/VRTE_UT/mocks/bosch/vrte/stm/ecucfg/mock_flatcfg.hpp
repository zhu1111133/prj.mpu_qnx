//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/ecucfg/mock_flatcfg.hpp
/// @brief     Mock class for Flatcfg
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FLATCFG_HPP_INCLUDED
#define MOCK_FLATCFG_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "flatcfg/flatcfg.h"
#include "stm_flatcfg_generated.h"

class MockFlatCfg
{
public:
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept));
};

static MockFlatCfg* mockFlatCfgPtr = nullptr;

CREATE_MOCK_INSTANCE(MockFlatCfg, mockFlatCfgPtr);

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
}  // namespace flatcfg

#endif /* MOCK_FLATCFG_HPP_INCLUDED */
