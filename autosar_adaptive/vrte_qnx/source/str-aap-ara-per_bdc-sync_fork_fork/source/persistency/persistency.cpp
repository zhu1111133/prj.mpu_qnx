/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "IVersionPersistency.h"
#include "ipersistency_file_storage.h"
#include "ipersistency_keyvalue_storage.h"
#include "persistency.h"
#include "persistency_container.h"

#include "config/config.h"
#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/global_constants.h"

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/shared_handle.h>
#include <ara/per/update.h>

#include <ara/core/array.h>
#include <ara/core/initialization.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <algorithm>
#include <iostream>
#include <memory>
#include <mutex>
#include <set>

namespace persistency
{

using ara::per::PerErrc;

using persistency::PersistencyContainer;

using namespace ara::core;

// This function will be called by ara::core::Initialize(), if it is part of a loaded shared library.
// The feature set contains already loaded initialization features.
extern "C" void
ara_core_fcinit(ara::core::Vector<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result)
{
    CHRONO_MEASUREMENT;

    if ((nullptr == features) || (nullptr == result))
    {
        std::cerr << "librb-per: init invalid arguments\n";
        return;
    }

    ara::core::Array<ara::core::StringView, 1> needed {
        "librb-aralog_logging",
    };

    std::cout << "librb-per: init invoked\n";

    GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
    /**
     * Check if all the features that are needed for the initialization are
     * present and return with DEP_NEEDED, if that is not the case.
     **/
    // coverity[autosar_cpp14_a8_5_2_violation] #62781: This initialization has been changed to Braced-initialization {}
    auto is_feature { [features](ara::core::StringView dep) noexcept {
        auto find_dep { std::find_if(
            features->cbegin(), features->cend(), [dep](const ara::core::String& feature) noexcept {
                return feature == dep;
            }) };
        return find_dep != features->cend();
    } };
    if (std::all_of(needed.cbegin(), needed.cend(), is_feature))
    {
        auto init { Persistency::initialize() };
        if (init)
        {
            std::cout << "librb-per: initialize success.\n";

            features->emplace_back("librb-per");
            result->EmplaceValue(ara::core::InitializationStatus::DONE);
        }
        else
        {
            std::cerr << "librb-per: initialize failed.\n";
            // change to ara::core::CoreInitErrc::kInitializationFuncError when ara::core is supporting it
            result->EmplaceError(PerErrc::kExtInternal);
            GLOBAL_MEM::get().deinitialize();
        }

        return;
    }

    std::cout << "librb-per: deferred, needed feature missing\n";
    GLOBAL_MEM::get().deinitialize();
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
    GLOBAL_MEM::get().deinitialize();
}

// out of line initialization
bool Persistency::initialized { false };
bool Persistency::configLoaded { false };

std::mutex&
Persistency::getMutex() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static std::mutex m_ {};
    return m_;
}

ara::core::Result<void>
Persistency::initialize()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { getMutex() };

    auto result { ara::core::Result<void>::FromValue() };

    if (isInitialized())
    {
        ARA_PER_LOG_DEBUG() << "already initialized";
        return result;
    }

    // load config from IPC and store it in the ECUCFG config container
    result = initConfig();
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "initialize config failed";
        return result;
    }
    initialized = true;
    result.EmplaceValue();
    return result;
}

ara::core::Result<bool>
Persistency::loadConfig()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { getMutex() };

    if (Persistency::configLoaded)
    {
        ARA_PER_LOG_DEBUG() << "config already loaded";
        return Result<bool>::FromValue(false);  // Config already loaded, return false
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "loading persistency config";

        // Create persistency objects
        auto result { initPersistency() };
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "initPersistency() failed";
            return Result<bool>::FromError(result.Error());
        }

        // save new storage info stuff since we loaded a new configuration
        auto cleanupResult { persistency::cleanUpPersistencyStorageInfo() };
        if (!cleanupResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "cleanupPersistencyStorageInfo failed";
            return Result<bool>::FromError(cleanupResult.Error());
        }
        auto saveResult { persistency::savePersistencyStorageInfo() };
        if (!saveResult.HasValue())
        {
            ARA_PER_LOG_ERROR() << "savePersistencyStorageInfo failed";
            return Result<bool>::FromError(saveResult.Error());
        }

        // success
        Persistency::configLoaded = true;
        return Result<bool>::FromValue(true);
    }
}

ara::core::Result<void>
Persistency::installStorage(const ara::core::InstanceSpecifier& instanceSpecifier, CheckValidity checkValidity) noexcept
{
    Result<void> result {};

    // config should already be loaded, error on our part if it isn't
    if (!Persistency::configLoaded)
    {
        ARA_PER_LOG_ERROR() << "config is not loaded";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // attempt to find storage
    std::shared_ptr<IPersistencyStorage> storagePtr { nullptr };
    {
        auto fsOpt { PersistencyContainer::getFs(instanceSpecifier) };
        if (fsOpt.has_value() && fsOpt != nullptr)
        {
            storagePtr = *std::move(fsOpt);
        }
        else
        {
            auto kvsOpt { PersistencyContainer::getKvs(instanceSpecifier) };
            if (kvsOpt.has_value() && kvsOpt != nullptr)
            {
                storagePtr = *std::move(kvsOpt);
            }
            else
            {
                ARA_PER_LOG_ERROR() << "attempted to install/update storage that was not configured:"
                                    << instanceSpecifier;
                return Result<void>::FromError(PerErrc::kStorageNotFound);
            }
        }
    }
    IPersistencyStorage& storage { *storagePtr };

    // attempt to install if not already installed
    if (!storage.isInstalled())
    {
        result = storage.update(checkValidity);
        if (result.HasValue())
        {
            ARA_PER_LOG_DEBUG() << "storage install/update successful:" << instanceSpecifier;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "storage install/update failed:" << instanceSpecifier;
            return result;
        }
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "storage install/update skipped, already installed:" << instanceSpecifier;
        // early return since we didn't do anything
        return result;
    }

    // sync storage version information
    result = persistency::savePersistencyStorageInfo();
    if (!result)
    {
        ARA_PER_LOG_ERROR() << "savePersistencyStorageInfo failed";
        return result;
    }

    // finished
    return result;
}

ara::core::Result<void>
Persistency::installAllStorages() noexcept
{
    // config should already be loaded, error on our part if it isn't
    if (!Persistency::configLoaded)
    {
        ARA_PER_LOG_ERROR() << "config is not loaded";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // keep track so we can potentially skip stuff at the end
    Result<void> result {};
    bool didAnInstall { false };

    // go through all kvs instances
    for (auto&& pair : PersistencyContainer::getKvsMap())
    {
        IPersistencyKvsStorage& kvs { *pair.second };

        // update storage if not already installed
        if (!kvs.isInstalled())
        {
            result = kvs.update(CheckValidity::ENABLE);
            didAnInstall = true;

            if (!result.HasValue())
            {
                ARA_PER_LOG_ERROR() << "kvs install/update failed";
                break;
            }
            else
            {
                ARA_PER_LOG_DEBUG() << "kvs install/update successful";
            }
        }
    }

    // go through all fs instances (only if nothing failed earlier)
    if (result.HasValue())
    {
        for (auto&& pair : PersistencyContainer::getFsMap())
        {
            IPersistencyFileStorage& fs { *pair.second };

            // update storage if not already installed
            if (!fs.isInstalled())
            {
                result = fs.update(CheckValidity::ENABLE);
                didAnInstall = true;

                if (!result.HasValue())
                {
                    ARA_PER_LOG_ERROR() << "fs install/update failed";
                    break;
                }
                else
                {
                    ARA_PER_LOG_DEBUG() << "fs install/updated successful";
                }
            }
        }
    }

    // if we actually installed something, then we can also sync storage info
    if (didAnInstall)
    {
        // use separate result so that success here doesn't cover up earlier failure
        auto saveResult { persistency::savePersistencyStorageInfo() };
        if (!saveResult)
        {
            ARA_PER_LOG_ERROR() << "savePersistencyStorageInfo failed";
            return saveResult;
        }
    }

    // finished
    return result;
}

void
Persistency::unloadConfig()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { getMutex() };

    Persistency::configLoaded = false;
    static_cast<void>(PersistencyContainer::clear());
}

ara::core::Result<void>
Persistency::deinitialize()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { getMutex() };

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
    auto result { ara::core::Result<void>::FromValue() };

    // initialize configuration
    auto configRes { config::getConfig() };
    if (!configRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "config initialization failed";
        result.EmplaceError(configRes.Error());
    }

    return result;
}

ara::core::Result<void>
Persistency::initPersistency()
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<void>::FromValue() };

    for (auto&& fsConfig : config::Config().fileStorages())
    {
        auto fs { make_FileStorage(fsConfig) };
        if (fs == nullptr)
        {
            ARA_PER_LOG_ERROR() << "make_FileStorage failed for: " << fsConfig.name();
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
        else
        {
            result = PersistencyContainer::setFs(fsConfig, fs);
            ARA_PER_LOG_DEBUG() << "FS added to map: " << fsConfig.name();
        }
        if(!result.HasValue()){
            return result;
        }
    }


    for (auto&& kvsConfig : config::Config().keyValueStorages())
    {
        auto kvs { make_KvsStorage(kvsConfig) };
        if (kvs == nullptr)
        {
            ARA_PER_LOG_ERROR() << "make_KvsStorage failed for: " << kvsConfig.name();
            result.EmplaceError(PerErrc::kExtInternal);
            break;
        }
        else
        {
            result = PersistencyContainer::setKvs(kvsConfig, kvs);
            ARA_PER_LOG_DEBUG() << "KVS added to map: " << kvsConfig.name();
        }
        if(!result.HasValue())
        {
            return result;
        }
    }

    return result;
}

}  // namespace persistency
