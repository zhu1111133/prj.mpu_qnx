/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "updatestrategy_kvs.h"

#include "key_value_storage/kvs_impl.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"
#include "utils/serializer.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>
#include <ara/core/string.h>

#include <cinttypes>
#include <limits>
#include <set>
#include <sstream>

using ara::core::Optional;
using ara::core::Span;
using ara::core::StringView;

using ara::per::KeyValueStorage;
using ara::per::PerErrc;

using config::RedundancyHandling;
using InitValueViewT = config::DataElement::InitValueViewT;

using utils::PerElementHelper;

namespace
{
// RULECHECKER_comment(4, 2, check_max_instructions, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", false)
// RULECHECKER_comment(3, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", false)
// RULECHECKER_comment(2, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
// RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false)
ara::core::Result<void>
overWriteKvsPairNonArray(StringView key, StringView value, StringView type, ara::per::KeyValueStorage& kvs) noexcept
{
    using RetT = ara::core::Result<void>;

    std::string valStr { value.data(), value.size() };

    if (type == "uint8_t")
    {
        // use extended type so that stream is parsed as integer rather than character
        unsigned int val { 0U };
        if (!std::sscanf(valStr.c_str(), "%u", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        if (std::numeric_limits<uint8_t>::max() < val)
        {
            return ara::core::Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        return kvs.SetValueLocal(key, static_cast<std::uint8_t>(val));
    }
    else if (type == "uint16_t")
    {
        std::uint16_t val { 0U };
        if (!std::sscanf(valStr.c_str(), "%hu", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "uint32_t")
    {
        std::uint32_t val { 0U };
        if (!std::sscanf(valStr.c_str(), "%u", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "uint64_t")
    {
        std::uint64_t val { 0U };
        if (!std::sscanf(valStr.c_str(), "%" SCNu64, &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "int8_t")
    {
        // use extended type so that stream is parsed as integer rather than character
        int val { 0 };
        if (!std::sscanf(valStr.c_str(), "%d", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        if ((val < std::numeric_limits<int8_t>::min()) || (std::numeric_limits<int8_t>::max() < val))
        {
            return ara::core::Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        return kvs.SetValueLocal(key, static_cast<std::int8_t>(val));
    }
    else if (type == "int16_t")
    {
        std::int16_t val { 0 };
        if (!std::sscanf(valStr.c_str(), "%hd", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "int32_t")
    {
        std::int32_t val { 0 };
        if (!std::sscanf(valStr.c_str(), "%d", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "int64_t")
    {
        std::int64_t val { 0 };
        if (!std::sscanf(valStr.c_str(), "%" SCNd64, &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "bool")
    {
        bool val;
        int valTemp {};
        if (!std::sscanf(valStr.c_str(), "%d", &valTemp))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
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
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "float")
    {
        float val { 0.0f };
        if (!std::sscanf(valStr.c_str(), "%f", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "double")
    {
        double val { 0.0 };
        if (!std::sscanf(valStr.c_str(), "%lf", &val))
        {
            ARA_PER_LOG_ERROR() << "converting data failed - f_type - " << type << " f_value - " << value;
            return RetT::FromError(PerErrc::kExtInternal);
        }
        return kvs.SetValueLocal(key, val);
    }
    else if (type == "string")
    {
        // need to explicitly use string, otherwise will be deduced to SetValueLocal<StringView>, causing linker error
        ara::core::String val;
        try
        {
            val = value;
        }
        catch (std::bad_alloc&)
        {
            ARA_PER_LOG_ALLOC_FAILED(value.size(), "ara::core::String");
            return ara::core::Result<void>::FromError(ara::per::PerErrc::kExtInternal);
        }

        return kvs.SetValueLocal(key, val);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "updating kvs storage failed - wrong typename f_type - " << type << " f_value - " << value;
        // Type / value / key is not available
        return RetT::FromError(PerErrc::kExtInternal);
    }
}

/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<void>
overWriteKvsPairArray(StringView key, Span<const StringView> arrayValue, StringView type, ara::per::KeyValueStorage& kvs) noexcept
{
    using RetT = ara::core::Result<void>;

    ara::core::Vector<std::uint8_t> vectorData {};

    // we only support vector<uint8_t>, throw an exception and fail to overwrite if input is not compatible
    for (StringView elem : arrayValue)
    {
        try
        {
            std::string elemStr { elem.data(), elem.size() };
            int val { std::stoi(elemStr) }; // ara::core::stoi aborts when an unexpected value is set - not good in this case
            if ((val < static_cast<int>(std::numeric_limits<uint8_t>::min())) ||
                (static_cast<int>(std::numeric_limits<uint8_t>::max()) < val))
            {
                return ara::core::Result<void>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
            vectorData.push_back(static_cast<std::uint8_t>(val));
        }
        catch (const std::invalid_argument& e)
        {
            // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
            ARA_PER_LOG_ERROR() << "for Key: " << key << " array element: " << elem
                                << " exception thrown when converting to integer from type '" << type
                                << "':" << e.what();
            return RetT::FromError(PerErrc::kExtInternal);
        }
        catch (const std::out_of_range& e)
        {
            // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
            ARA_PER_LOG_ERROR() << "for Key: " << key << " array element: " << elem
                                << " exception thrown when converting to integer from type '" << type
                                << "':" << e.what();
            return RetT::FromError(PerErrc::kExtInternal);
        }
    }

    return kvs.SetValueLocal(key, vectorData);
}

}  // namespace

namespace update_and_install
{

UpdateStrategyKvs::UpdateStrategyKvs(const config::KeyValueStorage& kvsConfig,
                                     std::shared_ptr<key_value_storage::KvsImpl> kvs)
    : UpdateStrategyStorage {}
    , m_kvs(std::move(kvs))
    , m_kvsConfig { kvsConfig }
{ }

// RULECHECKER_comment(2, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
/* RULECHECKER_comment(1, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", false) */
ara::core::Result<void>
UpdateStrategyKvs::updatePersistentData()
{
    CHRONO_MEASUREMENT;
    // variable to store the updated file
    std::set<StringView> updateDone {};

    // [SWS_PER_00388] When a new PortPrototype typed by a PersistencyKeyValueDatabaseInterface
    // is detected in an updated manifest, the Persistency shall create a Key-Value Storage
    auto mnOpt { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgN { (mnOpt.has_value() ? mnOpt->asMOutOfN()->november() : 0U) };
    bool isCrcConfigured { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value() };
    if (!PerElementHelper::setup(
            PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data()), cfgN, isCrcConfigured))
    {
        ARA_PER_LOG_ERROR() << "unable to create folder";
        // Unable to create folder
        return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    // Collect the configurations
    auto retStatus { ara::core::Result<void>::FromValue() };

    config::StorageUpdateStrategy config_updateStrategyCol { m_kvsConfig.updateStrategy() };

    for (auto&& dataElement : m_kvsConfig.dataElements())
    {
        auto retStatusLoop { ara::core::Result<void>::FromValue() };
        static_cast<void>(updateDone.insert(dataElement.key()));

        Optional<config::ElementUpdateStrategy> config_updateStrategyelem { dataElement.updateStrategy() };

        // TODO error checking completely missing

        // Element level update strategy takes precedence over collection level
        //                col = no      col = keep    col = del
        //  elem = no     key1=??       key2=keep     key3=del
        //  elem = keep   key4=keep     key5=keep     key6=keep
        //  elem = del    key7=del      key8=del      key9=del
        //  elem = over   key10=over    key11=over    key12=over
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
                    ARA_PER_LOG_ERROR() << "collection level - keepExisting";
                    retStatus = retStatusLoop;
                }
            }
            else  // config_updateStrategyCol == config::StorageUpdateStrategy::DELETE
            {
                retStatusLoop = m_kvs->RemoveKeyLocal(dataElement.key());
                if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
                {
                    ARA_PER_LOG_ERROR() << "collection level - delete";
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
                ARA_PER_LOG_ERROR() << "element level - keepExisting";
                retStatus = retStatusLoop;
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::DELETE)
        {
            // updateStrategy = delete should be followed
            retStatusLoop = m_kvs->RemoveKeyLocal(dataElement.key());
            if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
            {
                ARA_PER_LOG_ERROR() << "element level - delete";
                retStatus = retStatusLoop;
            }
        }
        else  // config_updateStrategyelem == config::ElementUpdateStrategy::OVERWRITE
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
                ARA_PER_LOG_ERROR() << "element level - overwrite";
                retStatus = retStatusLoop;
            }
        }
    }

    // Get the KVS and iterate over the KVS keys and check if it is updated or not by checking variable updateDone
    auto getAllKeysRes { m_kvs->GetAllKeysImpl() };
    if (!getAllKeysRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to get key";
        return ara::core::Result<void>::FromError(getAllKeysRes.Error());
    }

    for (StringView key : getAllKeysRes.Value())
    {
        auto retStatusLoop { ara::core::Result<void>::FromValue() };
        if (updateDone.count(key) == 0U)
        {
            // update is not done for this Key and this key would be not exist in manifest and
            // might have created dynamically.Hence use the Collection level update configuration

            // KEEP_EXISTING is a no-op, we don't need to do anything to keep the key we have

            if (config_updateStrategyCol == config::StorageUpdateStrategy::DELETE)
            {
                //[SWS_PER_00391] When an existing key of a Key-Value Storage cannot be associated with any
                // PersistencyKeyValueDatabaseInterface.
                // dataElement or PersistencyKeyValueDatabase.keyValuePair in an updated manifest, and the update
                // strategy of the PersistencyKeyValueDatabase or PersistencyKeyValueDatabaseInterface corresponding to
                // the Key-Value Storage is delete, the Persistency shall remove the entry for that key from the
                // Key-Value Storage
                retStatusLoop = m_kvs->RemoveKeyLocal(key);
                if ((!retStatusLoop) && (retStatusLoop.Error() != PerErrc::kKeyNotFound))
                {
                    ARA_PER_LOG_ERROR() << "non configured key, collection level - delete";
                    retStatus = retStatusLoop;
                }
            }
        }
    }

    auto retSync = m_kvs->SyncToStorageLocal();
    if (!retSync)
    {
        ARA_PER_LOG_ERROR() << "SyncToStorageLocal failed.";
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
    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };
    //  this is only valid because KeyExists() returns always an value
    auto keyVal { m_kvs->KeyExistsImpl(key).Value() };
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
        StringView val { *ara::core::get_if<StringView>(&value) };
        return overWriteKvsPairNonArray(key, val, type, *m_kvs);
    }
    else  // The variant InitValueViewT only has 2 states, so the type is Span<const StringView>
    {
        // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
        // coverity[dereference] Because nullptr is never returned by design.
        Span<const StringView> val { *ara::core::get_if<Span<const StringView>>(&value) };
        return overWriteKvsPairArray(key, val, type, *m_kvs);
    }
}

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::KeyValueStorage& kvsConfig, std::shared_ptr<key_value_storage::KvsImpl> kvs)
{
    return std::make_shared<UpdateStrategyKvs>(kvsConfig, kvs);
}

}  // namespace update_and_install
