//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v03xx/swp_process.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_

#include <array>
#include <memory>
#include <utility>

#include "ucm/app/pkg/bin/context.h"
#include "ucm/app/pkg/bin/v03xx/auth_block.h"
#include "ucm/app/pkg/bin/v03xx/bit_process.h"
#include "ucm/app/pkg/bin/v03xx/data_block.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/swp_process.h"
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

/// @class SWP_Process
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief SWP_Process implementation.

class SWP_Process : public lib::pkg::bin::SWP_Process,
                    virtual protected ucm::mock::Sequence
{
    using Base = lib::pkg::bin::SWP_Process;

protected:
    using Record      = BITable::Fields;
    using Buffer      = lib::buf::Model;
    using ErrorValue  = lib::pkg::bin::ErrorValue;
    using Context_Ptr = std::shared_ptr<Context>;

public:
    static lib::fun::Result<std::unique_ptr<SWP_Process>, lib::err::Error>
    create(Context_Ptr, const ucm::lib::fun::string&, PackageBlockFiles&&,
           uint32_t) noexcept
    {
        using Result =
            lib::fun::Result<std::unique_ptr<SWP_Process>, lib::err::Error>;
        return pop<Result&&>();
    }

    explicit SWP_Process(Context_Ptr, const ucm::lib::fun::string& outdir,
                         PackageBlockFiles&& swpfiles, const uint32_t)
        : lib::pkg::bin::SWP_Process(outdir, std::move(swpfiles))
    {}

    virtual ~SWP_Process() = default;

    lib::fun::Result<size_t, lib::err::Error>
    blk_fixed_size(BlockId) const noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::fun::Result<size_t, lib::err::Error>
    blk_float_size(BlockId) noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::fun::Result<size_t, lib::err::Error>
    blk_full_size(BlockId) noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::fun::Result<ResumeTuple, lib::err::Error>
    blk_processed_offset(size_t, bool) noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<ResumeTuple, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<ResumeTuple, lib::err::Error>{
            pop<ResumeTuple>()};
    }

    lib::err::Error generate_artefact_list() noexcept override
    {
        return pop<lib::err::Error>();
    }

protected:
    lib::err::Error verify_buff(size_t) noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::fun::Result<const uint8_t*, bosch::vrte::ucm::lib::err::Error>
    process_buff(size_t) noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<const uint8_t*, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<const uint8_t*, lib::err::Error>{
            pop<const uint8_t*>()};
    }

    lib::fun::Result<size_t, bosch::vrte::ucm::lib::err::Error>
    buff_blk_fixed_size() const noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::fun::Result<size_t, bosch::vrte::ucm::lib::err::Error>
    buff_blk_float_size() noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::fun::Result<size_t, bosch::vrte::ucm::lib::err::Error>
    buff_blk_full_size() noexcept override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{pop<size_t>()};
    }

    lib::pkg::bin::Block& dblock() noexcept override
    {
        return pop<lib::pkg::bin::Block&>();
    }

protected:
    Context_Ptr context_{};

    SWP_Process(SWP_Process const&) = delete;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SWP_Process(SWP_Process&&) = default;

    SWP_Process& operator=(SWP_Process const&) = delete;
    SWP_Process& operator=(SWP_Process&&)      = delete;

    Buffer& ablock_buffer() noexcept { return pop<Buffer&>(); };

    Buffer& dblock_buffer() noexcept { return pop<Buffer&>(); };

    lib::err::Error verify_file() noexcept override
    {
        return pop<lib::err::Error>();
    };

    lib::err::Error process_file(bool) noexcept override
    {
        return pop<lib::err::Error>();
    };

    virtual BIT_Process& bitable() noexcept
    {
        return pop<v03xx::BIT_Process&>();
    };

    virtual v03xx::DataBlock& data_block() noexcept
    {
        return pop<v03xx::DataBlock&>();
    };

    virtual v03xx::AuthBlock& auth_block() noexcept
    {
        return pop<v03xx::AuthBlock&>();
    };

    virtual const v03xx::AuthBlock& auth_block() const noexcept
    {
        return pop<const v03xx::AuthBlock&>();
    };

    virtual const v03xx::DataBlock& data_block() const noexcept
    {
        return pop<const v03xx::DataBlock&>();
    };

    lib::err::Error process_block_file(BlockId) noexcept override
    {
        return pop<lib::err::Error>();
    };

    lib::err::Error verify_block_file(BlockId) noexcept override
    {
        return pop<lib::err::Error>();
    };

    lib::err::Error process_atag() noexcept { return pop<lib::err::Error>(); };

    lib::err::Error process_BIT() noexcept { return pop<lib::err::Error>(); };

    lib::err::Error process_manifest() noexcept
    {
        return pop<lib::err::Error>();
    };

    lib::err::Error process_data() noexcept { return pop<lib::err::Error>(); };

    lib::err::Error verify_atag() noexcept { return pop<lib::err::Error>(); };

    lib::err::Error verify_BIT() noexcept { return pop<lib::err::Error>(); };

    lib::err::Error verify_manifest() noexcept
    {
        return pop<lib::err::Error>();
    };

    lib::err::Error verify_data() noexcept { return pop<lib::err::Error>(); };
};

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_
