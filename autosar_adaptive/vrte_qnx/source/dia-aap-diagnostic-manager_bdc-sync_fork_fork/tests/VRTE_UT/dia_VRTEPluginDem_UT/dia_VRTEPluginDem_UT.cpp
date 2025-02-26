//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "dia_VRTEPluginDem.h"

namespace dia {

class VrtePluginDemTest
   : public VrtePluginDem
{
public:
   VrtePluginDemTest()
   {
   };

   virtual ~VrtePluginDemTest()
   {
   };

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return VrtePluginDem::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return VrtePluginDem::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return VrtePluginDem::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return VrtePluginDem::factoryMethodDeinstall( f_ctxtId );
   }
};


TEST( dia_VRTEPluginDem, setup )
{
   dia::VrtePluginDem vrtePluginDem;

   vrtePluginDem.setup();
}

TEST( dia_VRTEPluginDem, shutdown )
{
   dia::VrtePluginDem vrtePluginDem;

   vrtePluginDem.shutdown();
}

TEST( dia_VRTEPluginDem, install )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.install() );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodInstall( ctxtId ) );
}

TEST( dia_VRTEPluginDem, deinstall )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.deinstall() );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodDeinstall( ctxtId ) );
}

TEST( dia_VRTEPluginDem, activate )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.activate() );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodActivate( ctxtId ) );
}

TEST( dia_VRTEPluginDem, deactivate )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.deactivate() );
   dia::UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodDeactivate( ctxtId ) );
}

} // namespace dia
