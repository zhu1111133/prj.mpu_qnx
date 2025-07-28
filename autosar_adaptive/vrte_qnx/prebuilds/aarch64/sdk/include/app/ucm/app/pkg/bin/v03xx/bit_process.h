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
/// @file         ucm/app/pkg/bin/v03xx/bit_process.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/app/pkg/bin/v03xx/bitable.h"
#include "ucm/app/pkg/bin/v03xx/hash_list.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class BIT_Process
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief BIT_Process implementation.

class BIT_Process final : public BITable
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, Ctor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, load_fixed_fields);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, get_record_offset);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, rec_has_all_hashes);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, load_hash_list);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, get_hash);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BIT_Process, get_available_block);
#endif

    using Base = BITable;

public:
    using HashResult =
        lib::fun::Result<std::array<uint8_t, consteval_maxhashsize>,
                         lib::err::Error>;

    explicit BIT_Process(lib::utl::PosixFIO& file) noexcept
        : Base(), file_{file} {};

    BIT_Process(BIT_Process&&)      = delete;
    BIT_Process(BIT_Process const&) = delete;

    BIT_Process& operator=(BIT_Process&&)      = delete;
    BIT_Process& operator=(BIT_Process const&) = delete;

    ~BIT_Process() = default;

    void reset() noexcept override;

    lib::err::Error set_records(uint16_t num_bit_entries) noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    load_fixed_fields(uint16_t rec_idx, size_t offset) noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    get_record_offset(size_t rec_idx) const noexcept;

    bool rec_has_all_hashes(size_t rec_idx) const noexcept;

    lib::err::Error load_hash_list(size_t rec_idx) noexcept;

    lib::fun::Result<uint64_t, lib::err::Error>
    get_available_block(size_t rec_idx, size_t group,
                        uint64_t block_id) const noexcept;

private:
    lib::utl::PosixFIO& file_;
    std::array<size_t, maxrecs>
        record_offsets_{};  ///< index of records in BITable
    std::array<bool, maxrecs> got_all_hashes_{};
    HashList hl_{file_};
    // lib::fun::vector<HashList> hash_list_{};
};

inline lib::fun::Result<size_t, lib::err::Error>
BIT_Process::get_record_offset(size_t rec_idx) const noexcept
{
    if (rec_idx < record_count_) {
        return lib::fun::Result<size_t, lib::err::Error>::FromValue(
            record_offsets_[rec_idx]);
    }
    return lib::fun::Result<size_t, lib::err::Error>::FromError(
        lib::err::Error(lib::err::UCMCode::kMissing));
}

inline bool BIT_Process::rec_has_all_hashes(size_t rec_idx) const noexcept
{
    if (rec_idx < record_count_) {
        return got_all_hashes_[rec_idx];
    }
    return false;
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_
