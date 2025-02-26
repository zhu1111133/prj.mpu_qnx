/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_CorePluginServiceHandlersInternal.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace srvhdl_internal {

class CorePluginServiceHandlersInternalTest
   : public CorePluginServiceHandlersInternal
{
public:
   CorePluginServiceHandlersInternalTest( std::string const f_name )
      : CorePluginServiceHandlersInternal( f_name )
   {
   }

   virtual ~CorePluginServiceHandlersInternalTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginServiceHandlersInternal
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<CorePluginServiceHandlersInternalTest> m_testObj_sp;
};

void UTCorePluginServiceHandlersInternal::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginServiceHandlersInternalTest>( "dia_coreplugin_srvhdl_internal_UT" );
   ASSERT_NE( nullptr, m_testObj_sp );
}

void UTCorePluginServiceHandlersInternal::TearDown()
{
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ------------------------------------------------------------------------------------------------

} // namespace srvhdl_internal

} // namespace dia
