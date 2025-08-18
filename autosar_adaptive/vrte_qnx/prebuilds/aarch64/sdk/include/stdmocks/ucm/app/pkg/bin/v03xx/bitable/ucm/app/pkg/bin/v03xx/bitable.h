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

/// @file         tests/VRTE_UT/ucm/app/pkg/bin/v03xx/bitable/ucm/app/pkg/bin/v03xx/bitable.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_

#include <array>
#include <type_traits>

#include "ucm/lib/buf/model.h"
#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/app/pkg/bin/types.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

class BITable : virtual protected ucm::mock::Sequence
{
protected:
    constexpr static size_t maxrecs               = 128U;
    constexpr static size_t consteval_maxhashsize = 64U;
    using Buffer                                  = lib::buf::Model;
    using ErrorValue                              = lib::pkg::bin::ErrorValue;

public:
    /// @brief BIT Record types.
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

    static lib::fun::Result<Type, lib::err::Error>
    str2type(const ucm::lib::fun::string&) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<Type, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<Type>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    static const char* type2str(Type) noexcept { return ""; }

    /// @brief BIT Record fields.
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
    } __attribute__((packed));

    constexpr static size_t fields_size() noexcept { return sizeof(Fields); }

    explicit BITable() noexcept {}

    BITable(BITable&&)      = default;
    BITable(BITable const&) = default;

    BITable& operator=(BITable&&)      = default;
    BITable& operator=(BITable const&) = delete;

    virtual ~BITable() = default;

    void log_info() noexcept {}

    void hton_table() noexcept {}
    void ntoh_table() noexcept {}

    size_t rec_count() const noexcept { return pop<size_t>(); }
    size_t rec_bytes() const noexcept { return pop<size_t>(); }

    lib::fun::Result<size_t, lib::err::Error> get_index(Type) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<size_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<size_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }
    lib::fun::Result<size_t, lib::err::Error> get_index(Type, size_t) noexcept
    {
        using Error  = lib::err::Error;
        using Result = lib::fun::Result<size_t, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<size_t>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    const Fields& get_record(size_t) const { return pop<const Fields&>(); }

    virtual void reset() noexcept {}

protected:
    std::size_t record_count_{0U};           ///< Number of records
    std::array<Fields, maxrecs> records_{};  ///< Buffer for records

    static void ntoh_record(Fields&) noexcept {}
    static void hton_record(Fields&) noexcept {}

    lib::err::Error add_record(Fields&&) noexcept
    {
        return pop<lib::err::Error>();
    }
};

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BITABLE_H_
