/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_container.h"

#include "config/config.h"
#include <ara/core/result.h>

#include <utils/logging.h>

namespace persistency
{

using ara::per::PerErrc;

using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Optional;
using ara::core::StringView;

PersistencyContainer::KvsMapT&
PersistencyContainer::persistencyKvsMap() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static KvsMapT km {};
    return km;
}

PersistencyContainer::FsMapT&
PersistencyContainer::persistencyFsMap() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static FsMapT fm {};
    return fm;
}

bool
PersistencyContainer::containsFs(const ara::core::InstanceSpecifier& fsSpecifier) noexcept
{
    auto fsConfigOpt { config::Config().fileStorage(fsSpecifier) };
    if (!fsConfigOpt.has_value())
    {
        return false;
    }
    auto it { persistencyFsMap().find(fsConfigOpt->name()) };
    if (it == persistencyFsMap().end())
    {
        return false;
    }
    else
    {
        return true;
    }
}

Optional<std::shared_ptr<IPersistencyFileStorage>>
PersistencyContainer::getFs(const config::FileStorage& fs) noexcept
{
    auto it { persistencyFsMap().find(fs) };
    if (it == persistencyFsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Port name '" << fs.name() << "' not in FS container";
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
    auto it { persistencyFsMap().find(fsPortName) };
    if (it == persistencyFsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Port name '" << fsPortName << "' not in FS container";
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
    auto fsConfigOpt { config::Config().fileStorage(fsSpecifier) };
    if (!fsConfigOpt.has_value())
    {
        ARA_PER_LOG_DEBUG() << "Instance specifier '" << fsSpecifier << "' is not a configured FS";
        return ara::core::nullopt;
    }
    auto it { persistencyFsMap().find(fsConfigOpt->name()) };
    if (it == persistencyFsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Instance specifier '" << fsSpecifier << "' not in FS container";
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
    return persistencyFsMap();
}

ara::core::Result<void>
PersistencyContainer::setFs(const config::FileStorage& fsConfig, const std::shared_ptr<IPersistencyFileStorage>& fs) noexcept
{
    try
    {
        persistencyFsMap()[fsConfig.name()] = fs;
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(sizeof(fs), "std::shared_ptr appended to map");
        ara::core::Result<void>::FromError(ara::per::PerErrc::kExtInternal);
    }
    return ara::core::Result<void>::FromValue();
}

bool
PersistencyContainer::containsKvs(const ara::core::InstanceSpecifier& kvsSpecifier) noexcept
{
    auto kvsConfigOpt { config::Config().keyValueStorage(kvsSpecifier) };
    if (!kvsConfigOpt.has_value())
    {
        return false;
    }
    auto it { persistencyKvsMap().find(kvsConfigOpt->name()) };
    if (it == persistencyKvsMap().end())
    {
        return false;
    }
    else
    {
        return true;
    }
}

Optional<std::shared_ptr<IPersistencyKvsStorage>>
PersistencyContainer::getKvs(const config::KeyValueStorage& kvs) noexcept
{
    auto it { persistencyKvsMap().find(kvs) };
    if (it == persistencyKvsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Port name '" << kvs.name() << "' not in KVS container";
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
    auto it { persistencyKvsMap().find(kvsPortName) };
    if (it == persistencyKvsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Port name '" << kvsPortName << "' not in KVS container";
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
    auto kvsConfigOpt { config::Config().keyValueStorage(kvsSpecifier) };
    if (!kvsConfigOpt.has_value())
    {
        ARA_PER_LOG_DEBUG() << "Instance specifier '" << kvsSpecifier << "' is not a configured KVS";
        return ara::core::nullopt;
    }
    auto it { persistencyKvsMap().find(kvsConfigOpt->name()) };
    if (it == persistencyKvsMap().end())
    {
        ARA_PER_LOG_DEBUG() << "Instance specifier '" << kvsSpecifier << "' not in KVS container";
        return ara::core::nullopt;
    }
    else
    {
        return it->second;
    }
}

Optional<std::shared_ptr<IPersistencyKvsStorage>>
// coverity[autosar_cpp14_a8_4_11_violation] Smart pointer usage is necessary for searching purpose.
PersistencyContainer::getKvs(std::shared_ptr<void> kvsImpl) noexcept
{
    for (auto&& it : PersistencyContainer::getKvsMap())
    {
        if (it.second->getKvsImpl() == kvsImpl)
        {
            return it.second;
        }
    }

    ARA_PER_LOG_DEBUG() << "KVS Impl '" << kvsImpl.get() << "' not in KVS container";
    return ara::core::nullopt;
}

ara::core::Result<void>
PersistencyContainer::setKvs(const config::KeyValueStorage& kvsConfig,
                             const std::shared_ptr<IPersistencyKvsStorage>& kvs) noexcept
{
    try
    {
        persistencyKvsMap()[kvsConfig.name()] = kvs;
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(sizeof(kvs), "std::shared_ptr appended to map");
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
    return ara::core::Result<void>::FromValue();
}

const PersistencyContainer::KvsMapT&
PersistencyContainer::getKvsMap() noexcept
{
    return persistencyKvsMap();
}

void
PersistencyContainer::clear() noexcept
{
    persistencyKvsMap().clear();
    persistencyFsMap().clear();
}

}  // namespace persistency
