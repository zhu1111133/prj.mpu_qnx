/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_vrte_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_PluginCrypto.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace crypto {

class PluginCryptoTest
   : public PluginCrypto
{
public:
   PluginCryptoTest()
      : PluginCrypto( "dia_plugin_crypto_UT" )
   {
   }

   virtual ~PluginCryptoTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return PluginCrypto::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return PluginCrypto::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return PluginCrypto::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return PluginCrypto::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTPluginCrypto
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<PluginCryptoTest> m_testObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTPluginCrypto::SetUp()
{
   m_testObj_sp = std::make_shared<PluginCryptoTest>();
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTPluginCrypto::TearDown()
{
   m_testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPluginCrypto, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace crypto

} // namespace dia
