/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/file_element_parser.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <array>

using ::testing::InSequence;
using ::testing::Return;

using FileElementParser = config::_detail::FileElementParser;
using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

using ara::core::StringView;

using ara::per::PerErrc;

using config::ElementUpdateStrategy;
using config::_detail::ParsedFrom;


/// @brief Test suite fixture.
class ConfigFileElementParser_UT : public ::testing::Test
{ };


/// @brief Both interface and deployment are null.
TEST_F(ConfigFileElementParser_UT, ParseName_AllNull)
{
    // test
    auto res = FileElementParser::parseName(nullptr, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but name is null.
TEST_F(ConfigFileElementParser_UT, ParseName_IfaceNameNull)
{
    // setup
    FileInterfaceT iface;

    // expectations
    EXPECT_CALL(iface, fileName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileElementParser::parseName(&iface, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but name is empty.
TEST_F(ConfigFileElementParser_UT, ParseName_IfaceNameEmpty)
{
    // setup
    FileInterfaceT iface;
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, fileName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = FileElementParser::parseName(&iface, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, success.
TEST_F(ConfigFileElementParser_UT, ParseName_IfaceSuccess)
{
    // setup
    FileInterfaceT iface;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, fileName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = FileElementParser::parseName(&iface, nullptr, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Only deployment is non-null, but name is null.
TEST_F(ConfigFileElementParser_UT, ParseName_DepNameNull)
{
    // setup
    FileDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, fileName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileElementParser::parseName(nullptr, &dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment is non-null, but name is empty.
TEST_F(ConfigFileElementParser_UT, ParseName_DepNameEmpty)
{
    // setup
    FileDeploymentT dep;
    std::string emptyName;

    // expectations
    EXPECT_CALL(dep, fileName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = FileElementParser::parseName(nullptr, &dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment is non-null, success.
TEST_F(ConfigFileElementParser_UT, ParseName_DepSuccess)
{
    // setup
    FileDeploymentT dep;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(dep, fileName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = FileElementParser::parseName(nullptr, &dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Deployment takes priority over interface when both are non-null.
TEST_F(ConfigFileElementParser_UT, ParseName_DepOverIface)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    std::string iName = "iface";
    std::string dName = "dep";

    // expectations
    EXPECT_CALL(iface, fileName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, fileName()).WillRepeatedly(Return(&dName));

    // test
    auto res = FileElementParser::parseName(&iface, &dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(dName, res.Value());
}


/// @brief Both interface and deployment are null.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_AllNull)
{
    // test
    auto res = FileElementParser::parseUpdateStrategy(nullptr, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but enum value is invalid.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_IfaceInvalidValue)
{
    // setup
    FileInterfaceT iface;
    volatile int vValue = 55; // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(iface, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = FileElementParser::parseUpdateStrategy(&iface, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only interface is non-null, success with all valid enum values.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_IfaceSuccess)
{
    using InOutValuePairT = struct {
        STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum in;
        ElementUpdateStrategy out;
    };

    // setup
    FileInterfaceT iface;
    std::array<InOutValuePairT, 3> inOutValues {{
        { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite, ElementUpdateStrategy::OVERWRITE },
        { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting, ElementUpdateStrategy::KEEP_EXISTING },
        { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete, ElementUpdateStrategy::DELETE }
    }};

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(iface, updateStrategy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = FileElementParser::parseUpdateStrategy(&iface, nullptr, "", "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), std::make_pair(val.out, ParsedFrom::INTERFACE));
    }
}

/// @brief Only deployment is non-null, but enum value is invalid.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_DepInvalidValue)
{
    // setup
    FileDeploymentT dep;
    volatile int vValue = 55; // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = FileElementParser::parseUpdateStrategy(nullptr, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only deployment is non-null, success with all valid enum values.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_DepSuccess)
{
    using InOutValuePairT = struct {
        STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum in;
        ElementUpdateStrategy out;
    };

    // setup
    FileDeploymentT dep;
    std::array<InOutValuePairT, 3> inOutValues {{
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite, ElementUpdateStrategy::OVERWRITE },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting, ElementUpdateStrategy::KEEP_EXISTING },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete, ElementUpdateStrategy::DELETE }
    }};

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(dep, updateStrategy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = FileElementParser::parseUpdateStrategy(nullptr, &dep, "", "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), std::make_pair(val.out, ParsedFrom::DEPLOYMENT));
    }
}

/// @brief Deployment takes priority over interface when both are non-null.
TEST_F(ConfigFileElementParser_UT, ParseUpdateStrategy_DepOverIface)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    auto goodInValueIface = STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting;
    auto goodInValueDep = STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete;
    auto goodOutValue = std::make_pair(ElementUpdateStrategy::DELETE, ParsedFrom::DEPLOYMENT);

    // expectations
    EXPECT_CALL(iface, updateStrategy()).WillRepeatedly(Return(goodInValueIface));
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(goodInValueDep));

    // test
    auto res = FileElementParser::parseUpdateStrategy(&iface, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res.Value(), goodOutValue);
}


/// @brief Both interface and deployment are null.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_AllNull)
{
    // setup
    auto res = FileElementParser::parseContentUri(nullptr, nullptr, "", "");
    ASSERT_FALSE(res.has_value());
}

/// @brief Both interface and deployment have null contentUri.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_AllContentUriNull)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;

    // expectations
    EXPECT_CALL(iface, contentUri()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, contentUri()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileElementParser::parseContentUri(&iface, &dep, "", "");
    ASSERT_FALSE(res.has_value());
}

/// @brief Both interface and deployment have empty contentUri.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_AllContentUriEmpty)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    std::string emptyValue;

    // expectations
    EXPECT_CALL(iface, contentUri()).WillRepeatedly(Return(&emptyValue));
    EXPECT_CALL(dep, contentUri()).WillRepeatedly(Return(&emptyValue));

    // test
    auto res = FileElementParser::parseContentUri(&iface, &dep, "", "");
    ASSERT_FALSE(res.has_value());
}

/// @brief Only interface has contentUri.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_IfaceSuccess)
{
    // setup
    FileInterfaceT iface;
    auto goodValueIn = std::string("success");
    auto goodValueOut = std::make_pair(StringView(goodValueIn), ParsedFrom::INTERFACE);

    // expectations
    EXPECT_CALL(iface, contentUri()).WillRepeatedly(Return(&goodValueIn));

    // test
    auto res = FileElementParser::parseContentUri(&iface, nullptr, "", "");
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res, goodValueOut);
}

/// @brief Only deployment has contentUri.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_DepSuccess)
{
    // setup
    FileDeploymentT dep;
    auto goodValueIn = std::string("success");
    auto goodValueOut = std::make_pair(StringView(goodValueIn), ParsedFrom::DEPLOYMENT);

    // expectations
    EXPECT_CALL(dep, contentUri()).WillRepeatedly(Return(&goodValueIn));

    // test
    auto res = FileElementParser::parseContentUri(nullptr, &dep, "", "");
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res, goodValueOut);
}

/// @brief Deployment takes priority over interface when both have contentUri.
TEST_F(ConfigFileElementParser_UT, ParseContentUri_DepOverIface)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    auto goodValueInIface = std::string("iface");
    auto goodValueInDep = std::string("dep");
    auto goodValueOut = std::make_pair(StringView(goodValueInDep), ParsedFrom::DEPLOYMENT);

    // expectations
    EXPECT_CALL(iface, contentUri()).WillRepeatedly(Return(&goodValueInIface));
    EXPECT_CALL(dep, contentUri()).WillRepeatedly(Return(&goodValueInDep));

    // test
    auto res = FileElementParser::parseContentUri(&iface, &dep, "", "");
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res, goodValueOut);
}


/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
