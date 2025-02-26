/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_CorePluginUpDownload.h"

using namespace ::testing;

namespace dia {

namespace updownload {

class CorePluginUpDownloadTest
   : public CorePluginUpDownload
{
public:
   CorePluginUpDownloadTest()
   {
   };

   virtual ~CorePluginUpDownloadTest()
   {
   };

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginUpDownload::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginUpDownload::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginUpDownload::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginUpDownload::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginUpDownload
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginUpDownloadTest> m_testObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginUpDownload::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginUpDownloadTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginUpDownload::TearDown()
{
   m_testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginUpDownload, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace updownload

} // namespace dia
