/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "read_write_accessor_impl.h"

#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"

#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/recovery.h>
#include <ara/core/pmr/memory_resource.h>


#include <fcntl.h>
#include <unistd.h>

#include <cstdint>

namespace ara
{
namespace per
{

using ara::core::Result;
using ara::per::PerErrc;
using ara::per::PersistencyCallback;

using config::RedundancyHandling;

using file_storage::acquireFileNameLock;
using file_storage::releaseFileNameLock;
using utils::ExtnOpenMode;

using utils::CheckedArithmetic;
using utils::FileSystemHelper;
using utils::PerElementHelper;

// RULECHECKER_comment(4, 8, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(3, 8, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(2, 8, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
/* RULECHECKER_comment(1, 8, check_max_parameters, "Required by current design.", false) */
/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
ara::core::Result<void>
ReadWriteAccessorImpl::Init(const utils::pmr::String& filePath,
                            const ExtnOpenMode& openMode,
                            const config::FileStorage& fsConfig,
                            std::shared_ptr<resource_management::SizeObserver> sizeObserver,
                            std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                            CheckValidity checkValidity,
                            bool isAlreadyLocked)
{
    CHRONO_MEASUREMENT;
    m_filePath = filePath;
    mOpenMode = openMode;
    m_portName = fsConfig.name();
    mSizeObserver = sizeObserver;
    m_fileStateInfo = fileStateInfo;
    m_checkValidity = checkValidity;

    // check whether the requested file is already opened for any of the file operation,if so then
    // return resource busy error
    if (!isAlreadyLocked && !acquireFileNameLock(m_filePath))
    {
        ARA_PER_LOG_ERROR() << "Resource Busy - " << filePath;
        return Result<void>::FromError(PerErrc::kResourceBusy);  // Resource is already opened
    }

    // setup redundant files
    auto mnOpt { fsConfig.redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgM { 0U };
    if (mnOpt.has_value())
    {
        auto mn { *mnOpt->asMOutOfN() };
        m_cfgN = mn.november();
        cfgM = mn.mike();
    }
    m_isCrcConfigured = fsConfig.redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC).has_value();

    // check if file already exists. File installation is done elsewhere, but if this is the first call on a file that
    // was not configured in the manifest and has not been created before, we need to install it here.
    if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(m_filePath.c_str()))
    {
        // utils::PerElementHelper::setup() creates the file directory and empty redundant/crc files if needed
        // We need to reserve the space for the file group before creating the file. Because all of the files
        // will be empty, the size of the file group will be the size of the directory.

        // Storage space is reserved after the file is created, so we can confirm it immediately after reserving
        auto rsvResult { mSizeObserver->reserveStorage(static_cast<int64_t>(utils::GlobalConstants::DIR_METADATA_SIZE)) };
        if (!rsvResult)
        {
            releaseFileNameLock(m_filePath);
            return Result<void>::FromError(rsvResult.Error());
        }
        auto cfResult { mSizeObserver->confirmStorage(rsvResult.Value()) };
        if (!cfResult)
        {
            releaseFileNameLock(m_filePath);
            return Result<void>::FromError(cfResult.Error());
        }

        // create file setup if it doesn't exists
        if (!utils::PerElementHelper::setup(m_filePath, static_cast<unsigned int>(m_cfgN), m_isCrcConfigured))
        {
            releaseFileNameLock(m_filePath);
            ARA_PER_LOG_ERROR() << "Setup failed for file : " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // The file was set up correctly, add it to the file state info list
        m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kByApplication);
    }

    if (checkValidity == CheckValidity::ENABLE)
    {
        // physically verify the File based on configuration
        if (!utils::PerElementHelper::verify(
                m_filePath, static_cast<unsigned int>(cfgM), static_cast<unsigned int>(m_cfgN), m_isCrcConfigured))
        {
            releaseFileNameLock(m_filePath);
            ARA_PER_LOG_ERROR() << "Integrity failed for file: " << filePath;
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }
    }

    // Set the current actual size of file group from the file system and get containts size
    uint64_t contentsSize;
    {
        auto result { initFileGroupSize() };
        if (!result)
        {
            releaseFileNameLock(m_filePath);
            return Result<void>::FromError(result.Error());
        }
        contentsSize = result.Value();
    }

    // Reserve initial file group size
    Result<RsvIdT> rsvResult { Result<RsvIdT>::FromError(PerErrc::kExtInternal) };
    {
        int64_t diffSize { 0 };
        if ((mOpenMode & ExtnOpenMode::kTruncate) == ExtnOpenMode::kTruncate)
        {
            diffSize = -(static_cast<int64_t>(contentsSize));
        }
        rsvResult = mSizeObserver->reserveStorage(diffSize);
        if (!rsvResult)
        {
            releaseFileNameLock(m_filePath);
            return Result<void>::FromError(rsvResult.Error());
        }
    }

    // create FileStorage Pipe
    m_pipe = pipeline::PipeFactory::createFsPipe(filePath, openMode, fsConfig, m_pipe_alloc);
    if (m_pipe == nullptr)
    {
        // pipeline is not initialized
        ARA_PER_LOG_ERROR() << "Creation of FS pipe failed " << filePath;
        releaseFileNameLock(m_filePath);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Confirm initial file group size
    {
        auto cfResult { mSizeObserver->confirmStorage(rsvResult.Value()) };
        if (!cfResult)
        {
            // releaseFileNameLock() is processed at destructor
            return Result<void>::FromError(cfResult.Error());
        }
        mFileGroupSize += static_cast<uint64_t>(cfResult.Value());
    }

    // Set Position Info
    mNowPosition = m_pipe->GetPosition();

    // WORKAROUND for MovePosition
    auto masterFilePath { m_filePath };
    masterFilePath += utils::PerElementHelper::fileSep;
    masterFilePath += utils::PerElementHelper::masterFileName;

    auto mvResult { FileSystemHelper::getFileSize(masterFilePath.c_str()) };
    if (!mvResult)
    {
        ARA_PER_LOG_ERROR() << "getFileSize failed " << filePath;
        // releaseFileNameLock() is processed at destructor
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    mEndPosition = mvResult.Value();
    // WORKAROUND for MovePosition

    // If openMode is kAtTheEnd or kAppend, call MovePosition to move the position accordingly
    if (static_cast<bool>(openMode & ExtnOpenMode::kAtTheEnd))
    {
        if (!m_pipe->MovePosition(ara::per::Origin::kEnd, 0))
        {
            ARA_PER_LOG_ERROR() << "OpenMode kAtTheEnd failed " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    // Added to ensure first block is always loaded before any read occurs.
    if ((0U < mEndPosition) && (!static_cast<bool>(openMode & ExtnOpenMode::kAppend)))
    {
        auto getRes { GetChar() };
        if (!getRes)
        {
            if (getRes.Error() != PerErrc::kIsEof)
            {
                if (getRes.Error() == PerErrc::kValidationFailed)
                {
                    m_validationErrorOnInit = true;
                    ARA_PER_LOG_ERROR() << "kValidation failure on file: " << filePath;
                    return Result<void>::FromError(PerErrc::kValidationFailed);
                }
                else
                {
                    ARA_PER_LOG_ERROR() << "Failed " << filePath;
                    return Result<void>::FromError(PerErrc::kExtInternal);
                }
            }
        }
        else
        {
            if (!MovePosition(ara::per::Origin::kBeginning, 0))
            {
                ARA_PER_LOG_ERROR() << "Failed " << filePath;
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
    }

    return Result<void>::FromValue();  // pipeline is initialized with valid object
}

ReadWriteAccessorImpl::~ReadWriteAccessorImpl()
{
    // if the pipeline is successfully initialized then the corresponding file name entry will be made
    // in the lock list. if not,then there is no need of release the file as it's filePath already
    // not exist in the lock list
    if (m_pipe != nullptr)
    {
        if (m_fileSyncRequired)
        {
            static_cast<void>(SyncToFileLocal());  // nothing to switch here, depending on what SyncToFile() returns
            m_fileSyncRequired = false;
        }

        m_pipe.reset();
        releaseFileNameLock(m_filePath);
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::WriteText(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with " << s;

    // return kExtInternal if pipeline is not initialized
    auto retVal { ara::core::Result<void>::FromError(PerErrc::kExtInternal) };
    auto rsvResult { Result<RsvIdT>::FromError(PerErrc::kExtInternal) };
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        // Calculate what the file size would be after the new text is written to file
        Result<uint64_t> calculateResult { calculateMasterFileSize(static_cast<uint64_t>(s.size())) };
        if (!calculateResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "Calculate master file size failed";
            return Result<void>::FromError(calculateResult.Error());
        }
        auto masterFileSize { calculateResult.Value() };
        if (masterFileSize != mEndPosition)
        {
            // Pre-processing for resource management
            rsvResult = reserveStorage(masterFileSize);
            if (!rsvResult)
            {
                ARA_PER_LOG_ERROR() << "Pre-processing for resource management failed";
                return Result<void>::FromError(rsvResult.Error());
            }
        }

        retVal = m_pipe->WriteText(s);
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
        }
        else
        {
            // WORKAROUND for Position
            mNowPosition = mNextPos;

            m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kByApplication);
            m_fileSyncRequired = true;
        }

        // Post-processing of resource management
        if (masterFileSize != mEndPosition)
        {
            auto result { confirmReservedStorage(rsvResult.Value(), retVal) };
            if (!result)
            {
                m_fileSyncRequired = false;
                return Result<void>::FromError(result.Error());
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }

    return retVal;
}

/// @param[in] b A Span of Byte containing the bytes to be written.
/// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
/// specific error.
ara::core::Result<void>
ReadWriteAccessorImpl::WriteBinary(ara::core::Span<const ara::core::Byte> b) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with " << b.size() << "bytes";

    // return kExtInternal if pipeline is not initialized
    auto retVal { ara::core::Result<void>::FromError(PerErrc::kExtInternal) };
    auto rsvResult { Result<RsvIdT>::FromError(PerErrc::kExtInternal) };
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        // Calculate what the file size would be after the new text is written to file
        Result<uint64_t> calculateResult { calculateMasterFileSize(static_cast<uint64_t>(b.size())) };
        if (!calculateResult.HasValue())
        {
            return Result<void>::FromError(calculateResult.Error());
        }
        auto masterFileSize { calculateResult.Value() };
        if (masterFileSize != mEndPosition)
        {
            // Pre-processing for resource management
            rsvResult = reserveStorage(masterFileSize);
            if (!rsvResult)
            {
                return Result<void>::FromError(rsvResult.Error());
            }
        }

        retVal = m_pipe->WriteBinary(b);
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
        }
        else
        {
            // WORKAROUND for Position
            mNowPosition = mNextPos;

            m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kByApplication);
            m_fileSyncRequired = true;
        }

        // Post-processing of resource management
        if (masterFileSize != mEndPosition)
        {
            auto result { confirmReservedStorage(rsvResult.Value(), retVal) };
            if (!result)
            {
                m_fileSyncRequired = false;
                return Result<void>::FromError(result.Error());
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed)";
    }
    return retVal;
}

ReadWriteAccessor&
ReadWriteAccessorImpl::operator<<(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << s;

    WriteText(s);
    return *this;
}

ara::core::Result<void>
ReadWriteAccessorImpl::SyncToFile() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";

    if (m_fileSyncRequired)
    {
        auto retVal = SyncToFileLocal();
        if (retVal)
        {
            m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kByApplication);
            m_fileSyncRequired = false;
        }

        return retVal;
    }
    else
    {
        return Result<void>::FromValue();
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::SyncToFileLocal() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        auto result { m_pipe->SyncToFileImpl(m_checkValidity) };
        if (result)
        {
            auto flagres { m_pipe->clearRecoveredFlag() };
            if (!flagres)
            {
                return Result<void>::FromError(flagres.Error());
            }
        }
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        return ara::core::Result<void>::FromError(PerErrc::kIntegrityCorrupted);
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::SetFileSize(uint64_t size) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << size;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->SetFileSize(size);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        return ara::core::Result<void>::FromError(PerErrc::kFileNotFound);
    }
}

ara::core::Result<char>
ReadWriteAccessorImpl::PeekChar() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result { m_pipe->PeekChar() };
        bool res { true };
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadWriteAccessorImpl::PeekByte() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result { m_pipe->PeekByte() };
        bool res { true };
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<char>
ReadWriteAccessorImpl::GetChar() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result { m_pipe->GetChar() };
        bool res { true };
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadWriteAccessorImpl::GetByte() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result { m_pipe->GetByte() };
        bool res { true };
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadText() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

    // check for validation error
    if (m_validationErrorOnInit)
    {
        ARA_PER_LOG_ERROR() << "Validation error during initialization";
        return Result<ara::core::String>::FromError(PerErrc::kValidationFailed);
    }
    else if ((0U < mEndPosition) && (!static_cast<bool>(mOpenMode & ExtnOpenMode::kAppend)))
    {
        auto getRes { GetChar() };
        if (!getRes)
        {
            if (getRes.Error() == PerErrc::kValidationFailed)
            {
                ARA_PER_LOG_ERROR() << "Error:" << getRes.Error().Value();
                return Result<ara::core::String>::FromError(PerErrc::kValidationFailed);
            }
        }
        else
        {
            if (!MovePosition(ara::per::Origin::kCurrent,  -1))
            {
                ARA_PER_LOG_ERROR() << "MovePosition() back to 0 after GetChar() failed";
                return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
            }
        }
    }

    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };

    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadText();
        bool res { true };
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadText(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << n;
    utils::AbortIfPersistencyNotInitialized();

    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadText(n);
        bool res { true };
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadWriteAccessorImpl::ReadBinary() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

    // check for validation error
    if (m_validationErrorOnInit)
    {
        ARA_PER_LOG_ERROR() << "Validation error during initialization";
        return Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed);
    }
    else if ((0U < mEndPosition) && (!static_cast<bool>(mOpenMode & ExtnOpenMode::kAppend)))
    {
        auto getRes { GetByte() };
        if (!getRes)
        {
            if (getRes.Error() == PerErrc::kValidationFailed)
            {
                ARA_PER_LOG_ERROR() << "Error:" << getRes.Error().Value();
                return Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed);
            }
        }
        else
        {
            if (!MovePosition(ara::per::Origin::kCurrent,  -1))
            {
                ARA_PER_LOG_ERROR() << "MovePosition() back to 0 after GetChar() failed";
                return Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal);
            }
        }
    }

    auto retVal { ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal) };
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadBinary();
        bool res { true };
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadWriteAccessorImpl::ReadBinary(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << n;
    utils::AbortIfPersistencyNotInitialized();

    auto retVal { ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal) };
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadBinary(n);
        bool res { true };
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadLine(const char delimiter) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << delimiter;
    utils::AbortIfPersistencyNotInitialized();

    // return PerErrc::kExtInternal if pipeline is not initialized
    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadLine(delimiter);
        bool res { true };
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed)";
    }
    return retVal;
}

uint64_t
ReadWriteAccessorImpl::GetPosition() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetPosition();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        return 0U;
    }
}

/// Set the position in byte in the file from start
ara::core::Result<void>
ReadWriteAccessorImpl::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << position;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result { m_pipe->SetPosition(position) };
        if (result)
        {
            mNowPosition = position;
        }
        return result;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed)";
        return Result<void>::FromError(PerErrc::kInvalidPosition);
    }
}

/// Set the position in byte in the file in relation to the current position
ara::core::Result<uint64_t>
ReadWriteAccessorImpl::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << static_cast<std::uint32_t>(origin) << "," << offset;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        if (origin == ara::per::Origin::kEnd)
        {
            // Get the end position for the file by checking the size of the master file
            const utils::pmr::String masterFilePath { m_filePath + utils::PerElementHelper::fileSep +
                                                      utils::PerElementHelper::masterFileName };
            auto getFileSizeRes { FileSystemHelper::getFileSize(masterFilePath.c_str()) };
            if (!getFileSizeRes)
            {
                ARA_PER_LOG_ERROR() << "getFileSize failed " << m_filePath;
                return Result<uint64_t>::FromError(PerErrc::kExtInternal);
            }

            offset += static_cast<int64_t>(getFileSizeRes.Value());

            auto result { m_pipe->MovePosition(ara::per::Origin::kBeginning, offset) };
            if (result)
            {
                mNowPosition = result.Value();
            }
            return result;
        }
        else
        {
            auto result { m_pipe->MovePosition(origin, offset) };
            if (result)
            {
                mNowPosition = result.Value();
            }
            return result;
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
        return Result<uint64_t>::FromError(PerErrc::kInvalidPosition);
    }
}

/// end of file reached
bool
ReadWriteAccessorImpl::IsEof() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->IsEof();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";

        // returns true as pipeline is not initialized
        return true;
    }
}

uint64_t
ReadWriteAccessorImpl::GetSize() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetSize();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";

        // returns zero as pipeline is not initialized
        return 0U;
    }
}

void
ReadWriteAccessorImpl::DoRecoverCallback(bool result) const
{
    CHRONO_MEASUREMENT;
    ara::core::InstanceSpecifier fsPort { ara::core::InstanceSpecifier(ara::core::StringView(m_portName.c_str())) };
    ara::core::Vector<ara::core::String> reportedElements {};
    ara::core::Vector<std::uint8_t> reportedInstances {};

    ara::core::String file_path;
    try
    {
        file_path = m_filePath;
    }
    catch (std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(m_filePath.size(), "ara::core::String");
        return;
    }

    reportedElements.push_back(file_path);
    if (!result)
    {
        PersistencyCallback::CallRecoveryReportCallback(
            fsPort, ara::per::RecoveryReportKind::kFileRecoveryFailed, reportedElements, reportedInstances);
    }
    else if (m_pipe->getRecoveredFlag().Value())
    {
        // The actual file recovery happens when SyncToFile() is next called (either by application or in the destructor).
        // If any other file state info happens between then and now, it will overwrite the kRecover event as expected.
        m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kRecover);

        if (!m_pipe->clearRecoveredFlag())
        {
            ARA_PER_LOG_ERROR() << "Failed to clear Recover flag.";
        }
        PersistencyCallback::CallRecoveryReportCallback(
            fsPort, ara::per::RecoveryReportKind::kFileRecovered, reportedElements, reportedInstances);
    }
    m_fileSyncRequired = true;
}

ara::core::Result<uint64_t>
ReadWriteAccessorImpl::calculateMasterFileSize(uint64_t writeSize) noexcept
{
    CHRONO_MEASUREMENT;

    Result<uint64_t> result { utils::CheckedArithmetic<uint64_t>::add(mNowPosition, writeSize) };
    if (!result.HasValue())
    {
        return Result<uint64_t>::FromError(result.Error());
    }

    mNextPos = result.Value();
    uint64_t size { 0U };
    if ((mOpenMode & ExtnOpenMode::kAppend) == ExtnOpenMode::kAppend)
    {
        result = utils::CheckedArithmetic<uint64_t>::add(mEndPosition, writeSize);
        if (!result.HasValue())
        {
            return Result<uint64_t>::FromError(result.Error());
        }
        size = result.Value();
    }
    else
    {
        uint64_t newEnd { mNextPos };
        size = (newEnd > mEndPosition) ? newEnd : mEndPosition;
    }
    return Result<uint64_t>::FromValue(size);
}

ara::core::Result<uint64_t>
ReadWriteAccessorImpl::initFileGroupSize() noexcept
{
    CHRONO_MEASUREMENT;
    // get size of file group with top directory
    auto result { FileSystemHelper::getOccupiedSize(m_filePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!result)
    {
        return Result<uint64_t>::FromError(result.Error());
    }
    uint64_t fgSize { result.Value() };
    // get size of file group with top directory
    auto resultSingleObj { FileSystemHelper::getOccupiedSizeSingleObject(m_filePath.c_str()) };
    if (!resultSingleObj)
    {
        return Result<uint64_t>::FromError(resultSingleObj.Error());
    }
    uint64_t dirSize { resultSingleObj.Value() };
    // set size of file group
    mFileGroupSize = fgSize - dirSize;
    mDirectorySize = dirSize;

    return Result<uint64_t>::FromValue(mFileGroupSize);
}

ara::core::Result<RsvIdT>
ReadWriteAccessorImpl::reserveStorage(uint64_t masterFileSize) const noexcept
{
    CHRONO_MEASUREMENT;
    // Calculate file group size after update
    auto fileGroupSizeResult { utils::FileSystemHelper::getTotalFileGroupSize(masterFileSize, m_cfgN, m_isCrcConfigured) };
    if (!fileGroupSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "fileGroupSizeResult calculate error";
        return Result<RsvIdT>::FromError(fileGroupSizeResult.Error());
    }

    // Calculate the size difference and reserve that size
    auto deltaSizeResult { utils::CheckedArithmetic<uint64_t>::sub(fileGroupSizeResult.Value(), mFileGroupSize) };
    if (!deltaSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "deltaSizeResult sub over flow";
        return Result<RsvIdT>::FromError(deltaSizeResult.Error());
    }

    auto rsvResult { mSizeObserver->reserveStorage(static_cast<RsvSizeT>(deltaSizeResult.Value())) };
    if (!rsvResult)
    {
        ARA_PER_LOG_ERROR() << "Failed to reserve storage for " << m_filePath;
        return Result<RsvIdT>::FromError(rsvResult.Error());
    }

    return rsvResult.Value();
}

ara::core::Result<void>
ReadWriteAccessorImpl::confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) noexcept
{
    CHRONO_MEASUREMENT;
    if (!success)
    {
        static_cast<void>(mSizeObserver->cancelStorage(rsvid));
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result { mSizeObserver->confirmStorage(rsvid) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "Failed to confirm reserved storage for " << m_filePath;
            return Result<void>::FromError(result.Error());
        }
        if (result.Value() < 0)
        {
            ARA_PER_LOG_ERROR() << "Failed to confirm reserved storage for " << m_filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
        uint64_t confirmResultValue { static_cast<uint64_t>(result.Value()) };
        Result<uint64_t> calculateResult { utils::CheckedArithmetic<uint64_t>::add(mFileGroupSize, confirmResultValue) };
        if (!calculateResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "Failed to confirm reserved storage for " << m_filePath;
            return Result<void>::FromError(calculateResult.Error());
        }
        mFileGroupSize = calculateResult.Value();
        // WORKAROUND for Position
        mEndPosition = mNextPos;
    }
    return Result<void>::FromValue();
}

}  // namespace per
}  // namespace ara
