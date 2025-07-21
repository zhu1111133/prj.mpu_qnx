//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v03xx/bit_process.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_

#include "ucm/app/pkg/bin/v03xx/bitable.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

class BIT_Process final : public BITable, virtual protected ucm::mock::Sequence
{
    using Base = BITable;

public:
    using HashResult =
        lib::fun::Result<std::array<uint8_t, consteval_maxhashsize>,
                         lib::err::Error>;

    explicit BIT_Process(lib::utl::PosixFIO&) noexcept {}

    BIT_Process(BIT_Process&&)      = default;
    BIT_Process(BIT_Process const&) = delete;

    BIT_Process& operator=(BIT_Process&&)      = default;
    BIT_Process& operator=(BIT_Process const&) = delete;

    ~BIT_Process() = default;

    void reset() noexcept override {}

    lib::err::Error set_records(uint16_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::fun::Result<size_t, lib::err::Error>
    load_fixed_fields(uint16_t, size_t) noexcept
    {
        return pop<lib::fun::Result<size_t, lib::err::Error>&&>();
    }

    lib::fun::Result<size_t, lib::err::Error>
    get_record_offset(size_t) const noexcept
    {
        return pop<lib::fun::Result<size_t, lib::err::Error>&&>();
    }

    bool rec_has_all_hashes(size_t) const noexcept { return pop<bool>(); }

    lib::err::Error load_hash_list(size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::fun::Result<uint64_t, lib::err::Error>
    get_available_block(size_t, size_t, uint64_t) const noexcept
    {
        if (pop<bool>()) {
            return lib::fun::Result<uint64_t, lib::err::Error>::FromValue(
                pop<uint64_t>());
        }
        return lib::fun::Result<uint64_t, lib::err::Error>::FromError(
            pop<lib::err::Error>());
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

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__BIT_PROCESS_H_
