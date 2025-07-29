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
#ifndef DIA_PLUGIN_CERTIFICATE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_CERTIFICATE_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_CryptoTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

typedef std::vector<uint8_t> CertificateType;

//! Layout of a certificate
class CertificateInfo
   : public ukernel::ObjectWithUID
{
public:
   CertificateInfo( std::string     f_name,
                    CertificateType f_certificate,
                    Format          f_format,
                    std::string     f_privateKey,
                    bool            f_isCertInCrypto,
                    tls::AlgoFamily f_algId
                    )
      : ukernel::ObjectWithUID( f_name ),
        m_cert( f_certificate ),
        m_format( f_format ),
        m_key( f_privateKey ),
        m_isCertInCrypto( f_isCertInCrypto ),
        m_algId( f_algId )
   {
   }

   CertificateType const m_cert;           //!<
   Format const          m_format;         //!<
   std::string const     m_key;            //!<
   bool const            m_isCertInCrypto; //!<
   tls::AlgoFamily const m_algId;          //!<
};

class CertificateManager
{
public:
   CertificateManager();

   ~CertificateManager();

   //! Register certificate to internal repo
   //!
   //! \param[in] f_name            -- Unique name of this certificate
   //! \param[in] f_certificate     -- Raw bytes of the certificate data
   //! \param[in] f_format          -- Encoding format of the certificate
   //! \param[in] f_privateKeyISpec -- Instance specifier of the private key associated with the certificate
   //! \param[in] f_alg             -- Algorithm family of the certificate key
   //!
   //! \return UID of the certificate
   //! \retval UID != 0 -- If certificate was added successfully
   UID addCertificate( std::string const     f_name,
                       CertificateType const f_certificate,
                       Format const          f_format,
                       std::string const     f_privateKeyISpec,
                       tls::AlgoFamily const f_alg );

   //! Request CertificateInfo for a given ID.
   //!
   //! \param[in] f_certId -- Id of requested certificate
   //!
   //! \retval CertificateInfo of requested certificate
   //! \retval nullptr -- if id is not in repo
   std::shared_ptr<CertificateInfo const> const getCertificateInfo( UID const f_certId ) const;

private:
   std::map<UID, std::shared_ptr<CertificateInfo const>> m_certMap; //! Repo of all registered certificates
};

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CERTIFICATE_MANAGER_H_INCLUDED
