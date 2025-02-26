/*!
 * \file    dia_VRTEPluginDcm_UT.cpp
 *
 * \class   VrtePluginDcm_UT
 *
 * \brief   Test cases for VrtePluginDcm class.
 *
 * \ingroup  tests\VRTE_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>

#include <dia_VRTEPluginDcm.h>
#include <dia_DiagConversationAdapter.h>
// #include "dia_TesterPresentListener.h"

namespace dia {

//! static dia_DiagConversationAdapter definition. Declaration in dia_DiagConversationAdapter.h -> can be moved to a dia_DiagConversationAdapter.cpp file
std::shared_ptr<dia_DiagConversationAdapter> dia_DiagConversationAdapter::diagConAdapt = 0;

/*!
 * \class   VrtePluginDcmTest
 *
 * \brief   base class for unit test related to VrtePluginDcm to use protected methods
 *
 * \ingroup dia_vrteplugin_dcm
 *
 */
class VrtePluginDcmTest
   : public VrtePluginDcm
{
public:
   VrtePluginDcmTest()
   {
   };

   virtual ~VrtePluginDcmTest()
   {
   };

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return VrtePluginDcm::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return VrtePluginDcm::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return VrtePluginDcm::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return VrtePluginDcm::factoryMethodDeinstall( f_uid );
   }
};


/*
 * *************************************************************************************************************************
 *                               VRTE Plugin
 * *************************************************************************************************************************
 */

//! Setup method returns always DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, setup )
{
   std::unique_ptr<VrtePluginDcm> plugin = std::make_unique<VrtePluginDcm>();

   ASSERT_EQ( plugin->setup(), DIA_SUCCESS );
}

//! Shutdown method returns always DIA_SUCESS
TEST( dia_VRTEPluginDcm_UT, shutdown )
{
   std::unique_ptr<VrtePluginDcm> plugin = std::make_unique<VrtePluginDcm>();

   ASSERT_EQ( plugin->shutdown(), DIA_SUCCESS );
}

//! install method returns always DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, install )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();
   dia::TesterPresentListenerMock mobjTesterPresentListenerMock;
   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->install(), DIA_SUCCESS );
   dia::UID uid { 0U };
   EXPECT_CALL(mobjTesterPresentListenerMock,initializeAndRegisterInterface());
   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodInstall( uid ) );
}


//! deinstalll method returns always DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, deinstall )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();
   dia::TesterPresentListenerMock mobjTesterPresentListenerMock;
   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->deinstall(), DIA_SUCCESS );
   dia::UID uid { 0U };
   EXPECT_CALL(mobjTesterPresentListenerMock,deInitializeAndDeRegisterInterface());
   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodDeinstall( uid ) );
}


// Correct sequence. install + activate. Correct Security Levels available
TEST( dia_VRTEPluginDcm_UT, activate )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->activate(), DIA_SUCCESS );
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodActivate( uid ) );
}
//! deactivate always returns DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, deactivate )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->deactivate(), DIA_SUCCESS );
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodDeactivate( uid ) );
}

}
