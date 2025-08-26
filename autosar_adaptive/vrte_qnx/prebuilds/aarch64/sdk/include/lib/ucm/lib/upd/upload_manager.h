//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/upload_manager.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_

#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/upd/object.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/upload_writer.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UploadManager final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_kUpload);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_kStream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_closed_False);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_kUpload_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, close_upload_error);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_upload_error);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_closed_False);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, No_valid_object);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_enable_false);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_success_stream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_failure_stream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_counters_err);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_Package_Inconsistent);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_BlockInconsistent1);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_BlockInconsistent2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_IncorrectBlock);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, close_true);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, close_stream);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, close_err);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, close);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_add_max_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, write_add_cur_fail);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_2_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_2_fail_1);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_2_fail_2);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_2_fail_3);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_upload_2_success);
    FRIEND_TEST(Test_ucm_lib_upd_upload_manager, start_upload_2_fail);
#endif

public:
    /// @brief Constructs an UploadManager object with the given UpdateContext.
    /// @param context The UpdateContext object.
    explicit UploadManager(UpdateContext& context);
    UploadManager(UploadManager&&)                 = delete;
    UploadManager(UploadManager const&)            = delete;
    UploadManager& operator=(UploadManager&&)      = delete;
    UploadManager& operator=(UploadManager const&) = delete;
    ~UploadManager();

    /// @brief Closes the UploadManager.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type close() noexcept;

    /// @brief Starts the UploadManager.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type start() noexcept;

    /// @brief Starts the upload process with the given parameters.
    /// @param bid The block ID.
    /// @param artefact_tot_sz The total size of the artefact.
    /// @param artefact_rxed_sz The size of the artefact received.
    /// @param swp_head_sz The size of the SWP header.
    /// @param resume_offset The resume offset.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type
    start(pkg::bin::SWP_Process::BlockId bid, std::size_t artefact_tot_sz,
          std::size_t artefact_rxed_sz, std::size_t swp_head_sz,
          std::size_t resume_offset) noexcept;

    /// @brief Writes a block of data to the UploadManager.
    /// @param buff The buffer containing the data to be written.
    /// @param block The block to which the data will be written.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type write(const ara_data_type& buff, usize_type block) noexcept;

    /// @brief Writes a specific size of data to a specific block in the UploadManager.
    /// @param buff The buffer containing the data to be written.
    /// @param size The size of the data to be written.
    /// @param block The block to which the data will be written.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type
    write(const uint8_t* buff, usize_type size, usize_type block) noexcept;

    /// @brief Sets the method of the current update Object.
    /// @param method The method to be set for the current update Object.
    void write_method(Object::Method method);

    /// @brief Gets the method of the current update Object.
    /// @return The method of the current update Object.
    Object::Method write_method();

    /// @brief Gets the current write stage.
    /// @return The current write stage.
    UploadWriter::Stage write_stage() const noexcept;

    /// @brief Cancels the upload process.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type cancel() noexcept;

private:
    bool closed_{true};  ///< Flag indicating if the UploadManager is closed.
    UpdateContext& ucontext_;     ///< Reference to the UpdateContext object.
    app::CoreContext& ccontext_;  ///< Reference to the CoreContext object.
    UploadWriter writer_;         ///< UploadWriter object for writing data.

    /// @brief Returns a reference to the vector of Objects.
    /// @return A reference to the vector of Objects.
    fun::vector<Object>& objects() noexcept;

    /// @brief Returns a reference to the ObjectStore.
    /// @return A reference to the ObjectStore.
    ObjectStore& object_store() noexcept;

    /// @brief Returns a reference to the current update Object.
    /// @return A reference to the current update Object.
    Object& update_object() noexcept;

    /// @brief Acquires the pipeline for the upload process.
    /// @return Returns an error object indicating the success or failure of the operation.
    lib::err::Error pipeline_acquire() noexcept;

    /// @brief Closes the upload process.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type close_upload() noexcept;

    /// @brief Starts the upload process.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type start_upload() noexcept;

    /// @brief Starts the upload process with the given parameters.
    /// @param bid The block ID.
    /// @param artefact_tot_sz The total size of the artefact.
    /// @param artefact_rxed_sz The size of the artefact received.
    /// @param swp_head_sz The size of the SWP head.
    /// @param resume_offset The resume offset.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type
    start_upload(pkg::bin::SWP_Process::BlockId bid,
                 std::size_t artefact_tot_sz, std::size_t artefact_rxed_sz,
                 std::size_t swp_head_sz, std::size_t resume_offset) noexcept;

    /// @brief Writes data to the upload process.
    /// @param buff The buffer containing the data to be written.
    /// @param size The size of the data to be written.
    /// @return Returns an error code indicating the success or failure of the operation.
    ara_error_type write_upload(const uint8_t* buff, usize_type size) noexcept;
};

inline fun::vector<Object>& UploadManager::objects() noexcept
{
    return ucontext_.object_store().objects();
}

inline ObjectStore& UploadManager::object_store() noexcept
{
    return ucontext_.object_store();
}

inline Object& UploadManager::update_object() noexcept
{
    return object_store().currobj();
}

inline UploadWriter::Stage UploadManager::write_stage() const noexcept
{
    return writer_.stage();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_
