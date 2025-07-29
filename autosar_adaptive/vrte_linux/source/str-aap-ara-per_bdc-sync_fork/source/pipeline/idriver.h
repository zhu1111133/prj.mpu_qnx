/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_IDRIVER_H
#define PIPELINE_IDRIVER_H

#include "ara/per/file_storage.h"

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

namespace pipeline
{
// Extended open mode
enum class ExtnOpenMode : uint8_t
{
    // Modes from ara::per::OpenMode
    kAtTheBeginning = 1U << 0U,  // Sets the seek position to the beginning of the file
    kAtTheEnd = 1U << 1U,        // Sets the seek position to the end of the file
    kTruncate = 1U << 2U,        // Removes existing content when the file is opened
    kAppend = 1U << 3U,          // Appends to the end

    // Extended modes
    kExtnIn = 1U << 4U,   // Open for reading
    kExtnOut = 1U << 5U,  // Open for writing
    kBinary = 1U << 6U,   // Open in binary mode
};

inline pipeline::ExtnOpenMode
ToExtnOpenMode(const ara::per::OpenMode& openMode) noexcept
{
    // Simply cast OpenMode to ExtnOpenMode, because the first 4 bytes should be identical
    return static_cast<pipeline::ExtnOpenMode>(openMode);
};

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

    virtual ara::core::Result<void>
    close() = 0;

    virtual ara::core::Result<void>
    open() = 0;

    virtual ara::core::Result<void>
    reopen(const ExtnOpenMode& openMode) = 0;

    virtual ara::core::Result<uint32_t>
    write(const int32_t index, uint8_t* block, const uint32_t blockId, const uint32_t dataSize) = 0;

    virtual ara::core::Result<uint32_t>
    read(const int32_t index, uint8_t* block, const uint32_t blockId) = 0;

    virtual ara::core::Result<void>
    sync() = 0;

    virtual ara::core::Result<void>
    seek(const uint32_t blockId) = 0;

    virtual ara::core::Result<uint32_t>
    tell() = 0;

    virtual ara::core::Result<ara::core::Vector<FileInfo>>
    getFilesInfo() = 0;

    virtual const ara::core::String&
    getPathName() const = 0;

    virtual uint64_t
    getExtendedSize(const uint64_t masterFileSize) const = 0;

    virtual bool
    addDummyFile(int32_t index) = 0;
};

constexpr ExtnOpenMode
operator|(ExtnOpenMode left, ExtnOpenMode right) noexcept
{
    return ExtnOpenMode(static_cast<uint8_t>(left) | static_cast<uint8_t>(right));
}

constexpr ExtnOpenMode
operator&(ExtnOpenMode left, ExtnOpenMode right) noexcept
{
    return ExtnOpenMode(static_cast<uint8_t>(left) & static_cast<uint8_t>(right));
}

}  // namespace pipeline

#endif  // PIPELINE_IDRIVER_H
