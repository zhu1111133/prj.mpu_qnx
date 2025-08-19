// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <mutex>

#define private public
// class under test
#include "TimeBaseConfiguration.h"
#undef private

using namespace ara::tsync;

static const char* CONFIG_DATA_NAME = "TestConfig";

class TimeBaseConfigurationSizeTestFixture
    : public ::testing::TestWithParam<std::tuple<std::vector<TimeBaseConfigData>, int>> {};

// Considered test cases:
// No configuration added - returns size 0.
// One configuration added - returns size 1.
// Two different configurations added - returns size 2.
// Two equal configurations added - returns size 1.
INSTANTIATE_TEST_SUITE_P(
    TimeBaseConfigurationSize, TimeBaseConfigurationSizeTestFixture,
    ::testing::Values(
        std::make_tuple(std::vector<TimeBaseConfigData>{}, 0), std::make_tuple(std::vector<TimeBaseConfigData>{{}}, 1),
        std::make_tuple(std::vector<TimeBaseConfigData>{{"1", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""},
                                                        {"2", 2, TimeBaseConfigData::TimeBaseType::Offset, "1"}},
                        2),
        std::make_tuple(std::vector<TimeBaseConfigData>{{"1", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""},
                                                        {"1", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""}},
                        1)));

namespace testing {
namespace daemon_timebaseconfiguration_ut {

TEST(Daemon_TimeBaseConfiguration_UT, AddConfigData) {
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    TimeBaseConfigData data;
    data.name = CONFIG_DATA_NAME;
    instance.AddConfigData(data);

    TimeBaseConfigData retrievedData = instance.GetConfigData(CONFIG_DATA_NAME);
    EXPECT_EQ(data.name, retrievedData.name);
    EXPECT_EQ(data.id, retrievedData.id);
    EXPECT_EQ(data.type, retrievedData.type);
    EXPECT_EQ(data.referenced_timebase_name, retrievedData.referenced_timebase_name);
}

TEST(Daemon_TimeBaseConfiguration_UT, AddMoreConfigData) {
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    TimeBaseConfigData data;
    data.name = CONFIG_DATA_NAME;
    data.id = 1;
    data.type = TimeBaseConfigData::TimeBaseType::Synchronized;
    instance.AddConfigData(data);

    TimeBaseConfigData retrievedData = instance.GetConfigData(CONFIG_DATA_NAME);
    EXPECT_EQ(data.name, retrievedData.name);
    EXPECT_EQ(data.id, retrievedData.id);
    EXPECT_EQ(data.type, retrievedData.type);
    EXPECT_EQ(data.referenced_timebase_name, retrievedData.referenced_timebase_name);
}

// Note: This test is not strictly required due to the singleton nature
// of TimeBaseConfiguration. It is covered by the other tests. Better
// to be explicit, though.
TEST(Daemon_TimeBaseConfiguration_UT, Replace) {
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    TimeBaseConfigData data;
    data.name = CONFIG_DATA_NAME;
    data.id = 1;
    data.type = TimeBaseConfigData::TimeBaseType::Synchronized;
    instance.AddConfigData(data);

    TimeBaseConfigData retrievedData = instance.GetConfigData(CONFIG_DATA_NAME);
    EXPECT_EQ(data.name, retrievedData.name);
    EXPECT_EQ(data.id, retrievedData.id);
    EXPECT_EQ(data.type, retrievedData.type);
    EXPECT_EQ(data.referenced_timebase_name, retrievedData.referenced_timebase_name);

    data.id = 2;
    instance.AddConfigData(data);

    retrievedData = instance.GetConfigData(CONFIG_DATA_NAME);
    EXPECT_EQ(data.name, retrievedData.name);
    EXPECT_EQ(data.id, retrievedData.id);
    EXPECT_EQ(data.type, retrievedData.type);
    EXPECT_EQ(data.referenced_timebase_name, retrievedData.referenced_timebase_name);
}

// Test whether in case if no configuration was added that begin (cbegin) and
// end (cend) iterators are equal.
TEST(Daemon_TimeBaseConfiguration_UT, Begin_End_ConfigurationEmpty_AreEqual) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();

    // Act
    auto begin_it = instance.begin();
    auto end_it = instance.end();
    auto cbegin_it = instance.cbegin();
    auto cend_it = instance.cend();

    // Assert
    ASSERT_EQ(begin_it, end_it);
    ASSERT_EQ(cbegin_it, cend_it);
}

// Test whether in case if there is configuration was added, the distance between begin (cbegin)
// and end (cend) is equal to amount of configurations.
TEST(Daemon_TimeBaseConfiguration_UT, Begin_End_OneConfig_IteratorsValid) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();

    TimeBaseConfigData data;
    instance.AddConfigData(data);

    // Act
    auto begin_it = instance.begin();
    auto end_it = instance.end();
    auto cbegin_it = instance.cbegin();
    auto cend_it = instance.cend();

    // Assert
    ASSERT_EQ(std::distance(begin_it, end_it), 1);
    ASSERT_EQ(std::distance(cbegin_it, cend_it), 1);
}

// Test whether if there is no configuration was added, GetConfigData will return
// default configuration for any name
TEST(Daemon_TimeBaseConfiguration_UT, GetConfigData_NonExistingName_ReturnsDefaultConfiguration) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();

    TimeBaseConfigData defaultConfig;

    // Act
    auto config = instance.GetConfigData("1");

    // Assert
    ASSERT_EQ(config.name, defaultConfig.name);
    ASSERT_EQ(config.type, defaultConfig.type);
    ASSERT_EQ(config.id, defaultConfig.id);
    ASSERT_EQ(config.referenced_timebase_name, defaultConfig.referenced_timebase_name);
}

// Test whether if there is no configuration was added, GetConfigData will return
// default configuration for any instance specifier
TEST(Daemon_TimeBaseConfiguration_UT, GetConfigData_NonExistingInstanceSpecifier_ReturnsDefaultConfiguration) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();

    TimeBaseConfigData defaultConfig;
    ara::core::InstanceSpecifier configSpecifier("mytest/config");

    // Act
    auto config = instance.GetConfigData(configSpecifier);

    // Assert
    ASSERT_EQ(config.name, defaultConfig.name);
    ASSERT_EQ(config.type, defaultConfig.type);
    ASSERT_EQ(config.id, defaultConfig.id);
    ASSERT_EQ(config.referenced_timebase_name, defaultConfig.referenced_timebase_name);
}

// Test whether in case if there is configuration was added, GetConfigData will return
// correct configuration by InstanceSpecifier
TEST(Daemon_TimeBaseConfiguration_UT, GetConfigData_ByInstanceSpecifier_ReturnsCorrectConfiguration) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();
    ara::core::InstanceSpecifier configSpecifier("mytest/config");
    TimeBaseConfigData expectedConfig{configSpecifier.ToString().data(), 1,
                                      TimeBaseConfigData::TimeBaseType::Synchronized, ""};

    instance.AddConfigData(expectedConfig);

    // Act
    auto config = instance.GetConfigData(configSpecifier);

    // Assert
    ASSERT_EQ(config.name, expectedConfig.name);
    ASSERT_EQ(config.type, expectedConfig.type);
    ASSERT_EQ(config.id, expectedConfig.id);
    ASSERT_EQ(config.referenced_timebase_name, expectedConfig.referenced_timebase_name);
}

// Test that size return correct value based on amount of added configurations.
TEST_P(TimeBaseConfigurationSizeTestFixture, Size_DifferentConfigs_ReturnsCorrectValue) {
    // Arrange
    TimeBaseConfiguration& instance = TimeBaseConfiguration::GetInstance();
    instance._configurations.clear();

    auto parameters = GetParam();
    auto& configs = std::get<0>(parameters);
    auto& expected_result = std::get<1>(parameters);

    for (auto& config : configs) {
        instance.AddConfigData(config);
    }

    // Act
    auto size = instance.size();

    // Assert
    ASSERT_EQ(size, expected_result);
}

}  // namespace daemon_timebaseconfiguration_ut
}  // namespace testing
