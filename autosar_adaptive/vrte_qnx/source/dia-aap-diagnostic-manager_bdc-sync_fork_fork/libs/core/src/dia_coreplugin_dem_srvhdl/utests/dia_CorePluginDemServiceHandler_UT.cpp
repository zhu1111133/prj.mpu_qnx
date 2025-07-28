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
// project headers
#include <dia_CorePluginDemServiceHandler.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace dem_srvhdl {

class CorePluginDemServiceHandlerTest
   : public CorePluginDemServiceHandler
{
public:
   CorePluginDemServiceHandlerTest()
      : CorePluginDemServiceHandler( "dia_coreplugin_dem_srvhdl_UT" )
   {
   }

   ~CorePluginDemServiceHandlerTest() override
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginDemServiceHandler::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginDemServiceHandler::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginDemServiceHandler::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginDemServiceHandler::factoryMethodDeinstall( f_ctxtId );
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
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginDemServiceHandler, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
