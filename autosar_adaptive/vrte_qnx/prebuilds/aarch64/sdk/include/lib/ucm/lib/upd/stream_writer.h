//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/stream_writer.h
/// @brief        This file contains the declaration of the StreamWriter class.
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_

#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/span.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/transaction_stream.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class StreamWriter final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_header_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_header_verify_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_header_extract_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_manifest_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_manifest_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, make_transaction_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, make_transaction_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, setup_successful);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, setup_successful_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                setup_failure_on_process_header);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                setup_failure_on_process_manifest);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                setup_failure_on_make_transaction);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                remove_padding_success_with_state_change_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                remove_padding_success_with_state_change_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                remove_padding_success_without_state_change);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, remove_padding_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                remove_padding_failure_on_upd_cnt);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_block_trs_greater);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_block_trs_less);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_block_trs_equal);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, set_block_size_float_zero);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, set_block_size_fixed_zero);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, set_block_size_no_change);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                set_block_size_failure_on_float);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                set_block_size_failure_on_fixed);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, extract_fixed_success_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, extract_fixed_success_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, extract_fixed_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_success_with_state_change);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_success_with_state_change_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_success_without_state_change);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_failure_on_set_block_size);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_failure_on_process_block);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_failure_on_ppl_restart);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_failure_on_wrong_size);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                extract_float_failure_on_write_verify);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, check_records_completed_false);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, check_records_completed_true_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, check_records_completed_true_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_block_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_block_verify_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_block_extract_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, process_block_feed_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                process_block_failure_on_upd_cnt);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                process_block_success_with_write_verify);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                process_block_error_with_write_verify_wrong_size);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                process_block_error_with_write_verify_write_result);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, finish_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, finish_failure_on_update_cnt);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                finish_failure_on_state_not_completed);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                finish_failure_on_transaction_stream_finish);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_success);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_failure_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_failure_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, write_cancel);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                setup_failure_on_update_counters);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file_close_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file_finish_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file_verify_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file_create);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_write_checksum_file_create_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_none);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_stopped);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_start);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_start_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_restart);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_restart_error);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                write_verify_ppl_restart_sm_default);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                cancel_operation_not_permitted_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, cancel_success_1);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, cancel_success_2);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, cancel_success_3);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer, cancel_failure);
    FRIEND_TEST(Test_ucm_lib_upd_stream_writer,
                cancel_operation_not_permitted_2);
#endif

public:
    /// @class StreamWriter
    /// @brief This class is responsible for writing the stream data.
    explicit StreamWriter(UpdateContext& context);

    StreamWriter(StreamWriter&&)      = delete;
    StreamWriter(StreamWriter const&) = delete;

    StreamWriter& operator=(StreamWriter&&)      = delete;
    StreamWriter& operator=(StreamWriter const&) = delete;

    ~StreamWriter() = default;

    err::Error setup(size_t offset, bool resume) noexcept;

    err::Error write(fun::ByteSpan& buff, size_t size) noexcept;

    err::Error finish();

    err::Error cancel() noexcept;

    static std::unique_ptr<StreamWriter>
    make_stream_writer(UpdateContext& context) noexcept;

private:
    UpdateContext& ucontext_;
    app::CoreContext& ccontext_;
    size_t curr_offset_{};
    size_t bit_rec_count_{};
    size_t bit_rec_idx_{0U};
    size_t bit_rec_block_idx_{0U};

    enum class ArtefactExtractionState : uint8_t
    {
        kRemovePadding,
        kExtractFixed,
        kExtractFloat,
        kCompleted
    };

    enum class PipelineCmd : uint8_t
    {
        kNone,     ///< No command
        kStopped,  ///< Pipeline stopped, waiting for starting again
        kStart,    ///< Start the pipeline
        kRestart   ///< Restart the pipeline
    };

    struct WriteCounter
    {
        size_t tot_rem_sz{0U};
        size_t tot_wr_sz{0U};
        size_t rem_sz{0U};
        size_t wr_sz{0U};
    };

    ArtefactExtractionState state_{};
    size_t block_sz_{0U};
    size_t block_rx_sz_{0U};
    size_t block_off_{0U};
    std::unique_ptr<TransactionStream> trans_stream_{};
    PipelineCmd ppl_cmd_{PipelineCmd::kNone};
    bool do_verify_{false};
    utl::PosixFIO checksum_file_{};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

private:
    SWPackage& swpackage() noexcept;
    pkg::bin::SWP_Process& processor();

    err::Error process_header(bool verify) noexcept;
    err::Error process_manifest() noexcept;
    err::Error process_block(size_t blk_flt_sz) noexcept;
    err::Error remove_padding(fun::ByteSpan& buff, WriteCounter& cnt) noexcept;
    err::Error extract_fixed(fun::ByteSpan& buff, WriteCounter& cnt) noexcept;
    err::Error extract_float(fun::ByteSpan& buff, WriteCounter& cnt) noexcept;
    err::Error make_transaction() noexcept;

    void write_block(fun::ByteSpan& buff, WriteCounter& cnt) noexcept;
    err::Error set_block_size(bool is_float) noexcept;
    err::Error write_verify();  ///< Check if the write was successful
    bool check_records_completed() noexcept;
    err::Error ppl_restart_sm();  ///< state machine to restart the pipeline
};

inline SWPackage& StreamWriter::swpackage() noexcept
{
    return *ucontext_.swpackage();
}

inline pkg::bin::SWP_Process& StreamWriter::processor()
{
    return swpackage().processor();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_
