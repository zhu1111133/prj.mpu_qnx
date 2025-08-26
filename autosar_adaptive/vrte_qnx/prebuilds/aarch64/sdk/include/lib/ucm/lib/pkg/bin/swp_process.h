//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/bin/swp_process.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_

#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/cancel_handler.h"
#include "ucm/lib/pkg/bin/types.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

/// @class SWP_Process swp_process.h ucm/lib/pkg/bin/swp_process.h
/// @ingroup bosch_vrte_ucm_lib_pkg_bin
/// @brief Base class for a SWP processor.
///
class SWP_Process
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_lib_pkg_bin_swp__process;
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, check_outdir_stat_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process,
                check_outdir_not_a_directory);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, check_outdir_success);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, check_swpfile_stat_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, check_swpfile_success);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, verify_fd_open_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, verify_fd_open_failure2);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, verify_success);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, verify_partial_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, extract_fd_open_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, extract_fd_open_failure2);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, extract_success);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, extract_partial_failure);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, getters);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, file_exists);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, extract_block);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, verify_block);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, block_fixed_size);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, block_float_size);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, block_full_size);
    FRIEND_TEST(Test__ucm_lib_pkg_bin_swp__process, block_id_str);
#endif

public:
    enum class BlockId
    {
        kBlockAtag = 0U,
        kBlockBIT,
        kBlockManifest,
        kBlockData,
        kEnumMax
    };

    struct PackageBlockFiles
    {
        fun::string blk_atag_file{};
        fun::string blk_BIT_file{};
        fun::string blk_manifest_file{};
        fun::string blk_data_file{};
    };

    struct RecordInfo
    {
        size_t offset{};
        size_t blocks{};
    };

protected:
    /// @brief Create a SWP processor to extract to directory.
    explicit SWP_Process(const fun::string& outdir,
                         PackageBlockFiles&& swpfiles) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SWP_Process(SWP_Process&&)      = delete;
    SWP_Process(SWP_Process const&) = delete;

    SWP_Process& operator=(SWP_Process&&)      = delete;
    SWP_Process& operator=(SWP_Process const&) = delete;

    static lib::err::Error check_outdir(const fun::string& cdir) noexcept;

public:
    // @brief ResumeTuple is tuple object that holds three elements
    // 0. BlockId : The type of the block to which the offset belongs
    // 1. size_t  : block_sz
    // 2. size_t  : tot_rx_sz
    // 3. size_t  : block_rx_sz
    // 4. size_t  : head_blocks_sz
    using ResumeTuple = std::tuple<BlockId, size_t, size_t, size_t, size_t>;

    virtual ~SWP_Process() = default;
    /// @brief Verify the package without extracting it.
    lib::err::Error verify_all() noexcept;
    lib::err::Error verify_block(BlockId blk_id) noexcept;
    lib::err::Error verify_block_buff(size_t rec_idx) noexcept;

    /// @brief Extract all of the artefacts from swpfile_ to outdir_.
    lib::err::Error extract_all(bool skip_data) noexcept;
    lib::err::Error extract_block(BlockId blk_id) noexcept;
    lib::fun::Result<const uint8_t*, lib::err::Error>
    extract_block_buff(size_t rec_idx) noexcept;

    const fun::string& manifest_file() const noexcept;
    const fun::vector<fun::string>& artefacts() const noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    block_fixed_size(BlockId blk_id) const noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    block_float_size(BlockId blk_id) noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    block_full_size(BlockId blk_id) noexcept;

    virtual lib::fun::Result<ResumeTuple, lib::err::Error>
    processed_offset(size_t bytes, bool is_streaming) noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    buff_block_fixed_size() const noexcept;
    lib::fun::Result<size_t, lib::err::Error> buff_block_float_size() noexcept;
    lib::fun::Result<size_t, lib::err::Error> buff_block_full_size() noexcept;

    virtual size_t record_count() noexcept;
    virtual RecordInfo record_info(size_t idx) noexcept;

    void buff_block_reset() noexcept;
    size_t buff_block_write(const uint8_t* data, size_t size) noexcept;

    /// @brief Generates the list of artefacts contained in the SWP file.
    /// This is called in the streaming case, where the verification is done before SWP processing.
    /// @return Error object.
    virtual lib::err::Error generate_artefact_list() noexcept = 0;

    lib::err::Error cancel(bool en) noexcept;

protected:
    fun::string outdir_{};
    std::array<utl::PosixFIO, static_cast<size_t>(BlockId::kEnumMax)>
        file_descriptors_;
    fun::string mnffile_{};
    fun::vector<fun::string> artefacts_{};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

    virtual lib::err::Error verify_file() noexcept                     = 0;
    virtual lib::err::Error verify_buff(size_t rec_idx) noexcept       = 0;
    virtual lib::err::Error verify_block_file(BlockId blk_id) noexcept = 0;

    virtual lib::err::Error process_file(bool skip_data) noexcept = 0;
    virtual lib::fun::Result<const uint8_t*, lib::err::Error>
    process_buff(size_t rec_idx) noexcept                               = 0;
    virtual lib::err::Error process_block_file(BlockId blk_id) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_fixed_size(BlockId blk_id) const noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_float_size(BlockId blk_id) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_full_size(BlockId blk_id) noexcept = 0;

    virtual lib::fun::Result<ResumeTuple, lib::err::Error>
    blk_processed_offset(size_t bytes, bool is_streaming) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_fixed_size() const noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_float_size() noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_full_size() noexcept = 0;

    virtual Block& dblock() noexcept = 0;

    enum class ProcessingState : uint8_t
    {
        kInit,
        kProcessedAtag,
        kProcessedBIT,
        kProcessedManifest,
        kProcessedData,
    };

    ProcessingState process_state_{ProcessingState::kInit};
    ProcessingState verify_state_{ProcessingState::kInit};

    const char* block_id_str(BlockId id) const noexcept;

    virtual lib::err::Error cancel_processing(bool en) noexcept = 0;

private:
    lib::err::Error file_exists(BlockId id) noexcept;
    lib::err::Error file_open(BlockId id) noexcept;
    lib::err::Error file_close(BlockId id) noexcept;
};

inline const fun::string& SWP_Process::manifest_file() const noexcept
{
    return mnffile_;
}

inline const fun::vector<fun::string>& SWP_Process::artefacts() const noexcept
{
    return artefacts_;
}

inline size_t SWP_Process::record_count() noexcept
{
    return 0U;
}

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_
