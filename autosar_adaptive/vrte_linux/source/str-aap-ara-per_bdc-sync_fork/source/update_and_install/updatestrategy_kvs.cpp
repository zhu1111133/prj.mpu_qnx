/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "updatestrategy_kvs.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/serializer.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>
#include <ara/core/set.h>
#include <ara/core/string.h>

#include <sstream>

using ara::core::Optional;
using ara::core::Set;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::KeyValueStorage;
using ara::per::PerErrc;

using config::RedundancyHandling;
using InitValueViewT = config::DataElement::InitValueViewT;

using utils::Log;
using utils::PerElementHelper;

namespace
{

ara::core::Result<void>
overWriteKvsPairNonArray(StringView key, StringView value, StringView type, ara::per::KeyValueStorage& kvs) noexcept
{
    using RetT = ara::core::Result<void>;

    std::stringstream valStream;
    if (type != "string")
    {
        std::string valStr { value.data(), value.size() };
        valStream = std::stringstream(valStr);
    }

    if (type == "uint8_t")
    {
        // use extended type so that stream is parsed as integer rather than character
        unsigned int val = 0U;
        valStream >> val;
        return kvs.SetValue(key, static_cast<std::uint8_t>(val));
    }
    else if (type == "uint16_t")
    {
        std::uint16_t val = 0U;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "uint32_t")
    {
        std::uint32_t val = 0U;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "uint64_t")
    {
        std::uint64_t val = 0U;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "int8_t")
    {
        // use extended type so that stream is parsed as integer rather than character
        int val = 0;
        valStream >> val;
        return kvs.SetValue(key, static_cast<std::int8_t>(val));
    }
    else if (type == "int16_t")
    {
        std::int16_t val = 0;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "int32_t")
    {
        std::int32_t val = 0;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "int64_t")
    {
        std::int64_t val = 0;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "bool")
    {
        bool val = false;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "float")
    {
        float val = 0.0f;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "double")
    {
        double val = 0.0;
        valStream >> val;
        return kvs.SetValue(key, val);
    }
    else if (type == "string")
    {
        // need to explicitly use string, otherwise will be deduced to SetValue<StringView>, causing linker error
        String val { value.data(), value.size() };
        return kvs.SetValue(key, val);
    }
    else
    {
        Log.LogError() << "updating kvs storage failed - wrong typename f_type - " << type << " f_value - " << value;
        // Type / value / key is not available
        return RetT::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<void>
overWriteKvsPairArray(StringView key, Span<const StringView> arrayValue, StringView type, ara::per::KeyValueStorage& kvs) noexcept
{
    using RetT = ara::core::Result<void>;

    Vector<std::uint8_t> vectorData;

    // we only support vector<uint8_t>, throw an exception and fail to overwrite if input is not compatible
    for (StringView elem : arrayValue)
    {
        std::uint8_t val = 0U;
        try
        {
            std::string elemStr { elem.data(), elem.size() };
            val = static_cast<std::uint8_t>(std::stoi(elemStr));
            vectorData.push_back(val);
        }
        catch (const std::exception& e)
        {
            Log.LogError() << "UpdateStrategyKvs::overWriteKvsPair for Key: " << key << " array element: " << elem
                           << " exception thrown when converting to intger from type '" << type << "':" << e.what();
            return RetT::FromError(PerErrc::kExtInternal);
        }
    }

    return kvs.SetValue(key, vectorData);
}

}  // namespace

namespace update_and_install
{

UpdateStrategyKvs::UpdateStrategyKvs(const config::KeyValueStorage& kvsConfig, std::shared_ptr<KeyValueStorage> kvs)
    : m_kvs(std::move(kvs))
    , m_kvsConfig { kvsConfig }
{ }

ara::core::Result<void>
UpdateStrategyKvs::updatePersistentData()
{
    CHRONO_MEASUREMENT;
    // variable to store the updated file
    Set<StringView> updateDone;

    // [SWS_PER_00388] When a new PortPrototype typed by a PersistencyKeyValueDatabaseInterface
    // is detected in an updated manifest, the Persistency shall create a Key-Value Storage
    auto mnOpt = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N);
    std::uint32_t cfgN = (mnOpt.has_value() ? mnOpt->asMOutOfN()->november() : 0U);
    bool isCrcConfigured = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value();
    if (!PerElementHelper::setup(
            PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data()), cfgN, isCrcConfigured))
    {
        Log.LogError() << "UpdateStrategyKvs::updatePersistentData unable to create folder";
        // Unable to create folder
        return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    // Collect the configurations
    auto retStatus = ara::core::Result<void>::FromValue();

    config::StorageUpdateStrategy config_updateStrategyCol = m_kvsConfig.updateStrategy();

    for (auto&& dataElement : m_kvsConfig.dataElements())
    {
        auto retStatusLoop = ara::core::Result<void>::FromValue();
        static_cast<void>(updateDone.insert(dataElement.key()));

        Optional<config::ElementUpdateStrategy> config_updateStrategyelem = dataElement.updateStrategy();

        // TODO error checking completely missing

        // Element level update strategy takes precedence over collection level
        //                col = no      col = keep    col = del
        //    elem = no   key1=??       key2=keep     key3=del
        //    elem = keep key4=keep     key5=keep     key6=keep
        //    elem = del  key7=del      key8=del      key9=del
        //    elem = over key10=over    key11=over    key12=over
        if (!config_updateStrategyelem.has_value())
        {
            // [SWS_PER_00380] An update strategy defined for a single key (PersistencyKeyValuePair.updateStrategy,
            // PersistencyDataElement.updateStrategy) shall always be preferred over the update strategy defined for the
            // enclosing Key-Value Storage (PersistencyDeployment.updateStrategy, PersistencyInterface.updateStrategy).
            // The latter shall only be used if the former does not exist.
            if (config_updateStrategyCol == config::StorageUpdateStrategy::KEEP_EXISTING)
            {
                retStatusLoop = keepExistingKvsPair(dataElement.key(), dataElement.initValue(), dataElement.valueType());
                if (!retStatusLoop)
                {
                    Log.LogError() << "UpdateStrategyKvs::updatePersistentData collection level - keepExisting";
                    retStatus = retStatusLoop;
                }
            }
            else if (config_updateStrategyCol == config::StorageUpdateStrategy::DELETE)
            {
                retStatusLoop = m_kvs->RemoveKey(dataElement.key());
                if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
                {
                    Log.LogError() << "UpdateStrategyKvs::updatePersistentData collection level - delete";
                    retStatus = retStatusLoop;
                }
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::KEEP_EXISTING)
        {
            // updateStrategy = keepexisting should be followed
            retStatusLoop = keepExistingKvsPair(dataElement.key(), dataElement.initValue(), dataElement.valueType());
            if (!retStatusLoop)
            {
                Log.LogError() << "UpdateStrategyKvs::updatePersistentData element level - keepExisting";
                retStatus = retStatusLoop;
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::DELETE)
        {
            // updateStrategy = delete should be followed
            retStatusLoop = m_kvs->RemoveKey(dataElement.key());
            if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
            {
                Log.LogError() << "UpdateStrategyKvs::updatePersistentData element level - delete";
                retStatus = retStatusLoop;
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::OVERWRITE)
        {
            // updateStrategy = overwrite should be followed
            if (dataElement.initValue().has_value())
            {
                retStatusLoop = overWriteKvsPair(dataElement.key(), *dataElement.initValue(), dataElement.valueType());
            }
            else
            {
                retStatusLoop = overWriteKvsPair(dataElement.key(), "", dataElement.valueType());
            }
            if (!retStatusLoop)
            {
                Log.LogError() << "UpdateStrategyKvs::updatePersistentData element level - overwrite";
                retStatus = retStatusLoop;
            }
        }
    }

    // Get the KVS and iterate over the KVS keys and check if it is updated or not by checking variable updateDone
    auto getAllKeysRes = m_kvs->GetAllKeys();
    if (!getAllKeysRes.HasValue())
    {
        Log.LogError() << "UpdateStrategyKvs::" << __func__ << " failed to get key";
        return ara::core::Result<void>::FromError(getAllKeysRes.Error());
    }

    for (StringView key : getAllKeysRes.Value())
    {
        auto retStatusLoop = ara::core::Result<void>::FromValue();
        if (updateDone.count(key) == 0U)
        {
            // update is not done for this Key and this key would be not exist in manifest and
            // might have created dynamically.Hence use the Collection level update configuration

            // KEEP_EXISTING is a no-op, we don't need to do anything to keep the key we have
            // if (config_updatestrategyCol == config::StorageUpdateStrategy::KEEP_EXISTING) {}

            if (config_updateStrategyCol == config::StorageUpdateStrategy::DELETE)
            {
                //[SWS_PER_00391] When an existing key of a Key-Value Storage cannot be associated with any
                // PersistencyKeyValueDatabaseInterface.
                // dataElement or PersistencyKeyValueDatabase.keyValuePair in an updated manifest, and the update
                // strategy of the PersistencyKeyValueDatabase or PersistencyKeyValueDatabaseInterface corresponding to
                // the Key-Value Storage is delete, the Persistency shall remove the entry for that key from the
                // Key-Value Storage
                retStatusLoop = m_kvs->RemoveKey(key);
                if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
                {
                    Log.LogError() << "UpdateStrategyKvs::updatePersistentData non configured key, collection level - "
                                      "delete";
                    retStatus = retStatusLoop;
                }
            }
        }
    }

    auto retSync = m_kvs->SyncToStorage();
    if (!retSync)
    {
        Log.LogError() << "UpdateStrategyKvs SyncToStorage failed.";
        retStatus = retSync;
    }

    return retStatus;
}

ara::core::Result<void>
UpdateStrategyKvs::keepExistingKvsPair(ara::core::StringView key,
                                       const Optional<InitValueViewT>& valueOpt,
                                       ara::core::StringView type) const
{
    CHRONO_MEASUREMENT;
    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();
    //  this is only valid because KeyExists() returns always an value
    auto keyVal = m_kvs->KeyExists(key).Value();
    if (!keyVal)
    {
        // In case the there is no initValue, the keys are present only in the file system and not in the manifest.
        // Since the collection level updatestrategy = keep_existing, we need to retain the key value pair.
        // So no actions are done.
        if (valueOpt.has_value())
        {
            // [SWS_PER_00390] When a PersistencyKeyValueDatabaseInterface.dataElement and/or a
            // PersistencyKeyValueDatabase.keyValuePair with a new key is detected in an updated manifest, the
            // Persistency shall create a new entry in the Key-Value Storage
            retVal = overWriteKvsPair(key, *valueOpt, type);
        }
    }
    return retVal;
}

ara::core::Result<void>
UpdateStrategyKvs::overWriteKvsPair(ara::core::StringView key, const InitValueViewT& value, ara::core::StringView type) const
{
    CHRONO_MEASUREMENT;
    // [SWS_PER_00275] When an existing key of a Key-Value Storage can be associated with a
    // PersistencyKeyValueDatabaseInterface.dataElement or PersistencyKeyValueDatabase.keyValuePair in an updated
    // manifest, and the update strategy is overwrite, the Persistency shall replace the entry in the Key-Value Storage
    // with the new type and value
    if (ara::core::holds_alternative<StringView>(value))
    {
        StringView val = *ara::core::get_if<StringView>(&value);
        return overWriteKvsPairNonArray(key, val, type, *m_kvs);
    }
    else if (ara::core::holds_alternative<Span<const StringView>>(value))
    {
        Span<const StringView> val = *ara::core::get_if<Span<const StringView>>(&value);
        return overWriteKvsPairArray(key, val, type, *m_kvs);
    }
    else  // required by MISRA 6-4-2
    {
        // unreachable because variant only has 2 states, and can't be valueless-by-exception
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
}

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::KeyValueStorage& kvsConfig, std::shared_ptr<ara::per::KeyValueStorage> kvs)
{
    return std::make_shared<UpdateStrategyKvs>(kvsConfig, kvs);
}

}  // namespace update_and_install
