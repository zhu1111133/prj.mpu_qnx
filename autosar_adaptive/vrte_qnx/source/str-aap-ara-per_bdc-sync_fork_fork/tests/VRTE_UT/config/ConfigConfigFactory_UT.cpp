/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/config_factory.h"
#include "flatc/str_flatcfg_generated.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArgPointee;

using ara::per::PerErrc;

using config::_detail::ConfigFactory;

/// @brief Test suite fixture.
class ConfigConfigFactory_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigFileElementPtr = std::make_unique<MockConfigFileElement>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigFileElementPtr.reset();
        mockConfigDataElementPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementPtr.get()));
    }
};

/// @brief DataElement construction fails.
TEST_F(ConfigConfigFactory_UT, CreateDataElement_Fail)
{
    // setup
    DataRequiredComSpecT rcs;
    DataInterfaceT iface;
    DataDeploymentT dep;
    StringView kvsName = "kvsName";

    // expectations
    EXPECT_CALL(*mockConfigDataElementPtr, _constructor(&rcs, &iface, &dep, kvsName, _))
        .WillOnce(testing::SetArgReferee<4>(Result<void>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigFactory::CreateDataElement(&rcs, &iface, &dep, kvsName);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief DataElement construction succeeds.
TEST_F(ConfigConfigFactory_UT, CreateDataElement_Success)
{
    // setup
    DataRequiredComSpecT rcs;
    DataInterfaceT iface;
    DataDeploymentT dep;
    StringView kvsName = "kvsName";

    // expectations
    EXPECT_CALL(*mockConfigDataElementPtr, _constructor(&rcs, &iface, &dep, kvsName, _))
        .WillOnce(testing::SetArgReferee<4>(Result<void>::FromValue()));

    // test
    auto res = ConfigFactory::CreateDataElement(&rcs, &iface, &dep, kvsName);
    ASSERT_RESULT_SUCCESS(res);
}

/// @brief FileElement construction fails.
TEST_F(ConfigConfigFactory_UT, CreateFileElement_Fail)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    StringView fsName = "fsName";

    // expectations
    EXPECT_CALL(*mockConfigFileElementPtr, _constructor(&iface, &dep, fsName, _))
        .WillOnce(testing::SetArgReferee<3>(Result<void>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigFactory::CreateFileElement(&iface, &dep, fsName);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileElement construction succeeds.
TEST_F(ConfigConfigFactory_UT, CreateFileElement_Success)
{
    // setup
    FileInterfaceT iface;
    FileDeploymentT dep;
    StringView fsName = "fsName";

    // expectations
    EXPECT_CALL(*mockConfigFileElementPtr, _constructor(&iface, &dep, fsName, _))
        .WillOnce(testing::SetArgReferee<3>(Result<void>::FromValue()));

    // test
    auto res = ConfigFactory::CreateFileElement(&iface, &dep, fsName);
    ASSERT_RESULT_SUCCESS(res);
}

/// @brief FileStorage construction fails.
TEST_F(ConfigConfigFactory_UT, CreateFileStorage_Fail)
{
    // setup
    FsMappingT map;

    // expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, _constructor(_, _))
        .WillOnce(testing::SetArgReferee<1>(Result<void>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigFactory::CreateFileStorage(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage construction succeeds.
TEST_F(ConfigConfigFactory_UT, CreateFileStorage_Success)
{
    // setup
    FsMappingT map;

    // expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, _constructor(_, _))
        .WillOnce(testing::SetArgReferee<1>(Result<void>::FromValue()));

    // test
    auto res = ConfigFactory::CreateFileStorage(map);
    ASSERT_RESULT_SUCCESS(res);
}

/// @brief KeyValueStorage construction fails.
TEST_F(ConfigConfigFactory_UT, CreateKeyValueStorage_Fail)
{
    // setup
    KvsMappingT map;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, _constructor(_, _))
        .WillOnce(testing::SetArgReferee<1>(Result<void>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigFactory::CreateKeyValueStorage(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage construction succeeds.
TEST_F(ConfigConfigFactory_UT, CreateKeyValueStorage_Success)
{
    // setup
    KvsMappingT map;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, _constructor(_, _))
        .WillOnce(testing::SetArgReferee<1>(Result<void>::FromValue()));

    // test
    auto res = ConfigFactory::CreateKeyValueStorage(map);
    ASSERT_RESULT_SUCCESS(res);
}

/// @brief RedundancyHandling construction for storage fails.
TEST_F(ConfigConfigFactory_UT, CreateRedundancyHandling_Fail)
{
    // setup
    RhT rh;
    StringView storageName = "storageName";

    // expectations
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, _constructor(_, storageName, _))
        .WillOnce(testing::SetArgReferee<2>(Result<void>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = ConfigFactory::CreateRedundancyHandling(rh, storageName);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief RedundancyHandling construction for storage succeeds.
TEST_F(ConfigConfigFactory_UT, CreateRedundancyHandling_Success)
{
    // setup
    RhT rh;
    StringView storageName = "storageName";

    // expectations
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, _constructor(_, storageName, _))
        .WillOnce(testing::SetArgReferee<2>(Result<void>::FromValue()));

    // test
    auto res = ConfigFactory::CreateRedundancyHandling(rh, storageName);
    ASSERT_RESULT_SUCCESS(res);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
