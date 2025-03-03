/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_FILE_ELEMENT_PARSER_H
#define MOCK_CONFIG_FILE_ELEMENT_PARSER_H

#include "config/_detail/file_element_parser.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

using config::ElementUpdateStrategy;
using config::_detail::ParsedFrom;

class MockConfigFileElementParser
{
public:
    MOCK_METHOD(Result<StringView>, parseName, (const FileInterfaceT*, const FileDeploymentT*, StringView), (const, noexcept));
    MOCK_METHOD((Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>), parseUpdateStrategy, (const FileInterfaceT*, const FileDeploymentT*, StringView, StringView), (const, noexcept));
    MOCK_METHOD((Optional<std::pair<StringView, ParsedFrom>>), parseContentUri, (const FileInterfaceT*, const FileDeploymentT*, StringView, StringView), (const, noexcept));
};

std::unique_ptr<MockConfigFileElementParser> mockConfigFileElementParserPtr;

namespace config
{
namespace _detail
{

Result<StringView>
FileElementParser::parseName(const FileInterfaceT* iFileNullable, const FileDeploymentT* dFileNullable, StringView fsName) noexcept
{
    return mockConfigFileElementParserPtr->parseName(iFileNullable, dFileNullable, fsName);
}

Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
FileElementParser::parseUpdateStrategy(const FileInterfaceT* iFileNullable, const FileDeploymentT* dFileNullable, StringView fsName, StringView fileName) noexcept
{
    return mockConfigFileElementParserPtr->parseUpdateStrategy(iFileNullable, dFileNullable, fsName, fileName);
}

Optional<std::pair<StringView, ParsedFrom>>
FileElementParser::parseContentUri(const FileInterfaceT* iFileNullable, const FileDeploymentT* dFileNullable, StringView fsName, StringView fileName) noexcept
{
    return mockConfigFileElementParserPtr->parseContentUri(iFileNullable, dFileNullable, fsName, fileName);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_FILE_ELEMENT_PARSER_H
