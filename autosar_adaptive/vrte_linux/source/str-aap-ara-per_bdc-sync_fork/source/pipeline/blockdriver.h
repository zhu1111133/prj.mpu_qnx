/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_BLOCK_DRIVER_H
#define PIPELINE_BLOCK_DRIVER_H

#include "pipeline/idriver.h"
#include "pipeline/ifilehandler.h"
#include "utils/work_transaction.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

#include <stdint.h>

#include <atomic>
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
    CBlockDriver(ara::core::StringView pathName, const ExtnOpenMode& openMode);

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
    reopen(const ExtnOpenMode& openMode) override;

    /// @brief Closes the files associated with the and empties the file map
    /// @details All previously opened files (i.e. master, CRC and MOutOfN files) are closed, and the WorkTransaction
    /// object created in init() is deleted after commiting the transaction.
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
    ara::core::Result<ara::core::Vector<CIDriver::FileInfo>>
    getFilesInfo() override;

    /// @brief Gets the path to the directory where the files are contained
    /// @returns A String containing the path name
    const ara::core::String&
    getPathName() const override;

    uint64_t
    getExtendedSize(const uint64_t masterFileSize) const override;

    bool
    addDummyFile(const int32_t index) override;

private:
    std::atomic<bool> m_isOpen;
    std::mutex m_openMutex;

    ara::core::Map<int32_t, IFileHandler*> m_fileMap;

    const ara::core::String m_filePath;
    ExtnOpenMode m_fileMode;

    utils::WorkTransaction* m_transaction;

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

    /// @brief Extracts the directory name out of a path
    /// @param[in] path_str path to extract file name from
    /// @returns A String containing the directory name
    static ara::core::String
    getDirName(const ara::core::String& path_str);

    /// @brief Extracts the file name out of a path
    /// @param[in] path_str path to extract file name from
    /// @returns A String containing the file name
    static ara::core::String
    getFileName(const ara::core::String& path_str);

    /// @brief Checks if a file exists and is a regular file
    /// @param[in] path_str path to check
    /// @returns True if file exists, otherwise false
    static bool
    fileExists(const ara::core::String& path_str);

    /// @brief Checks if a directory exists and is a directory
    /// @param[in] path_str path to check
    /// @returns True if directory exists, otherwise false
    static bool
    directoryExists(const ara::core::String& path_str);

    /// @brief Appends a file to the internal file map, pairing an index with a file descriptor
    /// @param[in] index index of the file to append
    /// @param[in] filePath path to the file to append
    void
    appendFile(int32_t index, const ara::core::String& filePath);

    /// @brief Gets paths to files matching the given pattern
    /// @param[in] pattern the pattern to use for finding file paths
    /// @returns A vector of Strings, containing , or an error in case of an error
    static ara::core::Vector<ara::core::String>
    getFileList(const ara::core::String& pattern);
};

}  // namespace pipeline

#endif  // PIPELINE_BLOCK_DRIVER_H
