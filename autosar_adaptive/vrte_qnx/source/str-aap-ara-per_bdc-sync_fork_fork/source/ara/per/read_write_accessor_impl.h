/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef FILE_STORAGE_READ_WRITE_ACCESSOR_IMPL_H
#define FILE_STORAGE_READ_WRITE_ACCESSOR_IMPL_H

#include "config/file_storage.h"
#include "file_storage/file_lock.h"
#include "file_storage/file_state_info.h"
#include "pipeline/pipe_factory.h"
#include "resource_management/size_observer.h"
#include "utils/common.h"
#include "utils/global_constants.h"
#include "utils/pmr.h"

#include <ara/per/read_write_accessor.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

#include <fstream>
#include <string>

namespace ara
{
namespace per
{

using namespace resource_management;

///
/// \brief The ReadWriteAccessorImpl class
///
///
class ReadWriteAccessorImpl : public ReadWriteAccessor
{
public:
    ReadWriteAccessorImpl() = default;
    ~ReadWriteAccessorImpl() override;
    ara::core::Result<void>
    Init(const utils::pmr::String& filePath,
         const utils::ExtnOpenMode& openMode,
         const config::FileStorage& fsConfig,
         std::shared_ptr<resource_management::SizeObserver> sizeObserver,
         std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
         CheckValidity checkValidity,
         bool isAlreadyLocked = false);

    /// A StringView s containing the characters to be written.
    /// \return A Result of void. In case of an error, it contains anyof the errors defined below, or a vendor specific
    /// error
    ara::core::Result<void>
    WriteText(ara::core::StringView s) noexcept override;
    /// @param[in] b A Span of Byte containing the bytes to be written.
    /// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
    /// specific error.
    ara::core::Result<void>
    WriteBinary(ara::core::Span<const ara::core::Byte> b) noexcept override;
    /// Write string
    ReadWriteAccessor&
    operator<<(ara::core::StringView s) noexcept override;

    ara::core::Result<void>
    SyncToFile() noexcept override;

    ara::core::Result<void>
    SetFileSize(uint64_t size) noexcept override;

    ara::core::Result<char>
    PeekChar() const noexcept override;
    ara::core::Result<ara::core::Byte>
    PeekByte() const noexcept override;

    ara::core::Result<char>
    GetChar() noexcept override;
    ara::core::Result<ara::core::Byte>
    GetByte() noexcept override;

    ara::core::Result<ara::core::String>
    ReadText() noexcept override;

    ara::core::Result<ara::core::String>
    ReadText(uint64_t n) noexcept override;

    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary() noexcept override;

    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary(uint64_t n) noexcept override;

    /// @brief Reads a complete line of characters into a String, advancing the current position accordingly.
    ///
    /// The end of the line is demarcated by the delimiter, or by "\\n" (ASCII 0x10) if that parameter is omitted. The
    /// delimiter itself is not included in the returned String.
    ///
    /// If the end of the file is reached, the remaining characters are returned and the current position is set to the
    /// end of the file.
    ///
    /// In case of an error, the current position is not changed.
    /// @param[in] delimiter The character that is used as delimiter.
    /// @returns A Result containing a String. In case of an error, it contains any of the errors defined below, or a
    ///          vendor specific error.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    /// @error PerErrc::kIsEof Returned if the current position is at the end of the file or if the file is empty.
    ara::core::Result<ara::core::String>
    ReadLine(const char delimiter) noexcept override;

    uint64_t
    GetPosition() const noexcept override;
    /// Set the position in byte in the file from start
    ara::core::Result<void>
    SetPosition(uint64_t position) noexcept override;

    /// Set the position in byte in the file in relation to the current position
    ara::core::Result<uint64_t>
    MovePosition(ara::per::Origin origin, int64_t offset) noexcept override;

    /// end of file reached
    bool
    IsEof() const noexcept override;

    uint64_t
    GetSize() const noexcept override;

private:
    void
    DoRecoverCallback(bool result) const;
    /// @brief Calculate the master file size
    /// @param[in] writeSize Size to be written
    /// @returns Master file size after update or error code
    ara::core::Result<uint64_t>
    calculateMasterFileSize(uint64_t writeSize) noexcept;
    /// @brief Set the current actual size from the file system and get size of file group without directory
    /// @returns Size of file group without directory or error code
    ara::core::Result<uint64_t>
    initFileGroupSize() noexcept;
    /// @brief As pre-processing for resource management, reserve size difference before and after update
    /// @param[in] masterFileSize Master file size after update
    /// @returns Reserved id or error code
    ara::core::Result<RsvIdT>
    reserveStorage(uint64_t masterFileSize) const noexcept;
    /// @brief As post-processing for resource management, cancel reservation or update the storage size managed by resource management
    /// @param[in] rsvid Reserved storage id managed by resource management
    /// @param[in] success Update result that has value when success, or error when failure
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) noexcept;

    /// @brief Actual implementation of SyncToFile
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    SyncToFileLocal() noexcept;

    std::unique_ptr<pipeline::CBlk2Io> m_pipe { nullptr };
    utils::pmr::String m_filePath { GLOBAL_MEM::get().get_memory_resource() };
    utils::pmr::String m_portName { GLOBAL_MEM::get().get_memory_resource()};
    utils::ExtnOpenMode mOpenMode { utils::ExtnOpenMode::kAtTheBeginning };
    uint64_t mNowPosition { 0U };
    uint64_t mEndPosition { 0U };
    uint64_t mNextPos { 0U };
    std::shared_ptr<resource_management::SizeObserver> mSizeObserver { nullptr };
    uint64_t mFileGroupSize { 0U };
    uint64_t mDirectorySize { 0U };
    std::shared_ptr<file_storage::FileStateInfo> m_fileStateInfo { nullptr };
    std::uint32_t m_cfgN { 0U };
    bool m_isCrcConfigured { false };
    bool m_validationErrorOnInit { false };
    mutable bool m_fileSyncRequired { false };

    ara::core::pmr::safe_memory_resource m_pipe_mem { utils::GlobalConstants::PAGE_SIZE * 120U };
    ara::core::pmr::polymorphic_allocator<void> m_pipe_alloc { &m_pipe_mem };

    // This can be set to SKIP in the init() call for recovery. It will be retained until the object is destructed.
    // This object should be destructed after the recovery is complete.
    CheckValidity m_checkValidity { CheckValidity::ENABLE };
};

}  // namespace per
}  // namespace ara

#endif  // FILE_STORAGE_READ_WRITE_ACCESSOR_IMPL_H
