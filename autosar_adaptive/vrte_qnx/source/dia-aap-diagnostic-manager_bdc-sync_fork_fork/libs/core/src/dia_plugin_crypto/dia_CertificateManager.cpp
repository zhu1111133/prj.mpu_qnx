/*!
 * \file
 *
 * \brief      Crypto Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_CertificateManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

// ------------------------------------------------------------------------------------------------

CertificateManager::CertificateManager()
{
}

// ------------------------------------------------------------------------------------------------

CertificateManager::~CertificateManager()
{
}

// ------------------------------------------------------------------------------------------------

UID CertificateManager::addCertificate( std::string const     f_name,
                                        CertificateType const f_certificate,
                                        Format const          f_format,
                                        std::string const     f_privateKeyISpec,
                                        tls::AlgoFamily const f_alg )
{
   DIA_TR_SCOPE();

   auto certInf { std::make_shared<CertificateInfo>( f_name, f_certificate, f_format, f_privateKeyISpec, false, f_alg ) };

   m_certMap[certInf->getUid()] = certInf;

   return certInf->getUid();
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<CertificateInfo const> const CertificateManager::getCertificateInfo( UID const f_certId ) const
{
   DIA_TR_SCOPE();
   auto const pos { m_certMap.find( f_certId ) };

   if( m_certMap.end() == pos )
   {
      DIA_TR_WRN( "No Certificate with UID = 0x%x found", f_certId );

      return nullptr;
   }

   DIA_TR_INF( "Found Certificate with UID = 0x%x", f_certId );

   return pos->second;
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
