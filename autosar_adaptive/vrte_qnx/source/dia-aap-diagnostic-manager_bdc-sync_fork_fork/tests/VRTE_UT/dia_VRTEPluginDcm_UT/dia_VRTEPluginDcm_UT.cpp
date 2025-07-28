//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>

#include <dia_VRTEPluginDcm.h>

namespace dia {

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
   }

   virtual ~VrtePluginDcmTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return VrtePluginDcm::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return VrtePluginDcm::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return VrtePluginDcm::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return VrtePluginDcm::factoryMethodDeinstall( f_ctxtId );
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

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->install(), DIA_SUCCESS );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodInstall( ctxtId ) );
}


//! deinstalll method returns always DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, deinstall )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->deinstall(), DIA_SUCCESS );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodDeinstall( ctxtId ) );
}


// Correct sequence. install + activate. Correct Security Levels available
TEST( dia_VRTEPluginDcm_UT, activate )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->activate(), DIA_SUCCESS );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodActivate( ctxtId ) );
}
//! deactivate always returns DIA_SUCCESS
TEST( dia_VRTEPluginDcm_UT, deactivate )
{
   std::unique_ptr<VrtePluginDcmTest> plugin = std::make_unique<VrtePluginDcmTest>();

   ASSERT_NE( nullptr, plugin );

   ASSERT_EQ( plugin->deactivate(), DIA_SUCCESS );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, plugin->factoryMethodDeactivate( ctxtId ) );
}

}
