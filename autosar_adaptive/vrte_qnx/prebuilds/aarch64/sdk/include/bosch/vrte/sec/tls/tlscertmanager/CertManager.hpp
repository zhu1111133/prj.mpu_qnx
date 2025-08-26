/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_CERTMANAGER_HPP
#define TLS_INC_PUBLIC_CERTMANAGER_HPP

#include "TlsTypes.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include <functional>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace tls
{
namespace tlscertmanager
{

/// @brief Certificate Manager interfaces
class CertManager
{
public:
    using Sptr = std::shared_ptr<CertManager>;

    /// @brief Adding a certificate in the certmanager as instance specifier
    /// @param[in] iSpec Instance specifier of the certificate
    /// @param[in] privateKey_iSpec Instance specifier of the private key associated with the
    /// certificate
    /// @param[in] alg Algorithm family of the certificate key
    /// @return Cert entry ID in the cert Manger
    virtual ara::core::Result<CertId>
    AddCertificate(const ara::core::InstanceSpecifier& iSpec,
                   const ara::core::InstanceSpecifier& privateKey_iSpec,
                   AlgoFamily alg = kUndefinedAlg) = 0;

    /// @brief Adding a certificate in the certmanager as instance specifier
    /// @param[in] iSpec Instance specifier of the certificate
    /// @param[in] alg Algorithm family of the certificate key
    /// @return Cert entry ID in the cert Manger
    virtual ara::core::Result<CertId> AddCertificate(const ara::core::InstanceSpecifier& iSpec,
                                                     AlgoFamily alg = kUndefinedAlg) = 0;

    /// @brief Adding a certificate which is stored by the user.
    /// @param[in] certificate Raw bytes of the certificate data
    /// @param[in] format Encoding format of the certificate
    /// @param[in] privateKey_iSpec Private key associated with the certificate
    /// @param[in] alg Algorithm family of the certificate
    /// @return  Cert entry ID in the cert manager
    virtual ara::core::Result<CertId>
    AddCertificate(ara::core::Span<std::uint8_t> certificate,
                   Format format,
                   const ara::core::InstanceSpecifier& privateKey_iSpec,
                   AlgoFamily alg = kUndefinedAlg) = 0;

    /// @brief Adding certificate chain in certmanager as list of instance specifier.
    /// @param[in] iSpecList Instance specifier list
    /// @param[in] leafNodePrivateKey_iSpec Private key associated with the leaf certificate
    /// (index@0)
    /// @param[in] algolist Algorihm family of each certificate (Eg: ecc or rsa)
    /// @return Cert entry ID in the cert manager
    virtual ara::core::Result<CertId>
    AddCertChain(ara::core::Span<const ara::core::InstanceSpecifier> iSpecList,
                 const ara::core::InstanceSpecifier& leafNodePrivateKey_iSpec,
                 ara::core::Span<AlgoFamily> algolist) = 0;

    /// @brief Adding certificate chain in certmanager as list of instance specifier.
    /// @param[in] iSpecList Instance specifier list
    /// (index@0)
    /// @param[in] algolist Algorihm family of each certificate (Eg: ecc or rsa)
    /// @return Cert entry ID in the cert manager
    virtual ara::core::Result<CertId>
    AddCertChain(ara::core::Span<const ara::core::InstanceSpecifier> iSpecList,
                 ara::core::Span<AlgoFamily> algolist) = 0;

    /// @brief Adding a certificate chain as a single blob
    /// @param[in] certChain Blob of certificate
    /// @param[in] format Encoding format of the certificate
    /// @param[in] leafNodePrivateKey_iSpec Pravate key associated with the leaf certificate
    /// (initial entry)
    /// @param[in] algolist Algorithm ID of family of  certificate
    /// @return Cert entry ID in the cert manager
    virtual ara::core::Result<CertId>
    AddCertChain(ara::core::Span<std::uint8_t> certChain,
                 Format format,
                 const ara::core::InstanceSpecifier& leafNodePrivateKey_iSpec,
                 ara::core::Span<AlgoFamily> algolist) = 0;

    /// @brief Adding certificate in certchain as separate raw data bytes
    /// @param[in] certChain list of certificate data bytes
    /// @param[in] format Encoding format of each certificate
    /// @param[in] leafNodePrivateKey_iSpec Private key associated with the leaf certificate
    /// (index@0)
    /// @param[in] algolist Algorithm family of each certificate
    /// @return Cert entry ID in the cert manager
    virtual ara::core::Result<CertId>
    AddCertChain(ara::core::Span<ara::core::Span<std::uint8_t>> certChain,
                 ara::core::Span<Format> format,
                 const ara::core::InstanceSpecifier& leafNodePrivateKey_iSpec,
                 ara::core::Span<AlgoFamily> algolist) = 0;

    /// @brief Adds a CA certificate in the cert manager
    /// @param[in] iSpec Instance specifier of the CA certificate in crypto stack
    /// @param[in] alg Algorithm family of the certificate keys
    /// @return Cert entry ID in the cert manager
    virtual ara::core::Result<CertId> AddCACertificate(const ara::core::InstanceSpecifier& iSpec,
                                                       AlgoFamily alg = kUndefinedAlg) = 0;

    /// @brief Adds a CA certificate as raw data bytes in cert manager
    /// @param[in] certificate Raw bytes of the certificate data
    /// @param[in] format Encoding format of the CA certificate
    /// @param[in] alg Algorithm family of the certificate
    /// @return Cert entry ID of the cert manager
    virtual ara::core::Result<CertId> AddCACertificate(ara::core::Span<std::uint8_t> certificate,
                                                       Format format,
                                                       AlgoFamily alg = kUndefinedAlg) = 0;

    /// @brief Remove the cert entry and associated certificate from the cert Manager
    ///        Removing the associate certificate is done only if the certficate is passed by user
    /// @param[in] id Cert entry ID to be removed
    /// @return Ok
    virtual ara::core::Result<void> RemoveCert(CertId id) = 0;

    virtual ~CertManager() = default;
};

} // namespace tlscertmanager
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
