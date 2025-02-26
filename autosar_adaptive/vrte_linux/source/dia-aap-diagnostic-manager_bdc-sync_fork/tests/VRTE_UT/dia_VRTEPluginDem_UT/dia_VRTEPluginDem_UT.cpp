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

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return VrtePluginDem::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return VrtePluginDem::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return VrtePluginDem::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return VrtePluginDem::factoryMethodDeinstall( f_uid );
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
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodInstall( uid ) );
}

TEST( dia_VRTEPluginDem, deinstall )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.deinstall() );
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodDeinstall( uid ) );
}

TEST( dia_VRTEPluginDem, activate )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.activate() );
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodActivate( uid ) );
}

TEST( dia_VRTEPluginDem, deactivate )
{
   dia::VrtePluginDemTest vrtePluginDem;

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.deactivate() );
   dia::UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, vrtePluginDem.factoryMethodDeactivate( uid ) );
}

} // namespace dia
