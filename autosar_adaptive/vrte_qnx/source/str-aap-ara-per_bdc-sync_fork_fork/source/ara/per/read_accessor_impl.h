/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef FILE_STORAGE_READ_ACCESSOR_IMPL_H
#define FILE_STORAGE_READ_ACCESSOR_IMPL_H

#include "config/file_storage.h"
#include "file_storage/file_lock.h"
#include "file_storage/file_state_info.h"
#include "pipeline/pipe_factory.h"
#include "utils/common.h"
#include "utils/global_constants.h"
#include "utils/pmr.h"

#include <ara/per/read_accessor.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

#include <fstream>
#include <memory>
#include <string>

namespace ara
{
namespace per
{

/**
 * @brief The ReadAccessorImpl class
 */
class ReadAccessorImpl : public ReadAccessor
{
public:
    ReadAccessorImpl() = default;
    ~ReadAccessorImpl() override;
    ara::core::Result<void>
    Init(const utils::pmr::String& filePath,
         const utils::ExtnOpenMode& openMode,
         const config::FileStorage& fsConfig,
         std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
         CheckValidity checkValidity,
         bool isAlreadyLocked = false);

    ara::core::Result<char>
    PeekChar() const noexcept override;

    ara::core::Result<ara::core::Byte>
    PeekByte() const noexcept override;

    ara::core::Result<char>
    GetChar() noexcept override;

    ara::core::Result<ara::core::Byte>
    GetByte() noexcept override;

    /**
     * @brief Reads all remaining characters into a String, starting from the current position.
     *
     * The current position is set to the end of the file.
     *
     * In case of an error, the current position is not changed.
     *
     * @traceid{SWS_PER_00420}@tracestatus{valid}
     * @uptrace{RS_PER_00001}
     * @uptrace{RS_PER_00004}
     * @uptrace{RS_AP_00119}
     * @uptrace{RS_AP_00120}
     * @uptrace{RS_AP_00121}
     * @uptrace{RS_AP_00127}
     * @uptrace{RS_AP_00132}
     * @threadsafety{no}
     * @returns A Result containing a String. In case of an error, it contains any of the errors defined below, or a
     * vendor specific error.
     * @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
     * @error PerErrc::kValidationFailed Returned if the validity of stored data cannot be ensured.
     * @error PerErrc::kEncryptionFailed Returned if the decryption of stored data fails.
     * @error PerErrc::kIsEof Returned if the current position is at the end of the file or if the file is empty.
     * @verbatim embed:rst:leading-asterisk
     *   .. uml:: ReadAccessorImpl_Read_SD.puml
     *  @endverbatim
     */
    ara::core::Result<ara::core::String>
    ReadText() noexcept override;

    ara::core::Result<ara::core::String>
    ReadText(uint64_t n) noexcept override;

    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary() noexcept override;

    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary(uint64_t n) noexcept override;

    /**
     * @brief recovers a block of data of a given size.
     */
    ara::core::Result<ara::core::String>
    RecoverData() const noexcept;

    /** @brief Reads a complete line of characters into a String, advancing the current position accordingly.
     *
     * The end of the line is demarcated by the delimiter, or by "\\n" (ASCII 0x10) if that parameter is omitted.
     * The delimiter itself is not included in the returned String.
     *
     * If the end of the file is reached, the remaining characters are returned and the current position is set to
     * the end of the file.
     *
     * In case of an error, the current position is not changed.
     * @param[in] delimiter The character that is used as delimiter.
     * @returns A Result containing a String. In case of an error, it contains any of the errors defined below, or a
     *          vendor specific error.
     * @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
     * @error PerErrc::kIsEof Returned if the current position is at the end of the file
        or if the file is empty.
     */
    ara::core::Result<ara::core::String>
    ReadLine(const char delimiter) noexcept override;

    uint64_t
    GetPosition() const noexcept override;
    /**
     *  @brief Set the position in byte in the file from start
     */
    ara::core::Result<void>
    SetPosition(uint64_t position) noexcept override;

    /**
     *  @brief Set the position in byte in the file in relation to the current position
     */
    ara::core::Result<uint64_t>
    MovePosition(ara::per::Origin origin, int64_t offset) noexcept override;

    /**
     *  @brief end of file reached
     */
    bool
    IsEof() const noexcept override;

    uint64_t
    GetSize() const noexcept override;

private:
    /**
     *  @brief Execute the Callback by changing the argument according to the result of the Read process received in the
     * argument
     *  @param[in] result Read processing result
     */
    ara::core::pmr::safe_memory_resource m_pipe_mem { utils::GlobalConstants::PAGE_SIZE * 120U };
    ara::core::pmr::polymorphic_allocator<void> m_pipe_alloc { &m_pipe_mem };
    void
    DoRecoverCallback(bool result) const;

    std::unique_ptr<pipeline::CBlk2Io> m_pipe {};
    utils::pmr::String m_filePath { GLOBAL_MEM::get().get_memory_resource() };  // hold the storage location of the file
    utils::pmr::String m_portName { GLOBAL_MEM::get().get_memory_resource() };
    std::shared_ptr<file_storage::FileStateInfo> m_fileStateInfo { nullptr };
    mutable bool m_fileSyncRequired { false };
};

}  // namespace per
}  // namespace ara

#endif  // FILE_STORAGE_READ_ACCESSOR_IMPL_H
