/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_container.h"

#include "config/config.h"

#include <utils/logging.h>

namespace persistency
{

using ara::per::PerErrc;

using utils::Log;

using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Optional;
using ara::core::StringView;

PersistencyContainer::FsMapT PersistencyContainer::persistencyFsMap;
PersistencyContainer::KvsMapT PersistencyContainer::persistencyKvsMap;

Optional<std::shared_ptr<IPersistencyFileStorage>>
PersistencyContainer::getFs(const config::FileStorage& fs) noexcept
{
    auto it = persistencyFsMap.find(fs);
    if (it == persistencyFsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Port name '" << fs.name() << "' not in FS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

Optional<std::shared_ptr<IPersistencyFileStorage>>
PersistencyContainer::getFs(StringView fsPortName) noexcept
{
    auto it = persistencyFsMap.find(fsPortName);
    if (it == persistencyFsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Port name '" << fsPortName << "' not in FS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

Optional<std::shared_ptr<IPersistencyFileStorage>>
PersistencyContainer::getFs(const InstanceSpecifier& fsSpecifier) noexcept
{
    auto fsConfigOpt = config::Config().fileStorage(fsSpecifier);
    if (!fsConfigOpt.has_value())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Instance specifier '" << fsSpecifier << "' is not a configured FS";
        return ara::core::nullopt;
    }
    auto it = persistencyFsMap.find(fsConfigOpt->name());
    if (it == persistencyFsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Instance specifier '" << fsSpecifier << "' not in FS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

const PersistencyContainer::FsMapT&
PersistencyContainer::getFsMap() noexcept
{
    return persistencyFsMap;
}

void
PersistencyContainer::setFs(const config::FileStorage& fsConfig, const std::shared_ptr<IPersistencyFileStorage>& fs) noexcept
{
    persistencyFsMap[fsConfig.name()] = fs;
}

Optional<std::shared_ptr<IPersistencyKvsStorage>>
PersistencyContainer::getKvs(const config::KeyValueStorage& kvs) noexcept
{
    auto it = persistencyKvsMap.find(kvs);
    if (it == persistencyKvsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Port name '" << kvs.name() << "' not in KVS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

Optional<std::shared_ptr<IPersistencyKvsStorage>>
PersistencyContainer::getKvs(StringView kvsPortName) noexcept
{
    auto it = persistencyKvsMap.find(kvsPortName);
    if (it == persistencyKvsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Port name '" << kvsPortName << "' not in KVS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

Optional<std::shared_ptr<IPersistencyKvsStorage>>
PersistencyContainer::getKvs(const InstanceSpecifier& kvsSpecifier) noexcept
{
    auto kvsConfigOpt = config::Config().keyValueStorage(kvsSpecifier);
    if (!kvsConfigOpt.has_value())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Instance specifier '" << kvsSpecifier
                      << "' is not a configured KVS";
        return ara::core::nullopt;
    }
    auto it = persistencyKvsMap.find(kvsConfigOpt->name());
    if (it == persistencyKvsMap.end())
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " Instance specifier '" << kvsSpecifier << "' not in KVS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

void
PersistencyContainer::setKvs(const config::KeyValueStorage& kvsConfig,
                             const std::shared_ptr<IPersistencyKvsStorage>& kvs) noexcept
{
    persistencyKvsMap[kvsConfig.name()] = kvs;
}

const PersistencyContainer::KvsMapT&
PersistencyContainer::getKvsMap() noexcept
{
    return persistencyKvsMap;
}

void
PersistencyContainer::clear() noexcept
{
    persistencyKvsMap.clear();
    persistencyFsMap.clear();
}

}  // namespace persistency
