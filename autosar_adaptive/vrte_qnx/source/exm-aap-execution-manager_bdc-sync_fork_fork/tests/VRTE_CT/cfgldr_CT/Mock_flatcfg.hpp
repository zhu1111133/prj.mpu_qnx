
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
/// @copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.

//====================================================================================

/// @file      Mock_flatcfg.hpp
/// @brief     Definition of flatcfg Mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Masato Ieda

#ifndef MOCK_FLATCFG_HPP_INCLUDED
#define MOCK_FLATCFG_HPP_INCLUDED

#include "flatcfg/flatcfg.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <iostream>

namespace flatcfg
{

class MockFlatCfg : public flatcfg::FlatCfg
{
public:
    using flatcfg::FlatCfg::FlatCfg;
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>), getSwClusterList, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<std::shared_ptr<void>>), load, (const ara::core::String&), (noexcept, override));
};

static std::unique_ptr<flatcfg::MockFlatCfg> s_mockFlatCfg_p{};

ara::core::Result<ara::core::Vector<ara::core::String>> FlatCfg::getSwClusterList(void) noexcept
{
    return s_mockFlatCfg_p->getSwClusterList();
}

ara::core::Result<std::shared_ptr<void>> FlatCfg::load(const ara::core::String& SwClusterName) noexcept
{
    return s_mockFlatCfg_p->load(SwClusterName);
}

} // namespace flatcfg

#endif