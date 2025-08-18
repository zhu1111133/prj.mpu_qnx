//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/safe_tar.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Rocco Lamberto
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR__SAFE_TAR_H_
#define SAFE_TAR__UCM_TAR__SAFE_TAR_H_

#include <unistd.h>
#include <sys/stat.h>
#include <memory>
#include <dirent.h>
#include <mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/archive.h"
#include "ucm/tar/extract.h"
#include "ucm/tar/header_info.h"
#include "ucm/tar/pax_extended_header.h"
#include "ucm/tar/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief Current processing states
enum class ProcessStates : uint8_t
{
    kNoProcessing,
    kHeaderAnalysis,
    kMakesDir,
    kFileOpen,
    kBlocksExtract,
    kFileClose,
    kEndBlock,
    kMoveToDestFolder,
    kCleanUp,
    kEndProcess  ///< end extraction process
};

/// @brief Safe TAR class
/// TAR archives extractor
class SafeTAR final : public IArchive
{

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_class_methods);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_class_methods2);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_process_ext_header);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_process_file);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_verify_header);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_file_type);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_extraction_function);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_extraction_function_err);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_check_header);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_file_accesses);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_file_write);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_fwrite_err);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_close_file);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_create_sandbox);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_cleanup_fail);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_move_sandbox_fails);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_notify_file_processed);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_loop_over_content);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_machine);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_extract_header_directory);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_process_file);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_extract_header);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_end_of_archive);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_set_file_attributes);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_extract_header_file);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_state_start);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_clean_up);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_remove_deep);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_file_extraction);
    FRIEND_TEST(Test__ucm_tar__safe_tar, test_destructor);
#endif

private:
    enum class State : uint8_t
    {
        kStart,
        kExtractHeader,
        kProcessExtHeader,
        kProcessFile,
        kEndOfArchive,
        kFinished,
        kError
    };

    static constexpr std::size_t block_size{512U};  ///< max bock size
    static constexpr std::uint8_t tar_num_end_blocks{
        2U};  ///< number of end blocks
    static constexpr mode_t access_mode{
        static_cast<mode_t>(S_IRWXU | S_IRGRP)};  ///< access permissions
    static constexpr size_t max_extheader_size{
        2048U};  /// maximum supported size of ext header

    uint32_t zero_blocks_counter_{0U};  ///< current number of end block found
    size_t cnt_avail_data_{0U};         ///< number of character accumulated
    ara::core::Array<char, block_size> blk_{};  ///< array with a block of data
    HeaderInfo header_{};  ///< object used handle each header
    PaxExtendedHeader extended_header_{};
    ConfPar
        cfg_;  ///< configuration parameters, the same used for tar extraction
    int fd_out_{-1};  ///< file descriptor for out file
    size_t
        dst_remaining_bytes_{};  ///< size of specific file into the tar archive
    fun::string dst_file_{};     ///< name of the file being extracted
    fun::string path_{};         ///< path of the file being extracted
    ProcessStates process_state_{ProcessStates::kNoProcessing};
    size_t blocks_counter_{0U};  ///< current number of blocks extracted
    bool is_sandbox_created_{
        false};                   ///< internal sandbox status, true existing
    State state_{State::kStart};  ///< state of the state machine

public:
    explicit SafeTAR(ConfPar& conf_par);
    explicit SafeTAR(ConfPar&& conf_par);

    SafeTAR(SafeTAR&&)                 = delete;
    SafeTAR(SafeTAR const&)            = delete;
    SafeTAR& operator=(SafeTAR const&) = delete;
    SafeTAR& operator=(SafeTAR&&)      = delete;
    ~SafeTAR() override;

    /// @brief Performs the unpack of the TAR archive
    /// @param pnt_blk is the pointer to the current block of archive
    /// @param size_inp of input block
    /// @return information about the error that occurred.
    err::Error
    unpack(const char* pnt_blk, std::size_t size_inp) noexcept override;

    /// @brief Loops over the content of the tar archive and calls the callback
    /// @param pnt_blk Next data block of the archive
    /// @param size_inp Size of the data block of the archive
    /// @return information about the error that occurred.
    err::Error
    loop_over_content(const char* pnt_blk, std::size_t size_inp) noexcept;

    /// @brief Allows to get the information if header bock has been read
    /// @return =true if no errors
    bool get_header_read_sts() const noexcept;

    /// @brief Execute a clean up operation, in order to remove temp folder/files
    /// @return information about the error that occurred.
    err::Error clean_up() noexcept;

    /// @brief Returns the current the max block size
    static std::size_t get_block_size() noexcept { return block_size; }

    /// @brief Returns the default access mode
    constexpr static mode_t get_access_mode() noexcept { return access_mode; }

    /// @brief Checks if the input block is the end of TAR
    /// @return true, if EOA
    static bool
    is_zero_block(const ara::core::Array<char, block_size>& block) noexcept;

    /// @brief Returns the current processing state
    ProcessStates get_current_state() const noexcept { return process_state_; }

    /// @brief The extraction termination is called to move the sandbox content
    /// to the destination folder.
    /// @return information about the error that occurred.
    err::Error terminate() noexcept;

private:
    /// @brief Runs the state machine
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return information about the error that occurred.
    err::Error run_state_machine(bool do_extract) noexcept;

    /// @brief The state machine that processes the tar archive
    /// @param running Remains true till the state machine is finished for the current data block
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return information about the error that occurred.
    err::Error state_machine(bool& running, bool do_extract) noexcept;

    /// @brief State "start" of the state machine
    /// @param error_code Store information about the error of the operation
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return True if the next state of the state machine should be called immediately
    bool state_start(err::Error& error_code, bool do_extract) noexcept;
    /// @brief State "extract header" of the state machine
    /// @param error_code Store information about the error of the operation
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return True if the next state of the state machine should be called immediately
    bool state_extract_header(err::Error& error, bool do_extract) noexcept;
    /// @brief State
    /// @param error_code Store information about the error of the operation
    /// @return True if the next state of the state machine should be called immediately
    bool state_extract_header_file(err::Error& error_code) noexcept;
    /// @brief State "extract header" - case directory
    /// @param error_code Store information about the error of the operation
    /// @return True if the next state of the state machine should be called immediately
    bool state_extract_header_directory(err::Error& error_code) noexcept;
    /// @brief State "process extended header" of the state machine
    /// @param error_code Store information about the error of the operation
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return True if the next state of the state machine should be called immediately
    bool
    state_process_ext_header(err::Error& error_code, bool do_extract) noexcept;
    /// @brief State "process file" of the state machine
    /// @param error_code Store information about the error of the operation
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return True if the next state of the state machine should be called immediately
    bool state_process_file(err::Error& error_code, bool do_extract) noexcept;
    /// @brief State "end of archive" of the state machine
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return True if the next state of the state machine should be called immediately
    bool state_end_of_archive(bool do_extract) noexcept;
    /// @brief Processes a block of date
    /// @param pnt_blk Pointer to the data block
    /// @param size_inp Size of the data block
    /// @param do_extract Defines if data is extracted or only loop to get content information
    /// @return information about the error that occurred.
    err::Error process_data(const char* pnt_blk, std::size_t size_inp,
                            bool do_extract) noexcept;

    /// @brief Checks the archive header. Note that HeaderInfo must be already initialized
    /// @return information about the error that occurred.
    err::Error verify_header() noexcept;

    /// @brief Gets and checks the current header
    /// @param error_code value of the error code
    /// @return information about the error that occurred.
    err::Error get_and_check_header() noexcept;

    /// @brief Performs the operations needed to extract the current files
    /// @return information about the error that occurred.
    err::Error file_extraction() noexcept;

    /// @brief Checks if the current output file has been created, if not it creates it.
    /// @return information about the error that occurred.
    err::Error open_file() noexcept;

    /// @brief Writes data block on file
    /// @return information about the error that occurred.

    err::Error write_data_block_on_file() noexcept;

    /// @brief Checks if the file has been extracted and if so closes it
    /// @return information about the error that occurred.
    err::Error close_file() noexcept;

    /// @brief Sets the file attributes
    /// @return information about the error that occurred.
    err::Error set_file_attributes() noexcept;

    /// @brief Checks if received the cancel notification
    /// @return it true, cancel the archive extraction
    bool is_cancel_requested() const noexcept;

    /// @brief Notifies the progress extraction
    void notify_progress() const noexcept;

    /// @brief Notifies that a file is processed
    /// @return information about the error that occurred.
    err::Error notify_file_processed() noexcept;

    /// @brief Moves all the files and directories from sendbox to destination path.
    /// @return information about the error that occurred.
    /// @note the function returns false also when sandbox folder is missing, see also terminate() function
    err::Error move_from_sandbox() noexcept;

    /// @brief Creates sandbox folder
    /// @return information about the error that occurred.
    err::Error create_sandbox_folder() noexcept;

    /// @brief Checks if the padding is made with the value expected
    /// @param pnt buffer to check
    /// @param size number of byte to check
    /// @param pad_value expected padding value
    /// @return true, if buffer in input is set with expected value
    static bool
    check_padding(const char* pnt, size_t size, char pad_value = '\0') noexcept;

    /// @brief Verify that archive name has not .gz extension and name length is different
    /// by zero. The file name is retrieved from ConfPar input structure.
    /// @return information about the error that occurred.
    err::Error check_tar_name() const noexcept;

    /// @brief Checks if the input string starts with a slash, otherwise add it
    /// @param str string to check
    /// @return input string with leading slash
    static fun::string add_first_slash(fun::string& str) noexcept;

    /// @brief Remove a folder and its content
    /// @param path folder path
    /// @return information about the error that occurred.
    static err::Error remove_deep(const char* path) noexcept;

    /// @brief Looks for the input string the part to be replaced, and replace it in the output string
    /// @param str input string to check
    /// @param pre previous string, the one to replace
    /// @param news new string
    /// @return output string
    static fun::string
    replace_str(const fun::string& str, const fun::string& pre,
                const fun::string& news) noexcept;
};

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR__SAFE_TAR_H_
