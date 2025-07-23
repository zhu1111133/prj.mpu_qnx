/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef KEY_VALUE_STORAGE_KVS_IMPL_H
#define KEY_VALUE_STORAGE_KVS_IMPL_H

#include "config/key_value_storage.h"
#include "pipeline/blockdriver.h"
#include "pipeline/pipe.h"
#include "resource_management/size_observer.h"
#include "utils/global_constants.h"
#include "utils/icrc.h"

#include <ara/per/key_value_storage.h>

#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>

namespace key_value_storage
{

using namespace resource_management;

/// @brief key-value-storage internal implementation header
class KvsImpl final : public ara::per::KeyValueStorage
{
public:
    KvsImpl() = delete;
    KvsImpl(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<SizeObserver>& sizeObserver);

    ara::core::Result<void>
    valid() const;

    // rule of five
    // no copy, no move to prevent slicing
    ~KvsImpl() override = default;
    KvsImpl(const KvsImpl&) = delete;
    KvsImpl&
    operator=(const KvsImpl&) = delete;
    KvsImpl(KvsImpl&&) = delete;
    KvsImpl&
    operator=(KvsImpl&&) = delete;

    // pipe interface
    ara::core::Result<void>
    connectPipe(std::unique_ptr<pipeline::CIPipe> pipe);

    /// \brief   CIPipe interface to ioctl operation. To perform specific operation as per ioctl
    /// \details Each pipe performs its specialized operation and initimates to next CIPipe if connected
    ///          where required uses the connected CIDriver to access data from file system
    /// \param [in] cmd defined ioctl cmd
    /// \param [in] args IoctlReopenArgs
    /// \return A Result, contains one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    ioctl(pipeline::PipeIoctl cmd, void* args = nullptr);

    // initialize KVS
    ara::core::Result<void>
    init(bool appInitiatedRecoveryInProgress = false) noexcept;

    // KVS functions
    ara::core::Result<ara::core::Vector<ara::core::String>>
    GetAllKeys() const noexcept override;

    ara::core::Result<bool>
    KeyExists(ara::core::StringView key) const noexcept override;

    ara::core::Result<void>
    RemoveKey(ara::core::StringView key) noexcept override;

    ara::core::Result<void>
    RemoveAllKeys() noexcept override;

    ara::core::Result<void>
    SyncToStorage() noexcept override;

    ara::core::Result<void>
    DiscardPendingChanges() noexcept override;

    ara::core::Result<void>
    RemoveKeyValueStorage() noexcept;

    /// @brief Recovers as much possible of key value pairs.
    ///
    /// This method allows to recover as much key value pairs as possible when the redundancy checks fail.
    ///
    /// It will fail with kResourceBusy when the file is currently open.
    ///
    /// This method does a best-effort recovery of key value storage. After recovery, the key value storage might show
    /// outdated or initial content, or might be lost.
    ///
    /// @traceid{SWS_PER_00333}@tracestatus{valid}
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
    /// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
    ///          specific error.
    /// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
    /// PersistencyKeyValueStorageInterface configured for this Executable.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    /// @error PerErrc::kEncryptionFailed Returned if the encryption or decryption of stored data fails.
    /// @error PerErrc::kResourceBusy Returned if UpdatePersistency or ResetPersistency is currently being executed, or
    /// if ResetKeyValueStorage is currently being
    ///                               executed for the same Key-Value Storage, or a SharedHandle of the same Key-Value
    ///                               Storage is currently in use.
    /// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the added/updated
    /// values.
    /// @error PerErrc::kNotInitialized Returned if this function is called before ara::core::Initialize or after
    /// ara::core::Deinitialize.
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: KeyValueStorage_RecoverKVS_SD.puml
    /// .. uml:: KeyValueStorage_RecoverKVS.puml
    /// @endverbatim
    ara::core::Result<void>
    RecoverKeyValueStorage() noexcept;
    /// @brief Returns current disk usage of this Key Value Storage.
    ///
    /// Returns the space in bytes currently occupied by a Key-Value Storage.
    /// The returned size includes all meta data and the space used for redundancy and backups.
    /// The returned size is only accurate if no other operation on the Key-Value Storage takes place at
    /// the same time.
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
    /// @returns A Result containing the occupied space in bytes. In case of an error, it contains any of the errors defined
    ///          below, or a vendor specific error.
    ///
    /// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not
    ///          match any PersistencyKeyValueStorageInterface configured for this Executable.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    ara::core::Result<std::uint64_t>
    GetCurrentKeyValueStorageSize() const noexcept;

    // RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false)
    ara::core::Result<void> RecoverKey(ara::core::StringView) noexcept override;

    /// @brief Reset as much possible of key value pairs.
    ///
    /// Resets a key of this Key-Value Storage to its initial value.
    ///
    /// ResetKey allows to reset a single key to its initial value. If the key is currently not available in the
    /// Key-Value Storage, it is re-created. Afterwards, the key-value pair will appear in both cases as if
    /// it was newly installed from the current manifest.
    ///
    /// @param[in] key The key to be reset.
    /// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
    ///          specific error.
    /// @error PerErrc::kIllegalWriteAccess Returned if the Key-Value Storage is configured as read-only.
    /// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
    /// @error PerErrc::kIntegrityCorrupted Returned if stored data cannot be written because the structural integrity
    /// is corrupted.
    /// @error PerErrc::kEncryptionFailed Returned if the encryption or decryption of stored data fails.
    /// @error PerErrc::kInitValueNotAvailable Returned if no intitial value was configured for this key.
    /// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the restored
    /// value.
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: KeyValueStorage_ResetKey_SD.puml
    /// .. uml:: KeyValueStorage_ResetKey.puml
    /// @endverbatim
    ara::core::Result<void>
    ResetKey(ara::core::StringView key) noexcept override;

protected:
    // RULECHECKER_comment(2, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA.", false)
    ara::core::Result<ara::core::Vector<uint8_t>>
    FetchValueFromRamtable(ara::core::StringView key, uint16_t& type) const noexcept override;

    /* RULECHECKER_comment(2, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA.", false) */
    void
    SetValueToRamtable(ara::core::StringView key, const ara::core::Vector<uint8_t>& value, uint16_t& type) noexcept override;

private:
    ara::core::Result<void> error;

    /// @brief calculater object to calc crc
    std::shared_ptr<utils::CICrc> m_crcCalculator;

    /// for resource management
    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver;
    uint64_t m_fileGroupSize;

    struct KvsValue
    {
        ara::core::Vector<uint8_t> value {};
        uint16_t type {};
    };

    struct KvsMetaData
    {
        uint32_t magic {};
        uint32_t valueLength {};
        uint16_t keyLength {};
        uint16_t type {};
        uint32_t crc {};

        ara::core::Result<uint32_t>
        calcCrc(std::shared_ptr<utils::CICrc> crcCalculator) const;
    };

    // lock the map access
    mutable std::mutex m_lock;

    ara::core::Map<ara::core::String, KvsValue> m_kvsRamDb;
    std::unique_ptr<pipeline::CIPipe> m_pipe;
    config::KeyValueStorage m_kvsConfig;

    static const constexpr uint32_t headerSize = 128U;
    static const constexpr uint32_t paddingSize = 88U;

    /// KVS binary format header
    struct FileHeader
    {
        // if we have a newer compiler we could initialize in-place but until then
        // we initialize by hand
        char id[16] {};
        char version[16] {};
        uint32_t blockCount {};           ///< file size in blocks
        uint32_t crc {};
        uint8_t padding[paddingSize] {};  // padding for header
    } fileHeader;

    struct Buffer
    {
        uint8_t* memory {};      ///< pointer to the memory block
        const uint32_t size {};  ///< size of the memory block
        uint32_t cursor {};      ///< current position in the memory block
        uint32_t index {};       ///< index of the current memory block in the file
    };

    /// deserialize KVS - from file and fill the KVS map
    ara::core::Result<void>
    deserialize(bool appInitiatedRecoveryInProgress = false);

    /// deserialize KVS with Redundancy::recover - from file and fill the KVS map
    ara::core::Result<void>
    deserialize_recover();

    /// serialize KVS - from map and write to file
    ara::core::Result<void>
    serialize();

    /// @brief Restores as much possible of key value pairs.
    ///
    /// This method should recover as much as possible from a broken key value storage. It is used by
    /// "RecoverKeyValueStorage"
    ///
    /// This method does a best-effort restoration of key value storage. After recovery, the key value storage might
    /// miss some data that cannot be restored.
    ///
    /// This metthod can only be called under the condition that the call has got the control via mutex "m_lock"
    ///
    /// @returns A Result of void. In case of an error, it contains any of the errors or a vendor
    ///          specific error.
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: KeyValueStorage_RecoverKVS_SD.puml
    /// .. uml:: KeyValueStorage_RecoverKVS.puml
    /// @endverbatim
    ara::core::Result<void>
    RestoreKeyValueStorage() noexcept;

    /// @brief Convert the type and value string obtained from config::KeyValueStorage's DataElement to KvsValue type.
    /// @pre   Must be a non-array type.
    ///
    /// @param[in] configType string about the type of Value
    /// @param[in] configValue string for Value
    /// @param[in] kvsValue pointer to kvsValue data
    /// @returns A Result of void. In case of an error, it contains any of the errors or a vendor
    ///          specific error.
    static ara::core::Result<void>
    ConvertSingleDataConfigToKvsValue(ara::core::StringView configType,
                                      ara::core::StringView configValue,
                                      KvsValue& kvsValue) noexcept;

    /// @brief Convert the type and value string obtained from config::KeyValueStorage's DataElement to KvsValue type.
    /// @pre   Must be a array type.
    ///
    /// @param[in] configType string about the type of Value
    /// @param[in] configValue string for Value
    /// @param[in] kvsValue pointer to kvsValue data
    /// @returns A Result of void. In case of an error, it contains any of the errors or a vendor
    ///          specific error.
    static ara::core::Result<void>
    ConvertArrayDataConfigToKvsValue(ara::core::StringView configType,
                                     ara::core::Span<const ara::core::StringView> configValue,
                                     KvsValue& kvsValue) noexcept;

    /// @brief try to find first valid "KvsMetaData" in given block data
    ///
    /// This method should recover as much as possible from a broken key value storage. It is used by
    /// "RecoverKeyValueStorage"
    ///
    /// This method does a best-effort restoration of key value storage. After recovery, the key value storage might
    /// miss some data that cannot be restored.
    ///
    /// This metthod can only be called under the condition that the call has got the control via mutex "m_lock"
    ///
    /// @param[in] block_data pointer to block data
    /// @returns A Result of uint32_t. It holds the offset of the found "KvsMetaData" or an error code.
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: FindValidMagic_AD.puml
    /// @endverbatim
    static ara::core::Result<uint32_t>
    FindValidMagic(const uint8_t* block_data) noexcept;

    /// @brief read data element from the buffer
    ///
    /// KVS data element (meta data, key or value) is read from the buffer.
    /// Data pointer is updated with the incoming data from the pipeline
    /// If the data is split across multiple pages the buffer is updated automatically.
    ///
    /// @param[in,out] buffer page handling
    /// @param[out] data memory to store the data into
    /// @param[in] dataSize size of data in bytes
    /// @result Result error on failure, or the number of bytes read
    ara::core::Result<uint32_t>
    readData(Buffer& buffer, uint8_t* data, uint32_t dataSize) const;

    /// @brief recover data element from the buffer
    ///
    /// KVS data element (meta data, key or value) is recover from the buffer.
    /// Data pointer is updated with the incoming data from the pipeline
    /// If the data is split across multiple pages the buffer is updated automatically.
    ///
    /// @param[in,out] buffer page handling
    /// @param[out] data memory to store the data into
    /// @param[in] dataSize size of data in bytes
    /// @result Result error on failure, or the number of bytes read
    ara::core::Result<uint32_t>
    recoverData(Buffer& buffer, uint8_t* data, uint32_t dataSize) const;

    /// @brief write data element to the buffer
    ///
    /// KVS data element (meta data, key or value) is read from the data pointer and written into the buffer.
    /// If the is not enough space in the current buffer page, the buffer is written and a new page is loaded into the
    /// buffer.
    ///
    /// @param[in,out] buffer page handling
    /// @param[in] data memory to read the data from
    /// @param[in] dataSize size of data in bytes
    /// @result Result error on failure, or the number of bytes written
    ara::core::Result<uint32_t>
    writeData(Buffer& buffer, const uint8_t* data, uint32_t dataSize) const;

    /// @brief read the FileHeader from the KVS binary file
    ///
    /// Compare the obtained FileHeader with the class local FileHeader
    /// and abort if the id and version does not match.
    ///
    /// @param[in,out] buffer page handling
    /// @param[out] fh FileHeader
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    readFileHeader(Buffer& buffer, FileHeader& fh);

    /// @brief recover the FileHeader from the KVS binary file
    ///
    /// Compare the obtained FileHeader with the class local FileHeader
    /// and abort if the id and version does not match.
    ///
    /// @param[in,out] buffer page handling
    /// @param[out] fh FileHeader
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    recoverFileHeader(Buffer& buffer, FileHeader& fh);

    /// @brief write the FileHeader from the KVS binary file
    ///
    /// read the first page of the binary file and update the PageCount.
    /// The id and version strings are overwritten. The comparison was already done while reading.
    ///
    /// @param[in,out] buffer page handling
    /// @param[in,out] fh FileHeader
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    writeFileHeader(Buffer& buffer, FileHeader& fh) const;

    /// @brief Actual processing for sync to storage
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    SyncToStorageLocal() noexcept;
    /// @brief Get the serialized KVS size from temporary storage on RAM.
    /// @returns Size of serialized KVS
    uint64_t
    getSerializeSize() const noexcept;
    /// @brief Calculate the file group size from the master file size.
    /// @param[in] masterFileSize Master file size
    /// @returns File group size calculated from master file size
    uint64_t
    calculateFileGroupSize(uint64_t masterFileSize) const noexcept;
    /// @brief Set the current actual size from the file system and get size of file group without directory
    /// @returns Size of file group without directory or error code
    ara::core::Result<uint64_t>
    initFileGroupSize() noexcept;
    /// @brief As pre-processing for resource management, reserve size difference before and after update
    /// @returns Reserved id or error code
    ara::core::Result<RsvIdT>
    reserveStorage() const noexcept;
    /// @brief As post-processing for resource management, cancel reservation or update the storage size managed by resource management
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) noexcept;
    /// @brief Calculate the crc value from FileHeader.
    /// @param[in] fh FileHeader object
    /// @param[in] crcCalculator crc calculator pointer
    /// @returns crc value calculated from FileHeader
    static ara::core::Result<uint32_t>
    calcCrc(const FileHeader& fh, std::shared_ptr<utils::CICrc> crcCalculator);

    /// @brief Wrapper for PersistencyCallback::CallRecoveryReportCallback
    /// @param[in] success whether to report recovery success or failure
    /// @returns crc value calculated from FileHeader
    void
    DoRecoverCallback(const bool success) const noexcept;
};

/// @brief Ara-per header string
static constexpr const ara::core::Array<char, 16> ID_STRING { "ara-per binary:" };
/// @brief  binary version
static constexpr const ara::core::Array<char, 16> VERSION { "1.1.0" };

}  // namespace key_value_storage

#endif  // KEY_VALUE_STORAGE_KVS_IMPL_H
