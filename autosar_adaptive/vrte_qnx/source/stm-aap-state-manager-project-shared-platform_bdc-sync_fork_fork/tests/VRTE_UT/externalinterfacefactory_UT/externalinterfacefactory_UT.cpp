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
/// @file      tests/VRTE_UT/externalinterfacefactory_UT/externalinterfacefactory_UT.cpp
/// @brief     Unit test of CExternalInterfacesFactory
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"

#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{
/// @defgroup CExternalInterfacesFactory_Test CExternalInterfacesFactory unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CExternalInterfacesFactory_UT
///     :id: TS_UNIT_CExternalInterfacesFactory_UT
///     :tags: test_interface
///
///     Test creation of interface factory.
///
///     .. doxygengroup:: CExternalInterfacesFactory_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CExternalInterfacesFactory_UT : public StateManagementTest
{
public:
    eh::CIEventHandlerMockDelegate m_mockEventHandler;
};

/// @addtogroup CExternalInterfacesFactory_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: instanceCreated**
/// 
/// Description: 
///       Create Factory instance.
/// Expected Result:
///       Factory instance is created.
///
/// @endverbatim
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
