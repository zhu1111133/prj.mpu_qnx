//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/externalinterfacefactory_UT/externalinterfacefactory_UT.cpp
/// @brief     Unit test of CExternalInterfacesFactory
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"

#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{
class CExternalInterfacesFactory_UT : public ::testing::Test
{
public:
    eh::testing::CMockEventHandler m_mockEventHandler;
};

/// <dt>Description</dt><dd>Create Factory instance</dd>
/// <dt>Expected result</dt><dd>Factory instance is created</dd>
TEST_F(CExternalInterfacesFactory_UT, instanceCreated)
{
    eh::CExternalInterfacesFactory externalInterfaceFactory(m_mockEventHandler);
    externalInterfaceFactory.start();
    // since the factory is empty, we do not assert anything
}
}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
