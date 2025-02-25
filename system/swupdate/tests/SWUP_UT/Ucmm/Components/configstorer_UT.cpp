

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/configstorer_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "configstorer.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw;
using namespace bosch::bsw::ucmm::mnf_parser;

// Test fixture for ConfigStorer class
class ConfigStorerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
    }

    void TearDown() override
    {
        STUB;
    }

    ConfigStorer configStorer;
};

TEST_F(ConfigStorerTest, AddApprovalRequiredValue)
{
    bool value = true;
    bool result = configStorer.AddApprovalRequiredValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddNotificationStateValue)
{
    const char* value = "transfer";
    bool result = configStorer.AddNotificationStateValue(value);
    EXPECT_TRUE(result);

    const char* value1 = "none";
    result = configStorer.AddNotificationStateValue(value1);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddSafetyPolicyValue)
{
    const char* value = "safety_policy";
    bool result = configStorer.AddSafetyPolicyValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddUcmValue)
{
    const char* value = "ucm_value";
    bool result = configStorer.AddUcmValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddActivationSwitchValue)
{
    bool value = true;
    bool result = configStorer.AddActivationSwitchValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddProcessValue)
{
    const char* value = "process_value";
    bool result = configStorer.AddProcessValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddStoringValue)
{
    const char* value = "storing_value";
    bool result = configStorer.AddStoringValue(value);
    EXPECT_TRUE(result);

    const char* value1 = "ucmMaster";
    result = configStorer.AddStoringValue(value1);
    EXPECT_TRUE(result);

    const char* value2 = "ucm";
    result = configStorer.AddStoringValue(value2);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddSoftwarePackageNameValue)
{
    const char* value = "package_name";
    bool result = configStorer.AddSoftwarePackageNameValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddSoftwarePackageSizeValue_Int)
{
    int32_t value = 100;
    bool result = configStorer.AddSoftwarePackageSizeValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, AddSoftwarePackageSizeValue_Double)
{
    double value = 99.9;
    bool result = configStorer.AddSoftwarePackageSizeValue(value);
    EXPECT_TRUE(result);
}

TEST_F(ConfigStorerTest, PushBackDriverNotificationObj)
{
    configStorer.PushBackDriverNotificationObj();
    EXPECT_EQ(configStorer.m_driver_notification.size(), 1);
}

TEST_F(ConfigStorerTest, PushBackSoftwarePackageObj)
{
    configStorer.PushBackSoftwarePackageObj();
    EXPECT_EQ(configStorer.m_software_package_obj.get_name(), "");
    EXPECT_EQ(configStorer.m_software_package_obj.get_size(), 0.0);
}

TEST_F(ConfigStorerTest, PushBackSoftwarePackageStoringObj)
{
    configStorer.PushBackSoftwarePackageStoringObj();
    EXPECT_EQ(configStorer.m_software_package_storing_obj.get_storing(), SoftwarePackageStoringEnum::kNone);
    EXPECT_EQ(configStorer.m_software_package_storing_obj.get_software_package().size(), 0);
}

TEST_F(ConfigStorerTest, PushBackSoftwarePackageStepObj)
{
    configStorer.PushBackSoftwarePackageStepObj();
    EXPECT_EQ(configStorer.m_software_package_step_obj.get_activation_switch(), false);
    EXPECT_EQ(configStorer.m_software_package_step_obj.get_process(), "");
    EXPECT_EQ(configStorer.m_software_package_step_obj.get_transfer().size(), 0);
}

TEST_F(ConfigStorerTest, PushBackUcmStepObj)
{
    configStorer.PushBackUcmStepObj();
    EXPECT_EQ(configStorer.m_ucm_step_obj.get_ucm(), "");
    EXPECT_EQ(configStorer.m_ucm_step_obj.get_software_package_step().size(), 0);
}

TEST_F(ConfigStorerTest, PushBackVehicleRolloutStepObj)
{
    configStorer.PushBackVehicleRolloutStepObj();
    EXPECT_EQ(configStorer.m_vehicle_rollout_step_obj.get_safety_policy().size(), 0);
    EXPECT_EQ(configStorer.m_vehicle_rollout_step_obj.get_ucm_processing().size(), 0);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
