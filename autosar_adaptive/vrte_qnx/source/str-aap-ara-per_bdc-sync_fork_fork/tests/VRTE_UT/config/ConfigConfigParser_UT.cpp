/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/config_parser.h"
#include "tests/mocks/config/mock_config_config_factory.h"
#include "tests/mocks/config/mock_config_validation.h"
#include "tests/mocks/utils/mock_environment.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_flatcfg.h"
#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::StrictMock;

using ara::core::Map;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::PerErrc;

using config::FileStorage;
using config::KeyValueStorage;
using config::_detail::ConfigParser;

/// @brief Test suite fixture.
class ConfigConfigParser_UT : public ::testing::Test
{
protected:
    std::string m_centralStorageUri = "centralStorageUri";

public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigConfigFactoryPtr = std::make_unique<MockConfigConfigFactory>();
        mockConfigValidationPtr = std::make_unique<MockConfigValidation>();
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
        mockFlatCfgPtr = std::make_unique<MockFlatCfg>();
        STRFlatBuffer::mockFreeFunctionsPtr = std::make_unique<StrictMock<STRFlatBuffer::MockFreeFunctions>>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        STRFlatBuffer::mockFreeFunctionsPtr.reset();
        mockFlatCfgPtr.reset();
        mockEnvironmentPtr.reset();
        mockConfigConfigFactoryPtr.reset();
        mockConfigValidationPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(STRFlatBuffer::mockFreeFunctionsPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFlatCfgPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigFactoryPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigValidationPtr.get()));
    }
};

/// @brief FlatCfg getSwClusterList returned an error.
TEST_F(ConfigConfigParser_UT, LoadConfigurationFiles_GetSwClusterListError)
{
    // setup
    using ResT = Result<Vector<String>>;

    // expectations
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigParser::loadConfigurationFiles();
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FlatCfg getSwClusterList returned an empty list.
TEST_F(ConfigConfigParser_UT, LoadConfigurationFiles_GetSwClusterListEmptyList)
{
    // setup
    Vector<String> emptyList;
    using ResT = Result<Vector<String>>;

    // expectations
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(emptyList));

    // test
    auto res = ConfigParser::loadConfigurationFiles();
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigUnavailable);
}

/// @brief FlatCfg load returned an error.
TEST_F(ConfigConfigParser_UT, LoadConfigurationFiles_LoadError)
{
    // setup
    Vector<String> singleList { "example" };
    using ResT = Result<std::shared_ptr<void>>;

    // expectations
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(singleList));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigParser::loadConfigurationFiles();
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigUnavailable);
}

/// @brief FlatCfg load returned null.
TEST_F(ConfigConfigParser_UT, LoadConfigurationFiles_LoadNull)
{
    // setup
    Vector<String> singleList { "example" };
    std::shared_ptr<void> spNull { nullptr };

    // expectations
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(singleList));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(spNull));

    // test
    auto res = ConfigParser::loadConfigurationFiles();
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigUnavailable);
}

/// @brief Load non-empty configuration successfully.
TEST_F(ConfigConfigParser_UT, LoadConfigurationFiles_Success)
{
    // setup
    Vector<String> multiList { "hello", "world", "null" };
    auto sp0 = std::static_pointer_cast<void, int>(std::make_shared<int>(0));
    auto sp1 = std::static_pointer_cast<void, int>(std::make_shared<int>(1));
    auto spNull = std::shared_ptr<void> { nullptr };

    // expectations
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(multiList));
    EXPECT_CALL(*mockFlatCfgPtr, load(_)).WillOnce(Return(sp0)).WillOnce(Return(sp1)).WillOnce(Return(spNull));

    // test
    auto res = ConfigParser::loadConfigurationFiles();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->size(), 2);
    EXPECT_EQ(res->at(multiList[0]), sp0);
    EXPECT_EQ(res->at(multiList[1]), sp1);
}

/// @brief Swcl map is empty.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_SwclMapEmpty)
{
    // setup
    Map<String, std::shared_ptr<const void>> emptySwclMap;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(emptySwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping list is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping list is empty.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> emptyPtmVec;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&emptyPtmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(nullptr);
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element name is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element name is empty.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementNameEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string emptyName;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element process is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementProcessNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element process name is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementProcessNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element process name is empty.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementProcessNameEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string emptyName;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element process name doesn't match current process.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementProcessNameMismatch)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";
    std::string mismatchName = "mismatch";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&mismatchName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element centralStorageUri is null.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementCentralStorageUriNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(nullptr));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, ProcessToMachineMapping element centralStorageUri is empty.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_PtmListElementCentralStorageUriEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };
    std::string emptyUri;

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(&emptyUri));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Swcl map has single pair, centralStorageUri parsed successfully, uri is invalid.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_SingleUriSuccessUriInvalid)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };
    std::string badUriScheme = "file://";
    std::string badUriPath = "badUri";
    std::string badUri = badUriScheme + badUriPath;

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(&badUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(badUri))).WillOnce(Return(false));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first, singleSwclMap.begin()->first);
    EXPECT_EQ(res->second, badUriPath);
}

/// @brief Swcl map has single pair, centralStorageUri parsed successfully, uri is valid.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_SingleUriSuccessUriValid)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(&m_centralStorageUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(m_centralStorageUri)))
        .WillOnce(Return(true));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first, singleSwclMap.begin()->first);
    EXPECT_EQ(res->second, m_centralStorageUri);
}

/// @brief Swcl map has single pair with two valid PtM mappings, first PtM parsed successfully, second skipped.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_MultiPtmSuccessSkipped)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.front(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.front(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.front(), persistencyCentralStorageURI()).WillRepeatedly(Return(&m_centralStorageUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(m_centralStorageUri)))
        .WillOnce(Return(true));

    // test
    auto res = ConfigParser::parseCentralStorageUri(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first, singleSwclMap.begin()->first);
    EXPECT_EQ(res->second, m_centralStorageUri);
}

/// @brief Swcl map has two pairs, first pair parsed successfully, second skipped.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_MultiFileSuccessSkipped)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> multiSwclMap {
        {"success", nullptr},
        {"skipped", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, ProcessToMachineMapping()).WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(&m_centralStorageUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(m_centralStorageUri)))
        .WillOnce(Return(true));

    // test
    auto res = ConfigParser::parseCentralStorageUri(multiSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first, multiSwclMap.begin()->first);
    EXPECT_EQ(res->second, m_centralStorageUri);
}

/// @brief Swcl map has two pairs, first pair has no centralStorageUri, second parsed successfully.
TEST_F(ConfigConfigParser_UT, ParseCentralStorageUri_MultiFileSkippedSuccess)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> multiSwclMap {
        {"skipped", nullptr},
        {"success", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<ProcessToMachineMapping> ptmVec;
    ptmVec.emplace_back(std::make_unique<ProcessToMachineMapping>());
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectation variables (so we don't overwrite them when setting them multiple times)
    auto& exp_getStrEcuCfg = EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_));
    auto& exp_cfgPtmMapping = EXPECT_CALL(cfg, ProcessToMachineMapping());

    // expectations - first pair (skipped because no ptm mappings)
    exp_getStrEcuCfg.WillOnce(Return(&cfg));
    exp_cfgPtmMapping.WillOnce(Return(nullptr));

    // expectations - second pair (success)
    exp_getStrEcuCfg.WillOnce(Return(&cfg));
    exp_cfgPtmMapping.WillRepeatedly(Return(&ptmVec));
    EXPECT_CALL(*ptmVec.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*ptmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*ptmVec.back(), persistencyCentralStorageURI()).WillRepeatedly(Return(&m_centralStorageUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(m_centralStorageUri)))
        .WillOnce(Return(true));

    // test
    auto res = ConfigParser::parseCentralStorageUri(multiSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first, std::next(multiSwclMap.begin())->first);
    EXPECT_EQ(res->second, m_centralStorageUri);
}

/// @brief Swcl map is empty.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_SwclMapEmpty)
{
    // setup
    Map<String, std::shared_ptr<const void>> emptySwclMap;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(emptySwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping list is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping list is empty.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> emptyFsmVec;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&emptyFsmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(nullptr);
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element iref is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementIrefNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element iref port name is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementIrefPortNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element iref port name is empty.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementIrefPortNameEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string emptyName;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element process is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementProcessNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string goodName = "goodName";
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*fsmVec.back(), process()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element process name is null.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementProcessNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*fsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorageMapping element process name doesn't match current process.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FsmListElementProcessNameMismatch)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";
    std::string mismatchName = "mismatch";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*fsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&mismatchName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, FileStorage construction fails.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_FileStorageConstructorFails)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*fsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileStorage(_))
        .WillOnce(Return(Result<FileStorage>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Swcl map has single pair, FileStorage construction succeeds.
TEST_F(ConfigConfigParser_UT, ParseFileStorageMappings_Success)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToFileStorageMapping> fsmVec;
    fsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToFileStorageMapping>());
    IREF4FileStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };
    FileStorage fs { utils::mocked };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToFileStorageMapping()).WillRepeatedly(Return(&fsmVec));
    EXPECT_CALL(*fsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*fsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileStorage(_)).WillOnce(Return(fs));

    // test
    auto res = ConfigParser::parseFileStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first.size(), 1U);
    EXPECT_EQ(*(res->first.begin()), singleSwclMap.begin()->first);
    EXPECT_EQ(res->second.size(), 1U);
    // can't check value of res->second.front() because it's a mocked object (Vector<FileStorage>)
}

/// @brief Swcl map is empty.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_SwclMapEmpty)
{
    // setup
    Map<String, std::shared_ptr<const void>> emptySwclMap;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(emptySwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping list is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping list is empty.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> emptyKvsmVec;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&emptyKvsmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(nullptr);
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element iref is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementIrefNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element iref port name is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementIrefPortNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element iref port name is empty.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementIrefPortNameEmpty)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string emptyName;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element process is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementProcessNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "goodName";
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*kvsmVec.back(), process()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element process name is null.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementProcessNameNull)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*kvsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorageMapping element iref process name doesn't match current process.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KvsmListElementProcessNameMismatch)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    StringView procNameView = "process";
    std::string mismatchName = "mismatch";

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*kvsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&mismatchName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->first.empty());
    EXPECT_TRUE(res->second.empty());
}

/// @brief Swcl map has single pair, KeyValueStorage construction fails.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_KeyValueStorageConstructorFails)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*kvsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateKeyValueStorage(_))
        .WillOnce(Return(Result<KeyValueStorage>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Swcl map has single pair, KeyValueStorage construction succeeds.
TEST_F(ConfigConfigParser_UT, ParseKeyValueStorageMappings_Success)
{
    // setup
    using namespace STRFlatBuffer;
    Map<String, std::shared_ptr<const void>> singleSwclMap {
        {"example", nullptr}
    };
    STREcuCfg cfg;
    flatbuffers::OffsetVector<PersistencyPortPrototypeToKeyValueStorageMapping> kvsmVec;
    kvsmVec.emplace_back(std::make_unique<PersistencyPortPrototypeToKeyValueStorageMapping>());
    IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "goodName";
    Process proc;
    std::string procName = "process";
    StringView procNameView { procName.c_str(), procName.size() };
    KeyValueStorage kvs { utils::mocked };

    // expectations
    EXPECT_CALL(*mockFreeFunctionsPtr, GetSTREcuCfg(_)).WillOnce(Return(&cfg));
    EXPECT_CALL(cfg, PersistencyPortPrototypeToKeyValueStorageMapping()).WillRepeatedly(Return(&kvsmVec));
    EXPECT_CALL(*kvsmVec.back(), iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*kvsmVec.back(), process()).WillRepeatedly(Return(&proc));
    EXPECT_CALL(proc, shortName()).WillRepeatedly(Return(&procName));
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procNameView));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateKeyValueStorage(_)).WillOnce(Return(kvs));

    // test
    auto res = ConfigParser::parseKeyValueStorageMappings(singleSwclMap);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->first.size(), 1U);
    EXPECT_EQ(*(res->first.begin()), singleSwclMap.begin()->first);
    EXPECT_EQ(res->second.size(), 1U);
    // can't check value of res->second.front() because it's a mocked object (Vector<KeyValueStorage>)
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
