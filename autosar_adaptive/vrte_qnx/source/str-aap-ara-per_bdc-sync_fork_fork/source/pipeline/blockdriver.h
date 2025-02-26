/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_BLOCK_DRIVER_H
#define PIPELINE_BLOCK_DRIVER_H

#include "pipeline/idriver.h"
#include "utils/ifilehandler.h"
#include "utils/pmr.h"
#include "utils/work_transaction.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"
#include <ara/core/pmr/memory_resource.h>

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>

namespace pipeline
{

/// @brief BlockDriver - A file driver that invokes the final file input/output operations. The last component of the
/// pipeline.
///
/// @details This is the last part of the pipeline, which controls the input/output operations for files processed in
/// the pipeline. Uses a file handler as an interface to invoke the OS operations. Any of the operations performed in
/// this class are invoked by other pipes or drivers in the pipeline, e.g. writing of the master file or redundant file
/// copies.
///
/// The public interfaces which are used to perform file i/o operations implicitly call open() if the block driver has
/// not yet been initialised, helping uphold file integrity.
///
/// The i/o operations are performed using 4kB blocks. For larger operations, the caller must call the operations for
/// the required number of blocks.
class CBlockDriver : public CIDriver
{
public:
    CBlockDriver() = delete;

    /// @brief Constructor, initialises the object with starting values
    /// @param[in] pathName path to the file
    /// @param[in] extnOpenMode extended open mode to open the file in
    CBlockDriver(ara::core::StringView pathName,
                 const utils::ExtnOpenMode& openMode,
                 const ara::core::pmr::polymorphic_allocator<void>& alloc);

    // rule of five
    // no copy, no move to prevent slicing
    ~CBlockDriver() override;
    CBlockDriver(const CBlockDriver&) = delete;
    CBlockDriver&
    operator=(const CBlockDriver&) = delete;
    CBlockDriver(CBlockDriver&&) = delete;
    CBlockDriver&
    operator=(CBlockDriver&&) = delete;

    /// @brief Opens the block driver
    /// @details Calls init() internally, invoking redundancy checks. Uses double-checked locking, thread-safe. Not to
    /// be confused with opening a file handler on the OS level. The file is only opened if the m_isOpen flag is set to
    /// false  (i.e. open() is called for the first time after construction, or close() has been called).
    /// @returns A result, or an error in case of an error
    ara::core::Result<void>
    open() override;

    /// @brief Closes, then opens the file again in the given open mode
    /// @details This can be used to change the open modes that were defined in the constructor
    /// @param[in] extnOpenMode extended open mode to open the file in
    /// @returns A result, or an error in case of an error
    ara::core::Result<void>
    reopen(const utils::ExtnOpenMode& openMode) override;

    /// @brief Closes the files associated with the and empties the file map
    /// @details All previously opened files (i.e. master, CRC and MOutOfN files) are closed, and the WorkTransaction
    /// object created in init() is deleted after committing the transaction.
    /// @returns A result, never fails
    ara::core::Result<void>
    close() override;

    /// @brief Reads the contents of the block for the file at the file index
    /// @param[in] index index of the file to read from
    /// @param[in] block buffer to read the block's contents into
    /// @param[in] blockId identifier to the block index to read from
    /// @returns A result containing the number of bytes read, or an error in case of an error
    ara::core::Result<uint32_t>
    read(const int32_t index, uint8_t* block, const uint32_t blockId) override;

    /// @brief Writes the contents of the buffer into the block for the file at the file index
    /// @param[in] index index of the file to write to
    /// @param[in] block buffer containing the content to write to the block
    /// @param[in] blockId identifier to the block index to write to
    /// @param[in] dataSize size of the data to write, in bytes
    /// @returns A result containing the number of bytes written, or an error in case of an error
    ara::core::Result<uint32_t>
    write(const int32_t index, uint8_t* block, const uint32_t blockId, const uint32_t dataSize) override;

    /// @brief Synchronizes the modified the data to the disk on the OS
    /// @returns A result, or an error in case of an error
    ara::core::Result<void>
    sync() override;

    /// @brief Not yet implemented
    /// @returns A result containing the current position in bytes from beginning, or an error in case of an error
    ara::core::Result<uint32_t>
    tell() override;

    /// @brief Not yet implemented
    /// @param[in] blockId identifier to the block index to seek in
    /// @returns A result, or an error in case of an error
    ara::core::Result<void>
    seek(const uint32_t blockId) override;

    /// @brief Gets the info structures for the files held in this object
    /// @returns A result containing a vector of FileInfo, or an error in case of an error
    ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>
    getFilesInfo() override;

    /// @brief Gets the path to the directory where the files are contained
    /// @returns A String containing the path name
    const utils::pmr::String&
    getPathName() const override;

    /// @brief Adds a dummy file to the file map
    /// @param[in] index index of the file
    void
    addDummyFile(const int32_t index) override;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc;
    std::atomic<bool> m_isOpen;
    std::mutex m_openMutex;

    utils::pmr::Map<int32_t, std::unique_ptr<utils::IFileHandler>> m_fileMap;

    const utils::pmr::String m_filePath;
    utils::ExtnOpenMode m_fileMode;

    std::unique_ptr<utils::WorkTransaction> m_transaction;

    /// @brief Initialises the block driver
    /// @details Constructs a WorkTransaction object for the file, to ensure data retention in case of power loss. If
    /// the file is opened for writing (i.e. ExtnOpenMode::kExtnOut was configured in the constructor or
    /// reopen() call), the transaction is started, otherwise a recovery check is made to potentially recover a
    /// previously failed transaction.
    ///
    /// Checks the file directory on the OS level for MOutOfN copies, CRC and the master file, and appends them to the
    /// internal file map.
    ///
    /// The return value is considered a success if there is a chance of recovery from redundant copies - i.e. if the
    /// master file is not present, but there is at least one redundant copy, true is returned.
    /// @returns True on success, otherwise false
    bool
    init();

    /// @brief Extracts the file name out of a path
    /// @param[in] path_str path to extract file name from
    /// @returns A String containing the file name
    static utils::pmr::String
    getFileName(const utils::pmr::String& path_str);

    /// @brief Checks if a file exists and is a regular file
    /// @param[in] path_str path to check
    /// @returns True if file exists, otherwise false
    static bool
    fileExists(const utils::pmr::String& path_str);

    /// @brief Appends a file to the internal file map, pairing an index with a file descriptor
    /// @param[in] index index of the file to append
    /// @param[in] filePath path to the file to append
    void
    appendFile(int32_t index, const utils::pmr::String& filePath);

    /// @brief Gets paths to files matching the given pattern
    /// @param[in] pattern the pattern to use for finding file paths
    /// @returns A vector of Strings, containing , or an error in case of an error
    static utils::pmr::Vector<utils::pmr::String>
    getFileList(const utils::pmr::String& pattern);
};

}  // namespace pipeline

#endif  // PIPELINE_BLOCK_DRIVER_H
