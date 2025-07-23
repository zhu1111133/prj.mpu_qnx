/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "kvs_impl.h"
#include "kvs_type.h"

#include "pipeline/idriver.h"
#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/persistency_helper.h"
#include "utils/serializer.h"

#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/recovery.h>

#include <sstream>
#include <string>

namespace key_value_storage
{

using ara::core::Result;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;
using pipeline::ExtnOpenMode;
using utils::FileSystemHelper;
using utils::GlobalConstants;
using utils::PerElementHelper;

using ara::per::PersistencyCallback;
using utils::Deserializer;
using utils::Log;

using byte = uint8_t;  // use the uint8_t type from types.h

ara::core::Result<uint32_t>
KvsImpl::KvsMetaData::calcCrc(std::shared_ptr<utils::CICrc> crcCalculator) const
{
    CHRONO_MEASUREMENT;
    if (crcCalculator == nullptr)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint64_t crcVal = 0U;
    auto result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(&magic), static_cast<uint32_t>(sizeof(magic)), crcVal, true);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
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
    return ara::core::Result<uint32_t>::FromValue(static_cast<uint32_t>(crcVal));
}

KvsImpl::KvsImpl(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<SizeObserver>& sizeObserver)
    : error {}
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

    static_cast<void>(strncpy(fileHeader.id, ID_STRING.data(), sizeof(fileHeader.id)));
    static_cast<void>(strncpy(fileHeader.version, VERSION.data(), sizeof(fileHeader.version)));
    utils::CCrcFactory crcFactory;
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    if (result)
    {
        m_crcCalculator = result.Value();
    }
    else
    {
        Log.LogError() << "Creation of CRC algo failed";
        m_crcCalculator = nullptr;
        error.EmplaceError(result.Error());
        return;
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
KvsImpl::init(bool appInitiatedRecoveryInProgress) noexcept
{
    CHRONO_MEASUREMENT;
    if (!m_pipe)
    {
        Log.LogError() << "KVS init internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    std::lock_guard<std::mutex> lockGuard(m_lock);
    // Get the current actual size from the file system
    {
        auto result = initFileGroupSize();
        if (!result)
        {
            if (appInitiatedRecoveryInProgress)
            {
                // A recovery is being attempted, return success to allow recovery to happen
                return Result<void>::FromValue();
            }
            else
            {
                return Result<void>::FromError(result.Error());
            }
        }
    }

    Result<void> result = deserialize(appInitiatedRecoveryInProgress);

    if (!result && appInitiatedRecoveryInProgress)
    {
        // A recovery is being attempted, return success to allow recovery to happen
        result = Result<void>::FromValue();
    }

    return result;
}

Result<Vector<String>>
KvsImpl::GetAllKeys() const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    Vector<String> keys;

    std::lock_guard<std::mutex> lockGuard(m_lock);
    static_cast<void>(std::transform(
        m_kvsRamDb.cbegin(), m_kvsRamDb.cend(), std::back_inserter(keys), [](std::pair<String, KvsValue>&& x) {
            return std::get<0>(x);
        }));

    return Result<Vector<String>>::FromValue(std::move(keys));
}

Result<bool>
KvsImpl::KeyExists(StringView key) const noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    std::lock_guard<std::mutex> lockGuard(m_lock);

    auto hasKey = m_kvsRamDb.count(key.data()) > 0U;

    return Result<bool>::FromValue(hasKey);
}

Result<void>
KvsImpl::RemoveKey(StringView key) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    std::lock_guard<std::mutex> lockGuard(m_lock);

    auto it = m_kvsRamDb.find(key.data());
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
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    std::lock_guard<std::mutex> lockGuard(m_lock);
    m_kvsRamDb.clear();
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::SyncToStorage() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    auto rsvResult = Result<RsvIdT>::FromError(PerErrc::kExtInternal);
    auto syncResult = Result<void>::FromError(PerErrc::kExtInternal);
    // Check parameters
    if (!m_pipe)
    {
        Log.LogError() << "KVS SyncToStorage internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    // Use lock for guarantee atomicity
    std::lock_guard<std::mutex> lockGuard(m_lock);

    // Pre-processing for resource management
    {
        rsvResult = reserveStorage();
        if (!rsvResult)
        {
            return Result<void>::FromError(rsvResult.Error());
        }
    }
    // Actual processing for SyncToStorage
    {
        syncResult = SyncToStorageLocal();
    }
    // Post-processing of resource management
    {
        auto result = confirmReservedStorage(rsvResult.Value(), syncResult);
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
    }
    // Clear the recovered flag
    {
        auto clearResult = m_pipe->clearRecoveredFlag();
        if (!clearResult)
        {
            return Result<void>::FromError(clearResult.Error());
        }
    }
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::SyncToStorageLocal() noexcept
{
    // ioctl(REOPEN) for Pipeline
    {
        /* RULECHECKER_comment(1, 2, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
        ExtnOpenMode openMode = ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary | ExtnOpenMode::kExtnOut |
                                ExtnOpenMode::kExtnIn;
        auto reopenResult = m_pipe->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);
        if (!reopenResult)
        {
            Log.LogError() << "KvsImpl::SyncToStorageLocal: PipeIoctl::REOPEN failed.";
            return reopenResult;
        }
    }
    // Load from storage to temporary storage on RAM
    {
        auto result = serialize();
        if (!result)
        {
            Log.LogError() << "KvsImpl::SyncToStorageLocal: KVS serialize failed.";
            return result;
        }
    }
    // ioctl(SYNC) for Pipeline
    {
        auto syncResult = m_pipe->ioctl(pipeline::PipeIoctl::SYNC);
        if (!syncResult)
        {
            Log.LogError() << "KvsImpl::SyncToStorageLocal: PipeIoctl::SYNC failed.";
            return syncResult;
        }
    }

    return Result<void>::FromValue();
}

// Removes all pending changes to the Key-Value Storage since the last call to SyncToStorage() or since the Key-Value
// Storage was opened using OpenKeyValueStorage()
Result<void>
KvsImpl::DiscardPendingChanges() noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    Result<void> resultVoid { Result<void>::FromError(PerErrc::kExtInternal) };
    std::lock_guard<std::mutex> lockGuard(m_lock);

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
            Log.LogError() << "Deserialization of KVS failed.";
        }
    }
    else
    {
        Log.LogError() << "KvsImpl::DiscardPendingChanges: pipe reset could not be established.";
    }
    return resultVoid;
}

ara::core::Result<void>
KvsImpl::RemoveKeyValueStorage() noexcept
{
    utils::AbortIfPersistencyNotInitialized();

    std::lock_guard<std::mutex> lockGuard(m_lock);

    // Remove the keys from KVS RamDB
    m_kvsRamDb.clear();

    // Close the pipeline
    auto closeResult = m_pipe->ioctl(pipeline::PipeIoctl::CLOSE);
    if (!closeResult)
    {
        Log.LogError() << "KvsImpl::" << __func__ << "PipeIoctl::CLOSE failed.";
        return closeResult;
    }

    // Removal of the storage itself is left to the caller

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void>
KvsImpl::RecoverKeyValueStorage() noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lockGuard(m_lock);
    auto result = RestoreKeyValueStorage();
    return result;
}

ara::core::Result<void>
KvsImpl::RestoreKeyValueStorage() noexcept
{
    CHRONO_MEASUREMENT;
    m_kvsRamDb.clear();
    auto result = deserialize_recover();
    return result;
}

ara::core::Result<std::uint64_t>
KvsImpl::GetCurrentKeyValueStorageSize() const noexcept
{
    CHRONO_MEASUREMENT;
    return Result<uint64_t>::FromValue(m_sizeObserver->getStorageSize());
}

ara::core::Result<void>
KvsImpl::RecoverKey(ara::core::StringView) noexcept
{
    CHRONO_MEASUREMENT;
    auto result = Result<void>::FromError(PerErrc::kExtNotImplemented);
    return result;
}

ara::core::Result<void>
KvsImpl::ResetKey(ara::core::StringView key) noexcept
{
    CHRONO_MEASUREMENT;
    utils::AbortIfPersistencyNotInitialized();
    std::lock_guard<std::mutex> lockGuard(m_lock);

    // check if Initial Content file is present
    auto dataConfigOpt = m_kvsConfig.dataElement(key);
    if (!dataConfigOpt.has_value() || !dataConfigOpt->initValue().has_value())
    {
        Log.LogError() << "KvsImpl::ResetKey: No Initial content file available for File :" << key.data();
        return Result<void>::FromError(PerErrc::kInitValueNotAvailable);
    }
    const config::DataElement& dataConfig = *dataConfigOpt;
    const config::DataElement::InitValueViewT& initValue = *dataConfig.initValue();

    KvsValue kvsValue;
    Result<void> retVal;
    if (ara::core::holds_alternative<StringView>(initValue))
    {
        auto* initPtr = ara::core::get_if<StringView>(&initValue);
        retVal = ConvertSingleDataConfigToKvsValue(dataConfig.valueType(), *initPtr, kvsValue);
    }
    else if (ara::core::holds_alternative<Span<const StringView>>(initValue))
    {
        auto* initPtr = ara::core::get_if<Span<const StringView>>(&initValue);
        retVal = ConvertArrayDataConfigToKvsValue(dataConfig.valueType(), *initPtr, kvsValue);
    }
    else  // required by MISRA 6-4-2
    { }

    if (retVal.HasValue())
    {
        m_kvsRamDb[key.data()] = kvsValue;
    }
    return retVal;
}

Result<void>
KvsImpl::ConvertSingleDataConfigToKvsValue(StringView configType, StringView configValue, KvsValue& kvsValue) noexcept
{
    using RetT = Result<void>;

    RetT retVal;
    Vector<std::uint8_t> vecByteArray;
    std::uint16_t usrKvsType = 0U;

    std::string valStr { configValue.data(), configValue.size() };
    std::stringstream valSs;
    if (configType != "string")
    {
        valSs = std::stringstream(valStr);
    }

    if (configType == "uint8_t")
    {
        // use other type in case uint8_t is unsigned char (character types aren't interpreted as integers)
        unsigned int val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(static_cast<std::uint8_t>(val), vecByteArray);
        usrKvsType = UsrKvs<std::uint8_t>::getType();
    }
    else if (configType == "uint16_t")
    {
        std::uint16_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "uint32_t")
    {
        std::uint32_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "uint64_t")
    {
        std::uint64_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int8_t")
    {
        // use other type in case int8_t is char (character types aren't interpreted as integers)
        int val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(static_cast<std::int8_t>(val), vecByteArray);
        usrKvsType = UsrKvs<std::int8_t>::getType();
    }
    else if (configType == "int16_t")
    {
        std::int16_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int32_t")
    {
        std::int32_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "int64_t")
    {
        std::int64_t val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "bool")
    {
        bool val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "float")
    {
        float val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "double")
    {
        double val {};
        valSs >> val;
        utils::Serializer::convertDataTypeToByteArray(val, vecByteArray);
        usrKvsType = UsrKvs<decltype(val)>::getType();
    }
    else if (configType == "string")
    {
        utils::Serializer::convertDataStringToByteArray(valStr, vecByteArray);
        usrKvsType = UsrKvs<String>::getType();
    }
    else
    {
        Log.LogError() << "KvsImpl::ConvertDataConfigToKvsValue: updating kvs storage failed - wrong typename "
                          "configType - "
                       << configType << " configValue - " << configValue;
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

    RetT retVal;
    Vector<std::uint8_t> vecByteArray;
    std::uint16_t usrKvsType = 0U;

    // currently we only support vector<uint8_t>
    for (StringView value : configValue)
    {
        try
        {
            auto valU8 = static_cast<std::uint8_t>(std::stoi({ value.data(), value.size() }));
            vecByteArray.push_back(valU8);
        }
        catch (const std::exception& e)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " array element: " << value
                           << " exception thrown when converting to integer:" << e.what();
            retVal = RetT::FromError(PerErrc::kExtInternal);
        }
    }
    usrKvsType = UsrKvs<Vector<std::uint8_t>>::getType();

    if (retVal.HasValue())
    {
        kvsValue.type = usrKvsType;
        kvsValue.value = std::move(vecByteArray);
    }
    else
    {
        std::ostringstream oss;
        oss << "KvsImpl::ConvertDataConfigToKvsValue: updating kvs storage failed - wrong typename configType - "
            << configType << " configValue - ";
        for (auto&& val : configValue)
        {
            oss << val << ", ";
        }
        Log.LogError() << oss.str();
        // Type / value / key is not available
        retVal = RetT::FromError(PerErrc::kExtInternal);
    }

    return retVal;
}

Result<uint32_t>
KvsImpl::FindValidMagic(const uint8_t* block_data) noexcept
{
    CHRONO_MEASUREMENT;
    (void)block_data;
    auto result = Result<uint32_t>::FromError(PerErrc::kExtNotImplemented);
    return result;
}

/* RULECHECKER_comment(2, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA.", false) */
Result<Vector<uint8_t>>
KvsImpl::FetchValueFromRamtable(StringView key, uint16_t& type) const noexcept
{
    CHRONO_MEASUREMENT;
    auto result = Result<Vector<uint8_t>>::FromError(PerErrc::kKeyNotFound);
    std::lock_guard<std::mutex> lockGuard(m_lock);

    auto position = m_kvsRamDb.find(key.data());

    // return a vec of byte if key exist, otherwise return a error
    if (position != m_kvsRamDb.end())
    {
        type = position->second.type;

        result.EmplaceValue(position->second.value);
    }

    return result;
}

void
KvsImpl::SetValueToRamtable(StringView key, const Vector<uint8_t>& value, uint16_t& type) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lockGuard(m_lock);

    KvsValue KV;
    KV.type = type;
    KV.value = value;

    m_kvsRamDb[key.data()] = KV;
}

Result<void>
KvsImpl::ioctl(pipeline::PipeIoctl cmd, void* args)
{
    CHRONO_MEASUREMENT;
    if (!m_pipe)
    {
        Log.LogError() << "KVS init internal error : no pipe set";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    std::lock_guard<std::mutex> lockGuard(m_lock);

    return m_pipe->ioctl(cmd, args);
}

Result<void>
KvsImpl::serialize()
{
    CHRONO_MEASUREMENT;
    if (m_crcCalculator == nullptr)
    {
        Log.LogError() << "KVS serialize internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    constexpr static uint32_t kvsMetaDataSize = static_cast<uint32_t>(sizeof(KvsMetaData));

    // headerSize: leave space for the FileHeader in the first block
    uint8_t block[utils::GlobalConstants::driverBlockSize] {};
    Buffer buffer = { block, utils::GlobalConstants::driverBlockSize, headerSize, 0U };

    for (auto it = m_kvsRamDb.begin(); it != m_kvsRamDb.end(); ++it)
    {
        KvsMetaData s = { KVP_SYNC,
                          static_cast<uint32_t>(it->second.value.size()),
                          static_cast<uint16_t>(it->first.size()),
                          it->second.type,
                          0U };

        auto crcResult = s.calcCrc(m_crcCalculator);
        if (!crcResult)
        {
            Log.LogError() << "KVS cannot calculate CRC for metadata";
            return Result<void>::FromError(crcResult.Error());
        }
        s.crc = crcResult.Value();

        // write Meta data block
        auto writeMetaBlock = writeData(buffer, reinterpret_cast<const uint8_t*>(&s), kvsMetaDataSize);
        if (!writeMetaBlock)
        {
            Log.LogError() << "KVS meta data was not written correctly";
            return Result<void>::FromError(writeMetaBlock.Error());
        }

        // write key
        auto writeKey = writeData(buffer, reinterpret_cast<const uint8_t*>(it->first.c_str()), s.keyLength);
        if (!writeKey)
        {
            Log.LogError() << "KVS Key was not written correctly";
            return Result<void>::FromError(writeKey.Error());
        }

        // calculate key crc

        auto crcResultRaw = m_crcCalculator->calc(
            reinterpret_cast<const uint8_t*>(it->first.c_str()), s.keyLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KVS cannot calculate CRC for key";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        // write key crc

        uint32_t crcValue = static_cast<uint32_t>(crcResultRaw.Value());
        auto writeCrc = writeData(
            buffer, reinterpret_cast<const uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!writeCrc)
        {
            Log.LogError() << "KVS key crc data was not written correctly";
            return Result<void>::FromError(writeCrc.Error());
        }
        // write value
        auto writeValue = writeData(buffer, reinterpret_cast<const uint8_t*>(it->second.value.data()), s.valueLength);
        if (!writeValue)
        {
            Log.LogError() << "KVS value was not written correctly";
            return Result<void>::FromError(writeValue.Error());
        }

        // calculate value crc

        crcResultRaw = m_crcCalculator->calc(
            reinterpret_cast<const uint8_t*>(it->second.value.data()), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KVS cannot calculate CRC for value";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        // write value crc

        crcValue = static_cast<uint32_t>(crcResultRaw.Value());
        writeCrc = writeData(
            buffer, reinterpret_cast<const uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!writeCrc)
        {
            Log.LogError() << "KVS value crc data was not written correctly";
            return Result<void>::FromError(writeCrc.Error());
        }
    }

    // write last buffer but only if there is something to write
    // note : old test with buffer.cursor > 0 removed because this is always true, see
    // implementation of "writeData"
    if (((buffer.index == 0U) && (buffer.cursor > headerSize)) || (buffer.index > 0U))
    {
        // write END of transmission
        KvsMetaData s = { KVS_END, 0U, 0U, 0U, 0U };

        auto crcResult = s.calcCrc(m_crcCalculator);
        if (!crcResult)
        {
            Log.LogError() << "KVS cannot calculate CRC for KVS_END";
            return Result<void>::FromError(crcResult.Error());
        }
        s.crc = crcResult.Value();

        auto writeMetaBlock = writeData(buffer, reinterpret_cast<const uint8_t*>(&s), kvsMetaDataSize);
        if (!writeMetaBlock)
        {
            Log.LogError() << "KVS meta data was not written correctly";
            return Result<void>::FromError(writeMetaBlock.Error());
        }

        // write dirty buffer
        auto result = m_pipe->write(buffer.memory, buffer.index, buffer.size, false);
        if (!result)
        {
            Log.LogError() << "Dirty buffer not written correctly";
            return Result<void>::FromError(result.Error());
        }

        auto resultHeader = writeFileHeader(buffer, fileHeader);
        if (!resultHeader)
        {
            Log.LogError() << "FileHeader not written correctly";
            return Result<void>::FromError(resultHeader.Error());
        }
    }

    return Result<void>::FromValue();
}

/**
 * @brief Deserialize KVS - from file and fill the KVS map
 * @return ara::core::Result value on success, error on failure
 */
Result<void>
KvsImpl::deserialize(bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    KvsMetaData s;
    KvsValue kvs;

    if (m_crcCalculator == nullptr)
    {
        Log.LogError() << "KVS deserialize internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    uint8_t block[utils::GlobalConstants::driverBlockSize] {};
    Buffer buffer = { block, utils::GlobalConstants::driverBlockSize, 0U, 0U };

    Vector<uint8_t> temp;

    // read file header
    FileHeader fh;

    static_cast<void>(std::memcpy(fh.id, ID_STRING.data(), sizeof(fileHeader.id)));
    static_cast<void>(std::memcpy(fh.version, VERSION.data(), sizeof(fileHeader.version)));

    auto resultFh = readFileHeader(buffer, fh);
    if (!resultFh)
    {
        if (!appInitiatedRecoveryInProgress)
        {
            DoRecoverCallback(false);
        }
        return resultFh;
    }

    // first page is already read from 'readFileHeader'
    while (buffer.index < fh.blockCount)
    {
        // read KvsMetaData
        auto readMeta = readData(buffer, reinterpret_cast<uint8_t*>(&s), static_cast<uint32_t>(sizeof(s)));
        if (!readMeta)
        {
            Log.LogError() << "KVS meta data was not read correctly";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(readMeta.Error());
        }

        auto crcResult = s.calcCrc(m_crcCalculator);
        if (!crcResult)
        {
            Log.LogError() << "KVS read cannot calculate CRC for Metadata";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(crcResult.Error());
        }
        if (s.crc != crcResult.Value())
        {
            Log.LogError() << "KVS read Metadata CRC is wrong";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // detect END OF TRANSACTION
        if ((s.magic == KVS_END) && (s.valueLength == 0U) && (s.keyLength == 0U) && (s.type == 0U))
        {
            break;
        }

        if ((s.magic != KVP_SYNC) || (s.valueLength == 0U) || (s.keyLength == 0U) || (s.type == 0U))
        {
            Log.LogError() << "KVS read no valid magic found";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // read Key
        temp.resize(s.keyLength);

        auto readKey = readData(buffer, temp.data(), s.keyLength);
        if (!readKey)
        {
            Log.LogError() << "KVS key was not read correctly";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(readKey.Error());
        }

        // read Key crc

        uint32_t crcValue;

        auto readCrc = readData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            Log.LogError() << "KVS key crc was not read correctly";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(readCrc.Error());
        }

        // check Key crc
        auto crcResultRaw = m_crcCalculator->calc(temp.data(), s.keyLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KVS key crc calculation failed";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(crcResultRaw.Error());
        }

        uint32_t crcToCheck = static_cast<uint32_t>(crcResultRaw.Value());

        if (crcValue != crcToCheck)
        {
            Log.LogError() << "KVS key crc check failed";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        kvs.value.resize(s.valueLength);

        auto readValue = readData(buffer, kvs.value.data(), s.valueLength);
        if (!readValue)
        {
            Log.LogError() << "KVS value was not read correctly";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(readValue.Error());
        }

        // read Value crc

        readCrc = readData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            Log.LogError() << "KVS key crc was not read correctly";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(readCrc.Error());
        }

        // check value crc
        crcResultRaw = m_crcCalculator->calc(kvs.value.data(), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KVS value crc calculation failed";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(crcResultRaw.Error());
        }

        crcToCheck = static_cast<uint32_t>(crcResultRaw.Value());

        if (crcValue != crcToCheck)
        {
            Log.LogError() << "KVS key crc check failed";
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(false);
            }
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // KVS pair is read successfully and put into the map

        kvs.type = s.type;
        // - key is copied here
        m_kvsRamDb[{ temp.begin(), temp.end() }] = kvs;
    }

    auto res = m_pipe->getRecoveredFlag();
    if (res)
    {
        auto value = res.Value();
        if (value)
        {
            if (!m_pipe->clearRecoveredFlag())
            {
                Log.LogError() << "Function:KvsImpl::deserialize()-Failed to clear Recover flag.";
            }
            if (!appInitiatedRecoveryInProgress)
            {
                DoRecoverCallback(true);
            }
        }
    }
    return Result<void>::FromValue();
}

Result<void>
KvsImpl::deserialize_recover()
{
    CHRONO_MEASUREMENT;
    KvsMetaData s;
    KvsValue kvs;

    if (m_crcCalculator == nullptr)
    {
        Log.LogError() << "KvsImpl::deserialize_recover: internal error : no calculator";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    uint8_t block[utils::GlobalConstants::driverBlockSize] {};
    Buffer buffer = { block, utils::GlobalConstants::driverBlockSize, 0U, 0U };

    Vector<uint8_t> temp;

    // read file header
    FileHeader fh;

    static_cast<void>(std::memcpy(fh.id, ID_STRING.data(), sizeof(fileHeader.id)));
    static_cast<void>(std::memcpy(fh.version, VERSION.data(), sizeof(fileHeader.version)));

    auto resultFh = recoverFileHeader(buffer, fh);
    if (!resultFh)
    {
        return resultFh;
    }

    // first page is already read from 'readFileHeader'
    while (buffer.index < fh.blockCount)
    {
        // read KvsMetaData
        auto readMeta = recoverData(buffer, reinterpret_cast<uint8_t*>(&s), static_cast<uint32_t>(sizeof(s)));
        if (!readMeta)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: meta data was not read correctly";
            return Result<void>::FromError(readMeta.Error());
        }

        auto crcResult = s.calcCrc(m_crcCalculator);
        if (!crcResult)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: read cannot calculate CRC for Metadata";
            return Result<void>::FromError(crcResult.Error());
        }
        if (s.crc != crcResult.Value())
        {
            Log.LogError() << "KvsImpl::deserialize_recover: read Metadata CRC is wrong";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // detect END OF TRANSACTION
        if ((s.magic == KVS_END) && (s.valueLength == 0U) && (s.keyLength == 0U) && (s.type == 0U))
        {
            break;
        }

        if ((s.magic != KVP_SYNC) || (s.valueLength == 0U) || (s.keyLength == 0U) || (s.type == 0U))
        {
            Log.LogError() << "KvsImpl::deserialize_recover: read no valid magic found";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // read Key
        temp.resize(s.keyLength);

        auto readKey = recoverData(buffer, temp.data(), s.keyLength);
        if (!readKey)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key was not read correctly";
            return Result<void>::FromError(readKey.Error());
        }

        // read Key crc

        uint32_t crcValue;

        auto readCrc = recoverData(
            buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key crc was not read correctly";
            return Result<void>::FromError(readCrc.Error());
        }

        // check Key crc
        auto crcResultRaw = m_crcCalculator->calc(temp.data(), s.keyLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key crc calculation failed";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        uint32_t crcToCheck = static_cast<uint32_t>(crcResultRaw.Value());

        if (crcValue != crcToCheck)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key crc check failed";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        kvs.value.resize(s.valueLength);

        auto readValue = recoverData(buffer, kvs.value.data(), s.valueLength);
        if (!readValue)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: value was not read correctly";
            return Result<void>::FromError(readValue.Error());
        }

        // read Value crc

        readCrc = recoverData(buffer, reinterpret_cast<uint8_t*>(&crcValue), static_cast<uint32_t>(sizeof(crcValue)));
        if (!readCrc)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key crc was not read correctly";
            return Result<void>::FromError(readCrc.Error());
        }

        // check value crc
        crcResultRaw = m_crcCalculator->calc(kvs.value.data(), s.valueLength, 0U, true);

        if (!crcResultRaw)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: value crc calculation failed";
            return Result<void>::FromError(crcResultRaw.Error());
        }

        crcToCheck = static_cast<uint32_t>(crcResultRaw.Value());

        if (crcValue != crcToCheck)
        {
            Log.LogError() << "KvsImpl::deserialize_recover: key crc check failed";
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // KVS pair is read successfully and put into the map

        kvs.type = s.type;
        // - key is copied here
        m_kvsRamDb[{ temp.begin(), temp.end() }] = kvs;
    }

    return Result<void>::FromValue();
}

Result<uint32_t>
KvsImpl::readData(Buffer& buffer, uint8_t* data, const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        Log.LogError() << "KVS readData internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        Log.LogError() << "KVS readData internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain = dataSize;
    uint32_t dataCursor = 0U;

    while (dataRemain > 0U)
    {
        uint32_t blockRemain = buffer.size - buffer.cursor;
        uint32_t minRemain = std::min(blockRemain, dataRemain);

        static_cast<void>(std::memcpy(&data[dataCursor], &buffer.memory[buffer.cursor], minRemain));

        dataRemain -= minRemain;
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            buffer.index++;
            buffer.cursor = 0U;

            // read next block
            auto result = m_pipe->read(buffer.memory, buffer.index, false);
            if (!result)
            {
                Log.LogError() << "KVS readData failed.";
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
KvsImpl::recoverData(Buffer& buffer, uint8_t* data, const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        Log.LogError() << "KvsImpl::recoverData internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        Log.LogError() << "KvsImpl::recoverData internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain = dataSize;
    uint32_t dataCursor = 0U;

    while (dataRemain > 0U)
    {
        uint32_t blockRemain = buffer.size - buffer.cursor;
        uint32_t minRemain = std::min(blockRemain, dataRemain);

        static_cast<void>(std::memcpy(&data[dataCursor], &buffer.memory[buffer.cursor], minRemain));

        dataRemain -= minRemain;
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            buffer.index++;
            buffer.cursor = 0U;

            // read next block
            auto result = m_pipe->recover(buffer.memory, buffer.index, true);
            if (!result)
            {
                Log.LogError() << "KvsImpl::recoverData failed.";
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
KvsImpl::writeData(Buffer& buffer, const uint8_t* data, const uint32_t dataSize) const
{
    CHRONO_MEASUREMENT;
    if (!data)
    {
        Log.LogError() << "KVS readData internal error : no data";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (!buffer.memory)
    {
        Log.LogError() << "KVS readData internal error : no buffer memory";
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint32_t dataRemain = dataSize;
    uint32_t dataCursor = 0U;

    while (dataRemain > 0U)
    {
        uint32_t blockRemain = buffer.size - buffer.cursor;
        uint32_t minRemain = std::min(blockRemain, dataRemain);

        static_cast<void>(std::memcpy(&buffer.memory[buffer.cursor], &data[dataCursor], minRemain));

        dataRemain -= minRemain;
        dataCursor += minRemain;

        // data is split across blocks
        if (dataRemain > 0U)
        {
            // write next block
            auto result = m_pipe->write(buffer.memory, buffer.index, buffer.size, false);
            if (!result)
            {
                Log.LogError() << "KVS writeData failed.";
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
    auto result = m_pipe->read(buffer.memory, 0U, false);
    if (!result)
    {
        Log.LogError() << "KVS file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    if (result.Value() >= headerSize)
    {
        static_cast<void>(std::memcpy(&fh, buffer.memory, headerSize));
        buffer.cursor = headerSize;

        auto crcResult = calcCrc(fh, m_crcCalculator);
        if (!crcResult)
        {
            return Result<void>::FromError(crcResult.Error());
        }

        if (crcResult.Value() != fh.crc)
        {
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // compare file header content
        auto idCompare = std::memcmp(fh.id, fileHeader.id, sizeof(fileHeader.id));
        auto versionCompare = std::memcmp(fh.version, fileHeader.version, sizeof(fileHeader.version));

        if (idCompare || versionCompare)
        {
            Log.LogError() << "KVS file header content does not match";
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
    auto result = m_pipe->recover(buffer.memory, 0U, true);
    if (!result)
    {
        Log.LogError() << "KvsImpl::recoverFileHeader file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    if (result.Value() >= headerSize)
    {
        static_cast<void>(std::memcpy(&fh, buffer.memory, headerSize));
        buffer.cursor = headerSize;

        auto crcResult = calcCrc(fh, m_crcCalculator);
        if (!crcResult)
        {
            return Result<void>::FromError(crcResult.Error());
        }

        if (crcResult.Value() != fh.crc)
        {
            return Result<void>::FromError(PerErrc::kValidationFailed);
        }

        // compare file header content
        auto idCompare = std::memcmp(fh.id, fileHeader.id, sizeof(fileHeader.id));
        auto versionCompare = std::memcmp(fh.version, fileHeader.version, sizeof(fileHeader.version));

        if (idCompare || versionCompare)
        {
            Log.LogError() << "KvsImpl::recoverFileHeader file header content does not match";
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
    auto result = Result<uint32_t>::FromValue();

    // read buffer index 0
    result = m_pipe->read(buffer.memory, 0U, false);
    if (!result)
    {
        Log.LogError() << "KVS file header page not able to read.";
        return Result<void>::FromError(result.Error());
    }

    // +1 for counting the blocks (buffer index is 0 based)
    fh.blockCount = buffer.index + 1U;

    auto crcResult = calcCrc(fh, m_crcCalculator);
    if (!crcResult)
    {
        return Result<void>::FromError(crcResult.Error());
    }

    fh.crc = crcResult.Value();

    static_cast<void>(std::memcpy(buffer.memory, &fh, headerSize));

    // write buffer index 0
    auto resultWrite = m_pipe->write(buffer.memory, 0U, buffer.size, false);
    if (!resultWrite)
    {
        Log.LogError() << "KVS file header writeData failed";
        return Result<void>::FromError(resultWrite.Error());
    }

    return Result<void>::FromValue();
}

uint64_t
KvsImpl::getSerializeSize() const noexcept
{
    CHRONO_MEASUREMENT;
    constexpr static uint64_t kvsMetaDataSize = sizeof(KvsMetaData);
    constexpr static uint64_t crcValueSize = sizeof(uint32_t);
    uint64_t totalSize { 0U };

    if (m_kvsRamDb.empty())
    {
        return 0U;
    }

    // Header
    totalSize += headerSize;

    // Elements
    for (auto it = m_kvsRamDb.begin(); it != m_kvsRamDb.end(); ++it)
    {
        auto elmSize = kvsMetaDataSize            // Meta data block
                       + it->first.size()         // key
                       + crcValueSize             // key crc
                       + it->second.value.size()  // value
                       + crcValueSize;            // value crc
        totalSize += static_cast<uint64_t>(elmSize);
    }

    // END of transmission
    totalSize += kvsMetaDataSize;
    uint64_t blockNum = (totalSize + (GlobalConstants::driverBlockSize - 1U)) / GlobalConstants::driverBlockSize;
    totalSize = blockNum * GlobalConstants::driverBlockSize;
    return totalSize;
}

uint64_t
KvsImpl::calculateFileGroupSize(uint64_t masterFileSize) const noexcept
{
    CHRONO_MEASUREMENT;
    auto extendedSize = m_pipe->getExtendedSize(masterFileSize);
    return (masterFileSize + extendedSize);
}

ara::core::Result<uint64_t>
KvsImpl::initFileGroupSize() noexcept
{
    CHRONO_MEASUREMENT;

    auto userDataPath = PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data());

    // Get the total occupied size of the user data directory
    auto totalDirSizeRes = FileSystemHelper::getOccupiedSize(
        userDataPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
    if (!totalDirSizeRes)
    {
        Log.LogError() << "KvsImpl::" << __func__ << "getOccupiedSize failed for" << userDataPath;
        return Result<uint64_t>::FromError(totalDirSizeRes.Error());
    }

    // Because we only care about the size of the contents of the user data directory for calculating the file group
    // size, we need to get the size of the user_data directory so we can deduct that from the occupied size calculation
    auto dirOnlySizeRes = FileSystemHelper::getOccupiedSizeSingleObject(userDataPath.c_str());
    if (!dirOnlySizeRes)
    {
        Log.LogError() << "KvsImpl::" << __func__ << "getOccupiedSizeSingleObject failed for" << userDataPath;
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
    uint64_t masterFileSize = getSerializeSize();
    uint64_t fileGroupSize = calculateFileGroupSize(masterFileSize);

    // Calculate the difference size and reserve that size
    int64_t deltaSize = static_cast<int64_t>(fileGroupSize) - static_cast<int64_t>(m_fileGroupSize);
    auto rsvResult = m_sizeObserver->reserveStorage(deltaSize);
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
        auto result = m_sizeObserver->cancelStorage(rsvid);
        return Result<void>::FromError(success.Error());
    }
    else
    {
        auto result = m_sizeObserver->confirmStorage(rsvid);
        if (!result)
        {
            return Result<void>::FromError(result.Error());
        }
        m_fileGroupSize += static_cast<uint64_t>(result.Value());
    }
    return Result<void>::FromValue();
}

ara::core::Result<uint32_t>
KvsImpl::calcCrc(const FileHeader& fh, std::shared_ptr<utils::CICrc> crcCalculator)
{
    CHRONO_MEASUREMENT;
    if (crcCalculator == nullptr)
    {
        return Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }

    uint64_t crcVal = 0U;
    auto result = crcCalculator->calc(
        reinterpret_cast<const uint8_t*>(fh.id), static_cast<uint32_t>(sizeof(fh.id)), crcVal, true);
    if (!result)
    {
        return ara::core::Result<uint32_t>::FromError(result.Error());
    }
    else
    {
        crcVal = result.Value();
    }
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
    return ara::core::Result<uint32_t>::FromValue(static_cast<uint32_t>(crcVal));
}

void
KvsImpl::DoRecoverCallback(const bool success) const noexcept
{
    ara::core::InstanceSpecifier kvsPort = ara::core::InstanceSpecifier(m_kvsConfig.name());
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<std::uint8_t> reportedInstances;

    auto reportKind = (success) ? ara::per::RecoveryReportKind::kKeyValueStorageRecovered
                                : ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed;

    PersistencyCallback::CallRecoveryReportCallback(kvsPort, reportKind, reportedElements, reportedInstances);
}

}  // namespace key_value_storage
