/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#include "config_internal.h"
#include "config_parser.h"

#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <set>
#include <utility>

using ara::per::PerErrc;

using ara::core::Map;
using ara::core::Result;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

namespace config
{
namespace _detail
{

ConfigInternal::ConfigInternal(Result<void>& resOut) noexcept
{
    Result<void> initRes { init() };
    if (!initRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to initialize config";
        resOut = Result<void>::FromError(initRes.Error());
    }
    else
    {
        ARA_PER_LOG_INFO() << "initialized config";
    }
}

StringView
ConfigInternal::centralStorageUri() const noexcept
{
    return m_centralStorageUri;
}

Span<const FileStorage>
ConfigInternal::fsList() const noexcept
{
    return m_fsList;
}

Span<const KeyValueStorage>
ConfigInternal::kvsList() const noexcept
{
    return m_kvsList;
}

const Map<StringView, std::size_t>&
ConfigInternal::fsIndexMap() const noexcept
{
    return m_fsIndexMap;
}

const Map<StringView, std::size_t>&
ConfigInternal::kvsIndexMap() const noexcept
{
    return m_kvsIndexMap;
}

Result<void>
ConfigInternal::init() noexcept
{
    // helper typedef (e.g. in case we change return type)
    using RetT = Result<void>;

    std::set<String> usedFileNames {};

    // load configuration files into memory
    Result<Map<String, std::shared_ptr<const void>>> loadRes { ConfigParser::loadConfigurationFiles() };
    if (!loadRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to load configuration files";
        return RetT::FromError(loadRes.Error());
    }
    const Map<String, std::shared_ptr<const void>>& swclMap { loadRes.Value() };

    // parse centralStorageURI from configuration files
    Result<std::pair<String, StringView>> parseUriRes { ConfigParser::parseCentralStorageUri(swclMap) };
    if (!parseUriRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to parse centralStorageUri value";
        return RetT::FromError(parseUriRes.Error());
    }
    static_cast<void>(usedFileNames.insert(parseUriRes.Value().first));

    // parse file storages from configuration files
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { ConfigParser::parseFileStorageMappings(swclMap) };
    if (!parseFsRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to parse fsMappings";
        return RetT::FromError(parseFsRes.Error());
    }
    usedFileNames.insert(parseFsRes.Value().first.begin(), parseFsRes.Value().first.end());

    // parse key-value storages from configuration files
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes { ConfigParser::parseKeyValueStorageMappings(swclMap) };
    if (!parseKvsRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to parse kvsMappings";
        return RetT::FromError(parseKvsRes.Error());
    }
    usedFileNames.insert(parseKvsRes.Value().first.begin(), parseKvsRes.Value().first.end());

    // save used files
    for (auto&& nameBuffer : swclMap)
    {
        if (usedFileNames.count(nameBuffer.first) != 0U)
        {
            static_cast<void>(m_swclMap.insert(nameBuffer));
        }
        else
        {
            // will be unloaded in destructor at end of function scope
            ARA_PER_LOG_INFO() << "[file: " << nameBuffer.first << "] unloading configuration file, no elements used";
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
            ARA_PER_LOG_ERROR() << "multiple fsMappings with the same port name exist: " << fs.name();
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // save mapping
        std::size_t fsIndex { m_fsList.size() };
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
            ARA_PER_LOG_ERROR() << "multiple kvsMappings with the same port name exist: " << kvs.name();
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // save mapping
        std::size_t kvsIndex { m_kvsList.size() };
        m_kvsList.push_back(kvs);
        static_cast<void>(m_kvsIndexMap.emplace(kvs.name(), kvsIndex));
    }

    // success
    return {};
}

}  // namespace _detail
}  // namespace config
