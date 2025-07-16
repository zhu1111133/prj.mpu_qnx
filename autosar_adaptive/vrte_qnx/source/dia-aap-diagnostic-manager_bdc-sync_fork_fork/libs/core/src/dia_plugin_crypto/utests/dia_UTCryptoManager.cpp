/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_CryptoManager.h>
#include <dia_MockCryptoAdapter.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>


using namespace ::testing;

namespace dia {

namespace crypto {

class UTCryptoManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   CryptoManager* m_testObj_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

void UTCryptoManager::SetUp()
{
   m_testObj_p = getInstanceOfCryptoManager();
   ASSERT_NE( nullptr, m_testObj_p );
}

// ------------------------------------------------------------------------------------------------

void UTCryptoManager::TearDown()
{
   m_testObj_p->resetInstance();
   releaseInstanceOfCryptoManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, setAdapter_nullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->setAdapter( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, setAndRemoveAdapter_mock )
{
   std::unique_ptr<crypto::ICryptoAdapter> cryptoAdapter_up { std::make_unique<crypto::MockCryptoAdapter>( "TEST1" ) };
   UID const                               uidBackup { cryptoAdapter_up->getUID() };

   std::unique_ptr<crypto::ICryptoAdapter> cryptoAdapter2_up { std::make_unique<crypto::MockCryptoAdapter>( "TEST2" ) };

   // set adapter
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->setAdapter( std::move( cryptoAdapter2_up ) ) );
   // replace adapter
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->setAdapter( std::move( cryptoAdapter_up ) ) );

   // adapter UID mismatch
   auto               t { std::time( nullptr ) };
   auto               tm { *std::localtime( &t ) };
   std::ostringstream oss;

   oss << std::put_time( &tm, "%d-%m-%Y %H-%M-%S" );
   auto str { oss.str() };

   ASSERT_EQ( DIA_FAILED, m_testObj_p->removeAdapter( ukernel::getHashCodeFromString( str ) ) );
   // adapter will be removed
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->removeAdapter( uidBackup ) );
   // adapter is a nullptr
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->removeAdapter( "TEST1" ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, createSecureConnection_adapterNullptr )
{
   ASSERT_EQ( 0U, m_testObj_p->createSecureConnection( 1 ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, send_adapterNullptr )
{
   std::vector<uint8_t> data {};

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->send( 1U, data ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, receive_adapterNullptr )
{
   std::vector<uint8_t> data {};

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->receive( 1U, data ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, createSecureConnection )
{
   std::unique_ptr<crypto::ICryptoAdapter> cryptoAdapter_up { std::make_unique<crypto::MockCryptoAdapter>( "TEST1" ) };
   auto                                    cryptoAdapter_p { cryptoAdapter_up.get() };

   EXPECT_CALL( *( (crypto::MockCryptoAdapter*) cryptoAdapter_p ), createSecureConnection( 1U ) ).Times( 1 );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->setAdapter( std::move( cryptoAdapter_up ) ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->createSecureConnection( 1U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, send )
{
   std::unique_ptr<crypto::ICryptoAdapter> cryptoAdapter_up { std::make_unique<crypto::MockCryptoAdapter>( "TEST1" ) };
   auto                                    cryptoAdapter_p { cryptoAdapter_up.get() };

   EXPECT_CALL( *( (crypto::MockCryptoAdapter*) cryptoAdapter_p ), send( 1U, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->setAdapter( std::move( cryptoAdapter_up ) ) );

   std::vector<uint8_t> data {};

   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->send( 1U, data ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, receive )
{
   std::unique_ptr<crypto::ICryptoAdapter> cryptoAdapter_up { std::make_unique<crypto::MockCryptoAdapter>( "TEST1" ) };
   auto                                    cryptoAdapter_p { cryptoAdapter_up.get() };

   EXPECT_CALL( *( (crypto::MockCryptoAdapter*) cryptoAdapter_p ), receive( 1U, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->setAdapter( std::move( cryptoAdapter_up ) ) );

   std::vector<uint8_t> data {};

   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->receive( 1U, data ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, getCertificateInfo )
{
   ASSERT_EQ( nullptr, m_testObj_p->getCertificateInfo( ukernel::getHashCodeFromString( "Context1" ), 1U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoManager, getCertificateInfoNoContext )
{
   auto               t { std::time( nullptr ) };
   auto               tm { *std::localtime( &t ) };
   std::ostringstream oss;

   oss << std::put_time( &tm, "%d-%m-%Y %H-%M-%S" );
   auto str { oss.str() };

   ASSERT_EQ( nullptr, m_testObj_p->getCertificateInfo( ukernel::getHashCodeFromString( str ), 1U ) );
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
