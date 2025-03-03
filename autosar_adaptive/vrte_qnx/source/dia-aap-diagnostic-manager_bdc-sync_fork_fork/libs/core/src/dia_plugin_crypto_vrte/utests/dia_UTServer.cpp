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
#include <dia_CryptoManager.h>
#include <dia_CryptoAdapterVrte.h>


// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers

using namespace ::testing;

namespace dia {

namespace crypto {

class UTServer
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   CryptoManager* m_testObj_p { nullptr };
   // CryptoContextVrte* m_testObj_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

void UTServer::SetUp()
{
   auto cryptoAdapter = std::make_unique<cryptoVrte::CryptoAdapterVrte>( "UT_VRTE" );

   m_testObj_p = getInstanceOfCryptoManager();

   m_testObj_p->setAdapter( std::move( cryptoAdapter ) );
   ASSERT_NE( nullptr, m_testObj_p );
}

// ------------------------------------------------------------------------------------------------

void UTServer::TearDown()
{
   m_testObj_p->resetInstance();
   releaseInstanceOfCryptoManager();
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
