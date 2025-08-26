/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_CONFIG_PARSER_H
#define MOCK_CONFIG_CONFIG_PARSER_H

#include "config/_detail/config_parser.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Map;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

class MockConfigConfigParser
{
public:
    MOCK_METHOD((Result<Map<String, std::shared_ptr<const void>>>), loadConfigurationFiles, (), (const, noexcept));
    MOCK_METHOD((Result<std::pair<String, StringView>>),
                parseCentralStorageUri,
                ((const Map<String, std::shared_ptr<const void>>&)),
                (const, noexcept));
    MOCK_METHOD((Result<std::pair<std::set<String>, Vector<config::FileStorage>>>),
                parseFileStorageMappings,
                ((const Map<String, std::shared_ptr<const void>>&)),
                (const, noexcept));
    MOCK_METHOD((Result<std::pair<std::set<String>, Vector<config::KeyValueStorage>>>),
                parseKeyValueStorageMappings,
                ((const Map<String, std::shared_ptr<const void>>&)),
                (const, noexcept));
};

std::unique_ptr<MockConfigConfigParser> mockConfigConfigParserPtr;

namespace config
{
namespace _detail
{

Result<Map<String, std::shared_ptr<const void>>>
ConfigParser::loadConfigurationFiles() noexcept
{
    return mockConfigConfigParserPtr->loadConfigurationFiles();
}

Result<std::pair<String, StringView>>
ConfigParser::parseCentralStorageUri(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{
    return mockConfigConfigParserPtr->parseCentralStorageUri(swclMap);
}

Result<std::pair<std::set<String>, Vector<config::FileStorage>>>
ConfigParser::parseFileStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{
    return mockConfigConfigParserPtr->parseFileStorageMappings(swclMap);
}

Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>
ConfigParser::parseKeyValueStorageMappings(const Map<String, std::shared_ptr<const void>>& swclMap) noexcept
{
    return mockConfigConfigParserPtr->parseKeyValueStorageMappings(swclMap);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_CONFIG_PARSER_H
