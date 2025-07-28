/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/execution_client.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/abort.h>
#include <ara/core/map.h>
#include <ara/core/set.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <flatcfg/flatcfg.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Set;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;
using utils::Log;

// define internal helper
namespace config
{
/// @brief   Class that File/KeyValueStorage classes can friend it so our functions can construct them.
/// @details Holds the parsed data from the config files loaded from FlatCfg.
class ConfigInternal
{
public:
    /// @brief Constructs empty instance with no storages.
    ConfigInternal() noexcept = default;

    /// @brief Calls init() and propagates error (if one occurs).
    explicit ConfigInternal(Result<void>* resOut) noexcept
    {
        auto initRes = init();
        if (!initRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " failed to initialize config";
            *resOut = Result<void>::FromError(initRes.Error());
        }
        {
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " initialized config";
        }
    }

    ///@brief Central Storage URI loaded from MachineMapping.
    /// @note View is guaranteed to be valid and non-empty, sharing the lifetime of the instance.
    StringView
    centralStorageUri() const noexcept
    {
        return m_centralStorageUri;
    }

    /// @brief List of FileStorage objects.
    Span<const config::FileStorage>
    fsList() const noexcept
    {
        return m_fsList;
    }

    /// @brief List of KeyValueStorage objects.
    Span<const config::KeyValueStorage>
    kvsList() const noexcept
    {
        return m_kvsList;
    }

    /// @brief Maps FS port name to FileStorage index in list above (process name is implicit).
    const Map<StringView, std::size_t>&
    fsIndexMap() const noexcept
    {
        return m_fsIndexMap;
    }

    /// @brief Maps KVS port name to KeyValueStorage index in list above (process name is implicit).
    const Map<StringView, std::size_t>&
    kvsIndexMap() const noexcept
    {
        return m_kvsIndexMap;
    }

private:
    /// @brief   Loads all relevant data from storage into memory.
    /// @details Calls all load/parse functions in this class, and stores results in global static variables.
    Result<void>
    init() noexcept
    {
        // helper typedef in case we change return type
        using RetT = Result<void>;

        Set<String> usedFileNames;

        // load configuration files into memory
        auto loadRes = loadConfigurationFiles();
        if (!loadRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " failed to load configuration files";
            return RetT::FromError(loadRes.Error());
        }

        // parse centralStorageURI from configuration files
        auto parseUriRes = parseCentralStorageUri(loadRes.Value());
        if (!parseUriRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " failed to parse centralStorageUri value";
            return RetT::FromError(loadRes.Error());
        }
        static_cast<void>(usedFileNames.insert(parseUriRes.Value().first));

        // parse file storages from configuration files
        auto parseFsRes = parseFileStorageMappings(loadRes.Value());
        if (!parseFsRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " failed to parse fsMappings";
            return RetT::FromError(parseFsRes.Error());
        }
        usedFileNames.insert(parseFsRes.Value().first.begin(), parseFsRes.Value().first.end());

        // parse key-value storages from configuration files
        auto parseKvsRes = parseKeyValueStorageMappings(loadRes.Value());
        if (!parseKvsRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " failed to parse kvsMappings";
            return RetT::FromError(parseKvsRes.Error());
        }
        usedFileNames.insert(parseKvsRes.Value().first.begin(), parseKvsRes.Value().first.end());

        // save used files
        for (auto&& nameBuffer : loadRes.Value())
        {
            if (usedFileNames.count(nameBuffer.first) != 0U)
            {
                static_cast<void>(m_swclMap.insert(nameBuffer));
            }
            else
            {
                // will be unloaded in destructor at end of function scope
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << nameBuffer.first
                              << "] unloading configuration file, no elements used";
            }
        }

        // save central storage uri
        m_centralStorageUri = parseUriRes->second;

        // save fs mappings
        m_fsList.reserve(parseFsRes.Value().second.size());
        for (auto&& fs : parseFsRes.Value().second)
        {
            // if .name() isn't a StringView, then we will run into memory ownership/lifetime issues
            static_assert(std::is_same<decltype(fs.name()), StringView>::value, "");

            // check we haven't already loaded a FileStorage port with the same name
            if (m_fsIndexMap.count(fs.name()) != 0U)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION
                               << " multiple fsMappings with the same port name exist: " << fs.name();
                return RetT::FromError(PerErrc::kExtInternal);
            }

            // save mapping
            std::size_t fsIndex = m_fsList.size();
            m_fsList.push_back(fs);
            static_cast<void>(m_fsIndexMap.emplace(fs.name(), fsIndex));
        }

        // save kvs mappings
        m_kvsList.reserve(parseKvsRes.Value().second.size());
        for (auto&& kvs : parseKvsRes.Value().second)
        {
            // if .name() isn't a StringView, then we will run into memory ownership/lifetime issues
            static_assert(std::is_same<decltype(kvs.name()), StringView>::value, "");

            // check we haven't already loaded a KeyValueStorage port with the same name
            if (m_kvsIndexMap.count(kvs.name()) != 0U)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION
                               << " multiple kvsMappings with the same port name exist: " << kvs.name();
                return RetT::FromError(PerErrc::kExtInternal);
            }

            // save mapping
            std::size_t kvsIndex = m_kvsList.size();
            m_kvsList.push_back(kvs);
            static_cast<void>(m_kvsIndexMap.emplace(kvs.name(), kvsIndex));
        }

        // success
        return {};
    }

    /// @brief   Finds and loads flatcfg.bin configuration files into memory.
    /// @returns Mapping of file names to in-memory buffers.
    static Result<Map<String, std::shared_ptr<const void>>>
    loadConfigurationFiles() noexcept
    {
        // helper typedef in case we change return type
        using RetT = Result<Map<String, std::shared_ptr<const void>>>;

        RetT::value_type swclMap;

        // create flatcfg for our functional cluster using type from generated header file
        flatcfg::FlatCfg cfg(flatbuffers::vrte::STR {});
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [name: " << flatbuffers::vrte::STR::name()
                      << ", versionMajor: " << flatbuffers::vrte::STR::versionMajor()
                      << ", versionMinor: " << flatbuffers::vrte::STR::versionMinor() << "] initialized FlatCfg";

        // get list of all available configuration files
        Result<Vector<String>> swclNamesRes = cfg.getSwClusterList();
        if (!swclNamesRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION
                           << " error from FlatCfg::getSwClusterList(): " << swclNamesRes.Error().Message();
            return RetT::FromError(swclNamesRes.Error());
        }
        else if (swclNamesRes->empty())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " no configuration files found to load";
            return RetT::FromError(PerErrc::kExtInternal);
        }
        else
        {
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << ' ' << swclNamesRes->size()
                          << " configuration files found to load";
        }

        // load all config files
        for (auto&& name : swclNamesRes.Value())
        {
            Result<std::shared_ptr<void>> bufferRes = cfg.load(name);
            if (!bufferRes.HasValue())
            {
                Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << name
                              << "] skipping file, error from FlatCfg::load(...): " << bufferRes.Error().Message();
            }
            else if (bufferRes.Value() == nullptr)
            {
                Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << name
                              << "] skipping file, nullptr from FlatCfg::load(...)";
            }
            else
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << name << "] loaded file into memory";
                static_cast<void>(swclMap.emplace(name, bufferRes.Value()));
            }
        }
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << ' ' << swclNamesRes->size() << '/' << swclNamesRes->size()
                      << " configuration files loaded";

        // check we actually loaded files
        if (swclMap.empty())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " no configuration files loaded";
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // success
        return swclMap;
    }

    /// @brief Parses centralStorageURI values from all mappings for current process, and succeeds if all are identical.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Name file that was used, and centralStorageURI value.
    static Result<std::pair<String, StringView>>
    parseCentralStorageUri(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
    {
        // helper typedef in case we change return type
        using RetT = Result<std::pair<String, StringView>>;

        String usedFileName;
        Optional<StringView> centralStorageUri;

        // get process name to use later on in function
        String processName;
        {
            auto exec = utils::make_ExecutionClientExt();
            if (exec == nullptr)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " nullptr from ExecutionClientExt construction";
                return RetT::FromError(PerErrc::kExtInternal);
            }
            processName = exec->GetProcessIdentifier();
            if (processName.empty())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " current process name is empty";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }

        // go through all config files
        for (auto&& swclNameBuffer : swclMap)
        {
            StringView fileName = swclNameBuffer.first;
            const std::shared_ptr<const void>& buffer = swclNameBuffer.second;
            auto& cfg = *STRFlatBuffer::GetSTREcuCfg(buffer.get());  // this just does a type cast

            // check file has ptm mappings
            if (cfg.ProcessToMachineMapping() != nullptr)
            {
                // go through all ptm mappings
                for (auto&& ptmMapping : *cfg.ProcessToMachineMapping())
                {
                    // ensure mapping has a name
                    if ((ptmMapping != nullptr) && (ptmMapping->shortName() != nullptr) &&
                        (ptmMapping->shortName()->size() != 0U))
                    {
                        StringView shortName { ptmMapping->shortName()->c_str(), ptmMapping->shortName()->size() };

                        // skip if process name doesn't exist
                        if (ptmMapping->process() == nullptr || ptmMapping->process()->shortName() == nullptr)
                        {
                            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                          << ", ptmMapping: " << shortName << "] skipping ptmMapping, no process name";
                        }
                        // skip if process name doesn't match
                        else if (ptmMapping->process()->shortName()->c_str() != processName)
                        {
                            Log.LogInfo()
                                << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                << ", ptmMapping: " << shortName << "] skipping ptmMapping, incompatible process name: "
                                << ptmMapping->process()->shortName()->c_str();
                        }
                        // skip if uri storage doesn't exist
                        else if (ptmMapping->persistencyCentralStorageURI() == nullptr)
                        {
                            Log.LogWarn()
                                << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                << ", ptmMapping: " << shortName << "] skipping ptmMapping, no centralStorageUri";
                        }
                        // skip if uri storage is empty
                        else if (ptmMapping->persistencyCentralStorageURI()->size() == 0U)
                        {
                            Log.LogWarn()
                                << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                << ", ptmMapping: " << shortName << "] skipping ptmMapping, empty centralStorageUri";
                        }
                        // success
                        else
                        {
                            usedFileName = fileName;
                            StringView uri { ptmMapping->persistencyCentralStorageURI()->c_str(),
                                             ptmMapping->persistencyCentralStorageURI()->size() };
                            centralStorageUri = uri;
                            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                          << ", process: " << processName << ", ptmMapping: " << shortName
                                          << ", centralStorageUri: " << uri << "] loaded centralStorageUri";

                            // stop because we only want a single uri value
                            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " skipping remaining ptmMappings and files";
                            break;
                        }
                    }
                    // skip invalid ptm mapping
                    else
                    {
                        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                      << "] skipping invalid ptmMapping (null or no name)";
                    }
                }

                // file has no ptm mappings for current process
                if (!centralStorageUri.has_value())
                {
                    Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                  << "] skipping file, no ptmMappings found for current process";
                }
            }
            // file has no ptm mappings
            else
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                              << "] skipping file, no ptmMappings found";
            }
        }

        // check we actually set centralStorageURI
        if (!centralStorageUri.has_value())
        {
            constexpr const char* defaultCentralStorageUri = "/opt/vrte/str-aap-ara-per/var/";
            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [process: " << processName
                          << ", centralStorageUri: " << defaultCentralStorageUri
                          << "] no centralStorageUri found, using default value";
            centralStorageUri.emplace(defaultCentralStorageUri);
        }

        // success
        return RetT::value_type { usedFileName, *centralStorageUri };
    }

    /// @brief Parses all FileStorage mappings from the provided buffers.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Names of files that were used, and list of parsed FileStorage objects.
    static Result<std::pair<Set<String>, Vector<FileStorage>>>
    parseFileStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
    {
        // helper typedef in case we change return type
        using RetT = Result<std::pair<Set<String>, Vector<FileStorage>>>;

        Set<String> usedFileNames;
        Vector<FileStorage> fsVec;

        // get process name to use later on in function
        String processName;
        {
            auto exec = utils::make_ExecutionClientExt();
            if (exec == nullptr)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " nullptr from ExecutionClientExt construction";
                return RetT::FromError(PerErrc::kExtInternal);
            }
            processName = exec->GetProcessIdentifier();
            if (processName.empty())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " current process name is empty";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }

        // keep track of stats for logging
        std::int32_t fsSkippedCount = 0;
        std::int32_t fsTotalCount = 0;

        // go through all config files
        for (auto&& swclNameBuffer : swclMap)
        {
            StringView fileName = swclNameBuffer.first;
            const std::shared_ptr<const void>& buffer = swclNameBuffer.second;
            auto& cfg = *STRFlatBuffer::GetSTREcuCfg(buffer.get());  // this just does a type cast

            // check file has fs mappings
            if (cfg.PersistencyPortPrototypeToFileStorageMapping() != nullptr)
            {
                // go through all fs mappings
                for (auto&& fsMapping : *cfg.PersistencyPortPrototypeToFileStorageMapping())
                {
                    // ensure mapping has a name
                    if ((fsMapping != nullptr) && (fsMapping->iref() != nullptr) &&
                        (fsMapping->iref()->port_shortName() != nullptr) &&
                        (fsMapping->iref()->port_shortName()->size() != 0U))
                    {
                        StringView portName { fsMapping->iref()->port_shortName()->c_str(),
                                              fsMapping->iref()->port_shortName()->size() };

                        // skip if process name doesn't exist
                        if (fsMapping->process() == nullptr || fsMapping->process()->shortName() == nullptr)
                        {
                            ++fsSkippedCount;
                            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                          << ", fsMapping: " << portName << "] skipping fsMapping, no process name";
                        }
                        // skip if process name doesn't match
                        else if (fsMapping->process()->shortName()->c_str() != processName)
                        {
                            ++fsSkippedCount;
                            Log.LogInfo()
                                << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                << ", fsMapping: " << portName << "] skipping fsMapping, incompatible process name: "
                                << fsMapping->process()->shortName()->c_str();
                        }
                        // defer to FileStorage constructor
                        else
                        {
                            Result<void> res;
                            FileStorage fs(*fsMapping, &res);

                            // failure
                            if (!res.HasValue())
                            {
                                Log.LogError()
                                    << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                    << ", fsMapping: " << portName << "] config::FileStorage construction failed";
                                return RetT::FromError(res.Error());
                            }
                            // success
                            else
                            {
                                fsVec.emplace_back(fs);
                                static_cast<void>(usedFileNames.emplace(fileName));
                                Log.LogInfo()
                                    << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                    << ", fsMapping: " << portName << "] loaded fsMapping";
                            }
                        }
                    }
                    // skip invalid fs mapping
                    else
                    {
                        ++fsSkippedCount;
                        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                      << "] skipping invalid fsMapping (null or no name)";
                    }

                    ++fsTotalCount;
                }

                // log skipped count
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << "] skipped " << fsSkippedCount
                              << "/" << fsTotalCount << " fsMappings from file";
            }
            // file has no fs mappings
            else
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                              << "] skipping file, no fsMappings found";
            }
        }

        // return success
        return RetT::FromValue({ usedFileNames, fsVec });
    }

    /// @brief Parses all KeyValueStorage mappings from the provided buffers.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Names of files that were used, and list of parsed KeyValueStorage objects.
    static Result<std::pair<Set<String>, Vector<KeyValueStorage>>>
    parseKeyValueStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
    {
        using RetT = Result<std::pair<Set<String>, Vector<KeyValueStorage>>>;
        Set<String> usedFileNames;
        Vector<KeyValueStorage> kvsVec;

        // get process name to use later on in function
        String processName;
        {
            auto exec = utils::make_ExecutionClientExt();
            if (exec == nullptr)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " nullptr from ExecutionClientExt construction";
                return RetT::FromError(PerErrc::kExtInternal);
            }
            processName = exec->GetProcessIdentifier();
            if (processName.empty())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " current process name is empty";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }

        // keep track of stats for logging
        std::int32_t kvsSkippedCount = 0;
        std::int32_t kvsTotalCount = 0;

        // go through all config files
        for (auto&& swclNameBuffer : swclMap)
        {
            StringView fileName = swclNameBuffer.first;
            const std::shared_ptr<const void>& buffer = swclNameBuffer.second;
            auto& cfg = *STRFlatBuffer::GetSTREcuCfg(buffer.get());  // this just does a type cast

            // check file has kvs mappings
            if (cfg.PersistencyPortPrototypeToKeyValueStorageMapping() != nullptr)
            {
                // go through all kvs mappings
                for (auto&& kvsMapping : *cfg.PersistencyPortPrototypeToKeyValueStorageMapping())
                {
                    if ((kvsMapping != nullptr) && (kvsMapping->iref() != nullptr) &&
                        (kvsMapping->iref()->port_shortName() != nullptr) &&
                        (kvsMapping->iref()->port_shortName()->size() != 0U))
                    {
                        StringView portName { kvsMapping->iref()->port_shortName()->c_str(),
                                              kvsMapping->iref()->port_shortName()->size() };

                        // skip if process name doesn't exist
                        if (kvsMapping->process() == nullptr || kvsMapping->process()->shortName() == nullptr)
                        {
                            ++kvsSkippedCount;
                            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                          << ", kvsMapping: " << portName << "] skipping kvsMapping, no process name";
                        }
                        // skip if process name doesn't match
                        else if (kvsMapping->process()->shortName()->c_str() != processName)
                        {
                            ++kvsSkippedCount;
                            Log.LogInfo()
                                << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                << ", kvsMapping: " << portName << "] skipping kvsMapping, incompatible process name: "
                                << kvsMapping->process()->shortName()->c_str();
                        }
                        // defer to KeyValueStorage constructor
                        else
                        {
                            Result<void> res;
                            KeyValueStorage kvs(*kvsMapping, &res);

                            // failure
                            if (!res.HasValue())
                            {
                                Log.LogError()
                                    << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                    << ", kvsMapping: " << portName << "] config::KeyValueStorage construction failed";
                                return RetT::FromError(res.Error());
                            }
                            // success
                            else
                            {
                                kvsVec.emplace_back(kvs);
                                static_cast<void>(usedFileNames.emplace(fileName));
                                Log.LogInfo()
                                    << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << ", process: " << processName
                                    << ", kvsMapping: " << portName << "] loaded kvsMapping";
                            }
                        }
                    }
                    // skip invalid kvs mapping
                    else
                    {
                        ++kvsSkippedCount;
                        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                                      << "] skipping invalid kvsMapping (null or no name)";
                    }

                    ++kvsTotalCount;
                }

                // log skipped count
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName << "] skipped " << kvsSkippedCount
                              << "/" << kvsTotalCount << " kvsMappings from file";
            }
            // file has no kvs mappings
            else
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [file: " << fileName
                              << "] skipping file, no kvsMappings found";
            }
        }

        // return success
        return RetT::FromValue({ usedFileNames, kvsVec });
    }

    // data members
    StringView m_centralStorageUri;
    Map<String, std::shared_ptr<const void>> m_swclMap;
    Vector<config::FileStorage> m_fsList;
    Vector<config::KeyValueStorage> m_kvsList;

    // maps [view of portName in file buffer] -> [index of Storage in list]
    Map<StringView, std::size_t> m_fsIndexMap;
    Map<StringView, std::size_t> m_kvsIndexMap;
};

}  // namespace config

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Holds all internal configuration state.
config::ConfigInternal s_config;

/// @brief   Caches the first result of ConfigInternal(...) and stores it in s_config.
/// @details Is thread-safe.
Result<void>
initConfigOnce() noexcept
{
    auto initFn = []() noexcept -> Result<void> {
        Result<void> res;
        s_config = config::ConfigInternal(&res);
        return res;
    };
    // initialisation of static function locals is thread-safe and guaranteed to only happen once
    // this means we don't need to use std::mutex or std::once_flag to protect init() from being called more than once
    static const Result<void> res { initFn() };
    return res;
}

/// @brief Set when getConfig() or Config() is called for the first time.
/// @note  Used over atomic_bool because it is guaranteed to be lock-free.
std::atomic_flag s_configRequested {};

}  // namespace

// definitions for declarations from header file
namespace config
{
Result<Config>
getConfig() noexcept
{
    static_cast<void>(s_configRequested.test_and_set());
    Result<void> res { initConfigOnce() };
    if (res)
    {
        return Config();
    }
    else
    {
        return Result<Config>::FromError(res.Error());
    }
}

Config::Config() noexcept
{
    // safety check
    bool isFirstCall = !s_configRequested.test_and_set();
    Result<void> res { initConfigOnce() };
    if (isFirstCall || !res.HasValue())
    {
        ara::core::Abort("Illegal call to config::Config() constructor before successful call to config::getConfig()");
    }
}

StringView
Config::centralStorageUri() const noexcept
{
    return s_config.centralStorageUri();
}

Span<const FileStorage>
Config::fileStorages() const noexcept
{
    return s_config.fsList();
}

Span<const KeyValueStorage>
Config::keyValueStorages() const noexcept
{
    return s_config.kvsList();
}

Optional<FileStorage>
Config::fileStorage(StringView portName) const noexcept
{
    auto it = s_config.fsIndexMap().find(portName);
    if (it != s_config.fsIndexMap().end())
    {
        return s_config.fsList()[it->second];
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<KeyValueStorage>
Config::keyValueStorage(StringView portName) const noexcept
{
    auto it = s_config.kvsIndexMap().find(portName);
    if (it != s_config.kvsIndexMap().end())
    {
        return s_config.kvsList()[it->second];
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<FileStorage>
Config::fileStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    StringView portName = instanceSpecifier.ToString();
    auto lastSeparatorPos = portName.rfind("/");
    if (lastSeparatorPos != StringView::npos)
    {
        ++lastSeparatorPos;
        portName = portName.substr(lastSeparatorPos);
    }
    return fileStorage(portName);
}

Optional<KeyValueStorage>
Config::keyValueStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    StringView portName = instanceSpecifier.ToString();
    auto lastSeparatorPos = portName.rfind("/");
    if (lastSeparatorPos != StringView::npos)
    {
        ++lastSeparatorPos;
        portName = portName.substr(lastSeparatorPos);
    }
    return keyValueStorage(portName);
}

}  // namespace config
