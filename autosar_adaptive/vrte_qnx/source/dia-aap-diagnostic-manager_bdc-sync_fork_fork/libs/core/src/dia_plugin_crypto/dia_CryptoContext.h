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
#ifndef DIA_PLUGIN_CRYPTO_CRYPTO_CONTEXT_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_CRYPTO_CONTEXT_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_CryptoTypes.h>
#include <dia_CertificateManager.h>

// 3rd library headers

// C++ standard library headers
#include <string>
#include <vector>


namespace dia {

namespace crypto {

/// \brief Interface for TLS Context
/// @details APIs are used by the users to setup server, client or certificate/PSK management
class CryptoContext
   : public ukernel::ObjectWithUID
{
public:
   CryptoContext( std::string const f_name )
      : ukernel::ObjectWithUID( f_name )
   {
   }

   CryptoContext( std::string const f_name, Protocol const f_protocolType, Version const f_version, Version const f_minVersion )
      : ukernel::ObjectWithUID( f_name ),
        m_protocol( f_protocolType )
   {
      (void) setProtocolVersions( f_minVersion, f_version );
   }

   /// \brief Sets the protocol to use (TLS or DTLS)
   /// \param[in] f_protocol -- Protocol type
   /// \return
   virtual tDiaResult setProtocol( Protocol const f_protocol = TLS )
   {
      m_protocol = f_protocol;

      return DIA_SUCCESS;
   }

   /// \brief Sets the protocol version to use. If set, will be chosen as highest version
   /// \param[in] f_version -- Version
   /// \return
   virtual tDiaResult setProtocolVersions( Version const f_minVersion, Version const f_version )
   {
      tDiaResult retCode { DIA_SUCCESS };

      if( f_version < f_minVersion )
      {
         DIA_TR_WRN( "VERSION is smaller than minimal VERSION." );
         retCode = DIA_FAILED;
      }
      else
      {
         m_minVersion = f_minVersion;
         m_version    = f_version;
      }

      return retCode;
   }

   //! Add a new certificate to this context's certificate handler
   UID addCertificate( std::string const f_name, CertificateType const f_certificate,
                       Format const f_format, std::string const f_privateKeyISpec, tls::AlgoFamily const f_alg );

   std::shared_ptr<CertificateInfo const> const getCertificateInfo( UID const f_certId ) const;

private:
   Protocol m_protocol { TLS };           //!< Crypto protocol used for this context
   Version  m_version { VERSION_1_3 };    //!< Protocol version of this context
   Version  m_minVersion { VERSION_1_2 }; //!< Minimal protocol version of this context

   CertificateManager m_certificateManager;
};

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_CRYPTO_CONTEXT_H_INCLUDED
