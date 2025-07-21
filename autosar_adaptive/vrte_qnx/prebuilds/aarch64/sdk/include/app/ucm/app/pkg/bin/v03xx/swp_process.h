//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/pkg/bin/v03xx/swp_process.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin_v03xx

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_

#include <array>
#include <memory>
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/app/pkg/bin/context.h"
#include "ucm/app/pkg/bin/v03xx/data_block.h"
#include "ucm/app/pkg/bin/v03xx/auth_block.h"
#include "ucm/app/pkg/bin/v03xx/bit_process.h"
#include "ucm/app/pkg/bin/v03xx/hash_list.h"

#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/fun/vector.h"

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

class SWP_Process : public lib::pkg::bin::SWP_Process
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_app_pkg_bin_v03xx__SWP_Process;
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, CTor);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, verify_file);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, process_file);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, bit_entries_verify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, rec_swpsave);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, rec_swpverify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, mnf_swpsave);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, mnf_swpverify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, mnf_swpload);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, rec_extract_1);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, rec_extract_2);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, rec_verify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, bit_process);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_swpverify);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_swpload);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, tag_swpload);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, local_hash_update);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, update_hash_length);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_swpload_fixed);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, auth_swpload_fixed);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process,
                verify_block_file_fail);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process,
                process_block_file_fail);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_fixed_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_float_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_full_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, blk_processed_offset);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, buff_blk_fixed_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, buff_blk_float_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, buff_blk_full_size);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, utility_functions);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, verify_buff);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, process_buff);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process,
                generate_artefact_list);
    FRIEND_TEST(Test__ucm_app_pkg_bin_v03xx__SWP_Process, cancel_processing);
#endif
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static size_t consteval_maxhashsize{64U};
    using Base = lib::pkg::bin::SWP_Process;

    // Block processing states
    enum class BState : unsigned
    {
        kHInit_,
        kDInit_,
        kHConv_,
        kReady_,
        kError_,
    };

protected:
    using Record      = BITable::Fields;
    using Buffer      = lib::buf::Model;
    using ErrorValue  = lib::pkg::bin::ErrorValue;
    using Context_Ptr = std::shared_ptr<Context>;

public:
    static lib::fun::Result<std::unique_ptr<SWP_Process>, lib::err::Error>
    create(Context_Ptr context, const ucm::lib::fun::string& outdir,
           PackageBlockFiles&& swpfiles, uint32_t format) noexcept;

private:
    explicit SWP_Process(Context_Ptr context,
                         const ucm::lib::fun::string& outdir,
                         PackageBlockFiles&& swpfiles,
                         v03xx::AuthBlock&& ablock, v03xx::DataBlock&& dblock,
                         uint32_t format) noexcept;

public:
    virtual ~SWP_Process() = default;

    /// @brief Retrieves the fixed size of a block.
    /// @param blk_id The ID of the block.
    /// @return Returns the fixed size of the block or an error.
    lib::fun::Result<size_t, lib::err::Error>
    blk_fixed_size(BlockId blk_id) const noexcept override;

    /// @brief Retrieves the floating size of a block.
    /// @param blk_id The ID of the block.
    /// @return Returns the floating size of the block or an error.
    lib::fun::Result<size_t, lib::err::Error>
    blk_float_size(BlockId blk_id) noexcept override;

    /// @brief Retrieves the full size of a block.
    /// @param blk_id The ID of the block.
    /// @return Returns the full size of the block or an error.
    lib::fun::Result<size_t, lib::err::Error>
    blk_full_size(BlockId blk_id) noexcept override;

    size_t record_count() noexcept override;
    RecordInfo record_info(size_t idx) noexcept override;
    lib::err::Error generate_artefact_list() noexcept override;

protected:
    lib::fun::Result<size_t, lib::err::Error>
    buff_blk_fixed_size() const noexcept override;
    lib::fun::Result<size_t, lib::err::Error>
    buff_blk_float_size() noexcept override;
    lib::fun::Result<size_t, lib::err::Error>
    buff_blk_full_size() noexcept override;

protected:
    Context_Ptr context_;

    SWP_Process(SWP_Process const&) = delete;
    SWP_Process(SWP_Process&&)      = delete;

    SWP_Process& operator=(SWP_Process const&) = delete;
    SWP_Process& operator=(SWP_Process&&)      = delete;

    /// @brief Get the Authentication Tag buffer from context.
    /// @return Buffer object containing the Authentication Tag.
    Buffer& ablock_buffer() noexcept;

    /// @brief Get the DataBlock buffer from context.
    /// @return Buffer object containing the Data Block.
    Buffer& dblock_buffer() noexcept;

    /// @brief Authenticate the contents of the binary swp file.
    /// @return An Error object denoting the result of the operation.
    lib::err::Error verify_file() noexcept override;

    /// @brief Process the contents of the binary swp file.
    ///        Extract the contents of the binary swp file.
    /// @return An Error object denoting the result of the operation.
    lib::err::Error process_file(bool skip_data) noexcept override;

    /// @brief Get the BIT of the binary swp file.
    /// @return A BIT object.
    virtual v03xx::BIT_Process& bitable() noexcept;

    /// @brief Get the DataBlock object from the swp file.
    /// @return DataBlock object.
    virtual v03xx::DataBlock& data_block() noexcept;

    /// @brief Get the AuthBlock object from the swp file.
    /// @return AuthBlock object.
    virtual v03xx::AuthBlock& auth_block() noexcept;

    /// @brief Get the AuthBlock object from the swp file.
    /// @return A const reference to AuthBlock object.
    virtual const v03xx::AuthBlock& auth_block() const noexcept;

    /// @brief Get the DataBlock object from the swp file.
    /// @return A const reference to DataBlock object.
    virtual const v03xx::DataBlock& data_block() const noexcept;

    /// @brief Processes a block file.
    /// @param blk_id The ID of the block to be processed.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error process_block_file(BlockId blk_id) noexcept override;

    /// @brief Verifies a block file.
    /// @param blk_id The ID of the block to be verified.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_block_file(BlockId blk_id) noexcept override;

    /// @brief Processes the Authentication Tag (ATAG).
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error process_atag() noexcept;

    /// @brief Processes the Block Information Table (BIT).
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error process_BIT() noexcept;

    /// @brief Processes the manifest.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error process_manifest() noexcept;

    /// @brief Processes the data.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error process_data() noexcept;

    /// @brief Verifies the Authentication Tag (ATAG).
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_atag() noexcept;

    /// @brief Verifies the Block Information Table (BIT).
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_BIT() noexcept;

    /// @brief Verifies the manifest.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_manifest() noexcept;

    /// @brief Verifies the data.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_data() noexcept;

    /// @brief Obtains successfully processed bytes in a swpkg.
    /// @return Returns in terms of `bytes` from where the processing can begin in case of an interruption.
    lib::fun::Result<ResumeTuple, lib::err::Error>
    blk_processed_offset(size_t bytes, bool is_streaming) noexcept override;

    /// @brief Gets the data block reference.
    /// @return Returns the data block reference.
    lib::pkg::bin::Block& dblock() noexcept override;

    /// @brief Verifies the data in the temporary buffer.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error verify_buff(size_t rec_idx) noexcept override;

    /// @brief Processes the data in the temporary buffer.
    /// @return Returns an error in case of failure of the operation or the pointer to the buffer.
    lib::fun::Result<const uint8_t*, lib::err::Error>
    process_buff(size_t rec_idx) noexcept override;

    lib::err::Error cancel_processing(bool en) noexcept override;

private:
    BState tag_state_{BState::kHInit_};
    v03xx::DataBlock data_block_;
    v03xx::AuthBlock auth_block_;
    v03xx::BIT_Process bitable_{
        file_descriptors_[static_cast<size_t>(BlockId::kBlockBIT)]};
    uint32_t format_;
    size_t data_offset_process_{};
    size_t data_offset_verify_{};
    uint8_t blkhash[consteval_maxhashsize]{};
    lib::fun::vector<HashList> hash_list_{};
    size_t rec_idx_{};

    void local_hash_update(const uint8_t* buff) noexcept;

    /// @brief Reset the datablock object.
    void blk_reset() noexcept;

    /// @brief Load Authentication Tag from the swpfile.
    /// @param[in] verify A boolean to determine whether to verify the ATAG.
    /// @return Error object to denote whether the ATAG is loaded successfully.
    lib::err::Error tag_swpload(bool verify = false) noexcept;

    /// @brief Process Authentication Tag.
    /// @return Error object to denote if the ATAG is processed successfully.
    lib::err::Error tag_process() noexcept;

    /// @brief Load Block from the swpfile.
    /// @return Error object to denote whether the Block is loaded successfully.
    lib::err::Error blk_swpload(BlockId id, bool verify = false) noexcept;

    /// @brief Loads the fixed part of a block from the software package file.
    /// @param id The ID of the block to be loaded.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error blk_swpload_fixed(BlockId id) noexcept;

    /// @brief Loads the fixed part of the ATAG block from the software package file.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error auth_swpload_fixed() noexcept;

    /// @brief Process the BIT block.
    /// @return Error object to denote if the BIT block is processed successfully.
    lib::err::Error bit_process(bool verify = false) noexcept;

    /// @brief Load blocks related to manifest from the swpfile into a file.
    /// @return Error object to denote if the Blocks are loaded successfully.
    lib::err::Error mnf_swpsave() noexcept;

    /// @brief Verify blocks related to manifest from the swpfile.
    /// @return Error object to denote if the Blocks are verified successfully.
    lib::err::Error mnf_swpverify() noexcept;

    /// @brief Load blocks related to artifacts from the swpfile into a file.
    /// @return Error object to denote if the Blocks are loaded successfully.
    lib::err::Error rec_swpsave() noexcept;

    /// @brief Verify blocks related to artifacts from the swpfile into a file.
    /// @return Error object to denote if the Blocks are verified successfully.
    lib::err::Error rec_swpverify() noexcept;

    /// @brief Verify entries in BIT from the swpfile.
    /// @return Error object to denote the result of verification of entries in BIT.
    lib::err::Error bit_entries_verify() noexcept;

    /// @brief Verify a single block related to artifact from the swpfile.
    /// @return Error object to denote if the Block is verified successfully.
    lib::err::Error rec_verify(BlockId id, const Record&) noexcept;

    /// @brief Load block related to artifact from the swpfile into a vector.
    /// @return Error object to denote if the Block is loaded successfully.
    lib::err::Error
    rec_extract(BlockId id, const Record&, lib::utl::PosixFIO&) noexcept;

    /// @brief Gets the hash type from auth block object
    /// @return Error object to denote if fetched successfully.
    lib::err::Error update_hash_length(uint16_t) noexcept;

    /// @brief Checks the validity of a block ID.
    /// @param id The ID of the block to be checked.
    /// @return Returns an error object indicating the success or failure of the operation.
    static lib::err::Error check_id(BlockId id) noexcept;

    lib::err::Error on_cancel() noexcept;
};

inline void SWP_Process::local_hash_update(const uint8_t* buff) noexcept
{
    std::memcpy(blkhash, buff, consteval_maxhashsize);
}

inline lib::buf::Model& SWP_Process::ablock_buffer() noexcept
{
    return context_->auth_buffer();
}

inline lib::buf::Model& SWP_Process::dblock_buffer() noexcept
{
    return context_->data_buffer();
}

inline size_t SWP_Process::record_count() noexcept
{
    return bitable().rec_count();
}

inline lib::pkg::bin::Block& SWP_Process::dblock() noexcept
{
    return data_block();
}

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__SWP_PROCESS_H_
