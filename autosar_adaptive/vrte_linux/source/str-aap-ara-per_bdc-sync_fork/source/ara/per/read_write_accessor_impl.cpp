/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "read_write_accessor_impl.h"

#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"

#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/recovery.h>

#include <fcntl.h>
#include <unistd.h>

#include <array>
#include <cassert>
#include <cstdint>

namespace ara
{
namespace per
{

using ara::core::Result;
using ara::core::String;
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
ReadWriteAccessorImpl::Init(const ara::core::String& filePath,
                            const ExtnOpenMode& openMode,
                            const config::FileStorage& fsConfig,
                            std::shared_ptr<resource_management::SizeObserver> sizeObserver,
                            std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                            bool isAlreadyLocked,
                            bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    m_filePath = filePath;
    mOpenMode = openMode;
    m_portName = fsConfig.name();
    mSizeObserver = sizeObserver;
    m_fileStateInfo = fileStateInfo;
    m_appInitiatedRecoveryInProgress = appInitiatedRecoveryInProgress;

    // check whether the requested file is already opened for any of the file operation,if so then
    // return resource busy error
    if (!isAlreadyLocked && !acquireFileNameLock(filePath))
    {
        Log.LogError() << "ReadWriteAccessorImpl::Init: Resource Busy - " << filePath;
        return Result<void>::FromError(PerErrc::kResourceBusy);  // Resource is already opened
    }

    // setup redundant files
    auto mnOpt = fsConfig.redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N);
    std::uint32_t cfgN = 0U;
    std::uint32_t cfgM = 0U;
    if (mnOpt.has_value())
    {
        auto mn = *mnOpt->asMOutOfN();
        cfgN = mn.november();
        cfgM = mn.mike();
    }
    bool isCrcConfigured = fsConfig.redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC).has_value();

    // check if file already exists
    if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(filePath.c_str()))
    {
        // create file setup if it doesn't exists
        if (!utils::PerElementHelper::setup(filePath, static_cast<unsigned int>(cfgN), isCrcConfigured))
        {
            releaseFileNameLock(filePath);
            Log.LogError() << "ReadWriteAccessorImpl::Init : setup failed for file : " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // Calculate how much space the new file occupies on the file system
        auto dirRes = FileSystemHelper::getOccupiedSizeSingleObject(filePath.c_str());
        if (!dirRes)
        {
            releaseFileNameLock(filePath);
            return Result<void>::FromError(dirRes.Error());
        }

        // Storage space is reserved after the file is created, so we can confirm it immediately after reserving
        auto rsvResult = mSizeObserver->reserveStorage(static_cast<int64_t>(dirRes.Value()));
        if (!rsvResult)
        {
            releaseFileNameLock(filePath);
            return Result<void>::FromError(rsvResult.Error());
        }
        auto cfResult = mSizeObserver->confirmStorage(rsvResult.Value());
        if (!cfResult)
        {
            releaseFileNameLock(filePath);
            return Result<void>::FromError(cfResult.Error());
        }
    }

    // physically verify the File based on configuration
    if (!m_appInitiatedRecoveryInProgress)
    {
        if (!utils::PerElementHelper::verify(
                filePath, static_cast<unsigned int>(cfgM), static_cast<unsigned int>(cfgN), isCrcConfigured))
        {
            releaseFileNameLock(filePath);
            Log.LogError() << "ReadWriteAccessorImpl::Init - Integrity failed for file: " << filePath;
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }
    }

    // Set the current actual size of file group from the file system and get containts size
    uint64_t contentsSize;
    {
        auto result = initFileGroupSize();
        if (!result)
        {
            releaseFileNameLock(filePath);
            return Result<void>::FromError(result.Error());
        }
        contentsSize = result.Value();
    }

    // Reserve initial file group size
    Result<RsvIdT> rsvResult = Result<RsvIdT>::FromError(PerErrc::kExtInternal);
    {
        int64_t diffSize { 0 };
        if ((mOpenMode & ExtnOpenMode::kTruncate) == ExtnOpenMode::kTruncate)
        {
            diffSize = -(static_cast<int64_t>(contentsSize));
        }
        rsvResult = mSizeObserver->reserveStorage(diffSize);
        if (!rsvResult)
        {
            releaseFileNameLock(filePath);
            return Result<void>::FromError(rsvResult.Error());
        }
    }

    // create FileStorage Pipe
    m_pipe = pipeline::PipeFactory::createFsPipe(filePath, openMode, fsConfig);
    if (m_pipe == nullptr)
    {
        // pipeline is not initialized
        Log.LogError() << "ReadWriteAccessorImpl::Init - creation of FS pipe failed " << filePath;
        releaseFileNameLock(filePath);
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Confirm initial file group size
    {
        auto cfResult = mSizeObserver->confirmStorage(rsvResult.Value());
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
    auto masterFilePath = m_filePath;
    masterFilePath += utils::PerElementHelper::fileSep;
    masterFilePath += utils::PerElementHelper::masterFileName;

    auto mvResult = FileSystemHelper::getFileSize(masterFilePath.c_str());
    if (!mvResult)
    {
        Log.LogError() << "ReadWriteAccessorImpl::Init - getFileSize failed " << filePath;
        // releaseFileNameLock() is processed at destructor
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    mEndPosition = mvResult.Value();
    // WORKAROUND for MovePosition

    // If openMode is kAtTheEnd or kAppend, call MovePosition to move the position accordingly
    if (static_cast<bool>(openMode & ExtnOpenMode::kAtTheEnd))
    {
        if (!MovePosition(ara::per::Origin::kEnd, 0))
        {
            Log.LogError() << "ReadAccessorImpl::Init - OpenMode kAtTheEnd failed " << filePath;
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    // Added to ensure first block is always loaded before any read occurs.
    // After Feature WI #34955 is completed, consider removing this, or implementing fix
    // at a lower level. For more information, see Defect WI #34727 about kIsEof.
    if ((0U < mEndPosition) && (!static_cast<bool>(openMode & ExtnOpenMode::kAppend)))
    {
        auto getRes = GetChar();
        if (!getRes)
        {
            if (getRes.Error() != PerErrc::kIsEof)
            {
                Log.LogError() << "ReadAccessorImpl::Init - failed " << filePath;
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            if (!MovePosition(ara::per::Origin::kBeginning, 0))
            {
                Log.LogError() << "ReadAccessorImpl::Init - failed " << filePath;
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
    }

    return Result<void>::FromValue();  // pipeline is initialized with valid object
}

ReadWriteAccessorImpl::~ReadWriteAccessorImpl()
{
    // if the pipeline is successfully initialized then the corrosponding file name entry will be made
    // in the lock list. if not,then there is no need of release the file as it's filePath already
    // not exist in the lock list
    if (m_pipe != nullptr)
    {
        static_cast<void>(SyncToFile());  // nothing to switch here, depending on what SyncToFile() returns
        m_pipe.reset();
        releaseFileNameLock(m_filePath);
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::WriteText(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;

    // return kExtInternal if pipeline is not initialized
    auto retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    auto rsvResult = Result<RsvIdT>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        // Calculate what the file size would be after the new text is written to file
        auto masterFileSize = calculateMasterFileSize(static_cast<uint64_t>(s.size()));
        if (masterFileSize != mEndPosition)
        {
            // Pre-processing for resource management
            rsvResult = reserveStorage(masterFileSize);
            if (!rsvResult)
            {
                return Result<void>::FromError(rsvResult.Error());
            }
        }

        retVal = m_pipe->WriteText(s);
        if (!retVal)
        {
            Log.LogError() << "ReadWriteAccessorImpl::WriteText: error:" << retVal.Error().Value();  // log the error
        }
        else
        {
            // WORKAROUND for Position
            mNowPosition = mNextPos;
        }

        // Post-processing of resource management
        if (masterFileSize != mEndPosition)
        {
            auto result = confirmReservedStorage(rsvResult.Value(), retVal);
            if (!result)
            {
                return Result<void>::FromError(result.Error());
            }
        }
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::WriteText() - pipeline initialization failed)";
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

    // return kExtInternal if pipeline is not initialized
    auto retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    auto rsvResult = Result<RsvIdT>::FromError(PerErrc::kExtInternal);
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        // Calculate what the file size would be after the new text is written to file
        auto masterFileSize = calculateMasterFileSize(static_cast<uint64_t>(b.size()));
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
            Log.LogError() << "ReadWriteAccessorImpl::WriteBinary: error:" << retVal.Error().Value();  // log the error
        }
        else
        {
            // WORKAROUND for Position
            mNowPosition = mNextPos;
        }

        // Post-processing of resource management
        if (masterFileSize != mEndPosition)
        {
            auto result = confirmReservedStorage(rsvResult.Value(), retVal);
            if (!result)
            {
                return Result<void>::FromError(result.Error());
            }
        }
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::WriteBinary() - pipeline initialization failed)";
    }
    return retVal;
}

ReadWriteAccessor&
ReadWriteAccessorImpl::operator<<(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;
    auto retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    auto rsvResult = Result<RsvIdT>::FromError(PerErrc::kExtInternal);

    if (m_pipe != nullptr)
    {
        auto masterFileSize = calculateMasterFileSize(static_cast<uint64_t>(s.size()));
        if (masterFileSize != mEndPosition)
        {
            // Pre-processing for resource management
            rsvResult = reserveStorage(masterFileSize);
            if (!rsvResult)
            {
                Log.LogError() << "ReadWriteAccessorImpl::operator<< - Pre-processing for resource management failed";
                return *this;
            }
        }
        static_cast<void>(m_pipe->operator<<(s));  // ignore returned *this. caller operator will return its own *this.

        // WORKAROUND for Position
        retVal = ara::core::Result<void>::FromValue();
        mNowPosition = mNextPos;

        // Post-processing of resource management
        if (masterFileSize != mEndPosition)
        {
            auto result = confirmReservedStorage(rsvResult.Value(), retVal);
            if (!result)
            {
                return *this;
            }
        }
        return *this;
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::operator<< - pipeline initialization failed";
        return *this;
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::SyncToFile() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();

    if (m_pipe != nullptr)
    {
        auto result = m_pipe->SyncToFileImpl(m_appInitiatedRecoveryInProgress);
        if (result)
        {
            auto flagres = m_pipe->clearRecoveredFlag();
            if (!flagres)
            {
                return Result<void>::FromError(flagres.Error());
            }

            m_fileStateInfo->updateFileStateInfo(m_filePath, file_storage::FileStateInfoEvent::kByApplication);
        }
        return result;
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::SyncToFile() - pipeline initialization failed";
        return ara::core::Result<void>::FromError(PerErrc::kIntegrityCorrupted);
    }
}

ara::core::Result<void>
ReadWriteAccessorImpl::SetFileSize(uint64_t size) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->SetFileSize(size);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::SetFileSize() - pipeline initialization failed";
        return ara::core::Result<void>::FromError(PerErrc::kFileNotFound);
    }
}

ara::core::Result<char>
ReadWriteAccessorImpl::PeekChar() const noexcept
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
        Log.LogError() << "ReadWriteAccessorImpl::PeekChar() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadWriteAccessorImpl::PeekByte() const noexcept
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
        Log.LogError() << "ReadWriteAccessorImpl::PeekByte() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<char>
ReadWriteAccessorImpl::GetChar() noexcept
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
        Log.LogError() << "ReadWriteAccessorImpl::GetChar() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<char>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::Byte>
ReadWriteAccessorImpl::GetByte() noexcept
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
        Log.LogError() << "ReadWriteAccessorImpl::GetByte() - pipeline initialization failed";
        // returning EOF for the failure case
        return Result<ara::core::Byte>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadText() noexcept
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
            Log.LogError() << "ReadWriteAccessorImpl::ReadText: error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::ReadText() - pipeline initialization failed)";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadText(uint64_t n) noexcept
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
            Log.LogError() << "ReadWriteAccessorImpl::ReadText(n): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::ReadText(n) - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadWriteAccessorImpl::ReadBinary() noexcept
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
            Log.LogError() << "ReadWriteAccessorImpl::ReadBinary(): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::ReadBinary() - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
ReadWriteAccessorImpl::ReadBinary(uint64_t n) noexcept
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
            Log.LogError() << "ReadWriteAccessorImpl::ReadBinary(n): error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::ReadBinary(n) - pipeline initialization failed";
    }
    return retVal;
}

ara::core::Result<ara::core::String>
ReadWriteAccessorImpl::ReadLine(const char delimiter) noexcept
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
            Log.LogError() << "ReadWriteAccessorImpl::ReadLine: error:" << retVal.Error().Value();  // log the error
            res = (retVal.Error() == PerErrc::kValidationFailed) ? false : true;
        }
        DoRecoverCallback(res);
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::ReadLine() - pipeline initialization failed)";
    }
    return retVal;
}

uint64_t
ReadWriteAccessorImpl::GetPosition() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetPosition();
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::GetPosition() - pipeline initialization failed";
        return 0U;
    }
}

/// Set the position in byte in the file from start
ara::core::Result<void>
ReadWriteAccessorImpl::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        auto result = m_pipe->SetPosition(position);
        if (result)
        {
            mNowPosition = position;
        }
        return result;
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::SetPosition() - pipeline initialization failed)";
        return Result<void>::FromError(PerErrc::kInvalidPosition);
    }
}

/// Set the position in byte in the file in relation to the current position
ara::core::Result<uint64_t>
ReadWriteAccessorImpl::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        if (origin == ara::per::Origin::kEnd)
        {
            // Get the end position for the file by checking the size of the master file
            const String masterFilePath = m_filePath + utils::PerElementHelper::fileSep +
                                          utils::PerElementHelper::masterFileName;
            auto getFileSizeRes = FileSystemHelper::getFileSize(masterFilePath.c_str());
            if (!getFileSizeRes)
            {
                Log.LogError() << "ReadWriteAccessorImpl::MovePosition - getFileSize failed " << m_filePath;
                return Result<uint64_t>::FromError(PerErrc::kExtInternal);
            }

            offset += static_cast<int64_t>(getFileSizeRes.Value());

            auto result = m_pipe->MovePosition(ara::per::Origin::kBeginning, offset);
            if (result)
            {
                mNowPosition = result.Value();
            }
            return result;
        }
        else
        {
            auto result = m_pipe->MovePosition(origin, offset);
            if (result)
            {
                mNowPosition = result.Value();
            }
            return result;
        }
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::MovePosition() - pipeline initialization failed";
        return Result<uint64_t>::FromError(PerErrc::kInvalidPosition);
    }
}

/// end of file reached
bool
ReadWriteAccessorImpl::IsEof() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->IsEof();
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::IsEof() - pipeline initialization failed";

        // returns true as pipeline is not initialized
        return true;
    }
}

uint64_t
ReadWriteAccessorImpl::GetSize() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    if (m_pipe != nullptr)
    {
        return m_pipe->GetSize();
    }
    else
    {
        Log.LogError() << "ReadWriteAccessorImpl::GetSize() - pipeline initialization failed";

        // returns zero as pipeline is not initialized
        return 0U;
    }
}

void
ReadWriteAccessorImpl::DoRecoverCallback(bool result) const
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
            Log.LogError() << "Function:ReadWriteAccessorImpl::DoRecoverCallback()-Failed to clear Recover flag.";
        }
        PersistencyCallback::CallRecoveryReportCallback(
            fsPort, ara::per::RecoveryReportKind::kFileRecovered, reportedElements, reportedInstances);
    }
}

uint64_t
ReadWriteAccessorImpl::calculateMasterFileSize(uint64_t writeSize) noexcept
{
    CHRONO_MEASUREMENT;
    uint64_t size { 0U };
    mNextPos = mNowPosition + writeSize;
    if ((mOpenMode & ExtnOpenMode::kAppend) == ExtnOpenMode::kAppend)
    {
        size = mEndPosition + writeSize;
    }
    else
    {
        auto newEnd = mNowPosition + writeSize;
        size = (newEnd > mEndPosition) ? newEnd : mEndPosition;
    }
    return size;
}

uint64_t
ReadWriteAccessorImpl::calculateFileGroupSize(uint64_t masterFileSize) const noexcept
{
    CHRONO_MEASUREMENT;
    auto extendedSize = m_pipe->getExtendedSize(masterFileSize);
    return (masterFileSize + extendedSize);
}

ara::core::Result<uint64_t>
ReadWriteAccessorImpl::initFileGroupSize() noexcept
{
    CHRONO_MEASUREMENT;
    uint64_t fgSize { 0U };
    uint64_t dirSize { 0U };
    // get size of file group with top directory
    {
        auto result = FileSystemHelper::getOccupiedSize(m_filePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
        if (!result)
        {
            return Result<uint64_t>::FromError(result.Error());
        }
        fgSize = result.Value();
    }
    // get size of file group with top directory
    {
        auto result = FileSystemHelper::getOccupiedSizeSingleObject(m_filePath.c_str());
        if (!result)
        {
            return Result<uint64_t>::FromError(result.Error());
        }
        dirSize = result.Value();
    }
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
    int64_t fileGroupSize = static_cast<int64_t>(calculateFileGroupSize(masterFileSize));

    // Calculate the size difference and reserve that size
    int64_t deltaSize = fileGroupSize - static_cast<int64_t>(mFileGroupSize);
    auto rsvResult = mSizeObserver->reserveStorage(deltaSize);
    if (!rsvResult)
    {
        Log.LogError() << "ReadWriteAccessorImpl::" << __func__ << "failed to reserve storage for " << m_filePath;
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
        auto result = mSizeObserver->cancelStorage(rsvid);
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result = mSizeObserver->confirmStorage(rsvid);
        if (!result)
        {
            Log.LogError() << "ReadWriteAccessorImpl::" << __func__ << "failed to confirm reserved storage for "
                           << m_filePath;
            return Result<void>::FromError(result.Error());
        }
        mFileGroupSize += static_cast<uint64_t>(result.Value());
        // WORKAROUND for Position
        mEndPosition = mNextPos;
    }
    return Result<void>::FromValue();
}

}  // namespace per
}  // namespace ara
