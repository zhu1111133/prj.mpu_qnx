/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config_factory.h"
#include "config_parser.h"
#include "validation.h"

#include "utils/checked_arithmetic.h"
#include "utils/environment.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/optional.h>

#include <flatcfg/flatcfg.h>

#include <cstdint>

using ara::core::Map;
using ara::core::Optional;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

Result<Map<String, std::shared_ptr<const void>>>
ConfigParser::loadConfigurationFiles() noexcept
{
    using RetT = Result<Map<String, std::shared_ptr<const void>>>;

    RetT::value_type swclMap {};

    // create flatcfg for our functional cluster using type from generated header file
    flatcfg::FlatCfg cfg { flatbuffers::vrte::STR {} };
    ARA_PER_LOG_INFO() << "[name: " << flatbuffers::vrte::STR::name()
                       << ", versionMajor: " << flatbuffers::vrte::STR::versionMajor()
                       << ", versionMinor: " << flatbuffers::vrte::STR::versionMinor() << "] initialized FlatCfg";

    // get list of all available configuration files
    Result<Vector<String>> swclNamesRes { cfg.getSwClusterList() };
    if (!swclNamesRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "error from FlatCfg::getSwClusterList(): " << swclNamesRes.Error().Message();
        return RetT::FromError(swclNamesRes.Error());
    }
    else if (swclNamesRes->empty())
    {
        ARA_PER_LOG_ERROR() << "no configuration files found to load";
        return RetT::FromError(PerErrc::kExtConfigUnavailable);
    }
    else
    {
        ARA_PER_LOG_INFO() << swclNamesRes->size() << " configuration files found to load";
    }

    // load all config files
    for (auto&& name : swclNamesRes.Value())
    {
        Result<std::shared_ptr<void>> bufferRes { cfg.load(name) };
        if (!bufferRes.HasValue())
        {
            ARA_PER_LOG_WARN() << "[file: " << name
                               << "] skipping file, error from FlatCfg::load(...): " << bufferRes.Error().Message();
        }
        else if (bufferRes.Value() == nullptr)
        {
            ARA_PER_LOG_WARN() << "[file: " << name << "] skipping file, nullptr from FlatCfg::load(...)";
        }
        else
        {
            ARA_PER_LOG_INFO() << "[file: " << name << "] loaded file into memory";
            static_cast<void>(swclMap.emplace(name, std::move(bufferRes).Value()));
        }
    }
    ARA_PER_LOG_INFO() << swclNamesRes->size() << '/' << swclNamesRes->size() << " configuration files loaded";

    // check we actually loaded files
    if (swclMap.empty())
    {
        ARA_PER_LOG_ERROR() << "no configuration files loaded";
        return RetT::FromError(PerErrc::kExtConfigUnavailable);
    }

    // success
    return swclMap;
}

// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
Result<std::pair<String, StringView>>
ConfigParser::parseCentralStorageUri(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{
    using RetT = Result<std::pair<String, StringView>>;

    String usedFileName {};
    Optional<StringView> centralStorageUri {};

    // get process name to use later on in function
    StringView processName { utils::Environment::processIdentifier() };

    // go through all config files
    for (auto&& swclNameBuffer : swclMap)
    {
        StringView fileName { swclNameBuffer.first };
        const std::shared_ptr<const void>& buffer { swclNameBuffer.second };
        auto& cfg { *STRFlatBuffer::GetSTREcuCfg(buffer.get()) };  // this just does a type cast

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
                    if ((ptmMapping->process() == nullptr) || (ptmMapping->process()->shortName() == nullptr) ||
                        (ptmMapping->process()->shortName()->size() == 0U))
                    {
                        ARA_PER_LOG_WARN() << "[file: " << fileName << ", ptmMapping: " << shortName
                                           << "] skipping ptmMapping, no process name";
                        continue;
                    }
                    StringView ptmProcessName { ptmMapping->process()->shortName()->c_str(),
                                                ptmMapping->process()->shortName()->size() };

                    // skip if process name doesn't match
                    if (ptmProcessName != processName)
                    {
                        ARA_PER_LOG_INFO()
                            << "[file: " << fileName << ", process: " << processName << ", ptmMapping: " << shortName
                            << "] skipping ptmMapping, incompatible process name: " << ptmProcessName;
                    }
                    // skip if uri storage doesn't exist
                    else if (ptmMapping->persistencyCentralStorageURI() == nullptr)
                    {
                        ARA_PER_LOG_WARN()
                            << "[file: " << fileName << ", process: " << processName << ", ptmMapping: " << shortName
                            << "] skipping ptmMapping, no centralStorageUri";
                    }
                    // skip if uri storage is empty
                    else if (ptmMapping->persistencyCentralStorageURI()->size() == 0U)
                    {
                        ARA_PER_LOG_WARN()
                            << "[file: " << fileName << ", process: " << processName << ", ptmMapping: " << shortName
                            << "] skipping ptmMapping, empty centralStorageUri";
                    }
                    // success
                    else
                    {
                        usedFileName = fileName;
                        StringView uri { ptmMapping->persistencyCentralStorageURI()->c_str(),
                                         ptmMapping->persistencyCentralStorageURI()->size() };

                        if (Validation::isUriStringValid(uri))
                        {
                            ARA_PER_LOG_INFO() << "[file: " << fileName << ", process: " << processName
                                               << ", ptmMapping: " << shortName << ", centralStorageUri: " << uri
                                               << "] loaded centralStorageUri";
                        }
                        else
                        {
                            ARA_PER_LOG_WARN() << "ATTENTION! THIS PRE VALIDATION WARNING WILL BECOME AN ERROR "
                                               << "WITH NEXT MAJOR RELEASE: [centralStorageUri: " << uri
                                               << "] centralStorageUri validation error";
                        }

                        // remove the scheme from the uriString, so the uriString will contain the path only
                        const ara::core::StringView schemeSeparator { "://" };
                        // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
                        // coverity[dereference] Because nullptr is never returned by design.
                        auto schemeEndPos { uri.find(schemeSeparator) };
                        if (schemeEndPos != ara::core::StringView::npos)
                        {
                            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
                            uri = uri.substr(schemeEndPos + schemeSeparator.size());
                        }

                        centralStorageUri = uri;

                        // stop because we only want a single uri value
                        ARA_PER_LOG_INFO() << "skipping remaining ptmMappings and files";
                        break;
                    }
                }
                // skip invalid ptm mapping
                else
                {
                    ARA_PER_LOG_WARN() << "[file: " << fileName << "] skipping invalid ptmMapping (null or no name)";
                }
            }

            // file has no ptm mappings with valid centralStorageUri for current process
            if (!centralStorageUri.has_value())
            {
                ARA_PER_LOG_INFO() << "[file: " << fileName << ", process: " << processName
                                   << "] skipping file, no ptmMappings matching current process with valid "
                                      "centralStorageUri";
            }
            else
            {
                // skip subsequent files since we have a centralStorageUri
                break;
            }
        }
        // file has no ptm mappings
        else
        {
            ARA_PER_LOG_INFO() << "[file: " << fileName << "] skipping file, no ptmMappings found";
        }
    }

    // check we actually set centralStorageURI
    if (!centralStorageUri.has_value())
    {
        ARA_PER_LOG_ERROR() << "[process: " << processName
                            << "], no centralStorageUri found, cannot create metadata files";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // success
    return RetT::value_type { usedFileName, *centralStorageUri };
}

// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
Result<std::pair<std::set<String>, Vector<FileStorage>>>
ConfigParser::parseFileStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{

    using RetT = Result<std::pair<std::set<String>, Vector<FileStorage>>>;

    std::set<String> usedFileNames {};
    Vector<FileStorage> fsVec {};

    // get process name to use later on in function
    StringView processName { utils::Environment::processIdentifier() };

    // go through all config files
    for (auto&& swclNameBuffer : swclMap)
    {
        StringView fileName { swclNameBuffer.first };
        const std::shared_ptr<const void>& buffer { swclNameBuffer.second };
        auto& cfg { *STRFlatBuffer::GetSTREcuCfg(buffer.get()) };  // this just does a type cast

        // check file has fs mappings
        if (cfg.PersistencyPortPrototypeToFileStorageMapping() != nullptr)
        {
            // keep track of stats for logging
            std::int32_t fsSkippedCount { 0 };
            std::int32_t fsTotalCount { 0 };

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
                        fsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(fsSkippedCount);
                        ARA_PER_LOG_WARN() << "[file: " << fileName << ", fsMapping: " << portName
                                           << "] skipping fsMapping, no process name";
                        continue;
                    }
                    StringView fsProcessName { fsMapping->process()->shortName()->c_str(),
                                               fsMapping->process()->shortName()->size() };

                    // skip if process name doesn't match
                    if (fsProcessName != processName)
                    {
                        fsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(fsSkippedCount);
                        ARA_PER_LOG_INFO()
                            << "[file: " << fileName << ", process: " << processName << ", fsMapping: " << portName
                            << "] skipping fsMapping, incompatible process name: " << fsProcessName;
                    }
                    // defer to FileStorage constructor
                    else
                    {
                        Result<FileStorage> fsRes { ConfigFactory::CreateFileStorage(*fsMapping) };

                        // failure
                        if (!fsRes.HasValue())
                        {
                            ARA_PER_LOG_ERROR()
                                << "[file: " << fileName << ", process: " << processName << ", fsMapping: " << portName
                                << "] config::FileStorage construction failed";
                            return RetT::FromError(fsRes.Error());
                        }
                        // success
                        else
                        {
                            fsVec.emplace_back(fsRes.Value());
                            static_cast<void>(usedFileNames.emplace(fileName));
                            ARA_PER_LOG_INFO() << "[file: " << fileName << ", process: " << processName
                                               << ", fsMapping: " << portName << "] loaded fsMapping";
                        }
                    }
                }
                // skip invalid fs mapping
                else
                {
                    fsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(fsSkippedCount);
                    ARA_PER_LOG_WARN() << "[file: " << fileName << "] skipping invalid fsMapping (null or no name)";
                }

                // count the mapping regardless of if we skipped it
                fsTotalCount = utils::CheckedArithmetic<int32_t>::safeIncrement(fsTotalCount);
            }

            // log skipped count
            ARA_PER_LOG_INFO() << "[file: " << fileName << "] skipped " << fsSkippedCount << "/" << fsTotalCount
                               << " fsMappings from file";
        }
        // file has no fs mappings
        else
        {
            ARA_PER_LOG_INFO() << "[file: " << fileName << "] skipping file, no fsMappings found";
        }
    }

    // return success
    return RetT::FromValue({ usedFileNames, fsVec });
}

// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>
ConfigParser::parseKeyValueStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{
    using RetT = Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>;

    std::set<String> usedFileNames {};
    Vector<KeyValueStorage> kvsVec {};

    // get process name to use later on in function
    StringView processName { utils::Environment::processIdentifier() };

    // go through all config files
    for (auto&& swclNameBuffer : swclMap)
    {
        StringView fileName { swclNameBuffer.first };
        const std::shared_ptr<const void>& buffer { swclNameBuffer.second };
        auto& cfg { *STRFlatBuffer::GetSTREcuCfg(buffer.get()) };  // this just does a type cast

        // check file has kvs mappings
        if (cfg.PersistencyPortPrototypeToKeyValueStorageMapping() != nullptr)
        {
            // keep track of stats for logging
            std::int32_t kvsSkippedCount { 0 };
            std::int32_t kvsTotalCount { 0 };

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
                        kvsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(kvsSkippedCount);
                        ARA_PER_LOG_WARN() << "[file: " << fileName << ", kvsMapping: " << portName
                                           << "] skipping kvsMapping, no process name";
                        continue;
                    }
                    StringView kvsProcessName { kvsMapping->process()->shortName()->c_str(),
                                                kvsMapping->process()->shortName()->size() };

                    // skip if process name doesn't match
                    if (kvsProcessName != processName)
                    {
                        kvsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(kvsSkippedCount);
                        ARA_PER_LOG_INFO()
                            << "[file: " << fileName << ", process: " << processName << ", kvsMapping: " << portName
                            << "] skipping kvsMapping, incompatible process name: " << kvsProcessName;
                    }
                    // defer to KeyValueStorage constructor
                    else
                    {
                        Result<KeyValueStorage> kvsRes { ConfigFactory::CreateKeyValueStorage(*kvsMapping) };

                        // failure
                        if (!kvsRes.HasValue())
                        {
                            ARA_PER_LOG_ERROR()
                                << "[file: " << fileName << ", process: " << processName << ", kvsMapping: " << portName
                                << "] config::KeyValueStorage construction failed";
                            return RetT::FromError(kvsRes.Error());
                        }
                        // success
                        else
                        {
                            kvsVec.emplace_back(kvsRes.Value());
                            static_cast<void>(usedFileNames.emplace(fileName));
                            ARA_PER_LOG_INFO() << "[file: " << fileName << ", process: " << processName
                                               << ", kvsMapping: " << portName << "] loaded kvsMapping";
                        }
                    }
                }
                // skip invalid kvs mapping
                else
                {
                    kvsSkippedCount = utils::CheckedArithmetic<int32_t>::safeIncrement(kvsSkippedCount);
                    ARA_PER_LOG_WARN() << "[file: " << fileName << "] skipping invalid kvsMapping (null or no name)";
                }

                // count the mapping regardless of if we skipped it
                kvsTotalCount = utils::CheckedArithmetic<int32_t>::safeIncrement(kvsTotalCount);
            }

            // log skipped count
            ARA_PER_LOG_INFO() << "[file: " << fileName << "] skipped " << kvsSkippedCount << "/" << kvsTotalCount
                               << " kvsMappings from file";
        }
        // file has no kvs mappings
        else
        {
            ARA_PER_LOG_INFO() << "[file: " << fileName << "] skipping file, no kvsMappings found";
        }
    }

    // return success
    return RetT::FromValue({ usedFileNames, kvsVec });
}

}  // namespace _detail
}  // namespace config
