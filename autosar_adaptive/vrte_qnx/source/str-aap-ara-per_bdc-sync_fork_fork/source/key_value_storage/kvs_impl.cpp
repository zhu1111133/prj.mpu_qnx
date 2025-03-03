/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "kvs_impl.h"
#include "kvs_type.h"

#include "persistency/persistency.h"
#include "pipeline/idriver.h"
#include "utils/ccrc_factory.h"
#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/common.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"
#include "utils/serializer.h"

#include <ara/per/per_error_domain.h>
#include <ara/per/recovery.h>

#include <cstdint>
#include <cinttypes>
#include <limits>
#include <sstream>
#include <string>

namespace key_value_storage
{

using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::per::PerErrc;
using ara::per::PersistencyCallback;
using ara::per::RecoveryReportKind;
using utils::Deserializer;
using utils::ExtnOpenMode;
using utils::FileSystemHelper;
using utils::GlobalConstants;
using utils::PerElementHelper;

using byte = uint8_t;  // use the uint8_t type from types.h

ara::core::Result<uint32_t>
KvsImpl::KvsMetaData::calcCrc(utils::CICrc* crcCalculator) const
{
    CHRONO_MEASUREMENT;
    if (crcCalculator == nullptr)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint64_t crcVal { 0U };
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    auto result { crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&magic), static_cast<uint32_t>(sizeof(magic)), crcVal, true) };
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&valueLength), static_cast<uint32_t>(sizeof(valueLength)), crcVal, false);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&keyLength), static_cast<uint32_t>(sizeof(keyLength)), crcVal, false);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&type), static_cast<uint32_t>(sizeof(type)), crcVal, false);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }

    if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < crcVal)
    {
        return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    return ara::core::Result<uint32_t>::FromValue(static_cast<uint32_t>(crcVal));
}

KvsImpl::KvsImpl(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<SizeObserver>& sizeObserver)
    : ara::per::KeyValueStorage {}
    , error {}
    , m_crcCalculator { nullptr }
    , m_sizeObserver { sizeObserver }
    , m_fileGroupSize {}
    , m_lock {}
    , m_kvsRamDb {}
    , m_pipe { nullptr }
    , m_kvsConfig { kvsConfig }
    , fileHeader {}
{
    CHRONO_MEASUREMENT;

    // coverity[cert_arr38_c_violation] sizes correctly with sizeof and does not overflow buffer.
    // coverity[cert_ctr52_cpp_violation] sizes correctly with sizeof and does not overflow buffer.
    static_cast<void>(strncpy(fileHeader.id, ID_STRING.data(), sizeof(fileHeader.id)));
    // coverity[cert_arr38_c_violation] sizes correctly with sizeof and does not overflow buffer.
    // coverity[cert_ctr52_cpp_violation] sizes correctly with sizeof and does not overflow buffer.
    static_cast<void>(strncpy(fileHeader.version, VERSION.data(), sizeof(fileHeader.version)));
    utils::CCrcFactory crcFactory {};
    auto result { crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET) };
    if (result)
    {
        m_crcCalculator = result.Value();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "Creation of CRC algo failed";
        m_crcCalculator = nullptr;
        error.EmplaceError(result.Error());
        return;
    }
}

KvsImpl::~KvsImpl()
{
    CHRONO_MEASUREMENT;
    if (m_pipe != nullptr)
    {
        // If implicit recovery has happened, we should sync the changes from it to storage. Before doing so, we need to
        // discard any pending changes that weren't synced to storage earlier.
        DiscardPendingChangesLocal();
        SyncToStorageLocal();
    }
}

ara::core::Result<void>
KvsImpl::valid() const
{
    CHRONO_MEASUREMENT;
    return error;
}

Result<void>
KvsImpl::connectPipe(std::unique_ptr<pipeline::CIPipe> pipe)
{
    CHRONO_MEASUREMENT;
    m_pipe = std::move(pipe);
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::init(CheckValidity checkValidity) noexcept
{
    CHRONO_MEASUREMENT;
    if (!m_pipe)
    {
        ARA_PER_LOG_ERROR() << "internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    std::lock_guard<std::mutex> lockGuard { m_lock };

    auto result { initFileGroupSize() };
    if (!result)
    {
        if (checkValidity == CheckValidity::SKIP)
        {
            // Return success even if initFileGroupSize() failed, because we're attempting a recovery and this function
            // failing does not matter. We still call the function so that the appropriate warnings are logged in case
            // initFileGroupSize() fails
            return Result<void>::FromValue();
        }
        else
        {
            ARA_PER_LOG_ERROR() << "failed to calculate initial file group size";
            return Result<void>::FromError(result.Error());
        }
    }

    if (checkValidity == CheckValidity::ENABLE)
    {
        return deserialize();
    }
    else
    {
        // Since we don't need to check for validity, skip deserialisation from memory until later
        return Result<void>::FromValue();
    }
}

Result<ara::core::Vector<ara::core::String>>
KvsImpl::GetAllKeys() const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    return GetAllKeysImpl();
}

Result<ara::core::Vector<ara::core::String>>
KvsImpl::GetAllKeysImpl() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    ara::core::Vector<ara::core::String> keys {};
    std::lock_guard<std::mutex> lockGuard { m_lock };

    try
    {
        static_cast<void>(std::transform(m_kvsRamDb.cbegin(),
                                         m_kvsRamDb.cend(),
                                         std::back_inserter(keys),
                                         [](std::pair<ara::core::String, KvsValue>&& x) {
                                             return std::get<0>(x);
                                         }));
    }
    catch (std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED("key size", "Appending ara::core::String to ara::core::Vector");
        return Result<ara::core::Vector<ara::core::String>>::FromError(PerErrc::kExtInternal);
    }

    return Result<ara::core::Vector<ara::core::String>>::FromValue(std::move(keys));
}

Result<bool>
KvsImpl::KeyExists(StringView key) const noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << key;
    return KeyExistsImpl(key);
}

Result<bool>
KvsImpl::KeyExistsImpl(StringView key) const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    std::lock_guard<std::mutex> lockGuard { m_lock };

    bool hasKey { m_kvsRamDb.count(key.data()) > 0U };

    return Result<bool>::FromValue(hasKey);
}

Result<void>
KvsImpl::RemoveKey(StringView key) noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << key;
    utils::AbortIfPersistencyNotInitialized();

    // check if the KVS is writable
    if (!IsWritable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a Key Value Storage ( name :" << m_kvsConfig.name()
                            << ") which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    return RemoveKeyLocal(key);
}

Result<void>
KvsImpl::RemoveKeyLocal(StringView key) noexcept
{
    CHRONO_MEASUREMENT;

    std::lock_guard<std::mutex> lockGuard { m_lock };

    auto it { m_kvsRamDb.find(key.data()) };
    if (it == m_kvsRamDb.end())
    {
        return Result<void>::FromError(PerErrc::kKeyNotFound);
    }
    static_cast<void>(m_kvsRamDb.erase(it));

    return Result<void>::FromValue();
}

Result<void>
KvsImpl::RemoveAllKeys() noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

    // check if the KVS is writable
    if (!IsWritable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a Key Value Storage ( name :" << m_kvsConfig.name()
                            << ") which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    return RemoveAllKeysLocal();
}

Result<void>
KvsImpl::RemoveAllKeysLocal() noexcept
{
    CHRONO_MEASUREMENT;

    std::lock_guard<std::mutex> lockGuard { m_lock };
    m_kvsRamDb.clear();
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::SyncToStorage() noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    utils::AbortIfPersistencyNotInitialized();

    // check if the KVS is writable
    if (!IsWritable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a Key Value Storage ( name :" << m_kvsConfig.name()
                            << ") which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    return SyncToStorageLocal();
}

Result<void>
KvsImpl::SyncToStorageLocal() noexcept
{
    CHRONO_MEASUREMENT;

    auto rsvResult { Result<RsvIdT>::FromError(PerErrc::kExtInternal) };
    auto syncResult { Result<void>::FromError(PerErrc::kExtInternal) };
    // Check parameters
    if (!m_pipe)
    {
        ARA_PER_LOG_ERROR() << "internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    // Use lock for guarantee atomicity
    std::lock_guard<std::mutex> lockGuard { m_lock };

    // Pre-processing for resource management
    {
        rsvResult = reserveStorage();
        if (!rsvResult)
        {
            return Result<void>::FromError(rsvResult.Error());
        }
    }

    // Actual processing for SyncToStorage
    // ioctl(REOPEN) for Pipeline

    /* RULECHECKER_comment(1, 2, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    ExtnOpenMode openMode { ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary | ExtnOpenMode::kExtnOut |
                            ExtnOpenMode::kExtnIn };
    syncResult = m_pipe->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);
    if (!syncResult)
    {
        ARA_PER_LOG_ERROR() << "PipeIoctl::REOPEN failed.";
    }
    // Load from storage to temporary storage on RAM
    else
    {
        syncResult = serialize();
        if (!syncResult)
        {
            ARA_PER_LOG_ERROR() << "KVS serialize failed.";
        }
        else
        {
            syncResult = m_pipe->ioctl(pipeline::PipeIoctl::SYNC);
            if (!syncResult)
            {
                ARA_PER_LOG_ERROR() << "PipeIoctl::SYNC failed.";
            }
            // ioctl(SYNC) for Pipeline
            else
            {
                syncResult = Result<void>::FromValue();
            }
        }
    }

    // Post-processing of resource management
    {
        auto result { confirmReservedStorage(rsvResult.Value(), syncResult) };
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
    }
    // Clear the recovered flag
    {
        auto clearResult { m_pipe->clearRecoveredFlag() };
        if (!clearResult)
        {
            return Result<void>::FromError(clearResult.Error());
        }
    }
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::DiscardPendingChanges() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    return DiscardPendingChangesLocal();
}

// Removes all pending changes to the Key-Value Storage since the last call to SyncToStorage() or since the Key-Value
// Storage was opened using OpenKeyValueStorage()
Result<void>
KvsImpl::DiscardPendingChangesLocal() noexcept
{
    CHRONO_MEASUREMENT;
    Result<void> resultVoid { Result<void>::FromError(PerErrc::kExtInternal) };
    std::lock_guard<std::mutex> lockGuard { m_lock };

    // clear KVS map
    m_kvsRamDb.clear();

    // reset CstreamBuffer to reset the get pointer to zero
    resultVoid = m_pipe->ioctl(pipeline::PipeIoctl::RESET);

    if (resultVoid)
    {
        // initialize the RAM copy with the working copy of transaction
        resultVoid = deserialize();
        if (!resultVoid)
        {
            ARA_PER_LOG_WARN() << "Deserialization of KVS failed.";
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "pipe reset could not be established.";
    }
    return resultVoid;
}

ara::core::Result<void>
KvsImpl::RemoveKeyValueStorage() noexcept
{
    utils::AbortIfPersistencyNotInitialized();

    std::lock_guard<std::mutex> lockGuard { m_lock };

    // Remove the keys from KVS RamDB
    m_kvsRamDb.clear();

    // Close the pipeline
    auto closeResult { m_pipe->ioctl(pipeline::PipeIoctl::CLOSE) };
    if (!closeResult)
    {
        ARA_PER_LOG_ERROR() << "PipeIoctl::CLOSE failed.";
        return closeResult;
    }

    // Removal of the storage itself is left to the caller

    return ara::core::Result<void>::FromValue();
}

void
KvsImpl::ClearKvsRamDb() noexcept
{
    if (persistency::Persistency::isInitialized())
    {
        std::lock_guard<std::mutex> lockGuard { m_lock };

        // clear the KVS RAM DB
        m_kvsRamDb.clear();
    }
}

ara::core::Result<void>
KvsImpl::RecoverKeyValueStorage() noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lockGuard { m_lock };
    auto result { RestoreKeyValueStorage() };
    return result;
}

ara::core::Result<void>
KvsImpl::RestoreKeyValueStorage() noexcept
{
    CHRONO_MEASUREMENT;
    m_kvsRamDb.clear();
    auto result { deserialize_recover() };
    return result;
}

ara::core::Result<std::uint64_t>
KvsImpl::GetCurrentKeyValueStorageSize() const noexcept
{
    CHRONO_MEASUREMENT;
    return Result<uint64_t>::FromValue(m_sizeObserver->getStorageSize());
}

bool
KvsImpl::IsWritable() const noexcept
{
    return m_kvsConfig.writable();
}

ara::core::Result<void>
KvsImpl::RecoverKey(ara::core::StringView) noexcept
{
    CHRONO_MEASUREMENT;
    auto result { Result<void>::FromError(PerErrc::kExtNotImplemented) };
    return result;
}

ara::core::Result<void>
KvsImpl::ResetKey(ara::core::StringView key) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << key;
    utils::AbortIfPersistencyNotInitialized();

    // check if the KVS is writable
    if (!IsWritable())
    {
        ARA_PER_LOG_ERROR() << "tried to modify a Key Value Storage ( name :" << m_kvsConfig.name()
                            << ") which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    std::lock_guard<std::mutex> lockGuard { m_lock };

    // check if Initial Content file is present
    auto dataConfigOpt { m_kvsConfig.dataElement(key) };
    if (!dataConfigOpt.has_value() || !dataConfigOpt->initValue().has_value())
    {
        ARA_PER_LOG_ERROR() << "No Initial content file available for File :" << key.data();
        return Result<void>::FromError(PerErrc::kInitValueNotAvailable);
    }
    const config::DataElement& dataConfig { *dataConfigOpt };
   // const config::DataElement::InitValueViewT initValue { *dataConfig.initValue() };
	const config::DataElement::InitValueViewT initValue { *dataConfig.initValue() }; //SEM: Removed reference from InitValueViewT to avoid 'dangling pointer to unnamed temporary' error

    KvsValue kvsValue {};
    Result<void> retVal {};
    if (ara::core::holds_alternative<StringView>(initValue))
    {
        auto* initPtr { ara::core::get_if<StringView>(&initValue) };
        retVal = ConvertSingleDataConfigToKvsValue(dataConfig.valueType(), *initPtr, kvsValue);
    }
    else  // The variant InitValueViewT only has 2 states, so the type is Span<const StringView>
    {
        auto* initPtr { ara::core::get_if<Span<const StringView>>(&initValue) };
        // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
        // coverity[dereference] Because nullptr is never returned by design.
        retVal = ConvertArrayDataConfigToKvsValue(dataConfig.valueType(), *initPtr, kvsValue);
    }

    if (retVal.HasValue())
    {
        try
        {
            m_kvsRamDb[key.data()] = kvsValue;
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(sizeof(kvsValue), "Addition to KeyBalueStorage");
            ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    return retVal;
}

// RULECHECKER_comment(4, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(3, 2, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(2, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
Result<void>
KvsImpl::ConvertSingleDataConfigToKvsValue(StringView configType, StringView configValue, KvsValue& kvsValue) noexcept
{
    using RetT = Result<void>;

    RetT retVal {};
    ara::core::Vector<std::uint8_t> vecByteArray {};
    std::uint16_t usrKvsType { 0U };

    std::string valStr {};
    try
    {
        valStr = configValue.data();
    }
    catch (std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(configValue.size(), "string");
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    if (configType == "uint8_t")
    {
        // use other type in case uint8_t is unsigned char (character types aren't interpreted as integers)
        unsigned int val {};
        if (!std::sscanf(valStr.c_str(), "%u", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        if (static_cast<unsigned int>(std::numeric_limits<uint8_t>::max()) < val)
        {
            ARA_PER_LOG_ERROR() << "val convert to uint8_t over flow";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtArithmeticOverflow);
        }
        else
        {
            utils::Serializer::convertDataTypeToByteArray(static_cast<std::uint8_t>(val), vecByteArray);
            usrKvsType = UsrKvs<std::uint8_t>::getType();
        }
    }
    else if (configType == "uint16_t")
    {
        std::uint16_t val {};
        if (!std::sscanf(valStr.c_str(), "%hu", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "uint32_t")
    {
        std::uint32_t val {};
        if (!std::sscanf(valStr.c_str(), "%u", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "uint64_t")
    {
        std::uint64_t val {};
        if (!std::sscanf(valStr.c_str(), "%" SCNu64, &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int8_t")
    {
        // use other type in case int8_t is char (character types aren't interpreted as integers)
        int val {};
        if (!std::sscanf(valStr.c_str(), "%d", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        if ((val < static_cast<int>(std::numeric_limits<int8_t>::min())) ||
            (static_cast<int>(std::numeric_limits<int8_t>::max()) < val))
        {
            ARA_PER_LOG_ERROR() << "val convert to int8_t over flow";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtArithmeticOverflow);
        }
        else
        {
            utils::Serializer::convertDataTypeToByteArray(static_cast<std::int8_t>(val), vecByteArray);
            usrKvsType = UsrKvs<std::int8_t>::getType();
        }
    }
    else if (configType == "int16_t")
    {
        std::int16_t val {};
        if (!std::sscanf(valStr.c_str(), "%hd", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int32_t")
    {
        std::int32_t val {};
        if (!std::sscanf(valStr.c_str(), "%d", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int64_t")
    {
        std::int64_t val {};
        if (!std::sscanf(valStr.c_str(), "%" SCNd64, &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "bool")
    {
        bool val {};
        int valTemp {};
        if (!std::sscanf(valStr.c_str(), "%d", &valTemp))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        else
        {
            if (valTemp == 0)
            {
                val = false;
            }
            else
            {
                val = true;
            }
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "float")
    {
        float val {};
        if (!std::sscanf(valStr.c_str(), "%f", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "double")
    {
        double val {};
        if (!std::sscanf(valStr.c_str(), "%lf", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - configType - " << configType << " configValue - "
                                << configValue;
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "string")
    {
        utils::Serializer::convertDataStringToByteArray(valStr, vecByteArray);
        usrKvsType = UsrKvs<ara::core::String>::getType();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "updating kvs storage failed - wrong typename configType - " << configType
                            << " configValue - " << configValue;
        retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    if (retVal.HasValue())
    {
        kvsValue.type = usrKvsType;
        kvsValue.value = std::move(vecByteArray);
    }

    return retVal;
}

Result<void>
KvsImpl::ConvertArrayDataConfigToKvsValue(StringView configType, Span<const StringView> configValue, KvsValue& kvsValue) noexcept
{
    using RetT = Result<void>;

    RetT retVal {};
    ara::core::Vector<std::uint8_t> vecByteArray {};

    // currently we only support vector<uint8_t>
    for (StringView value : configValue)
    {
        try
        {
            int valInt { std::stoi({ value.data(), value.size() }) };
            if ((valInt < static_cast<int>(std::numeric_limits<uint8_t>::min())) ||
                (static_cast<int>(std::numeric_limits<uint8_t>::max()) < valInt))
            {
                ARA_PER_LOG_ERROR() << "value convert to uint8_t over flow";
                retVal = RetT::FromError(PerErrc::kExtArithmeticOverflow);
                return retVal;
            }
            else
            {
                uint8_t valU8 { static_cast<std::uint8_t>(valInt) };
                try
                {
                    vecByteArray.push_back(valU8);
                }
                catch (std::bad_alloc&)
                {
                    ARA_PER_LOG_ALLOC_FAILED(sizeof(uint8_t), "uint8_t to ara::core::Vector");
                    RetT::FromError(PerErrc::kExtInternal);
                }
            }
        }
        catch (const std::exception& e)
        {
            ARA_PER_LOG_ERROR() << "array element: " << value
                                << " exception thrown when converting to integer:" << e.what();
            retVal = RetT::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal.HasValue())
    {
        kvsValue.type = UsrKvs<ara::core::Vector<std::uint8_t>>::getType();
        kvsValue.value = std::move(vecByteArray);
    }
    else
    {
        std::ostringstream oss {};
        oss << "updating kvs storage failed - wrong typename configType - " << configType << " configValue - ";
        for (auto&& val : configValue)
        {
            oss << val << ", ";
        }
        ARA_PER_LOG_ERROR() << oss.str();
        // Type / value / key is not available
        retVal = RetT::FromError(PerErrc::kExtInternal);
    }

    return retVal;
}

/* RULECHECKER_comment(2, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA.", false) */
Result<ara::core::Vector<uint8_t>>
KvsImpl::FetchValueFromRamtable(StringView key, uint16_t& type) const noexcept
{
    CHRONO_MEASUREMENT;
    auto result = Result<ara::core::Vector<uint8_t>>::FromError(PerErrc::kKeyNotFound);
    std::lock_guard<std::mutex> lockGuard { m_lock };

    auto position { m_kvsRamDb.find(key.data()) };

    // return a vec of byte if key exist, otherwise return a error
    if (position != m_kvsRamDb.end())
    {
        try
        {
            result.EmplaceValue(position->second.value);
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(position->second.value.size(), "uint8_t appended to ara::core::Vector");
            return Result<ara::core::Vector<uint8_t>>::FromError(PerErrc::kExtInternal);
        }
        type = position->second.type;
    }

    return result;
}

void
KvsImpl::SetValueToRamtable(StringView key, const ara::core::Vector<uint8_t>& value, uint16_t& type) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lockGuard { m_lock };

    KvsValue KV {};
    KV.type = type;
    KV.value = value;
	// KV.value.insert(value.end(), value.begin(), value.end()); //SEM: removed direct assignment (to avoid 'argument 1 null' error on direct assignment of KV.value)

    m_kvsRamDb[std::string(key.data(), key.size())] = KV;
}

Result<void>
KvsImpl::ioctl(pipeline::PipeIoctl cmd, void* args)
{
    CHRONO_MEASUREMENT;
    if (!m_pipe)
    {
        ARA_PER_LOG_ERROR() << "internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    std::lock_guard<std::mutex> lockGuard { m_lock };

    return m_pipe->ioctl(cmd, args);
}

// RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(1, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
Result<void>
KvsImpl::serialize()
{
    CHRONO_MEASUREMENT;
    if (m_crcCalculator == nullptr)
    {
        ARA_PER_LOG_ERROR() << "internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    constexpr static uint32_t kvsMetaDataSize { static_cast<uint32_t>(sizeof(KvsMetaData)) };

    // headerSize: leave space for the FileHeader in the first block
    // coverity[autosar_cpp14_a18_5_8_violation] This is by design to reduce dynamic allocations.
    uint8_t block[GlobalConstants::DRIVER_BLOCK_SIZE] {};
    Buffer buffer { block, utils::GlobalConstants::DRIVER_BLOCK_SIZE, headerSize, 0U };

    for (auto it { m_kvsRamDb.begin() }; it != m_kvsRamDb.end(); ++it)
    {
        uint64_t valueSize { it->second.value.size() };
        uint64_t keyLength { it->first.size() };
        EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                               "tested.");
        if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < valueSize)
        {
            ARA_PER_LOG_ERROR() << "KvsValue value size over flow";
            return Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        if (static_cast<uint64_t>(std::numeric_limits<uint16_t>::max()) < keyLength)
        {
            ARA_PER_LOG_ERROR() << "KvsValue type size over flow";
            return Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        EXCLUDE_COVERAGE_END();

        KvsMetaData s { KVP_SYNC, static_cast<uint32_t>(valueSize), static_cast<uint16_t>(keyLength), it->second.type, 0U };

        auto crcResult { s.calcCrc(m_crcCalculator.get()) };
        if (!crcResult)
        {
            ARA_PER_LOG_ERROR() << "KVS cannot calculate CRC for metadata";
            return Result<void>::FromError(crcResult.Error());
        }
        s.crc = crcResult.Value();

        // write Meta data block
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto writeMetaBlock { writeData(buffer, reinterpret_cast<const uint8_t*>(&s), kvsMetaDataSize) };
        if (!writeMetaBlock)
        {
            ARA_PER_LOG_ERROR() << "KVS meta data was not written correctly";
            return Result<void>::FromError(writeMetaBlock.Error());
        }

        // write key
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto writeKey { writeData(buffer, reinterpret_cast<const uint8_t*>(it->first.c_str()), s.keyLength) };
        if (!writeKey)
        {
            ARA_PER_LOG_ERROR() << "KVS Key was not written correctly";
            return Result<void>::FromError(writeKey.Error());
        }

        // calculate key crc
        // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto crcResultRaw { m_crcCalculator->calc(
            reinterpret_cast<const uint8_t*>(it->first.c_str()), s.keyLength, 0U, true) };

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "KVS cannot calculate CRC for key";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        // write key crc
        uint64_t crcValue64 { crcResultRaw.Value() };
        if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < crcValue64)
        {
            ARA_PER_LOG_ERROR() << "Key crc over flow";
            return Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        uint32_t crcValue { static_cast<uint32_t>(crcValue64) };
        // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto writeCrc { writeData(
            buffer, reinterpret_cast<const uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue))) };
        if (!writeCrc)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc data was not written correctly";
            return Result<void>::FromError(writeCrc.Error());
        }

        // write value
        auto writeValue { writeData(buffer, it->second.value.data(), s.valueLength) };
        if (!writeValue)
        {
            ARA_PER_LOG_ERROR() << "KVS value was not written correctly";
            return Result<void>::FromError(writeValue.Error());
        }

        // calculate value crc
        crcResultRaw = m_crcCalculator->calc(it->second.value.data(), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "KVS cannot calculate CRC for value";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        // write value crc
        crcValue64 = crcResultRaw.Value();
        if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < crcValue64)
        {
            ARA_PER_LOG_ERROR() << "Value crc over flow";
            return Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        crcValue = static_cast<uint32_t>(crcValue64);
        // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        writeCrc = writeData(
            buffer, reinterpret_cast<const uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!writeCrc)
        {
            ARA_PER_LOG_ERROR() << "KVS value crc data was not written correctly";
            return Result<void>::FromError(writeCrc.Error());
        }
    }

    // write last buffer but only if there is something to write
    // note : old test with buffer.cursor > 0 removed because this is always true, see
    // implementation of "writeData"
    if (((buffer.index == 0U) && (buffer.cursor > headerSize)) || (buffer.index > 0U))
    {
        // write END of transmission
        KvsMetaData s { KVS_END, 0U, 0U, 0U, 0U };

        auto crcResult { s.calcCrc(m_crcCalculator.get()) };
        if (!crcResult)
        {
            ARA_PER_LOG_ERROR() << "KVS cannot calculate CRC for KVS_END";
            return Result<void>::FromError(crcResult.Error());
        }
        s.crc = crcResult.Value();

        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto writeMetaBlock { writeData(buffer, reinterpret_cast<const uint8_t*>(&s), kvsMetaDataSize) };
        if (!writeMetaBlock)
        {
            ARA_PER_LOG_ERROR() << "KVS meta data was not written correctly";
            return Result<void>::FromError(writeMetaBlock.Error());
        }

        // write dirty buffer
        auto result { m_pipe->write(buffer.memory, buffer.index, buffer.size, CheckValidity::ENABLE) };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "Dirty buffer not written correctly";
            return Result<void>::FromError(result.Error());
        }

        auto resultHeader { writeFileHeader(buffer, fileHeader) };
        if (!resultHeader)
        {
            ARA_PER_LOG_ERROR() << "FileHeader not written correctly";
            return Result<void>::FromError(resultHeader.Error());
        }
    }

    return Result<void>::FromValue();
}

/**
 * @brief Deserialize KVS - from file and fill the KVS map
 * @return ara::core::Result value on success, error on failure
 */
/* RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", false) */
// RULECHECKER_comment(1, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
Result<void>
KvsImpl::deserialize()
{
    CHRONO_MEASUREMENT;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49664: This variable is not used on several paths, but used on a specific path
    KvsMetaData s {};
    KvsValue kvs {};

    if (m_crcCalculator == nullptr)
    {
        ARA_PER_LOG_ERROR() << "internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // coverity[autosar_cpp14_a18_5_8_violation] This is by design to reduce dynamic allocations.
    uint8_t block[utils::GlobalConstants::DRIVER_BLOCK_SIZE] {};
    Buffer buffer { block, utils::GlobalConstants::DRIVER_BLOCK_SIZE, 0U, 0U };

    ara::core::Vector<uint8_t> temp {};

    // read file header
    FileHeader fh {};

    static_cast<void>(std::memcpy(fh.id, ID_STRING.data(), sizeof(fileHeader.id)));
    static_cast<void>(std::memcpy(fh.version, VERSION.data(), sizeof(fileHeader.version)));

    auto resultFh { readFileHeader(buffer, fh) };
    if (!resultFh)
    {
        DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
        return resultFh;
    }

    // first page is already read from 'readFileHeader'
    while (buffer.index < fh.blockCount)
    {
        // read KvsMetaData
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto readMeta { readData(buffer, reinterpret_cast<uint8_t*>(&s), static_cast<uint32_t>(sizeof(s))) };
        if (!readMeta)
        {
            ARA_PER_LOG_ERROR() << "KVS meta data was not read correctly";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(readMeta.Error());
        }

        auto crcResult { s.calcCrc(m_crcCalculator.get()) };
        if (!crcResult)
        {
            ARA_PER_LOG_ERROR() << "KVS read cannot calculate CRC for Metadata";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(crcResult.Error());
        }
        if (s.crc != crcResult.Value())
        {
            ARA_PER_LOG_ERROR() << "KVS read Metadata CRC is wrong";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // detect END OF TRANSACTION
        if ((s.magic == KVS_END) && (s.valueLength == 0U) && (s.keyLength == 0U) && (s.type == 0U))
        {
            break;
        }

        if ((s.magic != KVP_SYNC) || (s.valueLength == 0U) || (s.keyLength == 0U) || (s.type == 0U))
        {
            ARA_PER_LOG_ERROR() << "KVS read no valid magic found";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // read Key
        try
        {
            temp.resize(s.keyLength);
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(s.keyLength, "Resizing ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        auto readKey { readData(buffer, temp.data(), s.keyLength) };
        if (!readKey)
        {
            ARA_PER_LOG_ERROR() << "KVS key was not read correctly";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(readKey.Error());
        }

        // read Key crc

        uint32_t crcValue;
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto readCrc { readData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue))) };
        if (!readCrc)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc was not read correctly";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(readCrc.Error());
        }

        // check Key crc
        auto crcResultRaw { m_crcCalculator->calc(temp.data(), s.keyLength, 0U, true) };

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc calculation failed";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(crcResultRaw.Error());
        }

        uint64_t crcToCheck { crcResultRaw.Value() };

        if (static_cast<uint64_t>(crcValue) != crcToCheck)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc check failed";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        try
        {
            kvs.value.resize(s.valueLength);
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(s.valueLength, "ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        auto readValue { readData(buffer, kvs.value.data(), s.valueLength) };
        if (!readValue)
        {
            ARA_PER_LOG_ERROR() << "KVS value was not read correctly";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(readValue.Error());
        }

        // read Value crc
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        readCrc = readData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc was not read correctly";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(readCrc.Error());
        }

        // check value crc
        crcResultRaw = m_crcCalculator->calc(kvs.value.data(), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "KVS value crc calculation failed";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(crcResultRaw.Error());
        }

        crcToCheck = crcResultRaw.Value();

        if (static_cast<uint64_t>(crcValue) != crcToCheck)
        {
            ARA_PER_LOG_ERROR() << "KVS key crc check failed";
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecoveryFailed);
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // KVS pair is read successfully and put into the map

        kvs.type = s.type;
        // - key is copied here
        try
        {
            m_kvsRamDb[{ temp.begin(), temp.end() }] = kvs;
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(temp.size(), "ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto res { m_pipe->getRecoveredFlag() };
    if (res)
    {
        auto value { res.Value() };
        if (value)
        {
            if (!m_pipe->clearRecoveredFlag())
            {
                ARA_PER_LOG_ERROR() << "Failed to clear Recover flag.";
            }
            DoRecoverCallback(RecoveryReportKind::kKeyValueStorageRecovered);
        }
    }
    return Result<void>::FromValue();
}

/* RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", false) */
// RULECHECKER_comment(1, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
Result<void>
KvsImpl::deserialize_recover()
{
    CHRONO_MEASUREMENT;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49664: This variable is not used on several paths, but used on a specific path
    KvsMetaData s {};
    KvsValue kvs {};

    ARA_PER_LOG_DEBUG() << "Starting recovery of key-value storage" << m_kvsConfig.name();

    if (m_crcCalculator == nullptr)
    {
        ARA_PER_LOG_ERROR() << "internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // coverity[autosar_cpp14_a18_5_8_violation] This is by design to reduce dynamic allocations.
    uint8_t block[utils::GlobalConstants::DRIVER_BLOCK_SIZE] {};
    Buffer buffer { block, utils::GlobalConstants::DRIVER_BLOCK_SIZE, 0U, 0U };

    ara::core::Vector<uint8_t> temp {};

    // read file header
    FileHeader fh {};

    static_cast<void>(std::memcpy(fh.id, ID_STRING.data(), sizeof(fileHeader.id)));
    static_cast<void>(std::memcpy(fh.version, VERSION.data(), sizeof(fileHeader.version)));

    auto resultFh { recoverFileHeader(buffer, fh) };
    if (!resultFh)
    {
        return resultFh;
    }

    // first page is already read from 'recoverFileHeader'
    while (buffer.index < fh.blockCount)
    {
        // read KvsMetaData
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto readMeta { recoverData(buffer, reinterpret_cast<uint8_t*>(&s), static_cast<uint32_t>(sizeof(s))) };
        if (!readMeta)
        {
            ARA_PER_LOG_ERROR() << "meta data was not read correctly";
            return Result<void>::FromError(readMeta.Error());
        }

        auto crcResult { s.calcCrc(m_crcCalculator.get()) };
        if (!crcResult)
        {
            ARA_PER_LOG_ERROR() << "read cannot calculate CRC for Metadata";
            return Result<void>::FromError(crcResult.Error());
        }
        if (s.crc != crcResult.Value())
        {
            ARA_PER_LOG_ERROR() << "read Metadata CRC is wrong";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // detect END OF TRANSACTION
        if ((s.magic == KVS_END) && (s.valueLength == 0U) && (s.keyLength == 0U) && (s.type == 0U))
        {
            break;
        }

        if ((s.magic != KVP_SYNC) || (s.valueLength == 0U) || (s.keyLength == 0U) || (s.type == 0U))
        {
            ARA_PER_LOG_ERROR() << "read no valid magic found";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        try
        {
            temp.resize(s.keyLength);
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(s.keyLength, "Resizing ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // read Key
        auto readKey { recoverData(buffer, temp.data(), s.keyLength) };
        if (!readKey)
        {
            ARA_PER_LOG_ERROR() << "key was not read correctly";
            return Result<void>::FromError(readKey.Error());
        }

        // read Key crc
        uint32_t crcValue;
        // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        auto readCrc { recoverData(
            buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue))) };
        if (!readCrc)
        {
            ARA_PER_LOG_ERROR() << "key crc was not read correctly";
            return Result<void>::FromError(readCrc.Error());
        }

        // check Key crc
        auto crcResultRaw { m_crcCalculator->calc(temp.data(), s.keyLength, 0U, true) };

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "key crc calculation failed";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        uint64_t crcToCheck { crcResultRaw.Value() };

        if (static_cast<uint64_t>(crcValue) != crcToCheck)
        {
            ARA_PER_LOG_ERROR() << "key crc check failed";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        try
        {
            kvs.value.resize(s.valueLength);
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(s.valueLength, "ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // read value
        auto readValue { recoverData(buffer, kvs.value.data(), s.valueLength) };
        if (!readValue)
        {
            ARA_PER_LOG_ERROR() << "value was not read correctly";
            return Result<void>::FromError(readValue.Error());
        }

        // read Value crc
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        readCrc = recoverData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            ARA_PER_LOG_ERROR() << "key crc was not read correctly";
            return Result<void>::FromError(readCrc.Error());
        }

        // check value crc
        crcResultRaw = m_crcCalculator->calc(kvs.value.data(), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            ARA_PER_LOG_ERROR() << "value crc calculation failed";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        crcToCheck = crcResultRaw.Value();

        if (static_cast<uint64_t>(crcValue) != crcToCheck)
        {
            ARA_PER_LOG_ERROR() << "key crc check failed";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // KVS pair is read successfully and put into the map

        kvs.type = s.type;
        // - key is copied here
        try
        {
            m_kvsRamDb[{ temp.begin(), temp.end() }] = kvs;
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(temp.size(), "ara::core::Vector");
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return Result<void>::FromValue();
}

Result<uint32_t>
KvsImpl::readData(Buffer& buffer, uint8_t data[], const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        ARA_PER_LOG_ERROR() << "internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        ARA_PER_LOG_ERROR() << "internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain { dataSize };
    uint32_t dataCursor { 0U };

    while (dataRemain > 0U)
    {
        uint32_t blockRemain { buffer.size - buffer.cursor };
        uint32_t minRemain { std::min(blockRemain, dataRemain) };
        // coverity[autosar_cpp14_m5_0_15_violation] Address not used for arithmetic, data is copied from it using memcpy command
        static_cast<void>(std::memcpy(&data[dataCursor], &buffer.memory[buffer.cursor], minRemain));

        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataRemain -= minRemain;
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            buffer.index++;
            buffer.cursor = 0U;

            // read next block
            auto result { m_pipe->read(buffer.memory, buffer.index, CheckValidity::ENABLE) };
            if (!result)
            {
                ARA_PER_LOG_ERROR() << "failed.";
                return result;
            }
        }
        else
        {
            buffer.cursor += minRemain;
        }
    }
    return Result<uint32_t>::FromValue(dataSize);
}

Result<uint32_t>
KvsImpl::recoverData(Buffer& buffer, uint8_t data[], const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        ARA_PER_LOG_ERROR() << "internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        ARA_PER_LOG_ERROR() << "internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain { dataSize };
    uint32_t dataCursor { 0U };

    while (dataRemain > 0U)
    {
        uint32_t blockRemain { buffer.size - buffer.cursor };
        uint32_t minRemain { std::min(blockRemain, dataRemain) };
        // coverity[autosar_cpp14_m5_0_15_violation] Address not used for arithmetic, data is copied from it using memcpy command
        static_cast<void>(std::memcpy(&data[dataCursor], &buffer.memory[buffer.cursor], minRemain));

        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataRemain -= minRemain;
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            buffer.index++;
            buffer.cursor = 0U;

            // read next block
            auto result { m_pipe->recover(buffer.memory, buffer.index) };
            if (!result)
            {
                ARA_PER_LOG_ERROR() << "failed.";
                return result;
            }
        }
        else
        {
            buffer.cursor += minRemain;
        }
    }
    return Result<uint32_t>::FromValue(dataSize);
}

Result<uint32_t>
KvsImpl::writeData(Buffer& buffer, const uint8_t data[], const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        ARA_PER_LOG_ERROR() << "internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        ARA_PER_LOG_ERROR() << "internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain { dataSize };
    uint32_t dataCursor { 0U };

    while (dataRemain > 0U)
    {
        uint32_t blockRemain { buffer.size - buffer.cursor };
        uint32_t minRemain { std::min(blockRemain, dataRemain) };
        // coverity[autosar_cpp14_m5_0_15_violation] Address not used for arithmetic, data is copied to it using memcpy command
        static_cast<void>(std::memcpy(&buffer.memory[buffer.cursor], &data[dataCursor], minRemain));

        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataRemain -= minRemain;
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            // write next block
            auto result { m_pipe->write(buffer.memory, buffer.index, buffer.size, CheckValidity::ENABLE) };
            if (!result)
            {
                ARA_PER_LOG_ERROR() << "failed.";
                return result;
            }

            buffer.index++;
            // note : cursor will be increased in next round, because "dataRemain" > 0
            buffer.cursor = 0U;
        }
        else
        {
            buffer.cursor += minRemain;
        }
    }
    return Result<uint32_t>::FromValue(dataSize);
}

/// @brief read the FileHeader from the KVS binary file
Result<void>
KvsImpl::readFileHeader(Buffer& buffer, FileHeader& fh)
{
    CHRONO_MEASUREMENT;

    // read buffer index 0
    auto result { m_pipe->read(buffer.memory, 0U, CheckValidity::ENABLE) };
    if (!result)
    {
        ARA_PER_LOG_WARN() << "file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    if (result.Value() >= headerSize)
    {
        static_cast<void>(std::memcpy(&fh, buffer.memory, headerSize));
        buffer.cursor = headerSize;

        auto crcResult { calcCrc(fh, m_crcCalculator.get()) };
        if (!crcResult)
        {
            return Result<void>::FromError(crcResult.Error());
        }

        if (crcResult.Value() != fh.crc)
        {
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // compare file header content
        auto idCompare { std::memcmp(fh.id, fileHeader.id, sizeof(fileHeader.id)) };
        auto versionCompare { std::memcmp(fh.version, fileHeader.version, sizeof(fileHeader.version)) };

        if (idCompare || versionCompare)
        {
            ARA_PER_LOG_ERROR() << "KVS file header content does not match";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }
    }
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::recoverFileHeader(Buffer& buffer, FileHeader& fh)
{
    CHRONO_MEASUREMENT;

    // read buffer index 0
    auto result { m_pipe->recover(buffer.memory, 0U) };
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    if (result.Value() >= headerSize)
    {
        static_cast<void>(std::memcpy(&fh, buffer.memory, headerSize));
        buffer.cursor = headerSize;

        auto crcResult { calcCrc(fh, m_crcCalculator.get()) };
        if (!crcResult)
        {
            return Result<void>::FromError(crcResult.Error());
        }

        if (crcResult.Value() != fh.crc)
        {
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // compare file header content
        auto idCompare { std::memcmp(fh.id, fileHeader.id, sizeof(fileHeader.id)) };
        auto versionCompare { std::memcmp(fh.version, fileHeader.version, sizeof(fileHeader.version)) };

        if (idCompare || versionCompare)
        {
            ARA_PER_LOG_ERROR() << "file header content does not match";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }
    }
    return Result<void>::FromValue();
}

/// @brief write the FileHeader from the KVS binary file
Result<void>
KvsImpl::writeFileHeader(Buffer& buffer, FileHeader& fh) const
{
    CHRONO_MEASUREMENT;
    auto result { Result<uint32_t>::FromValue() };

    // read buffer index 0
    result = m_pipe->read(buffer.memory, 0U, CheckValidity::ENABLE);
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    if (buffer.index == std::numeric_limits<uint32_t>::max())
    {
        ARA_PER_LOG_ERROR() << "block count over flow";
        return Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // +1 for counting the blocks (buffer index is 0 based)
    fh.blockCount = buffer.index + 1U;

    auto crcResult { calcCrc(fh, m_crcCalculator.get()) };
    if (!crcResult)
    {
        return Result<void>::FromError(crcResult.Error());
    }

    fh.crc = crcResult.Value();

    static_cast<void>(std::memcpy(buffer.memory, &fh, headerSize));

    // write buffer index 0
    auto resultWrite { m_pipe->write(buffer.memory, 0U, buffer.size, CheckValidity::ENABLE) };
    if (!resultWrite)
    {
        ARA_PER_LOG_ERROR() << "file header writeData failed";
        return Result<void>::FromError(resultWrite.Error());
    }

    return Result<void>::FromValue();
}

ara::core::Result<uint64_t>
KvsImpl::getSerializeSize() const noexcept
{
    CHRONO_MEASUREMENT;
    constexpr static uint64_t kvsMetaDataSize { sizeof(KvsMetaData) };
    constexpr static uint64_t crcValueSize { sizeof(uint32_t) };
    uint64_t totalSize { 0U };

    if (m_kvsRamDb.empty())
    {
        return ara::core::Result<uint64_t>::FromValue(0U);
    }

    // Header
    totalSize += headerSize;

    // Elements
    for (auto it { m_kvsRamDb.begin() }; it != m_kvsRamDb.end(); ++it)
    {
        uint64_t elmSize { kvsMetaDataSize            // Meta data block
                           + it->first.size()         // key
                           + crcValueSize             // key crc
                           + it->second.value.size()  // value
                           + crcValueSize };          // value crc

        auto addResult { utils::CheckedArithmetic<StorageSizeT>::add(totalSize, elmSize) };
        EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                               "tested.");
        if (!addResult.HasValue())
        {
            return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        EXCLUDE_COVERAGE_END();
        totalSize = static_cast<uint64_t>(addResult.Value());
    }

    // END of transmission
    auto addKvsMetaDataSizeResult { utils::CheckedArithmetic<uint64_t>::add(totalSize, kvsMetaDataSize) };
    EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                           "tested.");
    if (!addKvsMetaDataSizeResult.HasValue())
    {
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    EXCLUDE_COVERAGE_END();
    totalSize = static_cast<uint64_t>(addKvsMetaDataSizeResult.Value());

    auto addDriverBlockSizeResult { utils::CheckedArithmetic<uint64_t>::add(
        totalSize, (GlobalConstants::DRIVER_BLOCK_SIZE - 1U)) };
    EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                           "tested.");
    if (!addDriverBlockSizeResult.HasValue())
    {
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    EXCLUDE_COVERAGE_END();
    uint64_t blockNum { addDriverBlockSizeResult.Value() / GlobalConstants::DRIVER_BLOCK_SIZE };
    totalSize = blockNum * GlobalConstants::DRIVER_BLOCK_SIZE;

    return ara::core::Result<uint64_t>::FromValue(totalSize);
}

ara::core::Result<uint64_t>
KvsImpl::initFileGroupSize() noexcept
{
    CHRONO_MEASUREMENT;

    auto userDataPath { PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data()) };

    // Get the total occupied size of the user data directory
    auto totalDirSizeRes { FileSystemHelper::getOccupiedSize(
        userDataPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!totalDirSizeRes)
    {
        ARA_PER_LOG_WARN() << "getOccupiedSize failed for" << userDataPath;
        return Result<uint64_t>::FromError(totalDirSizeRes.Error());
    }

    // Because we only care about the size of the contents of the user data directory for calculating the file group
    // size, we need to get the size of the user_data directory so we can deduct that from the occupied size calculation
    auto dirOnlySizeRes { FileSystemHelper::getOccupiedSizeSingleObject(userDataPath.c_str()) };
    if (!dirOnlySizeRes)
    {
        ARA_PER_LOG_WARN() << "getOccupiedSizeSingleObject failed for" << userDataPath;
        return Result<uint64_t>::FromError(dirOnlySizeRes.Error());
    }

    // Set size of the file group
    m_fileGroupSize = totalDirSizeRes.Value() - dirOnlySizeRes.Value();

    return Result<uint64_t>::FromValue(m_fileGroupSize);
}

ara::core::Result<RsvIdT>
KvsImpl::reserveStorage() const noexcept
{
    CHRONO_MEASUREMENT;
    // Calculate file group size after update
    auto calculateResult { getSerializeSize() };
    EXCLUDE_COVERAGE_START("A large amount of memory is required to create a test to qualify, so it cannot be "
                           "tested.");
    if (!calculateResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "serializeSize calculate error";
        return ara::core::Result<RsvIdT>::FromError(calculateResult.Error());
    }
    EXCLUDE_COVERAGE_END();
    uint64_t masterFileSize { calculateResult.Value() };

    auto mnOpt { m_kvsConfig.redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgN { (mnOpt.has_value()) ? mnOpt->asMOutOfN()->november() : 0U };
    ara::core::Optional<config::RedundancyHandling> cfgCrc { m_kvsConfig.redundancyHandling(
        config::RedundancyHandling::Kind::CHECKSUM_CRC) };

    auto fileGroupSizeResult { utils::FileSystemHelper::getTotalFileGroupSize(masterFileSize, cfgN, cfgCrc.has_value()) };
    if (!fileGroupSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "fileGroupSize calculate error";
        return Result<RsvIdT>::FromError(fileGroupSizeResult.Error());
    }

    // Calculate the difference size and reserve that size
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    int64_t deltaSize { static_cast<int64_t>(fileGroupSizeResult.Value()) - static_cast<int64_t>(m_fileGroupSize) };
    auto rsvResult { m_sizeObserver->reserveStorage(deltaSize) };
    if (!rsvResult)
    {
        return Result<RsvIdT>::FromError(rsvResult.Error());
    }

    return rsvResult.Value();
}

ara::core::Result<void>
KvsImpl::confirmReservedStorage(RsvIdT rsvid, ara::core::Result<void> success) noexcept
{
    CHRONO_MEASUREMENT;
    if (!success)
    {
        static_cast<void>(m_sizeObserver->cancelStorage(rsvid));
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result { m_sizeObserver->confirmStorage(rsvid) };
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        m_fileGroupSize += static_cast<uint64_t>(result.Value());
    }
    return Result<void>::FromValue();
}

ara::core::Result<uint32_t>
KvsImpl::calcCrc(const FileHeader& fh, utils::CICrc* crcCalculator)
{
    CHRONO_MEASUREMENT;
    if (crcCalculator == nullptr)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint64_t crcVal { 0U };
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    auto result { crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(fh.id), static_cast<uint32_t>(sizeof(fh.id)), crcVal, true) };
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(fh.version), static_cast<uint32_t>(sizeof(fh.version)), crcVal, false);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
    // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&fh.blockCount), static_cast<uint32_t>(sizeof(fh.blockCount)), crcVal, false);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }

    if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < crcVal)
    {
        return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    return ara::core::Result<uint32_t>::FromValue(static_cast<uint32_t>(crcVal));
}

void
KvsImpl::DoRecoverCallback(const ara::per::RecoveryReportKind reportKind) const noexcept
{
    ara::core::InstanceSpecifier kvsPort { ara::core::InstanceSpecifier(m_kvsConfig.name()) };
    ara::core::Vector<ara::core::String> reportedElements {};
    ara::core::Vector<std::uint8_t> reportedInstances {};

    PersistencyCallback::CallRecoveryReportCallback(kvsPort, reportKind, reportedElements, reportedInstances);
}

}  // namespace key_value_storage
