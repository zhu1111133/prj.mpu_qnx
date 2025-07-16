//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/rte/sec/cert_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sec/cert_proxy.h"

/// @addtogroup bosch_vrte_ucm_app_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sec {

/// @brief Security provider API
///
class CertProxy final : public lib::rte::sec::CertProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sec__CertProxy, CTor);
    FRIEND_TEST(Test__ucm_app_rte_sec__CertProxy, Change);
    FRIEND_TEST(Test__ucm_app_rte_sec__CertProxy, Operator);
#endif

public:
    using lib::rte::sec::CertProxy::CertProxy;

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    ~CertProxy() = default;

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
	 * @brief Method to hash the data and verify with signature.
	 * @param [in] data 		: Reference to data array.
	 * @param [in] data_size 	: Size of data array.
	 * @param [in] sig 			: Reference to sig array.
	 * @param [in] sig_size 	: Size of sig array.
	 * @return "true" if the hash and signature are verified.
	 */
    bool hash_verify(const void* data, size_t data_size, const void* sig,
                     size_t sig_size) noexcept override;
};

}  // namespace sec
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SEC__CERT_PROXY_H_
