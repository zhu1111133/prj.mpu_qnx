/*!
 * \file
 *
 * \brief      TLS Types (take from RFCs)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_CRYPTO_TLS_TYPES_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_TLS_TYPES_H_INCLUDED


#include <functional>
#include <memory>

namespace dia {

namespace crypto {

enum Context : std::uint8_t
{
   WOLF_SSL,
   GNU_TLS,
   OPEN_SSL
};

enum Protocol : std::uint8_t
{
   TLS,
   DTLS
};

enum Version : std::uint8_t
{
   VERSION_1_2,
   VERSION_1_3
};

//! Encoding of the certificate
enum Format : std::uint8_t
{
   PEM,  //!< Privacy Enhanced Mail e.g. Public-Key Cryptography Standards (PKCS) coded in base64
   DER   //!< Distinguished Encoding Rules
};

namespace tls {

enum AlgoFamily :std::uint8_t
{
   UNDEFINED,
   RSA,  //!< Rivest-Shamir-Adleman
   ECC   //!< Elliptic curve cryptography
};

//! RFC 8446
//! names may change during implementation
enum SignatureSchemeId: std::uint16_t
{
   Sha256RsaPssRsae_OID_rsaEncryption = 0x0804,
   Sha384RsaPssRsae_OID_rsaEncryption = 0x0805,
   Sha512RsaPssRsae_OID_rsaEncryption = 0x0806,
   Sha256Ecdsa                        = 0x0403,
   Sha384Ecdsa                        = 0x0503,
   Sha512Ecdsa                        = 0x0603,
   Sha256Rsa                          = 0x0401,
   Sha384Rsa                          = 0x0501,
   Sha512Rsa                          = 0x0601,
   Sha256RsaPss_OID_RSASSA_PSS        = 0x0809,
   Sha384RsaPss_OID_RSASSA_PSS        = 0x080A,
   Sha512RsaPss_OID_RSASSA_PSS        = 0x080B,
   Ed25519                            = 0x0807,
   Ed448                              = 0x0808
};

//! RFC 5289
//! names may change during implementation
enum CipherSuiteID: std::uint16_t
{
   TLS_ECDHE_ECDSA_WITH_CHACHA20_POLY1305_SHA256 = 0xCCA9,
   TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384       = 0xC02C,
   TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256       = 0xC02B,
   TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384         = 0xC030,
   TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256         = 0xC02F,
   TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256         = 0xC027,
   TLS_RSA_WITH_AES_128_GCM_SHA256               = 0x009C,
   TLS_RSA_WITH_AES_256_GCM_SHA384               = 0x009D,
   TLS_AES_128_GCM_SHA256                        = 0x1301,
   TLS_AES_256_GCM_SHA384                        = 0x1302,
   TLS_CHACHA20_POLY1305_SHA256                  = 0x1303,
   TLS_AES_128_CCM_SHA256                        = 0x1304,
   TLS_PSK_WITH_NULL_SHA256                      = 0x00B0,
   TLS_PSK_WITH_NULL_SHA384                      = 0x00B1,
   TLS_PSK_WITH_AES_128_GCM_SHA256               = 0x00A8,
   TLS_PSK_WITH_AES_256_GCM_SHA384               = 0x00A9,
};

//! RFC 8446 - 4.2.7.  Supported Groups
//! names may change during implementation
enum CurveId: std::uint16_t
{
   /* Elliptic Curve Groups (ECDHE) */
   secp256r1 = 0x0017,
   secp384r1 = 0x0018,
   secp521r1 = 0x0019,
   x25519    = 0x001D,
   x448      = 0x001E
};

enum ConnectionStatus: std::uint16_t
{
   UNKNOWN,
   UNSECURE,
   SECURE,
   CLOSED,
   ERROR
};

using CertId              = std::uint32_t;
using PskId               = std::uint32_t;
using CipherSuiteConfigId = std::uint32_t;

} // namespace tls

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_TLS_TYPES_H_INCLUDED
