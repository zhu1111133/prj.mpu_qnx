//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sec/cert_proxy.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/rte/sec/cert_ident.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sec
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

/// @brief Security provider API
///
class CertProxy
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertProxy, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertProxy, Change);
    FRIEND_TEST(Test__ucm_lib_rte_sec__CertProxy, Operator);
#endif

public:
    explicit CertProxy(lib::rte::sec::CertIdent&& ident) noexcept;

    explicit CertProxy(lib::rte::sec::CertIdent&& ident, const void* data,
                       std::size_t size) noexcept;

public:
    using cert8_type  = fun::vector<std::uint8_t>;
    using digest_type = fun::vector<std::uint8_t>;

    CertProxy(CertProxy&&)      = delete;
    CertProxy(CertProxy const&) = delete;

    CertProxy& operator=(CertProxy&&)      = delete;
    CertProxy& operator=(CertProxy const&) = delete;

    virtual ~CertProxy() = default;

    /// @brief Returns the CertIdent object.
    const CertIdent& ident() const& noexcept;

    /// @brief Returns the root certificate.
    const cert8_type& cert8() const& noexcept;

    /// @brief Initialize the CertProxy.
    virtual bool init() noexcept = 0;

    /// @brief Finish initialization of the CertProxy.
    virtual bool fini() noexcept = 0;

    /// @brief Update data to hash in the CertProxy.
    virtual bool update(const void* data, std::size_t size) noexcept = 0;

    /// @brief Returns the hash digest.
    virtual digest_type digest() const noexcept = 0;

    /// @brief Method to verify the digest using crypto library.
    virtual bool verify(const digest_type& digest) noexcept = 0;

    /// @brief Method to verify the hash and signature.
    /// @param [in] hash 		: Reference to hash array.
    /// @param [in] hash_size 	: Size of hash array.
    /// @param [in] sig 			: Reference to sig array.
    /// @param [in] sig_size 	: Size of sig array.
    /// @return "true" if the hash and signature are verified.
    virtual bool verify(const void* hash, size_t hash_size, const void* sig,
                        size_t sig_size) noexcept = 0;

    /// @brief Method to hash the data and verify with signature.
    /// @param [in] data 		: Reference to data array.
    /// @param [in] data_size 	: Size of data array.
    /// @param [in] sig 			: Reference to sig array.
    /// @param [in] sig_size 	: Size of sig array.
    /// @return "true" if the hash and signature are verified.
    virtual bool hash_verify(const void* data, size_t data_size,
                             const void* sig, size_t sig_size) noexcept = 0;

private:
    CertIdent ident_;
    cert8_type cert8_{};
};

inline const CertIdent& CertProxy::ident() const& noexcept
{
    return ident_;
}

inline const CertProxy::cert8_type& CertProxy::cert8() const& noexcept
{
    return cert8_;
}

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_PROXY_H_
