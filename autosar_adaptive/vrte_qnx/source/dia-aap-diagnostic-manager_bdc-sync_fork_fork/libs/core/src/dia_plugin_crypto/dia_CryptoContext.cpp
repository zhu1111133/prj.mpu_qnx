/*!
 * \file
 *
 * \brief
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
#include <dia_HashCalculator.h>
#include <dia_CryptoManager.h>
#include <dia_CryptoTypes.h>
#include <dia_CryptoContext.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

// ------------------------------------------------------------------------------------------------

UID CryptoContext::addCertificate( std::string const f_name, CertificateType const f_certificate,
                                   Format const f_format, std::string const f_privateKeyISpec, tls::AlgoFamily const f_alg )
{
   DIA_TR_SCOPE();

   return m_certificateManager.addCertificate( f_name, f_certificate, f_format, f_privateKeyISpec, f_alg );
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<CertificateInfo const> const CryptoContext::getCertificateInfo( UID const f_certId ) const
{
   return m_certificateManager.getCertificateInfo( f_certId );
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
