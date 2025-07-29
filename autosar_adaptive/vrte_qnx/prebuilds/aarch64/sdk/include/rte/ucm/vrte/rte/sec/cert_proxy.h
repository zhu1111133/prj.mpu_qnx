// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/rte/sec/cert_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sec

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_PROXY_H_

#include "ucm/lib/fun/vector.h"
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_ident.h"
#include "ucm/lib/rte/sec/cert_proxy.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

#include "ucm/vrte/rte/sec/ara_crypto_includes.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sec {

/// @brief Security provider API
///
// coverity[autosar_cpp14_a12_1_6_violation:FALSE] #68777 - The constructor adds new initializations with respect the base class one
class CertProxy final : public lib::rte::sec::CertProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_NoX509Provider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_InvalidInstanceSpecifier);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_FailedToLoadCertificate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_NoSubjectKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_ZeroSubjectKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                CheckRootCertificatesSkid_Success2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, FiniReturnsTrue);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, UpdateReturnsTrue);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, DigestReturnsEmptyVector);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, SplitPemChain_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                SplitPemChain_FailParsingCertificate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, SplitPemChain_EmptyRawData);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                SplitPemChain_NoEndCertificate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                SplitPemChain_MultipleCertificates);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                ParseCertChain_NoCryptoProvider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                ParseCertChain_NoX509Provider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                ParseCertChain_FailParsingCertChainPem);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                ParseCertChain_FailParsingCertChainDer);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, ParseCertChain_SuccessPem);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, ParseCertChain_SuccessDer);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailNoCryptoProvider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailNoX509Provider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailEmptyCertChain);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailInvalidInstanceSpecifier);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailLoadCertificate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailNoSubjectKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_FailNoAuthorityKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_SuccessSubjectKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadRootCertificate_SuccessAuthorityKeyId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailParseCertChain);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailLoadRootCertificate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailVerifyCertChain);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailSubjectPubKey);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailGetPublicKey);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailGetPublicKey2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailGetAlgorithmId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailGetPrimitiveId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailCreateVerifierPublicCtx);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailCreateVerifierPublicCtx2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, LoadVerifier_FailSetKey);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                LoadVerifier_FailGetRequiredHashAlgId);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, LoadVerifier_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, Verify_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, Verify_FailCreateSignature);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, Verify_FailVerifyPrehashed);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, HashVerify_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, HashVerify_FailStart);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, HashVerify_FailUpdate);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, HashVerify_FailFinish);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                HashVerify_FailVerifyPrehashed);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, create_Success);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, create_FailLoadX509Provider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, create_SuccessWithData);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                create_FailLoadCryptoProvider);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                create_FailLoadCryptoProvider2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy,
                create_FailLoadX509Provider2);
    FRIEND_TEST(Test__ucm_vrte_rte_sec__CertProxy, create_FailLoadVerifier2);
#endif

    using Base = lib::rte::sec::CertProxy;

private:
    /// @brief Constructor.
    /// @param [in] ident 		: CertIdent object.
    explicit CertProxy(lib::rte::sec::CertIdent&& ident) noexcept;

    /// @brief Constructor.
    /// @param [in] ident 		: CertIdent object.
    /// @param [in] data		 	: Reference to array containing user certificate.
    /// @param [in] size			: Size of user certificate array.
    explicit CertProxy(lib::rte::sec::CertIdent&& ident, const void* data,
                       std::size_t size) noexcept;

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

public:
    using cert_proxy_result_t =
        lib::fun::Result<std::unique_ptr<CertProxy>, lib::err::Error>;

    /// @brief Creates the CertProxy object and initializes the class variables.
    /// @param [in] ident 		    : CertIdent object.
    /// @return Unique Pointer to CertProxy object if initialization is successful, nullptr if not.
    static cert_proxy_result_t
    create(lib::rte::sec::CertIdent&& ident) noexcept;

    /// @brief Creates the CertProxy object and initializes the class variables.
    /// @param [in] ident 		    : CertIdent object.
    /// @param [in] data		 	: Reference to array containing user certificate.
    /// @param [in] size			: Size of user certificate array.
    /// @return Unique Pointer to CertProxy object if initialization is successful, nullptr if not.
    static cert_proxy_result_t
    create(lib::rte::sec::CertIdent&& ident, const void* data,
           std::size_t size) noexcept;

    virtual ~CertProxy() = default;

    /// @brief Initialize the CertProxy.
    bool init() noexcept override;

    /// @brief Finish initialization of the CertProxy.
    bool fini() noexcept override;

    /// @brief Update data to hash in the CertProxy.
    bool update(const void* data, std::size_t size) noexcept override;

    /// @brief Returns the hash digest.
    digest_type digest() const noexcept override;

    /// @brief Method to verify the digest using crypto library.
    bool verify(const digest_type& digest) noexcept override;

    /**
	 * @brief Method to verify the hash and signature.
	 * @param [in] hash 		: Reference to hash array.
	 * @param [in] hash_size 	: Size of hash array.
	 * @param [in] sig 			: Reference to sig array.
	 * @param [in] sig_size 	: Size of sig array.
	 * @return "true" if the hash and signature are verified.
	 */
    bool verify(const void* hash, size_t hash_size, const void* sig,
                size_t sig_size) noexcept override;

    /**
	 * @brief Method to verify the hash and signature.
	 * @param [in] data 		: Reference to data array.
	 * @param [in] data_size 	: Size of data array.
	 * @param [in] sig 			: Reference to sig array.
	 * @param [in] sig_size 	: Size of sig array.
	 * @return "true" if the hash and signature are verified.
	 */
    bool
    hash_verify(const void*, size_t, const void*, size_t) noexcept override;

private:
    /**
	 * @brief Method to load crypto verifier.
	 * @return "true" if the verifier is properly loaded.
	 */
    bool load_verifier() noexcept;

    /**
     * @brief Splits a PEM chain into individual certificates.
     *
     * @param raw_data A vector containing the raw PEM data.
     * @return true if the PEM chain was successfully split, false otherwise.
     */
    bool split_pem_chain(const lib::fun::vector<uint8_t>& raw_data) noexcept;

    /**
     * @brief Parses the certificate chain.
     *
     * @return true if the certificate chain was successfully parsed, false otherwise.
     */
    bool parse_cert_chain() noexcept;

    /**
     * @brief Match certificate SKID with root certificate SKID.
     *
     * @return true if values match, false otherwise.
     */
    bool match_skid(const ara::core::Vector<ara::core::Byte>& root_skid,
                    const ara::crypto::x509::Certificate& cert) noexcept;

    /**
	* @brief Match certificate AKID with root certificate SKID.
	*
	* @return true if values match, false otherwise.
	*/
    bool match_akid(const ara::core::Vector<ara::core::Byte>& root_skid,
                    const ara::crypto::x509::Certificate& cert) noexcept;

    /**
	* @brief Returns the root certificate from the crypto storage matching the instance specifier.
	*
	* @return a non null pointer to the root certificate.
	*/
    std::unique_ptr<ara::crypto::x509::Certificate> get_root_cert(
        const lib::rte::sec::CertIdent::Certificate& cert_node) noexcept;

    /**
     * @brief Loads the root certificate.
     *
     * @return true if the root certificate was successfully loaded, false otherwise.
     */
    bool load_root_certificate() noexcept;

    /**
     * @brief Checks the Subject Key Identifier (SKID) of the root certificates.
     *
     * @return true if the SKID check was successful, false otherwise.
     */
    bool check_root_certificates_skid() noexcept;

    /**
     * @brief Checks if the given data is text.
     *
     * @param data A vector containing the data to check.
     * @return true if the data is text, false otherwise.
     */
    static bool is_text(const lib::fun::vector<uint8_t>& data) noexcept;

    /**
     * @brief Checks if the given data is zero.
     *
     * @param data A vector containing the data to check.
     * @return true if the data is zero, false otherwise.
     */
    static bool
    is_zero(const ara::core::Vector<ara::core::Byte>& data) noexcept;

    lib::err::Error load_x509_provider() noexcept;
    lib::err::Error load_crypto_provider() noexcept;

    std::shared_ptr<ara::core::InstanceSpecifier> cert_instance_name_{};
    ara::crypto::cryp::CryptoProvider::Uptr crypto_provider_{};
    ara::crypto::cryp::CryptoProvider::Uptr vctx_crypto_provider_{};
    ara::crypto::x509::Certificate::Uptr root_certificate_{nullptr};
    ara::crypto::x509::X509Provider::Uptr x509_provider_{};
    ara::core::Result<ara::crypto::cryp::VerifierPublicCtx::Uptr>
        verifier_public_ctx_{nullptr};
    std::unique_ptr<
        std::reference_wrapper<const ara::crypto::x509::X509PublicKeyInfo>>
        publicKeyInfo_{};
    ara::crypto::cryp::CryptoPrimitiveId::Uptrc algId_{};
    ara::crypto::CryptoAlgId cryptoPrimId_{};
    ara::core::Result<ara::crypto::cryp::PublicKey::Uptrc> publicKey_{nullptr};
    ara::core::Vector<ara::crypto::x509::Certificate::Uptr> certChain_{};
    ara::crypto::CryptoAlgId hashAlgId_{};
};

}  // namespace sec
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SEC__CERT_PROXY_H_
