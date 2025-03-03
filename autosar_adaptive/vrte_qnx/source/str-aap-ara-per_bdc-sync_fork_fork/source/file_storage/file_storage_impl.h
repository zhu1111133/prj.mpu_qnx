/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef FILE_STORAGE_FILE_STORAGE_IMPL_H
#define FILE_STORAGE_FILE_STORAGE_IMPL_H

#include "config/file_storage.h"
#include "resource_management/size_observer.h"

#include "utils/pmr.h"

#include <ara/per/file_storage.h>
#include <ara/per/read_accessor_impl.h>
#include <ara/per/read_write_accessor_impl.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>
#include <set>

namespace file_storage
{

using namespace resource_management;

class FileStorageImpl : public ara::per::FileStorage
{
public:
    FileStorageImpl() = delete;
    FileStorageImpl(const config::FileStorage& fsConfig,
                    std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                    std::shared_ptr<resource_management::SizeObserver> sizeObserver) noexcept;
    ~FileStorageImpl() override = default;

    // non-copyable
    FileStorageImpl(const FileStorageImpl&) = delete;
    FileStorageImpl&
    operator=(const FileStorageImpl&) = delete;
    // non-moveable
    FileStorageImpl(FileStorageImpl&&) = delete;
    FileStorageImpl&
    operator=(FileStorageImpl&&) & noexcept = delete;

    ara::core::Result<void>
    valid() const;

    /// Returns a vector of available (file) identifiers within this proxy
    /// @return a vector of identifiers
    ara::core::Result<ara::core::Vector<ara::core::String>>
    GetAllFileNames() const noexcept override;

    /// Returns a vector of available (file) identifiers within this proxy
    /// @return a vector of identifiers
    ara::core::Result<ara::core::Vector<ara::core::String>>
    GetAllFileNamesImpl() const noexcept;

    /// Deletes a file with the given identifier from this accessor.
    /// @param[in] fileName identifier of the file
    /// @return void
    ara::core::Result<void>
    DeleteFile(ara::core::StringView fileName) noexcept override;

    ara::core::Result<void>
    DeleteFileImpl(ara::core::StringView fileName, bool checkWritable) noexcept;

    /// Query if a file with the given identifier is available in the proxy
    /// @param[in] fileName identifier of the file
    /// @return bool true if the file exists, false otherwise.
    ara::core::Result<bool>
    FileExists(ara::core::StringView fileName) const noexcept override;

    /// Query if a file with the given identifier is available in the proxy
    /// @param[in] fileName identifier of the file
    /// @return bool true if the file exists, false otherwise.
    ara::core::Result<bool>
    FileExistsImpl(ara::core::StringView fileName) const noexcept;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileReadWrite(ara::core::StringView fileName) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileReadWrite(ara::core::StringView fileName, ara::per::OpenMode mode) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileReadWrite(ara::core::StringView fileName,
                      ara::per::OpenMode mode,
                      ara::core::Span<ara::core::Byte> buffer) noexcept override;

    /// Create accessor for reading.
    /// @param[in] fileName identifier of the blob
    /// @param[in] mode with which the blob shall be opened
    /// @return Read_accessor associated to the blob
    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>
    OpenFileReadOnly(ara::core::StringView fileName) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>
    OpenFileReadOnly(ara::core::StringView fileName, ara::per::OpenMode mode) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>
    OpenFileReadOnly(ara::core::StringView fileName,
                     ara::per::OpenMode mode,
                     ara::core::Span<ara::core::Byte> buffer) noexcept override;

    /// Create accessor for writing.
    /// @param[in] fileName identifier of the blob
    /// @param[in] mode with which the blob shall be opened
    /// @return Write_accessor associated to the blob
    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileWriteOnly(ara::core::StringView fileName) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileWriteOnly(ara::core::StringView fileName, ara::per::OpenMode mode) noexcept override;

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    OpenFileWriteOnly(ara::core::StringView fileName,
                      ara::per::OpenMode mode,
                      ara::core::Span<ara::core::Byte> buffer) noexcept override;

    ara::core::Result<void>
    RecoverFileImpl(ara::core::StringView fileName) noexcept;

    /// @brief Recovers a file of this File Storage.
    ///
    /// This method allows to recover a single file when the redundancy checks fail.
    ///
    /// It will fail with kResourceBusy when the file is currently open.
    ///
    /// This method does a best-effort recovery of the file. After recovery, the file might show outdated or initial
    /// content, or might be lost.
    ///
    /// @traceid{SWS_PER_00337}@tracestatus{valid}
    /// @uptrace{RS_PER_00001}
    /// @uptrace{RS_PER_00004}
    /// @uptrace{RS_PER_00009}
    /// @uptrace{RS_AP_00119}
    /// @uptrace{RS_AP_00120}
    /// @uptrace{RS_AP_00121}
    /// @uptrace{RS_AP_00127}
    /// @uptrace{RS_AP_00128}
    /// @uptrace{RS_AP_00129}
    /// @uptrace{RS_AP_00132}
    /// @threadsafety{re-entrant}
    /// @param[in] fileName Name of the file. May correspond to the PersistencyFile.fileName of a configured file.
    /// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
    ///          specific error.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    /// @error PerErrc::kEncryptionFailed Returned if the encryption or decryption of stored data fails.
    /// @error PerErrc::kResourceBusy Returned if the file is open, or if DeleteFile or ResetFile with the same file
    ///                               name is currently being executed.
    /// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the restored
    ///                                    file.
    /// @error PerErrc::kFileNotFound Returned if the provided file does not exist in the File Storage.
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: FileStorage_RecoverFile_AD.puml
    /// .. uml:: FileStorage_RecoverFile_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    RecoverFile(ara::core::StringView fileName) noexcept override;

    ara::core::Result<void>
    ResetFile(ara::core::StringView fileName) noexcept override;

    ara::core::Result<void>
    ResetFileImpl(ara::core::StringView fileName) noexcept;

    ara::core::Result<uint64_t>
    GetCurrentFileSize(ara::core::StringView fileName) const noexcept override;

    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: FileStorageImpl_getFileInfo_AD.puml
    /// .. uml:: FileStorageImpl_getFileInfo_SD.puml
    /// @endverbatim
    ara::core::Result<ara::per::FileInfo>
    GetFileInfo(ara::core::StringView fileName) const noexcept override;

    /// @brief Returns current disk usage of this File Storage.
    ///
    /// Returns the space in bytes currently occupied by a File Storage.
    /// The returned size includes all meta data and the space used for redundancy and backups.
    /// The returned size is only accurate if no other operation on the File Storage takes place at the
    /// same time.
    ///
    /// @traceid{SWS_PER_00406}@tracestatus{valid}
    /// @uptrace{RS_PER_00017}
    /// @uptrace{RS_AP_00119}
    /// @uptrace{RS_AP_00120}
    /// @uptrace{RS_AP_00121}
    /// @uptrace{RS_AP_00127}
    /// @uptrace{RS_AP_00128}
    /// @uptrace{RS_AP_00129}
    /// @uptrace{RS_AP_00132}
    /// @threadsafety{re-entrant}
    /// @returns A Result containing the occupied space in bytes. In case of an error, it contains any of the errors
    /// defined
    ///          below, or a vendor specific error.
    ///
    /// @error PerErrc::kFileNotFound Returned if the passed InstanceSpecifier does not
    ///        match any PersistencyFileStorageInterface configured for this Executable.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    ara::core::Result<std::uint64_t>
    GetCurrentFileStorageSize() const noexcept;

    /// @brief Get sizeObserver for resource management
    /// @returns Shared pointer of SizeObserver
    std::shared_ptr<SizeObserver>
    getSizeObserver() const noexcept;

private:
    ara::core::Result<std::unique_ptr<ara::per::ReadWriteAccessorImpl>>
    OpenFileWriteOnlyLocal(ara::core::StringView fileName,
                           ara::per::OpenMode mode,
                           CheckValidity checkValidity,
                           bool isAlreadyLocked) const noexcept;

    ara::core::Result<std::unique_ptr<ara::per::ReadAccessorImpl>>
    OpenFileReadOnlyLocal(ara::core::StringView fileName,
                          ara::per::OpenMode mode,
                          CheckValidity checkValidity,
                          bool isAlreadyLocked) const noexcept;

    ara::core::Result<void>
    WriteDataToTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept;

    ara::core::Result<void>
    ReadDataFromTempFile(ara::core::StringView src, ara::core::StringView dest) const noexcept;

    ara::core::Result<void>
    ResetFileLocal(ara::core::StringView fileName) const noexcept;

    /// @brief Get the file group size specified by fileName
    /// @details This checks the full size of an existing file by checking the occupied size of the file directory
    /// @param[in] filePath Path to file which to get the size from
    /// @returns File group size or error code
    static ara::core::Result<uint64_t>
    calculateFileGroupSizeFromPath(utils::pmr::String filePath) noexcept;

    /// @brief Calculate the file group size from the initial file and configured redundancy parameters
    /// @details This checks the size occupied by an initial file, and calculates the size that the file group will have
    ///          using the configured redundancy parameters
    /// @param[in] initFilePath path to the initial file
    /// @param[in] nCopies number of redundant copies to be created
    /// @param[in] isCrcEnabled whether crc is enabled or not
    /// @returns File group size or error code
    static ara::core::Result<uint64_t>
    calculateFileGroupSizeFromInitialFile(ara::core::StringView initFilePath,
                                          std::uint32_t nCopies,
                                          bool isCrcEnabled) noexcept;

    /// @brief Calculate the size of any missing parent dir sizes relevant for size calculation
    /// @details The checked parent directories are the user data directory and the storage directory above that.
    ///          For more details, see the top level architecture document for more details on the storage's file structure.
    ///
    ///          The size of the missing parent directories is used to reserve size for when they are created by `utils::PerElementHelper::setupFromInitFile`
    /// @returns The size of the missing parent directories
    int64_t
    calculateMissingParentDirSize() const noexcept;

    /// @brief As pre-processing for resource management, reserve the required storage size
    /// @param[in] diffSize Storage size for reservation
    /// @returns Reserved id or error code
    ara::core::Result<RsvIdT>
    reserveStorage(int64_t diffSize) const noexcept;

    /// @brief As post-processing for resource management, cancel reservation or update the storage size managed by resource management
    /// @param[in] rsvid Reserved storage id managed by resource management
    /// @param[in] success Update result that is true when success, or false when failure
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    confirmReservedStorage(RsvIdT rsvid, bool success) const noexcept;

    /// @brief As post-processing for resource management, cancel reservation or update the storage size managed by resource management
    /// @param[in] rsvid Reserved storage id managed by resource management
    /// @param[in] success Update result that has value when success, or error when failure
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) const noexcept;

    /// @brief Verifies the integrity of file in the storage before opening to ensure that it has not been corrupted
    /// @param[in] fileName name of the file to be verified
    /// @details Checks if the file has been installed before by seeing if there's an entry in FileStateInfo. If there
    ///          is no entry, it returns successfully because a file can only be corrupted after it has been installed.
    ///          If the file was found in FileStateInfo, it checks if the file directory exists. If not, returns error.
    /// @returns A result of void on success, error on failure.
    ara::core::Result<void>
    verifyFileIntegrity(ara::core::StringView fileName) const noexcept;

    utils::pmr::String
    resolveKey(ara::core::StringView key) const;

    /// Verifies if the given mode is valid for the file storage
    static bool
    verifyOpenMode(ara::per::OpenMode mode) noexcept;

    ara::core::pmr::polymorphic_allocator<void> m_alloc;

    ara::core::Result<void> m_error;
    config::FileStorage m_fsConfig;
    utils::pmr::String m_userDataDirPath { m_alloc };

    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver;
    std::shared_ptr<file_storage::FileStateInfo> m_fileStateInfo;
};

}  // namespace file_storage

#endif  // FILE_STORAGE_FILE_STORAGE_IMPL_H
