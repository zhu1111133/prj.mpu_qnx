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

/// @file         ucm/app/pkg/bin/v03xx/bitable.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/buf/model.h"
#include "ucm/lib/pkg/bin/error.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class BITable bitable.h ucm/app/pkg/bin/v03xx/bitable.h
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief Block information table for vendor=0x00 and format=0x01xx
///
class BITable
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BITable, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__BITable, record);
#endif

protected:
    constexpr static size_t maxrecs{128U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used
    constexpr static size_t consteval_maxhashsize{64U};
    using Buffer     = lib::buf::Model;
    using ErrorValue = lib::pkg::bin::ErrorValue;

public:
    /// @brief BIT Record types.
    /// Be very careful when modifying this enum. This has been used in other places and could change the behavior of swpkg processing.
    enum class Type : uint16_t
    {
        kUCM_BITable      = 0x0009U,
        kUCMS_AuthTag     = 0x0001U,
        kUCMS_Manifest    = 0x0003U,
        kUCMS_Application = 0x0005U,
        kUCMS_BinaryImage = 0x0007U,
        kUCMM_AuthTag     = 0xA009U,
        kUCMM_Manifest    = 0xA00BU,
        kUCMM_SWPackage   = 0xA00DU,
    };

    static lib::fun::Result<BITable::Type, lib::err::Error>
    str2type(const ucm::lib::fun::string&) noexcept;

    static const char* type2str(Type) noexcept;

    /// @brief BIT Record fields.
    //RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Fields
    {
        uint64_t bofft_;  ///< Offset of the first block
        uint64_t tsize_;  ///< Total size of the blocks in sequence group
        uint64_t dsize_;  ///< Total size of the data in sequence group
        uint64_t count_;  ///< Number of blocks for this group
        uint32_t group_;  ///< Group to which the record belongs
        uint16_t ident_;  ///< Identification of the record
        uint16_t asize_;  ///< Address size
        uint16_t ctype_;  ///< Compression type
        uint16_t calgo_;  ///< Compression algorithm
        uint32_t hash_list_size_;  ///< Padding
        uint8_t
            hash[consteval_maxhashsize];  ///hash of first block of the artefact
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
    } __attribute__((packed));

    constexpr static size_t fields_size() noexcept;

    constexpr static size_t fixed_size() noexcept;

    explicit BITable() noexcept;

    BITable(BITable&&)      = default;
    BITable(BITable const&) = delete;

    BITable& operator=(BITable&&)      = default;
    BITable& operator=(BITable const&) = delete;

    virtual ~BITable() = default;

    /// @brief Log information about the BIT - i.e. its records.
    ///
    void log_info() noexcept;

    void hton_table() noexcept;
    void ntoh_table() noexcept;

    size_t rec_count() const noexcept;
    size_t rec_bytes() const noexcept;

    lib::fun::Result<size_t, lib::err::Error> get_index(Type) noexcept;
    lib::fun::Result<size_t, lib::err::Error> get_index(Type, size_t) noexcept;

    const Fields& get_record(size_t idx) const;

    /// @brief Reset the BIT, setting count_ to 0.
    ///
    virtual void reset() noexcept;

protected:
    std::size_t record_count_{0U};           ///< Number of records
    std::array<Fields, maxrecs> records_{};  ///< Buffer for records

    static void ntoh_record(Fields&) noexcept;
    static void hton_record(Fields&) noexcept;

    lib::err::Error add_record(Fields&&) noexcept;
};

inline constexpr size_t BITable::fields_size() noexcept
{
    return sizeof(Fields);
}

inline constexpr size_t BITable::fixed_size() noexcept
{
    return fields_size();
}

inline size_t BITable::rec_count() const noexcept
{
    return record_count_;
}

inline size_t BITable::rec_bytes() const noexcept
{
    size_t mul_result{0U};
    static_cast<void>(
        lib::fun::mul_overflow(rec_count(), fields_size(), &mul_result));
    return mul_result;
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_
