/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/data_element_parser.h"
#include "tests/mocks/config/mock_config_init_value_parser.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <array>

using ::testing::_;
using ::testing::An;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;

using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;

using ara::per::PerErrc;

using DataElementParser = config::_detail::DataElementParser;
using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;
using InitValueT = Variant<StringView, Vector<StringView>>;

using config::ElementUpdateStrategy;
using config::_detail::ParsedFrom;

/// @brief Test suite fixture.
class ConfigDataElementParser_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigInitValueParserPtr = std::make_unique<MockConfigInitValueParser>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigInitValueParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigInitValueParserPtr.get()));
    }
};

/// @brief Both interface and deployment are null.
TEST_F(ConfigDataElementParser_UT, ParseKey_AllNull)
{
    // test
    auto res = DataElementParser::parseKey(nullptr, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but key is null.
TEST_F(ConfigDataElementParser_UT, ParseKey_IfaceKeyNull)
{
    // setup
    DataInterfaceT iface;

    // expectations
    EXPECT_CALL(iface, shortName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = DataElementParser::parseKey(&iface, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but key is empty.
TEST_F(ConfigDataElementParser_UT, ParseKey_IfaceKeyEmpty)
{
    // setup
    DataInterfaceT iface;
    std::string emptyKey;

    // expectations
    EXPECT_CALL(iface, shortName()).WillRepeatedly(Return(&emptyKey));

    // test
    auto res = DataElementParser::parseKey(&iface, nullptr, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, success.
TEST_F(ConfigDataElementParser_UT, ParseKey_IfaceSuccess)
{
    // setup
    DataInterfaceT iface;
    std::string goodKey = "success";

    // expectations
    EXPECT_CALL(iface, shortName()).WillRepeatedly(Return(&goodKey));

    // test
    auto res = DataElementParser::parseKey(&iface, nullptr, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodKey, res.Value());
}

/// @brief Only deployment is non-null, but key is null.
TEST_F(ConfigDataElementParser_UT, ParseKey_DepKeyNull)
{
    // setup
    DataDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, shortName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = DataElementParser::parseKey(nullptr, &dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment is non-null, but key is empty.
TEST_F(ConfigDataElementParser_UT, ParseKey_DepKeyEmpty)
{
    // setup
    DataDeploymentT dep;
    std::string emptyKey;

    // expectations
    EXPECT_CALL(dep, shortName()).WillRepeatedly(Return(&emptyKey));

    // test
    auto res = DataElementParser::parseKey(nullptr, &dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment is non-null, success.
TEST_F(ConfigDataElementParser_UT, ParseKey_DepSuccess)
{
    // setup
    DataDeploymentT dep;
    std::string goodKey = "success";

    // expectations
    EXPECT_CALL(dep, shortName()).WillRepeatedly(Return(&goodKey));

    // test
    auto res = DataElementParser::parseKey(nullptr, &dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodKey, res.Value());
}

/// @brief Deployment takes priority over interface when both are non-null.
TEST_F(ConfigDataElementParser_UT, ParseKey_DepOverIface)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;
    std::string iKey = "iface";
    std::string dKey = "dep;";

    // expectations
    EXPECT_CALL(iface, shortName()).WillRepeatedly(Return(&iKey));
    EXPECT_CALL(dep, shortName()).WillRepeatedly(Return(&dKey));

    // test
    auto res = DataElementParser::parseKey(&iface, &dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(dKey, res.Value());
}

/// @brief Both interface and deployment are null.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_AllNull)
{
    // test
    auto res = DataElementParser::parseUpdateStrategy(nullptr, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface is non-null, but enum value is invalid.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_IfaceInvalidValue)
{
    // setup
    DataInterfaceT iface;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(iface, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = DataElementParser::parseUpdateStrategy(&iface, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only interface is non-null, success with all valid enum values.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_IfaceSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum in;
        ElementUpdateStrategy out;
    };

    // setup
    DataInterfaceT iface;
    std::array<InOutValuePairT, 3> inOutValues {
        {{ STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite, ElementUpdateStrategy::OVERWRITE },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting, ElementUpdateStrategy::KEEP_EXISTING },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete, ElementUpdateStrategy::DELETE }}
    };

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(iface, updateStrategy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = DataElementParser::parseUpdateStrategy(&iface, nullptr, "", "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), std::make_pair(val.out, ParsedFrom::INTERFACE));
    }
}

/// @brief Only deployment is non-null, but enum value is invalid.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_DepInvalidValue)
{
    // setup
    DataDeploymentT dep;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = DataElementParser::parseUpdateStrategy(nullptr, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only deployment is non-null, success with all valid enum values.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_DepSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum in;
        ElementUpdateStrategy out;
    };

    // setup
    DataDeploymentT dep;
    std::array<InOutValuePairT, 3> inOutValues {
        {{ STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite, ElementUpdateStrategy::OVERWRITE },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting, ElementUpdateStrategy::KEEP_EXISTING },
         { STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete, ElementUpdateStrategy::DELETE }}
    };

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(dep, updateStrategy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = DataElementParser::parseUpdateStrategy(nullptr, &dep, "", "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), std::make_pair(val.out, ParsedFrom::DEPLOYMENT));
    }
}

/// @brief Deployment takes priority over interface when both are non-null.
TEST_F(ConfigDataElementParser_UT, ParseUpdateStrategy_DepOverIface)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;
    auto goodInValueIface = STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting;
    auto goodInValueDep = STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete;
    auto goodOutValue = std::make_pair(ElementUpdateStrategy::DELETE, ParsedFrom::DEPLOYMENT);

    // expectations
    EXPECT_CALL(iface, updateStrategy()).WillRepeatedly(Return(goodInValueIface));
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(goodInValueDep));

    // test
    auto res = DataElementParser::parseUpdateStrategy(&iface, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res.Value(), goodOutValue);
}

/// @brief Both interface and deployment are null.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_AllNull)
{
    // test
    auto res = DataElementParser::parseTypeName(nullptr, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Both interface and deployment have null typeName.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_AllTypeNameNull)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;

    // expectations
    EXPECT_CALL(iface, typeName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, initValue_typeName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = DataElementParser::parseTypeName(&iface, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Both interface and deployment have empty typeName.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_AllTypeNameEmpty)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, typeName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(dep, initValue_typeName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = DataElementParser::parseTypeName(&iface, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface has typeName.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_IfaceSuccess)
{
    // setup
    DataInterfaceT iface;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, typeName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = DataElementParser::parseTypeName(&iface, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Only deployment has typeName.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_DepSuccess)
{
    // setup
    DataDeploymentT dep;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(dep, initValue_typeName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = DataElementParser::parseTypeName(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Deployment takes priority over interface when both have typeName.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_DepOverIface)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;
    std::string goodName = "same name for interface and deployment";

    // expectations
    EXPECT_CALL(iface, typeName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(dep, initValue_typeName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = DataElementParser::parseTypeName(&iface, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Both interface and deployment have typeName, but values don't match.
TEST_F(ConfigDataElementParser_UT, ParseTypeName_ValueMismatch)
{
    // setup
    DataInterfaceT iface;
    DataDeploymentT dep;
    std::string iName = "iface";
    std::string dName = "dep";

    // expectations
    EXPECT_CALL(iface, typeName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, initValue_typeName()).WillRepeatedly(Return(&dName));

    // test
    auto res = DataElementParser::parseTypeName(&iface, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigInconsistent);
}

/// @brief Both deployment and required com spec are null.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_AllNull)
{
    // test
    auto res = DataElementParser::parseInitValue(nullptr, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(ara::core::nullopt, res.Value());
}

/// @brief Only deployment is non-null, but has no initValue (initValue_kind is null).
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepNoInitValue_NullKind)
{
    // setup
    DataDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(nullptr));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(ara::core::nullopt, res.Value());
}

/// @brief Only deployment is non-null, but has no initValue (initValue_kind is empty).
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepNoInitValue_EmptyKind)
{
    // setup
    DataDeploymentT dep;
    std::string emptyKind;

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&emptyKind));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(ara::core::nullopt, res.Value());
}

/// @brief Only deployment is non-null, but initValue kind is unsupported.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepUnsupportedKind)
{
    // setup
    DataDeploymentT dep;
    std::string badKind = "bad";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&badKind));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only deployment is non-null but parsing initValue with numerical initKind fails.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepParsingValueNumericalFails)
{
    // setup
    DataDeploymentT dep;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(Result<StringView>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only deployment is non-null but parsing initValue with array initKind fails.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepParsingValueArrayFails)
{
    // setup
    DataDeploymentT dep;
    std::string goodKind = "ArrayValueSpecification";
    StringView goodView = goodKind;

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueArray(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(Result<Vector<StringView>>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only deployment is non-null, initKind text success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepTextSuccess)
{
    // setup
    DataDeploymentT dep;
    std::string goodKind = "TextValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueText(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::DEPLOYMENT);
}

/// @brief Only deployment is non-null, initKind numerical success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepNumericalSuccess)
{
    // setup
    DataDeploymentT dep;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::DEPLOYMENT);
}

/// @brief Only deployment is non-null, initKind array success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepArraySuccess)
{
    // setup
    DataDeploymentT dep;
    std::string goodKind = "ArrayValueSpecification";
    StringView goodView = goodKind;
    Vector<StringView> goodOut { "success" };

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueArray(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(nullptr, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<Vector<StringView>>(&val));
    EXPECT_EQ(*ara::core::get_if<Vector<StringView>>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::DEPLOYMENT);
}

/// @brief Only required com spec is non-null, but has no initValue (initValue_kind is null).
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsNoInitValue_NullKind)
{
    // setup
    DataRequiredComSpecT rcs;

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(nullptr));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(ara::core::nullopt, res.Value());
}

/// @brief Only required com spec is non-null, but has no initValue (initValue_kind is empty).
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsNoInitValue_EmptyKind)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string emptyKind;

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&emptyKind));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(ara::core::nullopt, res.Value());
}

/// @brief Only required com spec is non-null, but initValue kind is unsupported.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsUnsupportedKind)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string badKind = "bad";

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&badKind));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Only required com spec is non-null, but parsing initValue with numerical initKind fails.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsParsingValueNumericalFails)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(Result<StringView>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only required com spec is non-null, but parsing initValue with array initKind fails.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsParsingValueArrayFails)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string goodKind = "ArrayValueSpecification";
    StringView goodView = goodKind;

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueArray(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(Result<Vector<StringView>>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only required com spec is non-null, initKind text success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsTextSuccess)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string goodKind = "TextValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueText(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::REQUIRED_COM_SPEC);
}

/// @brief Only required com spec is non-null, initKind numerical success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsNumericalSuccess)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::REQUIRED_COM_SPEC);
}

/// @brief Only required com spec is non-null, initKind array success.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_RcsArraySuccess)
{
    // setup
    DataRequiredComSpecT rcs;
    std::string goodKind = "ArrayValueSpecification";
    StringView goodView = goodKind;
    Vector<StringView> goodOut { "success" };

    // expectations
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueArray(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, nullptr, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<Vector<StringView>>(&val));
    EXPECT_EQ(*ara::core::get_if<Vector<StringView>>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::REQUIRED_COM_SPEC);
}

/// @brief Deployment takes priority over required com spec when both are non-null.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepOverRcs)
{
    // setup
    DataDeploymentT dep;
    DataRequiredComSpecT rcs;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataDeploymentT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::DEPLOYMENT);
}

/// @brief Deployment falls back to required com spec when both are non-null but deployment has no initValue.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepFallsBackToRcsIfEmpty)
{
    // setup
    DataDeploymentT dep;
    DataRequiredComSpecT rcs;
    std::string goodKind = "NumericalValueSpecification";
    StringView goodView = goodKind;
    StringView goodOut = "success";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(rcs, initValue_kind()).WillRepeatedly(Return(&goodKind));
    EXPECT_CALL(*mockConfigInitValueParserPtr, parseInitValueNumerical(An<const DataRequiredComSpecT&>(), _, _, goodView))
        .WillOnce(Return(goodOut));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, &dep, "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value().has_value());

    InitValueT val = res.Value()->first;
    ParsedFrom pf = res.Value()->second;

    ASSERT_NE(nullptr, ara::core::get_if<StringView>(&val));
    EXPECT_EQ(*ara::core::get_if<StringView>(&val), goodOut);
    EXPECT_EQ(pf, ParsedFrom::REQUIRED_COM_SPEC);
}

/// @brief Deployment does not fall back to required com spec if both are non-null and deployment fails to parse initValue.
TEST_F(ConfigDataElementParser_UT, ParseInitValue_DepNoFallbackIfFail)
{
    // setup
    DataDeploymentT dep;
    DataRequiredComSpecT rcs;
    std::string badKind = "bad";

    // expectations
    EXPECT_CALL(dep, initValue_kind()).WillRepeatedly(Return(&badKind));

    // test
    auto res = DataElementParser::parseInitValue(&rcs, &dep, "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
