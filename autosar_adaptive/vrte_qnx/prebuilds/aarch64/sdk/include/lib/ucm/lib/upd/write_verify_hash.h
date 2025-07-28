//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/write_verify_hash.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/fun/safe_stdlib.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/upd/write_verify_conf.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class WriteVerifyHash write_verify_hash.h ucm/lib/upd/write_verify_hash.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief The class provides the hashing layer for the WriteVerify
///
class WriteVerifyHash : public WriteVerifyConf
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create4);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create5);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hproxy_create6);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest4);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest5);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest6);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_verify_digest7);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update4);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update5);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update6);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerifyHash, hash_digest_update7);
#endif

private:
    /// @brief The maximum binary size of a hash.
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used to set the size of containers
    constexpr static std::size_t hash_maxsize{
        rte::sec::HashFactory::max_hash_txtsize()};

public:
    explicit WriteVerifyHash(rte::sec::Service& sservice) noexcept;

    WriteVerifyHash(WriteVerifyHash&&)      = delete;
    WriteVerifyHash(const WriteVerifyHash&) = delete;

    WriteVerifyHash& operator=(WriteVerifyHash&&)      = delete;
    WriteVerifyHash& operator=(const WriteVerifyHash&) = delete;

    ~WriteVerifyHash() = default;

    rte::sec::HashProxy* hproxy() noexcept;

    void hash_proxy_reset() noexcept;

    /// @brief Create a HashProxt based on the line information.
    err::Error hash_proxy_create(const fun::string& hash_type) noexcept;

    /// @brief Compare the digest in hproxy_ with the hash_value.
    err::Error hash_verify_digest(const fun::string& hash_value) noexcept;

    /// Calculate a digest with fio at location [s_offt, e_offt].
    err::Error
    hash_digest_update(utl::PosixFIO& fio, off_t s_offt, off_t e_offt) noexcept;

    /// Calculate a digest with fio for the whole fio file size.
    err::Error hash_digest_update(utl::PosixFIO& fio) noexcept;

private:
    rte::sec::Service& sservice_;
    std::unique_ptr<rte::sec::HashProxy> hproxy_{};
    std::array<std::uint8_t, hash_maxsize> hbuffer_{};
};

inline rte::sec::HashProxy* WriteVerifyHash::hproxy() noexcept
{
    return hproxy_.get();
}

inline void WriteVerifyHash::hash_proxy_reset() noexcept
{
    hproxy_.reset();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_
