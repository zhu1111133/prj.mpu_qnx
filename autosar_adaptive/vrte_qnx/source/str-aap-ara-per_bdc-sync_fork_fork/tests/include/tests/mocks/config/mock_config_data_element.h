/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_DATA_ELEMENT_H
#define MOCK_CONFIG_DATA_ELEMENT_H

#include "config/data_element.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;

using config::ElementUpdateStrategy;
using InitValueViewT = config::DataElement::InitValueViewT;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

class MockConfigDataElement
{
public:
    MOCK_METHOD(void,
                _constructor,
                (const DataRequiredComSpecT*, const DataInterfaceT*, const DataDeploymentT*, StringView, Result<void>&),
                (noexcept));
    MOCK_METHOD(Optional<ElementUpdateStrategy>, updateStrategy, (), (const, noexcept));
    MOCK_METHOD(StringView, key, (), (const, noexcept));
    MOCK_METHOD(StringView, valueType, (), (const, noexcept));
    MOCK_METHOD(Optional<InitValueViewT>, initValue, (), (const, noexcept));
};

std::unique_ptr<MockConfigDataElement> mockConfigDataElementPtr;

struct ExpectationFieldsConfigDataElement
{
    Optional<Optional<ElementUpdateStrategy>> updateStrategy;
    Optional<StringView> key;
    Optional<StringView> valueType;
    Optional<Optional<InitValueViewT>> initValue;
};

#ifndef MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION
    #define MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(mockRef, expectationFields, field, paramsWithParens)                  \
        if ((expectationFields).field.has_value())                                                                          \
        {                                                                                                                   \
            EXPECT_CALL((mockRef), field paramsWithParens).WillRepeatedly(::testing::Return(*((expectationFields).field))); \
        }                                                                                                                   \
        static_assert(true, "");
#endif

void
SetMockExpectations(MockConfigDataElement& dataConfigMock, const ExpectationFieldsConfigDataElement& exp) noexcept
{
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(dataConfigMock, exp, updateStrategy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(dataConfigMock, exp, key, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(dataConfigMock, exp, valueType, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(dataConfigMock, exp, initValue, ());
}

namespace config
{

DataElement::DataElement(const DataRequiredComSpecT* rcsDataNullable,
                         const DataInterfaceT* iDataNullable,
                         const DataDeploymentT* dDataNullable,
                         StringView kvsName,
                         Result<void>& resOut) noexcept
{
    mockConfigDataElementPtr->_constructor(rcsDataNullable, iDataNullable, dDataNullable, kvsName, resOut);
}

Optional<ElementUpdateStrategy>
DataElement::updateStrategy() const noexcept
{
    return mockConfigDataElementPtr->updateStrategy();
}

StringView
DataElement::key() const noexcept
{
    return mockConfigDataElementPtr->key();
}

StringView
DataElement::valueType() const noexcept
{
    return mockConfigDataElementPtr->valueType();
}

Optional<InitValueViewT>
DataElement::initValue() const noexcept
{
    return mockConfigDataElementPtr->initValue();
}

bool
operator<(const DataElement& lhs, const DataElement& rhs) noexcept
{
    // don't call mockPtr, .key() is mocked
    return lhs.key() < rhs.key();
}

bool
operator<(const DataElement& lhs, StringView rhs) noexcept
{
    // don't call mockPtr, .key() is mocked
    return lhs.key() < rhs;
}

bool
operator<(StringView lhs, const DataElement& rhs) noexcept
{
    // don't call mockPtr, .key() is mocked
    return lhs < rhs.key();
}

}  // namespace config

#endif  // MOCK_CONFIG_DATA_ELEMENT_H
