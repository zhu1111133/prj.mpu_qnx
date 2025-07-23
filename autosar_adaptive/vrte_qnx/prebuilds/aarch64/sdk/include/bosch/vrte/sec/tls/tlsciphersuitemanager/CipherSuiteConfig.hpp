/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_CIPHERSUITECONFIG_HPP
#define TLS_INC_PUBLIC_CIPHERSUITECONFIG_HPP

#include "TlsTypes.hpp"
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
namespace tlsciphersuitemanager
{
/// @brief CipherSuiteConfiguration
class CipherSuiteConfig
{
public:
    using Uptr = std::unique_ptr<CipherSuiteConfig>;

    /// @brief Sets the signature schemes that shall be supported in the communication
    /// @param[in] signatureSchemeList list of signature schemes
    /// @return Success when atleast one compatible signature scheme for the selected cipher suite
    /// is set
    virtual ara::core::Result<void>
    SetSignatureSchemes(ara::core::Vector<SignatureSchemeId> signatureSchemeList) = 0;

    /// @brief Sets the list of named curve ids that shall be supported in the communication
    /// @param[in] curveIdList list of curve ids
    /// @return Success
    virtual ara::core::Result<void>
    SetEllipticalCurveIds(ara::core::Vector<CurveId> curveIdList) = 0;

    /// @brief Sets the Certificate to be used for communication. This is needed for server and
    /// optional for client depending on whether client authentication is enabled or not. The
    /// function also checks if the set certificate is compatible with the cipher suite selected.
    /// @param[in] id CertId of the certificate loaded in the cert manager
    /// @param[in] serverName Server Name indication in case of SNI
    /// @return Success when certificate is set
    virtual ara::core::Result<void> SetCertificate(CertId id,
                                                   ara::core::String serverName = "") = 0;

    /// @brief Sets the PSK to be used for communication
    /// @param[in] id PskId of the Psk information loaded in Psk Manager
    /// @return Success
    virtual ara::core::Result<void> SetPsk(PskId id) = 0;

    /// @brief Sets the Key exchange algorithm and key exchange authentication algorithm that shall
    /// be used in the communication
    /// @param[in] algIds
    /// @param[in] authAlgIds
    /// @return Success
    /*virtual ara::core::Result<void>
    SetKeyExchangeAlgorithms(ara::core::Vector<ara::core::String> algIds,
                             ara::core::Vector<ara::core::String> authAlgIds) = 0;*/

    /// @brief Sets the CA certificate that shall be used for peer certificate verification
    /// @param[in] id CertId of the Root CA certificate loaded in the cert manager
    /// @return Success
    virtual ara::core::Result<void> SetCACertificate(CertId id) = 0;

    /// @brief Sets the priority for the suite
    /// @param priority Ranges from 0 - 65535
    /// @return Success
    virtual ara::core::Result<void> SetSuitePriority(std::uint16_t priority) noexcept = 0;

    /// @brief Will create an entry in the Cipher suite manager and returns an entry. Necessary
    /// validation of the set parameters will be carried out before creating an entry int the cipher
    /// suite manager. Set certificate, PSK etc will be validated for the target use cases.
    /// @return Success when all entered configurations are validated
    virtual ara::core::Result<CipherSuiteConfigId> CreateCipherConfigId() = 0;

    /// @brief Enable or disable the client authentication (mTLS)
    /// @param enable Enable or disable client authentication
    /// @return Success
    virtual ara::core::Result<void> SetClientAuthentication(bool enable) = 0;

    /// @brief Return the Client authentication enabled status
    /// @return status
    virtual ara::core::Result<bool> IsClientAuthenticationEnabled() = 0;

    virtual ~CipherSuiteConfig() = default;
};

} // namespace tlsciphersuitemanager
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
