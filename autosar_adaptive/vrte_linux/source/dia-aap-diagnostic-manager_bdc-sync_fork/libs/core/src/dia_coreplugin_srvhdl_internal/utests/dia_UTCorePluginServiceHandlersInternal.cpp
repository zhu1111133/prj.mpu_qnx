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
 * \copyright  (c) 2020 - 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_CorePluginServiceHandlersInternal.h>

using namespace ::testing;

namespace dia {

namespace srvhdl_internal {

class CorePluginServiceHandlersInternalTest
   : public CorePluginServiceHandlersInternal
{
public:
   CorePluginServiceHandlersInternalTest()
   {
   }

   virtual ~CorePluginServiceHandlersInternalTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginServiceHandlersInternal::factoryMethodDeinstall( f_uid );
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
   m_testObj_sp = std::make_shared<CorePluginServiceHandlersInternalTest>();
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
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( uid ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( uid ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( uid ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( uid ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCorePluginServiceHandlersInternal, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ------------------------------------------------------------------------------------------------

} // namespace srvhdl_internal

} // namespace dia
