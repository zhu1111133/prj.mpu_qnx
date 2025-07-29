/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_IDRIVER_H
#define PIPELINE_IDRIVER_H

#include "utils/ifilehandler.h"
#include "utils/pmr.h"

#include "ara/per/file_storage.h"

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

namespace pipeline
{
/// @brief A driver element to be attached to the beginning of the pipeline
///
/// @details These driver elements are intended to construct the second portion of the pipeline. If drivers are
/// connected to one another, the next driver shall be passed to the previous one's constructor, and linked internally.
class CIDriver
{
public:
    // file info structure
    struct FileInfo
    {
        int32_t index { 0 };
    };

    CIDriver() = default;

    // rule of five
    // no copy, no move to prevent slicing
    virtual ~CIDriver() = default;
    CIDriver(const CIDriver&) = delete;
    CIDriver&
    operator=(const CIDriver&) = delete;
    CIDriver(CIDriver&&) = delete;
    CIDriver&
    operator=(CIDriver&&) = delete;

    /// @brief closes the files opened by the driver
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    close() = 0;

    /// @brief opens the files to be used by the driver
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    open() = 0;

    /// @brief reopens the files to be used by the driver with a new open mode
    /// @param [in] extnOpenMode extended open mode to open the file in
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    reopen(const utils::ExtnOpenMode& openMode) = 0;

    /// @brief writes the contents of the buffer into the block for the file at the file index
    /// @param[in] index index of the file to write to
    /// @param[in] block buffer containing the content to write
    /// @param[in] blockId identifier to the block index to write to
    /// @param[in] dataSize size of the data to write, in bytes
    /// @return ara::core::Result<uint32_t> containing the number of bytes written, or an error in case of an error
    virtual ara::core::Result<uint32_t>
    write(const int32_t index, uint8_t* block, const uint32_t blockId, const uint32_t dataSize) = 0;

    /// @brief reads the contents of the block for the file at the file index
    /// @param[in] index index of the file to read from
    /// @param[in] block buffer to read the block's contents into
    /// @param[in] blockId identifier to the block index to read from
    /// @return ara::core::Result<uint32_t> containing the number of bytes read, or an error in case of an error
    virtual ara::core::Result<uint32_t>
    read(const int32_t index, uint8_t* block, const uint32_t blockId) = 0;

    /// @brief synchronizes the modified the data to the disk on the OS
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    sync() = 0;

    /// @brief Not yet implemented
    virtual ara::core::Result<void>
    seek(const uint32_t blockId) = 0;

    /// @brief Not yet implemented
    virtual ara::core::Result<uint32_t>
    tell() = 0;

    /// @brief Gets the info structures for the files held in this object
    /// @return ara::core::Result<utils::pmr::Vector<FileInfo>> containing a vector of FileInfo, or an error in case of
    virtual ara::core::Result<utils::pmr::Vector<FileInfo>>
    getFilesInfo() = 0;

    /// @brief Gets the path to the directory where the files are contained
    /// @return const utils::pmr::String& containing the path name
    virtual const utils::pmr::String&
    getPathName() const = 0;

    virtual void
    addDummyFile(int32_t index) = 0;
};

}  // namespace pipeline

#endif  // PIPELINE_IDRIVER_H
