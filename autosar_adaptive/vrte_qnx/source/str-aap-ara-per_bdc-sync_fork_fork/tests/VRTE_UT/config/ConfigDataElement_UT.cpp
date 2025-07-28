/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/data_element.h"
#include "tests/mocks/config/mock_config_data_element_parser.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <algorithm>

using ::testing::Mock;
using ::testing::Return;

using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;

using ara::per::PerErrc;

using config::DataElement;
using config::ElementUpdateStrategy;
using config::_detail::ParsedFrom;

using InitValueT = Variant<StringView, Vector<StringView>>;
using InitValueViewT = Variant<StringView, Span<const StringView>>;

/// @brief Helper function to make checking values easier.
bool
compareEqInitValueAndView(const Optional<std::pair<InitValueT, ParsedFrom>>& initValuePairOpt,
                          const Optional<InitValueViewT> initValueViewOpt) noexcept
{
    // check optionals match
    if (initValuePairOpt.has_value() != initValueViewOpt.has_value())
    {
        return false;
    }

    // both optionals are empty
    if (!initValuePairOpt.has_value())
    {
        return true;
    }

    const InitValueT& initValue = initValuePairOpt->first;
    const InitValueViewT& initValueView = *initValueViewOpt;

    using ara::core::get_if;
    using ara::core::holds_alternative;

    // both single values
    if (holds_alternative<StringView>(initValue) && holds_alternative<StringView>(initValueView))
    {
        return *get_if<StringView>(&initValue) == *get_if<StringView>(&initValueView);
    }
    // both multi values
    else if (holds_alternative<Vector<StringView>>(initValue) && holds_alternative<Span<const StringView>>(initValueView))
    {
        const Vector<StringView>& values = *get_if<Vector<StringView>>(&initValue);
        Span<const StringView> viewValues = *get_if<Span<const StringView>>(&initValueView);

        return std::equal(values.begin(), values.end(), viewValues.begin(), viewValues.end());
    }
    // both hold different types
    else
    {
        return false;
    }
}

/// @brief Test suite fixture.
class ConfigDataElement_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigDataElementParserPtr = std::make_unique<MockConfigDataElementParser>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigDataElementParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementParserPtr.get()));
    }
};

/// @brief DataElement constructor fails from parseKey returning error.
TEST_F(ConfigDataElement_UT, ConstructorFail_ParseKeyError)
{
    // setup
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief DataElement constructor fails from parseUpdateStrategy returning error.
TEST_F(ConfigDataElement_UT, ConstructorFail_ParseUpdateStrategyError)
{
    // setup
    StringView key = "key";
    using ResT = Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief DataElement constructor fails from parseTypeName returning error.
TEST_F(ConfigDataElement_UT, ConstructorFail_ParseTypeNameError)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief DataElement constructor fails from parseInitValue returning error.
TEST_F(ConfigDataElement_UT, ConstructorFail_ParseInitValueError)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    using ResT = Result<Optional<std::pair<InitValueT, ParsedFrom>>>;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief DataElement constructor fails because initValue exists but updateStrategy == DELETE and both parsed from same section.
TEST_F(ConfigDataElement_UT, ConstructorFail_But_InitValueExistsDelete)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::DEPLOYMENT}
    };
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigConstraintFailed);
}

/// @brief DataElement constructor success with null updateStrategy.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_UpdateStrategyNull)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ara::core::nullopt);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success with non-null updateStrategy.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_UpdateStrategyNonNull)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::KEEP_EXISTING, ParsedFrom::INTERFACE}
    };
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ElementUpdateStrategy::KEEP_EXISTING);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success with null initValue.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_InitValueNull)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::INTERFACE}
    };
    StringView typeName = "typeName";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ElementUpdateStrategy::DELETE);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success with StringView initValue.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_InitValueSingle)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ara::core::nullopt);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success with Vector<StringView> initValue.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_InitValueMulti)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    Vector<StringView> initValue { "multi1", "multi2" };
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ara::core::nullopt);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success even when initValue is null and updateStrategy != DELETE.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_But_InitValueNullAndNotDelete)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::OVERWRITE, ParsedFrom::DEPLOYMENT}
    };
    StringView typeName = "typeName";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ElementUpdateStrategy::OVERWRITE);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
}

/// @brief DataElement constructor success even if initValue exists but updateStrategy == DELETE and both parsed from different sections, but initValue set to null.
TEST_F(ConfigDataElement_UT, ConstructorSuccess_But_InitValueExistsDelete)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::INTERFACE}
    };
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(de.key(), key);
    EXPECT_EQ(de.updateStrategy(), ElementUpdateStrategy::DELETE);
    EXPECT_EQ(de.valueType(), typeName);
    EXPECT_TRUE(initValueOpt.has_value());
    EXPECT_FALSE(de.initValue().has_value());
}

/// @brief Member functions don't create copies of non-trivial types.
TEST_F(ConfigDataElement_UT, MembersDontCopy_SingleValue)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    StringView initValue = "single";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // check no copies were made
    EXPECT_EQ(de.key().data(), key.data());
    EXPECT_EQ(de.valueType().data(), typeName.data());
    ASSERT_TRUE(de.initValue().has_value());
    ASSERT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
    StringView original = *ara::core::get_if<StringView>(&(initValueOpt->first));
    Optional<InitValueViewT> initValueView = de.initValue();
    StringView parsed = *ara::core::get_if<StringView>(&*initValueView);
    EXPECT_EQ(original.data(), parsed.data());
}

/// @brief Member functions don't create copies of non-trivial types.
TEST_F(ConfigDataElement_UT, MembersDontCopy_MultiValue)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    Vector<StringView> initValue { "multi1", "multi2" };
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt {
        {InitValueT(initValue), ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // check no copies were made
    EXPECT_EQ(de.key().data(), key.data());
    EXPECT_EQ(de.valueType().data(), typeName.data());
    ASSERT_TRUE(de.initValue().has_value());
    ASSERT_TRUE(compareEqInitValueAndView(initValueOpt, de.initValue()));
    const Vector<StringView>& original = *ara::core::get_if<Vector<StringView>>(&(initValueOpt->first));
    Optional<InitValueViewT> initValueView = de.initValue();
    Span<const StringView> parsed = *ara::core::get_if<Span<const StringView>>(&*initValueView);
    EXPECT_TRUE(
        std::equal(original.begin(), original.end(), parsed.begin(), parsed.end(), [](StringView lhs, StringView rhs) {
            return lhs.data() == rhs.data();
        }));
}

/// @brief Comparison operator< compares using key() value.
TEST_F(ConfigDataElement_UT, ComparisonUsesElementName)
{
    // setup
    StringView key = "key";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView typeName = "typeName";
    Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt;

    // expectations
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseKey).WillOnce(Return(key));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseTypeName).WillOnce(Return(typeName));
    EXPECT_CALL(*mockConfigDataElementParserPtr, parseInitValue).WillOnce(Return(initValueOpt));

    // test
    Result<void> res;
    DataElement de { utils::mocked, nullptr, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // check comparisons (should be same as comparing against key value)
    EXPECT_FALSE(de < de);
    ASSERT_FALSE(key < "abc");
    EXPECT_FALSE(de < "abc");
    ASSERT_FALSE("xyz" < key);
    EXPECT_FALSE("xyz" < de);
    ASSERT_TRUE(key < "xyz");
    EXPECT_TRUE(de < "xyz");
    ASSERT_TRUE("abc" < key);
    EXPECT_TRUE("abc" < de);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
