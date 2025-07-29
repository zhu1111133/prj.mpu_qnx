/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_FILE_ELEMENT_H
#define MOCK_CONFIG_FILE_ELEMENT_H

#include "config/file_element.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;

using config::ElementUpdateStrategy;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

class MockConfigFileElement
{
public:
    MOCK_METHOD(void, _constructor, (const FileInterfaceT*, const FileDeploymentT*, StringView, Result<void>&), (noexcept));
    MOCK_METHOD(Optional<ElementUpdateStrategy>, updateStrategy, (), (const, noexcept));
    MOCK_METHOD(StringView, name, (), (const, noexcept));
    MOCK_METHOD(Optional<StringView>, contentUri, (), (const, noexcept));
};

std::unique_ptr<MockConfigFileElement> mockConfigFileElementPtr;

struct ExpectationFieldsConfigFileElement
{
    Optional<Optional<ElementUpdateStrategy>> updateStrategy;
    Optional<StringView> name;
    Optional<Optional<StringView>> contentUri;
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
SetMockExpectations(MockConfigFileElement& fileConfigMock, const ExpectationFieldsConfigFileElement& exp) noexcept
{
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fileConfigMock, exp, updateStrategy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fileConfigMock, exp, name, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fileConfigMock, exp, contentUri, ());
}

namespace config
{

FileElement::FileElement(const FileInterfaceT* iFileNullable,
                         const FileDeploymentT* dFileNullable,
                         StringView fsName,
                         Result<void>& resOut) noexcept
{
    mockConfigFileElementPtr->_constructor(iFileNullable, dFileNullable, fsName, resOut);
}

Optional<ElementUpdateStrategy>
FileElement::updateStrategy() const noexcept
{
    return mockConfigFileElementPtr->updateStrategy();
}

StringView
FileElement::name() const noexcept
{
    return mockConfigFileElementPtr->name();
}

Optional<StringView>
FileElement::contentUri() const noexcept
{
    return mockConfigFileElementPtr->contentUri();
}

bool
operator<(const FileElement& lhs, const FileElement& rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs.name() < rhs.name();
}

bool
operator<(const FileElement& lhs, StringView rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs.name() < rhs;
}

bool
operator<(StringView lhs, const FileElement& rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs < rhs.name();
}

}  // namespace config

#endif  // MOCK_CONFIG_FILE_ELEMENT_H
