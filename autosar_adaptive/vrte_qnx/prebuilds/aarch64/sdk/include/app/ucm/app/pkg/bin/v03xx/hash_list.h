// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/pkg/bin/v03xx/hash_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class HashList hash_list.h ucm/app/pkg/bin/v03xx/hash_list.h
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief Block information table for vendor=0x00 and format=0x03xx
///
class HashList
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, get_available_block);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, load_hash_list);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, loaded_group);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__HashList, get_hash);
#endif

public:
    constexpr static size_t consteval_maxhashsize{64U};

    using HashResult =
        lib::fun::Result<std::array<uint8_t, consteval_maxhashsize>,
                         lib::err::Error>;

    HashList(lib::utl::PosixFIO& file) noexcept : file_{file} {}

    HashList(HashList&&)      = delete;
    HashList(HashList const&) = delete;

    HashList& operator=(HashList&&)      = delete;
    HashList& operator=(HashList const&) = delete;

    virtual ~HashList() = default;

    HashResult get_hash(const uint32_t block_id) const noexcept;

    // RULECHECKER_comment(1, 3, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    lib::err::Error
    load_hash_list(size_t group, size_t float_offset, size_t hlist_size,
                   size_t block_count) noexcept;

    size_t loaded_group() const noexcept;

    lib::fun::Result<uint64_t, lib::err::Error>
    get_available_block(const uint64_t block_id) const noexcept;

    size_t load_ok() const noexcept;

    void reset() noexcept;

private:
    lib::utl::PosixFIO& file_;
    lib::fun::vector<std::array<uint8_t, consteval_maxhashsize>> hash_list_{};
    lib::fun::vector<uint32_t> hash_index_list_{};
    size_t group_{0U};
    bool load_ok_{false};
};

inline size_t HashList::loaded_group() const noexcept
{
    return group_;
}

inline size_t HashList::load_ok() const noexcept
{
    return load_ok_;
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__HASH_LIST_H_
