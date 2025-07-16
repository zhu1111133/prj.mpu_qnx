/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ipersistency_file_storage.h"
#include "ipersistency_keyvalue_storage.h"
#include "persistency.h"
#include "persistency_container.h"

#include "config/config.h"
#include "update_and_install/IVersionPersistency.h"
#include "utils/chrono_measurement.h"
#include "utils/execution_client.h"
#include "utils/logging.h"

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/shared_handle.h>
#include <ara/per/update.h>

#include <ara/core/initialization.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>

namespace persistency
{

using ara::per::PerErrc;

using persistency::PersistencyContainer;

using utils::Log;
using utils::make_ExecutionClientExt;

using namespace ara::core;

// This function will be called by ara::core::Initialize(), if it is part of a
// loaded shared library. The feature set contains already loaded
// initialization features.
extern "C" void
ara_core_fcinit(ara::core::Set<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result)
{
    CHRONO_MEASUREMENT;

    if ((nullptr == features) || (nullptr == result))
    {
        std::cerr << "librb-per: init invalid arguments\n";
        return;
    }
    ara::core::Set<ara::core::String> needed {
        "librb-aralog_logging",
    };

    std::cout << "librb-per: init invoked\n";

    /**
     * Check if all the features that are needed for the initialization are
     * present and return with DEP_NEEDED, if that is not the case.
     **/
    if (std::all_of(needed.cbegin(), needed.cend(), [features](const ara::core::String& s) {
            return features->find(s) != features->end();
        }))
    {
        auto init = Persistency::initialize();
        if (init)
        {
            std::cout << "librb-per: initialize success.\n";

            /** !!!
             * The ara::core::String here is important,
             * QCC will do strange things when a string literal is passed!
             **/
            features->insert(ara::core::String("librb-per"));
            result->EmplaceValue(ara::core::InitializationStatus::DONE);
        }
        else
        {
            std::cerr << "librb-per: initialize failed.\n";
            // change to ara::core::CoreInitErrc::kInitializationFuncError when ara::core is supporting it
            result->EmplaceError(PerErrc::kExtInternal);
        }

        return;
    }

    std::cout << "librb-per: deferred, needed feature missing\n";
    /**
     * This function will be called again until it returns DONE, an error
     * occurs or the dependencies cannot be resolved.
     **/
    result->EmplaceValue(ara::core::InitializationStatus::DEP_NEEDED);
}

// Deinitialization functions are invoked in the reverse order, that the
// inititialization functions returned DONE.
extern "C" void
ara_core_fcdeinit(ara::core::Result<void>* result)
{
    CHRONO_MEASUREMENT;
    std::cout << "librb-per: deinit invoked\n";

    if (!result)
    {
        std::cerr << "librb-per: deinit invalid argument\n";
        return;
    }

    *result = Persistency::deinitialize();
}

// out of line initialization
bool Persistency::initialized = false;
bool Persistency::configLoaded = false;
bool Persistency::storagesInstalled = false;

std::mutex Persistency::lock {};

ara::core::Result<void>
Persistency::initialize()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(lock);

    auto result = ara::core::Result<void>::FromValue();

    if (isInitialized())
    {
        Log.LogDebug() << "Persistency::initialize already initialized";
        return result;
    }

    // load config from IPC and store it in the ECUCFG config container
    result = initConfig();
    if (!result)
    {
        Log.LogError() << "Persistency::initialize initialize config failed";
        return result;
    }
    initialized = true;
    result.EmplaceValue();
    return result;
}

ara::core::Result<bool>
Persistency::loadConfig(const bool installStorages, bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(lock);

    if (Persistency::configLoaded)
    {
        if (Persistency::storagesInstalled)
        {
            Log.LogDebug() << "Persistency::" << __func__ << "- config already loaded and installed";
            return Result<bool>::FromValue(false);  // Config already loaded, return false
        }
        else if (!installStorages)
        {
            Log.LogDebug() << "Persistency::" << __func__ << "- config already loaded";
            return Result<bool>::FromValue(false);  // Config already loaded, return false
        }
    }
    else
    {
        Log.LogDebug() << "Persistency::" << __func__ << "- loading persistency config";

        // Create persistency objects
        auto result = initPersistency();
        if (!result)
        {
            Log.LogError() << "Persistency::" << __func__ << "- initPersistency() failed";
            return Result<bool>::FromError(result.Error());
        }
    }

    // Initialise (install) storages if needed
    if (!Persistency::storagesInstalled && installStorages)
    {
        Log.LogDebug() << "Persistency::" << __func__ << "- installing persistency config";

        auto result = installPersistency(appInitiatedRecoveryInProgress);
        if (!result)
        {
            Log.LogError() << "Persistency::" << __func__ << "- installPersistency() failed";
            return Result<bool>::FromError(result.Error());
        }
    }

    // Save the version details
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    if (!result)
    {
        Log.LogError() << "Persistency::" << __func__ << "- cleanUpPersistencyStorageInfo failed";
        return Result<bool>::FromError(result.Error());
    }

    Log.LogDebug() << "Persistency::" << __func__ << "- save persistency version";
    result = update_and_install::savePersistencyStorageInfo();
    if (!result)
    {
        Log.LogError() << "Persistency::" << __func__ << "- savePersistencyStorageInfo failed";
        return Result<bool>::FromError(result.Error());
    }

    // Init was successful

    if (!Persistency::configLoaded)
    {
        Persistency::configLoaded = true;
    }

    if (!Persistency::storagesInstalled && installStorages)
    {
        Persistency::storagesInstalled = true;
    }

    // Config was loaded in this function call, return true
    return Result<bool>::FromValue(true);
}

void
Persistency::unloadConfig()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(lock);

    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;
    static_cast<void>(PersistencyContainer::clear());
}

ara::core::Result<void>
Persistency::deinitialize()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(lock);

    initialized = false;
    static_cast<void>(PersistencyContainer::clear());

    return ara::core::Result<void>::FromValue();
}

bool
Persistency::isInitialized()
{
    return initialized;
}

ara::core::Result<void>
Persistency::initConfig()
{
    CHRONO_MEASUREMENT;
    auto result = ara::core::Result<void>::FromValue();

    // initialize configuration
    auto configRes = config::getConfig();
    if (!configRes.HasValue())
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " config initialization failed";
        result.EmplaceError(configRes.Error());
    }

    return result;
}

ara::core::Result<void>
Persistency::initPersistency()
{
    CHRONO_MEASUREMENT;
    auto result = ara::core::Result<void>::FromValue();

    for (auto&& fsConfig : config::Config().fileStorages())
    {
        auto fs = make_FileStorage(fsConfig);
        if (fs == nullptr)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " make_FileStorage failed for: " << fsConfig.name();
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
        else
        {
            static_cast<void>(PersistencyContainer::setFs(fsConfig, fs));
            Log.LogDebug() << ARA_PER_PRETTY_FUNCTION << " FS added to map: " << fsConfig.name();
        }
    }

    if (!result.HasValue())
    {
        return result;
    }

    for (auto&& kvsConfig : config::Config().keyValueStorages())
    {
        auto kvs = make_KvsStorage(kvsConfig);
        if (kvs == nullptr)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " make_KvsStorage failed for: " << kvsConfig.name();
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
        else
        {
            static_cast<void>(PersistencyContainer::setKvs(kvsConfig, kvs));
            Log.LogDebug() << ARA_PER_PRETTY_FUNCTION << " KVS added to map: " << kvsConfig.name();
        }
    }

    return result;
}

ara::core::Result<void>
Persistency::installPersistency(bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    auto result = ara::core::Result<void>::FromValue();

    for (auto&& pair : PersistencyContainer::getKvsMap())
    {
        const std::shared_ptr<IPersistencyKvsStorage>& kvs = pair.second;

        // Install/Update storage
        result = kvs->update(appInitiatedRecoveryInProgress);
        if (result)
        {
            Log.LogDebug() << "Persistency::" << __func__ << "KVS Install/Update successful for" << pair.first;
        }
        else
        {
            Log.LogError() << "Persistency::" << __func__ << "KVS Install/Update failed for" << pair.first;
            return result;
        }
    }

    for (auto&& pair : PersistencyContainer::getFsMap())
    {
        const std::shared_ptr<IPersistencyFileStorage>& fs = pair.second;

        // Install/Update storage
        result = fs->update(appInitiatedRecoveryInProgress);
        if (result)
        {
            Log.LogDebug() << "Persistency::" << __func__ << "FS Install/Update successful for" << pair.first;
        }
        else
        {
            Log.LogError() << "Persistency::" << __func__ << "FS Install/Update failed for" << pair.first;
            return result;
        }
    }

    return result;
}

}  // namespace persistency
