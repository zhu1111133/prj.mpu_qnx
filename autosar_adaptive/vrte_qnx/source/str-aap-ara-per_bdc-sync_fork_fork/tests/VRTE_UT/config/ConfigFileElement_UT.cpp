/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/file_element.h"
#include "tests/mocks/config/mock_config_file_element_parser.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

using ::testing::Mock;
using ::testing::Return;

using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;

using ara::per::PerErrc;

using config::ElementUpdateStrategy;
using config::FileElement;
using config::_detail::ParsedFrom;

/// @brief Test suite fixture.
class ConfigFileElement_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigFileElementParserPtr = std::make_unique<MockConfigFileElementParser>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigFileElementParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementParserPtr.get()));
    }
};

/// @brief FileElement constructor fails from parseName returning error.
TEST_F(ConfigFileElement_UT, ConstructorFail_ParseNameError)
{
    // setup
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileElement constructor fails from parseUpdateStrategy returning error.
TEST_F(ConfigFileElement_UT, ConstructorFail_ParseUpdateStrategyError)
{
    // setup
    StringView name = "name";
    using ResT = Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>;

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileElement constructor fails because contentUri exists but updateStrategy == DELETE and both parsed from same section.
TEST_F(ConfigFileElement_UT, ConstructorFail_But_ContentUriExistsDelete)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::DEPLOYMENT}
    };
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigConstraintFailed);
}

/// @brief FileElement constructor success with null updateStrategy.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_UpdateStrategyNull)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ara::core::nullopt);
    EXPECT_EQ(fe.contentUri(), contentUri);
}

/// @brief FileElement constructor success with non-null updateStrategy.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_UpdateStrategyNonNull)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::KEEP_EXISTING, ParsedFrom::INTERFACE}
    };
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ElementUpdateStrategy::KEEP_EXISTING);
    EXPECT_EQ(fe.contentUri(), contentUri);
}

/// @brief FileElement constructor success with null contentUri.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_ContentUriNull)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::INTERFACE}
    };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt;

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ElementUpdateStrategy::DELETE);
    EXPECT_EQ(fe.contentUri(), ara::core::nullopt);
}

/// @brief FileElement constructor success with non-null contentUri.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_ContentUriNonNull)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ara::core::nullopt);
    EXPECT_EQ(fe.contentUri(), contentUri);
}

/// @brief FileElement constructor success even with contentUri is null and updateStrategy != DELETE.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_But_ContentUriNullAndNotDelete)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::OVERWRITE, ParsedFrom::DEPLOYMENT}
    };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt;

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ElementUpdateStrategy::OVERWRITE);
    EXPECT_EQ(fe.contentUri(), ara::core::nullopt);
}

/// @brief FileElement constructor success even if contentUri exists but updateStrategy == DELETE and both parsed from different section.
TEST_F(ConfigFileElement_UT, ConstructorSuccess_But_ContentUriExistsDelete)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt {
        {ElementUpdateStrategy::DELETE, ParsedFrom::INTERFACE}
    };
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fe.name(), name);
    EXPECT_EQ(fe.updateStrategy(), ElementUpdateStrategy::DELETE);
    EXPECT_TRUE(contentUriOpt.has_value());
    EXPECT_FALSE(fe.contentUri().has_value());
}

/// @brief Member functions don't create copies of non-trivial types.
TEST_F(ConfigFileElement_UT, MembersDontCopy)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    StringView contentUri { "contentUri" };
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt {
        {contentUri, ParsedFrom::DEPLOYMENT}
    };

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // check no copies were made
    EXPECT_EQ(fe.name().data(), name.data());
    ASSERT_TRUE(fe.contentUri().has_value());
    EXPECT_EQ(fe.contentUri()->data(), contentUri.data());
}

/// @brief Comparison operator< compares using name() value.
TEST_F(ConfigFileElement_UT, ComparisonUsesElementName)
{
    // setup
    StringView name = "name";
    Optional<std::pair<ElementUpdateStrategy, ParsedFrom>> updateStrategyOpt;
    Optional<std::pair<StringView, ParsedFrom>> contentUriOpt;

    // expectations
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategyOpt));
    EXPECT_CALL(*mockConfigFileElementParserPtr, parseContentUri).WillOnce(Return(contentUriOpt));

    // test
    Result<void> res;
    FileElement fe { utils::mocked, nullptr, nullptr, "", res };
    ASSERT_RESULT_SUCCESS(res);

    // check comparisons (should be same as comparing against name value)
    EXPECT_FALSE(fe < fe);
    ASSERT_FALSE(name < "abc");
    EXPECT_FALSE(fe < "abc");
    ASSERT_FALSE("xyz" < name);
    EXPECT_FALSE("xyz" < fe);
    ASSERT_TRUE(name < "xyz");
    EXPECT_TRUE(fe < "xyz");
    ASSERT_TRUE("abc" < name);
    EXPECT_TRUE("abc" < fe);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
