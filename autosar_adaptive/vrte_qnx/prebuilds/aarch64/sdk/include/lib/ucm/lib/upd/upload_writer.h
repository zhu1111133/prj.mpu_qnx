//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/upload_writer.h
/// @brief        This file contains the declaration of the UploadWriter class.
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_

#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/span.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/types.h"
#include "ucm/lib/upd/object.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/stream_writer.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UploadWriter final
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test_ucm_lib_upd_upload_writer;
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, create_block_file_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, create_block_file_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finish_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finish_success_streaming);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finish_success_streaming_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finish_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_cancel_1);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_cancel_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_cancel_3);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_cancel_4);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_cancel_5);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_empty_buff);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_wrong_state);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, upload_block_file_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                upload_block_file_success_streaming);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, upload_block_file_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                upload_block_file_success_full_block);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                upload_block_file_fail_full_block);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, state_to_block_id);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_id_to_file_id);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_block_file_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_block_file_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_fixed_size_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_fixed_size_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_float_size_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_float_size_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finalize_atag_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finalize_atag_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finalize_block_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, finalize_block_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_preamble_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_fixed_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_float_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_bit_fixed_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_bit_float_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_fixed_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_success_stream_1);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_success_stream_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_artefacts_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_complete_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, update_state_invalid_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_preamble_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_fixed_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_atag_float_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_bit_fixed_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_bit_float_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_fixed_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_fail_stream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_artefacts_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, update_state_default);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, update_state_invalid_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, transfer_state_str);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, state);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_block_stream_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, write_block_stream_failure);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, stage);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_2_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_2_success_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_2_fail_stream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, start_2_fail_create_block_file);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, block_id_to_state);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, cancel_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer, cancel_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_fail_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_fail_3);
    FRIEND_TEST(Test_ucm_lib_upd_upload_writer,
                update_state_transfer_manifest_float_fail_4);
#endif

public:
    enum class Stage : uint8_t
    {
        kWritingHeader,
        kWritingArtefacts
    };

    struct SizeCounters
    {
        size_t block_sz{};
        size_t block_rx_sz{};
        size_t head_blocks_sz{};
        size_t tot_rx_sz{};
        off_t file_offset{};
    };

public:
    /// @class UploadWriter
    /// @brief This class is responsible for writing the upload data.
    explicit UploadWriter(UpdateContext& context);

    UploadWriter(UploadWriter&&)      = delete;
    UploadWriter(UploadWriter const&) = delete;

    UploadWriter& operator=(UploadWriter&&)      = delete;
    UploadWriter& operator=(UploadWriter const&) = delete;

    ~UploadWriter() = default;

    /// @brief Starts the upload process.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error start() noexcept;

    /// @brief Writes the upload data to the destination.
    /// @param buff Pointer to the buffer containing the data to be written.
    /// @param size The size of the data to be written.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error write(const uint8_t* buff, size_t size);

    /// @brief Finishes the upload process.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error finish() noexcept;

    Stage stage() const noexcept;

    lib::err::Error
    start(pkg::bin::SWP_Process::BlockId bid, std::size_t artefact_tot_sz,
          std::size_t artefact_rxed_sz, std::size_t swp_head_sz,
          std::size_t resume_offset) noexcept;

    /// @brief Sets the current transfer state.
    /// @param state The transfer state to be set.
    void state(fsm::TransferStateName state) noexcept;

    lib::err::Error cancel() noexcept;

private:
    bool resume_{false};
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    fsm::TransferState upload_state_{};
    SizeCounters size_counters_{};
    std::unique_ptr<StreamWriter> stream_writer_{};
    Stage curr_stage_{Stage::kWritingHeader};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

    /// @brief Uploads a block file.
    /// @param id The ID of the block to be uploaded.
    /// @param buff The buffer containing the data to be uploaded.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error
    upload_block_file(SWPackage::BlockId id, fun::ByteSpan& buff) noexcept;

    /// @brief Writes a block to file.
    /// @param id The ID of the block to be written.
    /// @param buff The buffer containing the data to be written.
    /// @param size The size of the data to be written.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error write_block_file(SWPackage::BlockId id, fun::ByteSpan& buff,
                                     size_t size, off_t offset) noexcept;

    /// @brief Writes a block to stream.
    /// @param id The ID of the block to be written.
    /// @param buff The buffer containing the data to be written.
    /// @param size The size of the data to be written.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error
    write_block_stream(fun::ByteSpan& buff, size_t size) noexcept;

    /// @brief Creates a block file.
    /// @param id The ID of the block to be created.
    /// @param size The size of the block to be created.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error
    create_block_file(SWPackage::BlockId id, size_t size) noexcept;

    /// @brief Updates the state of the upload process.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error update_state() noexcept;

    /// @brief Retrieves the current update object.
    /// @return Returns a reference to the current update object.
    Object& update_object() noexcept;

    /// @brief Converts the transfer state to a string representation.
    /// @param state The transfer state to be converted.
    /// @return Returns a string representation of the transfer state.
    static const char*
    transfer_state_str(fsm::TransferStateName state) noexcept;

    /// @brief Converts a block ID to a file ID.
    /// @param id The block ID to be converted.
    /// @return Returns the corresponding file ID.
    static Object::FileId block_id_to_file_id(SWPackage::BlockId id) noexcept;

    /// @brief Converts a block ID to TransferState.
    /// @param id The block ID to be converted.
    /// @return Returns the corresponding TransferStateName.
    static fsm::TransferStateName
    block_id_to_state(SWPackage::BlockId id) noexcept;

    /// @brief Converts a transfer state to a block ID.
    /// @param state The transfer state to be converted.
    /// @return Returns the corresponding block ID.
    static SWPackage::BlockId
    state_to_block_id(fsm::TransferStateName state) noexcept;

    /// @brief Retrieves the current transfer state.
    /// @return Returns the current transfer state.
    const fsm::TransferStateName& state() const noexcept;

    /// @brief Retrieves the fixed size of a block.
    /// @param id The ID of the block.
    /// @return Returns the fixed size of the block or an error.
    lib::fun::Result<size_t, lib::err::Error>
    block_fixed_size(SWPackage::BlockId id) noexcept;

    /// @brief Retrieves the floating size of a block.
    /// @param id The ID of the block.
    /// @return Returns the floating size of the block or an error.
    lib::fun::Result<size_t, lib::err::Error>
    block_float_size(SWPackage::BlockId id) noexcept;

    /// @brief Finalizes the ATAG.
    /// @param preamble A boolean indicating whether the preamble has to be finalized.
    /// @param completed A boolean indicating whether the process is completed.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error finalize_atag(bool preamble, bool completed) noexcept;

    /// @brief Finalizes a block.
    /// @param id The ID of the block to be finalized.
    /// @param completed A boolean indicating whether the process is completed.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error
    finalize_block(SWPackage::BlockId id, bool completed) noexcept;

    /// @brief Retrieves the transfer size.
    /// @return Returns the transfer size.
    size_t transfer_size() noexcept;

    /// @brief Retrieves the software package.
    /// @return Returns a reference to the software package.
    SWPackage& swpackage() noexcept;

    /// @brief Resets the counters.
    /// @param block_sz The size of the block.
    /// @param is_head A boolean indicating whether the block is part of the header block.
    void reset_counters(size_t block_sz, bool is_head = false) noexcept;

    /// @brief aligns Transfer counters with Streaming Counters
    void align_streaming_counters() noexcept;

    Object::Method write_method();
};

inline Object& UploadWriter::update_object() noexcept
{
    return ucontext_.object_store().currobj();
}

inline const fsm::TransferStateName& UploadWriter::state() const noexcept
{
    return upload_state_.st_name_;
}

inline size_t UploadWriter::transfer_size() noexcept
{
    return update_object().counters().max_bytes();
}

inline UploadWriter::Stage UploadWriter::stage() const noexcept
{
    return curr_stage_;
}

inline Object::Method UploadWriter::write_method()
{
    auto& object{update_object()};
    return object.method();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_
