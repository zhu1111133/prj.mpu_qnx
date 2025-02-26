/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_DATA_ELEMENT_PARSER_H
#define MOCK_CONFIG_DATA_ELEMENT_PARSER_H

#include "config/_detail/data_element_parser.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using InitValueT = Variant<StringView, Vector<StringView>>;

using config::ElementUpdateStrategy;
using config::_detail::ParsedFrom;

class MockConfigDataElementParser
{
public:
    MOCK_METHOD(Result<StringView>, parseKey, (const DataInterfaceT*, const DataDeploymentT*, StringView), (const, noexcept));
    MOCK_METHOD((Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>), parseUpdateStrategy, (const DataInterfaceT*, const DataDeploymentT*, StringView, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseTypeName, (const DataInterfaceT*, const DataDeploymentT*, StringView, StringView), (const, noexcept));
    MOCK_METHOD((Result<Optional<std::pair<InitValueT, ParsedFrom>>>), parseInitValue, (const DataRequiredComSpecT*, const DataDeploymentT*, StringView, StringView), (const, noexcept));
};

std::unique_ptr<MockConfigDataElementParser> mockConfigDataElementParserPtr;

namespace config
{
namespace _detail
{

Result<StringView>
DataElementParser::parseKey(const DataInterfaceT* iDataNullable, const DataDeploymentT* dDataNullable, StringView kvsName) noexcept
{
    return mockConfigDataElementParserPtr->parseKey(iDataNullable, dDataNullable, kvsName);
}

Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
DataElementParser::parseUpdateStrategy(const DataInterfaceT* iDataNullable, const DataDeploymentT* dDataNullable, StringView kvsName, StringView key) noexcept
{
    return mockConfigDataElementParserPtr->parseUpdateStrategy(iDataNullable, dDataNullable, kvsName, key);
}

Result<StringView>
DataElementParser::parseTypeName(const DataInterfaceT* iDataNullable, const DataDeploymentT* dDataNullable, StringView kvsName, StringView key) noexcept
{
    return mockConfigDataElementParserPtr->parseTypeName(iDataNullable, dDataNullable, kvsName, key);
}

Result<Optional<std::pair<InitValueT, ParsedFrom>>>
DataElementParser::parseInitValue(const DataRequiredComSpecT* rscDataNullable, const DataDeploymentT* dDataNullable, StringView kvsName, StringView key) noexcept
{
    return mockConfigDataElementParserPtr->parseInitValue(rscDataNullable, dDataNullable, kvsName, key);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_DATA_ELEMENT_PARSER_H
