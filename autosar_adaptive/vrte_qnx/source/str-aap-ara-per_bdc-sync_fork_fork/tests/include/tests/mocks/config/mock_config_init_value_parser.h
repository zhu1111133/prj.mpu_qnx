/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_INIT_VALUE_PARSER_H
#define MOCK_CONFIG_INIT_VALUE_PARSER_H

#include "config/_detail/init_value_parser.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Result;
using ara::core::StringView;
using ara::core::Vector;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

class MockConfigInitValueParser
{
public:
    MOCK_METHOD(StringView, parseInitValueText, (const DataRequiredComSpecT&, StringView, StringView, StringView), (noexcept));
    MOCK_METHOD(StringView, parseInitValueText, (const DataDeploymentT&, StringView, StringView, StringView), (noexcept));
    MOCK_METHOD(Result<StringView>, parseInitValueNumerical, (const DataRequiredComSpecT&, StringView, StringView, StringView), (noexcept));
    MOCK_METHOD(Result<StringView>, parseInitValueNumerical, (const DataDeploymentT&, StringView, StringView, StringView), (noexcept));
    MOCK_METHOD(Result<Vector<StringView>>, parseInitValueArray, (const DataRequiredComSpecT&, StringView, StringView, StringView), (noexcept));
    MOCK_METHOD(Result<Vector<StringView>>, parseInitValueArray, (const DataDeploymentT &, StringView, StringView, StringView), (noexcept));
};

std::unique_ptr<MockConfigInitValueParser> mockConfigInitValueParserPtr;

namespace config
{
namespace _detail
{

StringView
InitValueParser::parseInitValueText(const DataRequiredComSpecT& rcsData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueText(rcsData, kvsName, key, initKind);
}

StringView
InitValueParser::parseInitValueText(const DataDeploymentT& dData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueText(dData, kvsName, key, initKind);
}

Result<StringView>
InitValueParser::parseInitValueNumerical(const DataRequiredComSpecT& rcsData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueNumerical(rcsData, kvsName, key, initKind);
}

Result<StringView>
InitValueParser::parseInitValueNumerical(const DataDeploymentT& dData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueNumerical(dData, kvsName, key, initKind);
}

Result<Vector<StringView>>
InitValueParser::parseInitValueArray(const DataRequiredComSpecT& rcsData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueArray(rcsData, kvsName, key, initKind);
}

Result<Vector<StringView>>
InitValueParser::parseInitValueArray(const DataDeploymentT& dData, StringView kvsName, StringView key, StringView initKind) noexcept
{
    return mockConfigInitValueParserPtr->parseInitValueArray(dData, kvsName, key, initKind);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_INIT_VALUE_PARSER_H
