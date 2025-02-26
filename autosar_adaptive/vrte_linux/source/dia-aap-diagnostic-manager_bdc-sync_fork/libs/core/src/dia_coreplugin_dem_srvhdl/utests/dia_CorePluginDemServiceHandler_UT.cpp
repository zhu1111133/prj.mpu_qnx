/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_CorePluginDemServiceHandler.h>

using namespace ::testing;

namespace dia {

namespace dem_srvhdl {

class CorePluginDemServiceHandlerTest
   : public CorePluginDemServiceHandler
{
public:
   CorePluginDemServiceHandlerTest()
   {
   }

   ~CorePluginDemServiceHandlerTest() override
   {
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginDemServiceHandler::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginDemServiceHandler::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginDemServiceHandler::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginDemServiceHandler::factoryMethodDeinstall( f_uid );
   }
};

class UTCorePluginDemServiceHandler
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<CorePluginDemServiceHandlerTest> m_testObj_sp { nullptr };
};

void UTCorePluginDemServiceHandler::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginDemServiceHandlerTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

void UTCorePluginDemServiceHandler::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
