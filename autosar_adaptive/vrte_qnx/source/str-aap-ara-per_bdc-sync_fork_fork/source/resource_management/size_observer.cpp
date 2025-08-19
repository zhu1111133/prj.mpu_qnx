/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "size_observer.h"

#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <unistd.h>

namespace resource_management
{

using ara::per::PerErrc;
using utils::FileSystemHelper;
using utils::PerElementHelper;

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
SizeObserver::SizeObserver(const config::Storage& cfg)
{
    CHRONO_MEASUREMENT;
    RsvIdT id;
    // Parse config and set its value
    {
        auto result { parseConfig(cfg) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "Could not parse resource managemant config. Aborting";
            error.EmplaceError(result.Error());
            return;
        }
    }
    // Set path name
    {
        mFillerPathName = PerElementHelper::computePerMetaFilePath(mFolder, PerElementHelper::fillupFileName);
    }
    // Get current fill file size
    {
        auto result { readFillerSize() };
        if (!result)
        {
            error.EmplaceError(result.Error());
            return;
        }
    }
    // Get current storage size
    auto resultStrageSize { getOccupiedObservedSize(mFolder.c_str()) };
    if (!resultStrageSize)
    {
        error.EmplaceError(resultStrageSize.Error());
        return;
    }
    uint64_t size { 0U };
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    size = resultStrageSize.Value() - mFillerSize;
    // Check limit as a fail-safe
    auto resultStorage { reserveStorage(static_cast<int64_t>(size)) };
    if (!resultStorage)
    {
        error.EmplaceError(resultStorage.Error());
        return;
    }
    id = resultStorage.Value();
    // Update storage size and adjust fill file size
    {
        auto result { confirmStorage(id) };
        if (!result)
        {
            error.EmplaceError(result.Error());
            return;
        }
    }
}

ara::core::Result<void>
SizeObserver::valid() const
{
    CHRONO_MEASUREMENT;
    return error;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
ara::core::Result<void>
SizeObserver::parseConfig(const config::Storage& cfg) noexcept
{
    CHRONO_MEASUREMENT;
    // Get values from configuration
    mFolder = cfg.mainDeploymentUri();
    mMinSize = cfg.minimumSustainedSize();
    mMaxSize = cfg.maximumAllowedSize();

    // Check values
    if ((mMaxSize != 0U) && (mMinSize > mMaxSize))
    {
        ARA_PER_LOG_ERROR() << "MaximumAllowedSize (" << mMaxSize << ") is less than MinimumSustainedSize(" << mMinSize
                            << ")";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
    return ara::core::Result<void>::FromValue();
}

StorageSizeT
SizeObserver::getStorageSize() const
{
    CHRONO_MEASUREMENT;
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    return mStorageSize + mFillerSize;
}

ara::core::Result<RsvIdT>
SizeObserver::reserveStorage(RsvSizeT size)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mMutex };

    // Check that the newly proposed storage size does not exceed limits
    int64_t totalSize { static_cast<int64_t>(mStorageSize) + static_cast<int64_t>(size) };

    // Check that we've not reserved to remove more storage size than is available
    if (totalSize < mReservedSizeNegative)
    {
        ARA_PER_LOG_WARN() << "reserved negative size would exceed the storage size for" << mFolder;
        return ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace);
    }

    // Check that the reservation would not take the storage over the maximum size limit.
    // If mMaxSize is not configured, skip the check.
    std::int64_t extendedSize { totalSize + mReservedSizePositive };
    if ((mMaxSize != 0U) && (static_cast<std::uint64_t>(extendedSize) > mMaxSize))
    {
        ARA_PER_LOG_ERROR() << "reserved size would exceed the maximum size limit for" << mFolder;
        return ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace);
    }

    // Cancel potential duplicate reservations as fail-safe, and then register the reservation
    (void)cancelStorageImpl(mRsvId);
    auto result { registerReservation(size) };

    return result;
}

ara::core::Result<RsvSizeT>
SizeObserver::confirmStorage(RsvIdT id)
{
    CHRONO_MEASUREMENT;
    RsvSizeT size;
    std::lock_guard<std::mutex> guard { mMutex };
    // Check if ID exists
    if (!existsReservation(id))
    {
        ARA_PER_LOG_ERROR() << "reservation with id" << id << "doesn't exist";
        return ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal);
    }
    // Deregister reservation and update storage size
    {
        size = deregisterReservation(id);
        auto result { updateStorageSize(size) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "failed to update storage size";
            return ara::core::Result<RsvSizeT>::FromError(result.Error());
        }
    }
    return ara::core::Result<RsvSizeT>::FromValue(size);
}

ara::core::Result<void>
SizeObserver::cancelStorage(RsvIdT id)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mMutex };
    return cancelStorageImpl(id);
}

ara::core::Result<void>
SizeObserver::cancelStorageImpl(RsvIdT id)
{
    CHRONO_MEASUREMENT;
    // Check if ID exists
    if (!existsReservation(id))
    {
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
    // Deregister reservation
    {
        static_cast<void>(
            deregisterReservation(id));  // nothing to switch here, depending on size deregisterReservation() returns
    }
    return ara::core::Result<void>::FromValue();
}

void
SizeObserver::reset()
{
    CHRONO_MEASUREMENT;

    std::lock_guard<std::mutex> guard { mMutex };

    // Reset all of the size management variables to 0
    mFillerSize = 0U;
    mStorageSize = 0U;
    mRsvId = 0U;
    mRsvMap.clear();
    mReservedSizePositive = 0;
    mReservedSizeNegative = 0;
}

ara::core::Result<RsvIdT>
SizeObserver::registerReservation(RsvSizeT size) noexcept
{
    CHRONO_MEASUREMENT;

    auto result { utils::CheckedArithmetic<RsvIdT>::increment(mRsvId) };
    if (!result.HasValue())
    {
        return ara::core::Result<RsvIdT>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    RsvIdT id { mRsvId };
    mRsvId = result.Value();
    mRsvMap[id] = size;

    // Registered storage reservations can be deregistered in any order. Therefore, to avoid accidental overflows and
    // underflows, positive and negative reservations must be separated.

    if (size > 0)
    {
        auto addResult { utils::CheckedArithmetic<RsvSizeT>::add(mReservedSizePositive, size) };
        if (!addResult.HasValue())
        {
            return ara::core::Result<RsvIdT>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        mReservedSizePositive = addResult.Value();
    }
    else
    {
        auto subResult { utils::CheckedArithmetic<RsvSizeT>::sub(mReservedSizeNegative, size) };
        if (!subResult.HasValue())
        {
            return ara::core::Result<RsvIdT>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        mReservedSizeNegative = subResult.Value();
    }

    return ara::core::Result<RsvIdT>::FromValue(id);
}

RsvSizeT
SizeObserver::deregisterReservation(RsvIdT id) noexcept
{
    CHRONO_MEASUREMENT;
    auto size { mRsvMap[id] };
    static_cast<void>(mRsvMap.erase(id));

    if (size > 0)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        mReservedSizePositive -= size;
    }
    else
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        mReservedSizeNegative += size;
    }

    return size;
}

bool
SizeObserver::existsReservation(RsvIdT id) const noexcept
{
    CHRONO_MEASUREMENT;
    return mRsvMap.count(id) > 0U;
}

ara::core::Result<void>
SizeObserver::updateStorageSize(RsvSizeT diffSize) noexcept
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<void>::FromError(PerErrc::kExtInternal) };
    // Update storage size
    // coverity[autosar_cpp14_a4_7_1_violation] For design assumptions that calculate size without guards
    mStorageSize += static_cast<StorageSizeT>(diffSize);

    // Adjust fill file size
    auto fillerSize { calcFillSize(mStorageSize) };
    result = adjustFillSize(fillerSize);

    return result;
}

ara::core::Result<void>
SizeObserver::adjustFillSize(FileSizeT fillSize) noexcept
{
    CHRONO_MEASUREMENT;

    // Check if the size will be changed
    FileSizeT editFill { fillSize };
    if (fillSize == mFillerSize)
    {
        return ara::core::Result<void>::FromValue();
    }

    // Check if the file exists
    auto fileType { FileSystemHelper::getFileType(mFillerPathName.c_str()) };
    bool createFlag { false };
    ara::core::Result<uint64_t> dirSizeRes { ara::core::Result<uint64_t>::FromValue(0U) };
    switch (fileType)
    {
        case FileSystemHelper::FileType::E_NO_EXISTS:
            if (utils::FileSystemHelper::FileType::E_NO_EXISTS == utils::FileSystemHelper::getFileType(mFolder.c_str()))
            {
                createFlag = true;
            }
            if (!FileSystemHelper::createRecursive(mFillerPathName.c_str(), FileSystemHelper::FileType::E_IS_FILE))
            {
                ARA_PER_LOG_ERROR() << "failed to create filler file at" << mFillerPathName;
                return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
            }
            if (createFlag)
            {
                dirSizeRes = FileSystemHelper::getOccupiedSizeSingleObject(mFolder.c_str());
                if (dirSizeRes)
                {
                    mStorageSize += dirSizeRes.Value();
                    if (editFill < dirSizeRes.Value())
                    {
                        editFill = 0U;
                    }
                    else
                    {
                        editFill -= dirSizeRes.Value();
                    }
                }
                else
                {
                    ARA_PER_LOG_ERROR() << "getOccupiedSizeSingleObject failed";
                    return ara::core::Result<void>::FromError(dirSizeRes.Error());
                }
            }
            break;
        case FileSystemHelper::FileType::E_IS_FILE:
            break;
        default:
        {
            ARA_PER_LOG_ERROR() << "unknown fileType" << static_cast<int>(fileType);
            return ara::core::Result<void>::FromError(PerErrc::kFileNotFound);
        }
    }

    // Change file size
    int result;
    do {
        result = truncate(mFillerPathName.c_str(), static_cast<off_t>(editFill));
        if (result < 0)
        {
            if (errno != EINTR)
            {
                break;
            }
        }
    }
    while (result != 0);
    if (result != 0)
    {
        ARA_PER_LOG_ERROR() << "truncate failed";
        return ara::core::Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    // Update filler Size
    mFillerSize = editFill;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void>
SizeObserver::readFillerSize() noexcept
{
    CHRONO_MEASUREMENT;

    auto fillerFileType { FileSystemHelper::getFileType(mFillerPathName.c_str()) };
    if (fillerFileType != FileSystemHelper::FileType::E_IS_FILE)
    {
        if (fillerFileType == FileSystemHelper::FileType::E_IS_DIRECTORY)
        {
            if (!FileSystemHelper::removeRecursive(mFillerPathName.c_str()))
            {
                ARA_PER_LOG_ERROR() << "removeRecursive failed";
                return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
            }

            ARA_PER_LOG_WARN() << "removed the directory" << mFillerPathName << "to make space for filler file";
        }

        mFillerSize = 0U;
    }
    else
    {
        auto result { FileSystemHelper::getFileSize(mFillerPathName.c_str()) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "getFileSize failed";
            return ara::core::Result<void>::FromError(result.Error());
        }
        mFillerSize = result.Value();
    }
    return ara::core::Result<void>::FromValue();
}

uint64_t
SizeObserver::calcFillSize(StorageSizeT size) const noexcept
{
    CHRONO_MEASUREMENT;
    return (size < mMinSize) ? mMinSize - size : 0U;
}

ara::core::Result<uint64_t>
SizeObserver::getOccupiedObservedSize(const char* storagePath) noexcept
{
    CHRONO_MEASUREMENT;

    // Calculate the size occupied by all the files whose sizes are observed. We can do this by getting the full
    // size occupied by the storage, minus the size of a potential filler file and work_transaction directory.
    uint64_t observedSize { 0U };
    auto storagePathSizeRes { FileSystemHelper::getOccupiedSize(storagePath, FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!storagePathSizeRes)
    {
        if (storagePathSizeRes.Error() != PerErrc::kFileNotFound)
        {
            ARA_PER_LOG_ERROR() << "getOccupiedSize for storage failed";
            return ara::core::Result<uint64_t>::FromError(storagePathSizeRes.Error());
        }
    }
    else
    {
        observedSize = storagePathSizeRes.Value();
    }

    // Get the work_transaction directory size
    auto workTransactionDirPathRes { FileSystemHelper::getOccupiedSize(
        utils::PerElementHelper::getStorageWorkTransactionPath(storagePath).c_str(),
        FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!workTransactionDirPathRes)
    {
        if (workTransactionDirPathRes.Error() != PerErrc::kFileNotFound)
        {
            ARA_PER_LOG_ERROR() << "getOccupiedSize for storage failed";
            return ara::core::Result<uint64_t>::FromError(workTransactionDirPathRes.Error());
        }
    }
    else
    {
        // The work_transaction directory exists, remove its size from the observed size of the storage
        // coverity[autosar_cpp14_a4_7_1_violation] For design assumptions that calculate size without guards
        observedSize -= workTransactionDirPathRes.Value();
    }

    return ara::core::Result<uint64_t>::FromValue(observedSize);
}

std::shared_ptr<SizeObserver>
makeSizeObserver(const config::Storage& cfg)
{
    CHRONO_MEASUREMENT;
    auto sizeObserver { std::make_shared<SizeObserver>(cfg) };
    if (sizeObserver->valid())
    {
        ARA_PER_LOG_DEBUG() << "success";
        return sizeObserver;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "failed";
    }
    return nullptr;
}

}  // namespace resource_management
