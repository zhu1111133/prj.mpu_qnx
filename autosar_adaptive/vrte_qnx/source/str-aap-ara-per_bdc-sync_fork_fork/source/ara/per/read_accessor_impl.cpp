/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "read_accessor_impl.h"

#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"

#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/recovery.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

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

using utils::FileSystemHelper;
using utils::PerElementHelper;

/* RULECHECKER_comment(1, 7, check_max_parameters, "Required by current design.", false) */
/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
ara::core::Result<void>
ReadAccessorImpl::Init(const utils::pmr::String& filePath,
                       const ExtnOpenMode& openMode,
                       const config::FileStorage& fsConfig,
                       std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                       CheckValidity checkValidity,
                       bool isAlreadyLocked)
{
    CHRONO_MEASUREMENT;
    m_filePath = filePath;
    m_portName = fsConfig.name();
    m_fileStateInfo = fileStateInfo;

    // check whether requested file is opened for any of the file operation,if so then return
    // resource busy error
    if (!isAlreadyLocked && !acquireFileNameLock(m_filePath))
    {
        ARA_PER_LOG_ERROR() << "Resource Busy - " << filePath;
        return Result<void>::FromError(PerErrc::kResourceBusy);  // crc validation becomes fail
    }

    // setup redundant files
    auto mnOpt { fsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgN { 0U };
    std::uint32_t cfgM { 0U };
    if (mnOpt.has_value())
    {
        auto mn { *mnOpt->asMOutOfN() };
        cfgN = mn.november();
        cfgM = mn.mike();
    }
    bool isCrcConfigured { fsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value() };

    if (checkValidity == CheckValidity::ENABLE)
    {
        if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(filePath.c_str()))
        {
            // for only FileRead,file creation is not possible if the file does not exist
            releaseFileNameLock(m_filePath);
            ARA_PER_LOG_ERROR() << "File Not exist for ReadOnly operation";
            return Result<void>::FromError(PerErrc::kFileNotFound);
        }

        // physically verify the File based on configuration
        if (!utils::PerElementHelper::verify(
                m_filePath, static_cast<unsigned int>(cfgM), static_cast<unsigned int>(cfgN), isCrcConfigured))
        {
            releaseFileNameLock(m_filePath);
            ARA_PER_LOG_ERROR() << "Integrity failed for file: " << filePath;
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }
    }

    // create FileStorage Pipe
    m_pipe = pipeline::PipeFactory::createFsPipe(m_filePath, openMode, fsConfig, m_pipe_alloc);
    // read mode will not create the new file if the file is not existing
    if (m_pipe == nullptr)
    {
        releaseFileNameLock(m_filePath);
        return Result<void>::FromError(PerErrc::kExtInternal);  // implementation specific error
    }

    // If openMode is kAtTheEnd or kAppend, call MovePosition to move the position accordingly
    if (static_cast<bool>(openMode & ExtnOpenMode::kAtTheEnd))
    {
        if (!m_pipe->MovePosition(ara::per::Origin::kEnd, 0))
        {
            ARA_PER_LOG_ERROR() << "OpenMode kAtTheEnd failed " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (checkValidity == CheckValidity::ENABLE)
    {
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
        uint64_t endPosition = mvResult.Value();

        // Added to ensure first block is always loaded before any read occurs.
        if ((0U < endPosition) && (!static_cast<bool>(openMode & ExtnOpenMode::kAppend)))
        {
            auto getRes { GetChar() };
            if (!getRes)
            {
                if (getRes.Error() != PerErrc::kIsEof)
                {
                    if (getRes.Error() == PerErrc::kValidationFailed)
                    {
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
    }

    // recreate FileStorage Pipe because in the previous instance GetChar() created a file cache
    m_pipe = pipeline::PipeFactory::createFsPipe(m_filePath, openMode, fsConfig, m_pipe_alloc);

    // read mode will not create the new file if the file is not existing
    if (m_pipe == nullptr)
    {
        releaseFileNameLock(m_filePath);
        return Result<void>::FromError(PerErrc::kExtInternal);  // implementation specific error
    }

    // If openMode is kAtTheEnd or kAppend, call MovePosition to move the position accordingly
    if (static_cast<bool>(openMode & ExtnOpenMode::kAtTheEnd))
    {
        if (!m_pipe->MovePosition(ara::per::Origin::kEnd, 0))
        {
            ARA_PER_LOG_ERROR() << "OpenMode kAtTheEnd failed " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return Result<void>::FromValue();  // pipeline is initialized with valid object
}

ReadAccessorImpl::~ReadAccessorImpl()
{
    // if the pipeline is successfully initialized then the corresponding file name entry will be made
    // in the lock list. if not,then there is no need of release the file as it's filePath already
    // not exist in the lock list
    if (m_pipe != nullptr)
    {
        if (m_fileSyncRequired)
        {
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
            ExtnOpenMode openMode { ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn };

            // Reopen the file in read mode to sync the file to physical storage
            m_pipe->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);

            static_cast<void>(m_pipe->SyncToFileImpl(CheckValidity::ENABLE));
            m_pipe->clearRecoveredFlag();
            m_fileSyncRequired = false;
        }

        m_pipe.reset();
        releaseFileNameLock(m_filePath);
    }
}

ara::core::Result<char>
ReadAccessorImpl::PeekChar() const noexcept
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
ReadAccessorImpl::PeekByte() const noexcept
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
ReadAccessorImpl::GetChar() noexcept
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
ReadAccessorImpl::GetByte() noexcept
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
ReadAccessorImpl::ReadText() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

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
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed)";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadAccessorImpl::ReadText(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << n;

    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };
    utils::AbortIfPersistencyNotInitialized();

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

ara::core::Result<ara::core::String>
ReadAccessorImpl::RecoverData() const noexcept
{
    CHRONO_MEASUREMENT;
    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->RecoverData();
        if (!retVal)
        {
            ARA_PER_LOG_ERROR() << "Error:" << retVal.Error().Value();  // log the error
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadAccessorImpl::ReadBinary() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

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
ReadAccessorImpl::ReadBinary(uint64_t n) noexcept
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
ReadAccessorImpl::ReadLine(const char delimiter) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << delimiter;

    // return PerErrc::kExtInternal if pipeline is not initialized
    auto retVal { ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal) };
    utils::AbortIfPersistencyNotInitialized();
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
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed";
    }
    return retVal;
}

uint64_t
ReadAccessorImpl::GetPosition() const noexcept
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
ReadAccessorImpl::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << position;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->SetPosition(position);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Pipeline initialization failed)";
        return Result<void>::FromError(PerErrc::kInvalidPosition);
    }
}

/// Set the position in byte in the file in relation to the current position
ara::core::Result<uint64_t>
ReadAccessorImpl::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << static_cast<std::uint32_t>(origin) << "," << offset;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        if (origin == ara::per::Origin::kEnd)
        {
            // Get the end position for the file by checking the size of the master file
            const utils::pmr::String masterFileName { m_filePath + utils::PerElementHelper::fileSep +
                                                     utils::PerElementHelper::masterFileName};
            auto getFileSizeRes { FileSystemHelper::getFileSize(masterFileName.c_str()) };
            if (!getFileSizeRes)
            {
                ARA_PER_LOG_ERROR() << "getFileSize failed " << m_filePath;
                return Result<uint64_t>::FromError(PerErrc::kExtInternal);
            }

            offset += static_cast<int64_t>(getFileSizeRes.Value());

            return m_pipe->MovePosition(ara::per::Origin::kBeginning, offset);
        }
        else
        {
            return m_pipe->MovePosition(origin, offset);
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
ReadAccessorImpl::IsEof() const noexcept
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
        return true;
    }
}

uint64_t
ReadAccessorImpl::GetSize() const noexcept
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

        // returns zero as m_pipe is not initialized
        return 0U;
    }
}

void
ReadAccessorImpl::DoRecoverCallback(const bool result) const
{
    CHRONO_MEASUREMENT;
    ara::core::InstanceSpecifier fsPort { ara::core::InstanceSpecifier(ara::core::StringView(m_portName.c_str())) };
    ara::core::Vector<ara::core::String> reportedElements {};
    ara::core::Vector<std::uint8_t> reportedInstances {};

    ara::core::String file_path;
    try{
        file_path = m_filePath;
    }
    catch (std::bad_alloc&) {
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
        // The actual file recovery happens when we sync to physical storage in the destructor. We can write the
        // kRecover event into physical storage in preparation for that.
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

}  // namespace per
}  // namespace ara
