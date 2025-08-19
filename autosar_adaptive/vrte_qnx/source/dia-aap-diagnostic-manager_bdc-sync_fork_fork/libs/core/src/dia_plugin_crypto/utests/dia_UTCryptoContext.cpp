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
#include "dia_CryptoContext.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace crypto {

class UTCryptoContext
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CryptoContext> m_testObj_sp { nullptr };
};

// ------------------------------------------------------------------------------------------------

void UTCryptoContext::SetUp()
{
   m_testObj_sp = std::make_shared<CryptoContext>( "UTContext" );
}

// ------------------------------------------------------------------------------------------------

void UTCryptoContext::TearDown()
{
   m_testObj_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, setProtocol )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setProtocol( Protocol::TLS ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, setProtocolVersions_success1 )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setProtocolVersions( Version::VERSION_1_2, Version::VERSION_1_2 ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, setProtocolVersions_success2 )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setProtocolVersions( Version::VERSION_1_2, Version::VERSION_1_3 ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, setProtocolVersions_fail )
{
   ASSERT_EQ( DIA_FAILED, m_testObj_sp->setProtocolVersions( Version::VERSION_1_3, Version::VERSION_1_2 ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, addCertificate )
{
   std::string     certName { "Cert1" };
   CertificateType certType { std::vector<uint8_t>( 1U, 2U ) };
   Format          certFormat { Format::DER };
   std::string     certPrivateKeyISpec { "1" };
   tls::AlgoFamily certAlg { tls::AlgoFamily::RSA };

   // we will get an UID for this cert thus is
   ASSERT_EQ( ukernel::getHashCodeFromString( certName ), m_testObj_sp->addCertificate( certName, certType, certFormat, certPrivateKeyISpec, certAlg ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, getCertificateInfo_noCert )
{
   ASSERT_EQ( nullptr, m_testObj_sp->getCertificateInfo( 1U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCryptoContext, getCertificateInfo )
{
   std::string     certName { "Cert1" };
   CertificateType certType { std::vector<uint8_t>( 1U, 2U ) };
   Format          certFormat { Format::DER };
   std::string     certPrivateKeyISpec { "1" };
   tls::AlgoFamily certAlg { tls::AlgoFamily::RSA };

   // we will get an UID for this cert thus is
   auto certUid { m_testObj_sp->addCertificate( certName, certType, certFormat, certPrivateKeyISpec, certAlg ) };

   auto cert_sp { m_testObj_sp->getCertificateInfo( certUid ) };

   ASSERT_NE( nullptr, cert_sp );

   ASSERT_EQ( certName, cert_sp->getName() );
   ASSERT_EQ( certType, cert_sp->m_cert );
   ASSERT_EQ( certFormat, cert_sp->m_format );
   ASSERT_EQ( certPrivateKeyISpec, cert_sp->m_key );
   ASSERT_EQ( certAlg, cert_sp->m_algId );
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
