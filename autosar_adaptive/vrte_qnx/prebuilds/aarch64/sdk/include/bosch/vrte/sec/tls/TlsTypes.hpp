/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_TLSTYPES_HPP
#define TLS_INC_PUBLIC_TLSTYPES_HPP

#include "ara/core/exception.h"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/core/string.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/mem_region.h"
#include <functional>
#include <memory>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace tls
{
/// @brief Enum for the category of the endpoint
/// This enumeration defines a list of categories for TLS Endpoint
enum Category : std::uint8_t
{
    kUnknownCategory = 0, ///< Unknown category
    kTlsServer,           ///< Tls Server
    kTlsClient            ///< Tls Client
};

/// @brief Enum for the protocol of the endpoint
/// This enumeration defines a list of possible protocols that can be used with a TlsContext
enum Protocol : std::uint8_t
{
    kTls,
    kDtls
};

/// @brief Enum for the version of the endpoint
/// This enumeration defines a list of possible versions to be used with a TLS protocol in a given
/// context
enum Version : std::uint8_t
{
    kVersion12, ///< Tls Version 1.2
    kVersion13  ///< Tls Version 1.3
};

using AlgType = std::uint8_t;

/// @brief Enum for the algorithm family
/// This enumeration defines a list of possible algorithm families for a CipherSuite and
/// SignatureScheme, extends AlgType
enum AlgoFamily : AlgType
{
    kUndefinedAlg = 0, ///< Undefined algorithm
    kRsa,
    kEcc
};

/// @brief Enum for the Cipher type
/// This enumeration defines a list of possible cipher types for a CipherSuite
enum CipherType : AlgType
{
    kTls13 = 3,
    kPsk = 4,
};

/// @brief Enum for the Format type
/// This enumeration defines a list of possible formats for a Certificate
enum Format : std::uint8_t
{
    kPem,
    kDer
};

/// @brief Enum for the Key type
/// This enumeration defines a list of possible signature schemes that can be used in a Certificate
/// or Cipher Suite
enum SignatureSchemeId : std::uint16_t
{
    kUnknownSigScheme = 0,                        ///< Unknown Signature Scheme
    kSha256RsaPssRsae_OID_rsaEncryption = 0x0804, ///< Rsa Pss Rsae OID rsaEncryption
    kSha384RsaPssRsae_OID_rsaEncryption = 0x0805, ///< Rsa Pss Rsae OID rsaEncryption
    kSha512RsaPssRsae_OID_rsaEncryption = 0x0806, ///< Rsa Pss Rsae OID rsaEncryption
    kSha256Ecdsa = 0x0403,                        ///< Sha256Ecdsa with curve P-256
    kSha384Ecdsa = 0x0503,                        ///< Sha384Ecdsa with curve P-384
    kSha512Ecdsa = 0x0603,                        ///< Sha512Ecdsa with curve P-521
    kSha256Rsa = 0x0401,                          ///< Sha256Rsa Pkcs1v15
    kSha384Rsa = 0x0501,                          ///< Sha384Rsa Pkcs1v15
    kSha512Rsa = 0x0601,                          ///< Sha512Rsa Pkcs1v15
    kSha256RsaPss_OID_RSASSA_PSS = 0x0809,        ///< Rsa Pss OID RSASSA_PSS
    kSha384RsaPss_OID_RSASSA_PSS = 0x080A,        ///< Rsa Pss OID RSASSA_PSS
    kSha512RsaPss_OID_RSASSA_PSS = 0x080B,        ///< Rsa Pss OID RSASSA_PSS
    kEd25519 = 0x0807,                            ///< EdDsa with Ed25519
    kEd448 = 0x0808                               ///< EdDsa with Ed448
};

/// @brief Enum for the Cipher Suite ID
/// This enumeration defines a list of possible Cipher Suites that can be used in a TLS connection
enum CipherSuiteID : std::uint32_t
{
    TLS_UNKNOWN_CIPHER, ///< Unknown Cipher
    TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256 = 0xCCA9,
    TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384 = 0xC02C,
    TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256 = 0xC02B,
    TLS_ECDHE_ECDSA_WITH_AES_128_CCM = 0xC0AC,
    TLS_ECDHE_ECDSA_WITH_AES_128_CCM_8 = 0xC0AE,
    TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA256 = 0xC023,
    TLS_ECDHE_ECDSA_WITH_AES_256_CBC_SHA384 = 0xC024,
    TLS_ECDHE_ECDSA_WITH_NULL_SHA = 0xC006,
    TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384 = 0xC030,
    TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256 = 0xC02F,
    TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256 = 0xC027,
    /*TLS_RSA_WITH_AES_128_GCM_SHA256 = 0x009C,
    TLS_RSA_WITH_AES_256_GCM_SHA384 = 0x009D,*/
    TLS_AES_128_GCM_SHA256 = 0x1301,
    TLS_AES_256_GCM_SHA384 = 0x1302,
    TLS_CHACHA20_POLY1305_SHA256 = 0x1303,
    TLS_AES_128_CCM_SHA256 = 0x1304,
    TLS_AES_128_CCM_8_SHA256 = 0x1305,
    TLS_PSK_WITH_NULL_SHA256 = 0x00B0,
    TLS_PSK_WITH_NULL_SHA384 = 0x00B1,
    TLS_PSK_WITH_AES_128_GCM_SHA256 = 0x00A8,
    TLS_PSK_WITH_AES_256_GCM_SHA384 = 0x00A9,
};

/// @brief Enum for the Curve ID
/// This enumeration defines a list of possible ECC Curves that can be used in a TLS connection
enum CurveId : std::uint16_t
{
    kSecp256r1 = 0x0017,
    kSecp384r1 = 0x0018,
    kSecp521r1 = 0x0019,
    kX25519 = 0x001D,
    kX448 = 0x001E
};

/// @brief Read-Write Memory Region (intended for [in/out] arguments)
using ReadWriteMemRegion = ara::crypto::ReadWriteMemRegion;

/// @brief Read-Only Memory Region (intended for [in] arguments)
using ReadOnlyMemRegion = ara::crypto::ReadOnlyMemRegion;

/// @brief Enum for the Connection Status
/// This enumeration defines a list of possible status for a TLS Connection
enum ConnectionStatus : std::uint16_t
{
    kUnknown,
    kUnSecure,
    kSecure,
    kPeerClosed,
    kClosed,
    kAlert,
    kError
};

/// @brief Various Tls library return codes.
/// This enumeration defines a list of possible return codes that can be returned by the TLS Library
enum TlsReturnCode : std::uint32_t
{
    kSuccess,
    kUnsupported,
    kCtxNotInitialized,
    kInvalidParameter,
    kClientConnectFailed,
    kServerAcceptFailed,
    kProtocolLibraryError,
    kReadWriteError,
    kPeerUnreachable,
    kCertificateVerifyFailed,
    kCertificateNotFound,
    kCANotFound,
    kUnknownCertificate,
    kKeyNotFound,
    kUnknownCipherConfig,
    kSetCipherListFailure,
    kClearCipherFailure,
    kCryptoError,
    kVersionMismatch,
    kSetSocketError,
    kHandShakeFailed,
    kCreateSecureEndPointFailed,
    kUndefinedSocket,
    kSendBufferError,
    kReceiveBufferError,
    kSendFailure,
    kReceiveFailure,
    kAlgIdMismatch,
    kUnknownError,
    kWantReadWrite,
    kRuntimeError,
    kCryptoGetPrivateKeyError
};

using CertId = std::uint32_t;
using PskId = std::uint32_t;
using CipherSuiteConfigId = std::uint32_t;
using CipherSuiteLabel = ara::core::String;

} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
