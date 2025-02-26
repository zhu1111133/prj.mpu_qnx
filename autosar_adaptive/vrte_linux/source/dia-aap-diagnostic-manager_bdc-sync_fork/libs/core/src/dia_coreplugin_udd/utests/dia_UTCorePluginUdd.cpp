/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2019 - 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_CorePluginUdd.h"

using namespace ::testing;

namespace dia {

namespace udd {

class CorePluginUddTest
   : public CorePluginUdd
{
public:
   CorePluginUddTest()
   {
   };

   virtual ~CorePluginUddTest()
   {
   };

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginUdd::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginUdd::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginUdd::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginUdd::factoryMethodDeinstall( f_uid );
   }
};


class UTCorePluginUdd
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginUddTest> m_testObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginUdd::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginUddTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginUdd::TearDown()
{
   m_testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUdd, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace udd

} // namespace dia
