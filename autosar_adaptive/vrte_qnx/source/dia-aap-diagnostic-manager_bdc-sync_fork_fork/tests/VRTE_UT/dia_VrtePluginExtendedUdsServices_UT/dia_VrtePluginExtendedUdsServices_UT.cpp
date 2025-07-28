//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>

#define protected   public
#include <src/dia_VrtePluginExtendedUdsServices.h>
#undef protected

using ::testing::Return;
using ::testing::_;

using namespace dia::ukernel;

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

/*!
 * \class   VrtePluginExtendedUdsServicesTest
 *
 * \brief   base class for unit test related to VrtePluginExtendedUdsServices to use protected methods
 *
 * \ingroup dia_vrteplugin_dcm
 *
 */
class VrtePluginExtendedUdsServicesTest
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }

   VrtePluginExtendedUdsServices m_VrtePluginExtendedUdsServices;
};


/*
 * *************************************************************************************************************************
 *                               VrtePluginExtendedUdsServices
 * *************************************************************************************************************************
 */

// Test Method
// test_interface
/// Test setup, expect DIA_SUCCESS
TEST_F( VrtePluginExtendedUdsServicesTest, setup )
{
   ASSERT_EQ( m_VrtePluginExtendedUdsServices.setup(), DIA_SUCCESS );
}

// Test Method
// test_interface
/// Test shutdown, expect DIA_SUCCESS
TEST_F( VrtePluginExtendedUdsServicesTest, shutdown )
{
   ASSERT_EQ( m_VrtePluginExtendedUdsServices.shutdown(), DIA_SUCCESS );
}

// Test Method
// test_interface
/// Test factoryMethodInstall, check expect call for initializeAndRegisterInterface
TEST_F( VrtePluginExtendedUdsServicesTest, install )
{
   dia::UID                  uid { 0U };
   TesterPresentListenerMock mockTesterPresentListenerobj;

   ASSERT_EQ( m_VrtePluginExtendedUdsServices.install(), DIA_SUCCESS );

   EXPECT_CALL( mockTesterPresentListenerobj, initializeAndRegisterInterface() ).Times( 1 );
   ASSERT_EQ( DIA_SUCCESS, m_VrtePluginExtendedUdsServices.factoryMethodInstall( uid ) );
}


// Test Method
// test_interface
/// Test factoryMethodDeinstall, check expect call for deInitializeAndDeRegisterInterface
TEST_F( VrtePluginExtendedUdsServicesTest, deinstall )
{
   dia::UID                  uid { 0U };
   TesterPresentListenerMock mockTesterPresentListenerobj;

   ASSERT_EQ( m_VrtePluginExtendedUdsServices.deinstall(), DIA_SUCCESS );

   EXPECT_CALL( mockTesterPresentListenerobj, deInitializeAndDeRegisterInterface() ).Times( 1 );
   ASSERT_EQ( DIA_SUCCESS, m_VrtePluginExtendedUdsServices.factoryMethodDeinstall( uid ) );
}

DIA_IMPL_TRACE_CONTEXT( "udsservices" );

} // namespace udsservices

DIA_IMPL_TRACE_CONTEXT( "extended" );

} // namespace extended

DIA_IMPL_TRACE_CONTEXT( "vrteplugin" );

} // namespace vrteplugin

} // dia
