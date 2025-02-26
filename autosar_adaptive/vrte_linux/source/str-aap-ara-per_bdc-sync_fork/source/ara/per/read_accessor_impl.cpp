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
using pipeline::ExtnOpenMode;

using utils::FileSystemHelper;
using utils::Log;
using utils::PerElementHelper;

ara::core::Result<void>
ReadAccessorImpl::Init(const ara::core::String& filePath,
                       const ExtnOpenMode& openMode,
                       const config::FileStorage& fsConfig,
                       bool isAlreadyLocked,
                       bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    m_filePath = filePath;
    m_portName = fsConfig.name();
    ara::core::String cipherparams = "";
    // check whether requested file is opened for any of the file operation,if so then return
    // resource busy error
    if (!isAlreadyLocked && !acquireFileNameLock(filePath))
    {
        Log.LogError() << "ReadAccessorImpl::Init: Resource Busy - " << filePath;
        return Result<void>::FromError(PerErrc::kResourceBusy);  // crc validation becomes fail
    }

    if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(filePath.c_str()))
    {
        // for only FileRead,file creation is not possible if the file does not exist
        releaseFileNameLock(filePath);
        Log.LogError() << "ReadAccessorImpl::Init : File Not exist for ReadOnly operation";
        return Result<void>::FromError(PerErrc::kFileNotFound);
    }

    // setup redundant files
    auto mnOpt = fsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N);
    std::uint32_t cfgN = 0U;
    std::uint32_t cfgM = 0U;
    if (mnOpt.has_value())
    {
        auto mn = *mnOpt->asMOutOfN();
        cfgN = mn.november();
        cfgM = mn.mike();
    }
    bool isCrcConfigured = fsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value();

    // physically verify the File based on configuration
    if (!appInitiatedRecoveryInProgress)
    {
        if (!utils::PerElementHelper::verify(
                filePath, static_cast<unsigned int>(cfgM), static_cast<unsigned int>(cfgN), isCrcConfigured))
        {
            releaseFileNameLock(filePath);
            Log.LogError() << "ReadAccessorImpl::Init - Integrity failed for file: " << filePath;
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }
    }

    // create FileStorage Pipe
    m_pipe = pipeline::PipeFactory::createFsPipe(filePath, openMode, fsConfig);
    // read mode will not create the new file if the file is not existing
    if (m_pipe == nullptr)
    {
        releaseFileNameLock(filePath);
        return Result<void>::FromError(PerErrc::kExtInternal);  // implementation specific
                                                                // error
    }

    // If openMode is kAtTheEnd or kAppend, call MovePosition to move the position accordingly
    if (static_cast<bool>(openMode & ExtnOpenMode::kAtTheEnd))
    {
        if (!MovePosition(ara::per::Origin::kEnd, 0))
        {
            Log.LogError() << "ReadAccessorImpl::Init - OpenMode kAtTheEnd failed " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return Result<void>::FromValue();
}

ReadAccessorImpl::~ReadAccessorImpl()
{
    // if the pipeline is successfully initialized then the corrosponding file name entry will be made
    // in the lock list. if not,then there is no need of release the file as it's filePath already
    // not exist in the lock list
    if (m_pipe != nullptr)
    {
        m_pipe.reset();
        releaseFileNameLock(m_filePath);
    }
}

ara::core::Result<char>
ReadAccessorImpl::PeekChar() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result = m_pipe->PeekChar();
        bool res = true;
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::PeekChar() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadAccessorImpl::PeekByte() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result = m_pipe->PeekByte();
        bool res = true;
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::PeekByte() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<char>
ReadAccessorImpl::GetChar() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result = m_pipe->GetChar();
        bool res = true;
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::GetChar() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadAccessorImpl::GetByte() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result = m_pipe->GetByte();
        bool res = true;
        if (!result)
        {
            res = (result.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
        return result;
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::GetByte() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::String>
ReadAccessorImpl::ReadText() noexcept
{
    CHRONO_MEASUREMENT;

    auto retVal = ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadText();
        bool res = true;
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::ReadText: error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::ReadText() - pipeline initialization failed)";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadAccessorImpl::ReadText(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    auto retVal = ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadText(n);
        bool res = true;
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::ReadText(n): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::ReadText(n) - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadAccessorImpl::RecoverData() const noexcept
{
    CHRONO_MEASUREMENT;
    auto retVal = ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->RecoverData();
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::RecoverData(): error:" << retVal.Error().Value();  // log the error
        }
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::RecoverData() - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadAccessorImpl::ReadBinary() noexcept
{
    CHRONO_MEASUREMENT;

    auto retVal = ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadBinary();
        bool res = true;
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::ReadBinary(): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::ReadBinary() - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadAccessorImpl::ReadBinary(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    auto retVal = ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadBinary(n);
        bool res = true;
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::ReadBinary(n): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::ReadBinary(n) - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadAccessorImpl::ReadLine(const char delimiter) noexcept
{
    CHRONO_MEASUREMENT;

    // return PerErrc::kExtInternal if pipeline is not initialized
    auto retVal = ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        retVal = m_pipe->ReadLine(delimiter);
        bool res = true;
        if (!retVal)
        {
            Log.LogError() << "ReadAccessorImpl::ReadLine: error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::ReadLine() - pipeline initialization failed";
    }
    return retVal;
}

uint64_t
ReadAccessorImpl::GetPosition() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetPosition();
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::GetPosition() - pipeline initialization failed";
        return 0U;
    }
}

/// Set the position in byte in the file from start
ara::core::Result<void>
ReadAccessorImpl::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->SetPosition(position);
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::SetPosition() - pipeline initialization failed)";
        return Result<void>::FromError(PerErrc::kInvalidPosition);
    }
}

/// Set the position in byte in the file in relation to the current position
ara::core::Result<uint64_t>
ReadAccessorImpl::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        if (origin == ara::per::Origin::kEnd)
        {
            // Get the end position for the file by checking the size of the master file
            const ara::core::String masterFileName = m_filePath + utils::PerElementHelper::fileSep +
                                                     utils::PerElementHelper::masterFileName;
            auto getFileSizeRes = FileSystemHelper::getFileSize(masterFileName.c_str());
            if (!getFileSizeRes)
            {
                Log.LogError() << "ReadAccessorImpl::MovePosition - getFileSize failed " << m_filePath;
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
        Log.LogError() << "ReadAccessorImpl::MovePosition() - pipeline initialization failed";
        return Result<uint64_t>::FromError(PerErrc::kInvalidPosition);
    }
}

/// end of file reached
bool
ReadAccessorImpl::IsEof() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->IsEof();
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::IsEof() - pipeline initialization failed";
        return true;
    }
}

uint64_t
ReadAccessorImpl::GetSize() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetSize();
    }
    else
    {
        Log.LogError() << "ReadAccessorImpl::GetSize() - pipeline initialization failed";

        // returns zero as m_pipe is not initialized
        return 0U;
    }
}

void
ReadAccessorImpl::DoRecoverCallback(const bool result) const
{
    CHRONO_MEASUREMENT;
    ara::core::InstanceSpecifier fsPort = ara::core::InstanceSpecifier(ara::core::StringView(m_portName.c_str()));
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<std::uint8_t> reportedInstances;
    reportedElements.push_back(m_filePath);
    if (!result)
    {
        PersistencyCallback::CallRecoveryReportCallback(
            fsPort, ara::per::RecoveryReportKind::kFileRecoveryFailed, reportedElements, reportedInstances);
    }
    else if (m_pipe->getRecoveredFlag().Value())
    {
        if (!m_pipe->clearRecoveredFlag())
        {
            Log.LogError() << "Function:ReadAccessorImpl::DoRecoverCallback()-Failed to clear Recover flag.";
        }
        PersistencyCallback::CallRecoveryReportCallback(
            fsPort, ara::per::RecoveryReportKind::kFileRecovered, reportedElements, reportedInstances);
    }
}

}  // namespace per
}  // namespace ara
