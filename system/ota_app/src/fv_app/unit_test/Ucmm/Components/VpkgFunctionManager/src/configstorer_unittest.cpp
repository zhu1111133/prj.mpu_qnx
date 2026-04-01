#include "gtest/gtest.h"

#include "configstorer.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{

TEST(ConfigStorerTest, DriverNotificationValuesAreStored)
{
    auto config = ConfigStorer::get_instance();
    const auto before = config->get_driver_notification().size();

    EXPECT_TRUE(config->AddNotificationStateValue("activate"));
    EXPECT_TRUE(config->AddApprovalRequiredValue(true));
    config->PushBackDriverNotificationObj();

    ASSERT_EQ(config->get_driver_notification().size(), before + 1U);
    const auto& item = config->get_driver_notification().back();
    EXPECT_EQ(item.get_notification_state(), VehicleDriverNotificationEnum::kActivate);
    EXPECT_TRUE(item.get_approval_required());
}

TEST(ConfigStorerTest, NotificationStateCoversAllEnumValues)
{
    auto config = ConfigStorer::get_instance();

    EXPECT_TRUE(config->AddNotificationStateValue("transfer"));
    EXPECT_TRUE(config->AddNotificationStateValue("process"));
    EXPECT_TRUE(config->AddNotificationStateValue("rollBack"));
    EXPECT_TRUE(config->AddNotificationStateValue("finish"));
    EXPECT_TRUE(config->AddNotificationStateValue("cancel"));
    EXPECT_TRUE(config->AddNotificationStateValue("unknown_value"));
}

TEST(ConfigStorerTest, StoringValueCoversAllEnumValues)
{
    auto config = ConfigStorer::get_instance();

    EXPECT_TRUE(config->AddStoringValue("none"));
    EXPECT_TRUE(config->AddStoringValue("ucmMaster"));
    EXPECT_TRUE(config->AddStoringValue("ucm"));
    EXPECT_TRUE(config->AddStoringValue("invalid_storing"));
}

TEST(ConfigStorerTest, SoftwarePackageSizeDoubleOverload)
{
    auto config = ConfigStorer::get_instance();
    EXPECT_TRUE(config->AddSoftwarePackageSizeValue(3.14));
}

TEST(ConfigStorerTest, RolloutHierarchyIsAssembledFromPushBackOperations)
{
    auto config = ConfigStorer::get_instance();
    const auto before = config->get_vehicle_rollout_step().size();

    EXPECT_TRUE(config->AddSafetyPolicyValue("policy-A"));
    EXPECT_TRUE(config->AddUcmValue("UCM_B"));
    EXPECT_TRUE(config->AddProcessValue("process-B"));
    EXPECT_TRUE(config->AddActivationSwitchValue(true));
    EXPECT_TRUE(config->AddStoringValue("ucm"));
    EXPECT_TRUE(config->AddSoftwarePackageNameValue("SWP_B"));
    EXPECT_TRUE(config->AddSoftwarePackageSizeValue(42));
    config->PushBackSoftwarePackageObj();
    config->PushBackSoftwarePackageStoringObj();
    config->PushBackSoftwarePackageStepObj();
    config->PushBackUcmStepObj();
    config->PushBackVehicleRolloutStepObj();

    ASSERT_EQ(config->get_vehicle_rollout_step().size(), before + 1U);
    auto rollout = config->get_vehicle_rollout_step().back();
    ASSERT_FALSE(rollout.get_safety_policy().empty());
    EXPECT_EQ(rollout.get_safety_policy().back(), "policy-A");
    ASSERT_FALSE(rollout.get_ucm_processing().empty());
    auto ucmStep = rollout.get_ucm_processing().back();
    EXPECT_EQ(ucmStep.get_ucm(), "UCM_B");
    ASSERT_FALSE(ucmStep.get_software_package_step().empty());
    auto swStep = ucmStep.get_software_package_step().back();
    EXPECT_TRUE(swStep.get_activation_switch());
    EXPECT_EQ(swStep.get_process(), "process-B");
    ASSERT_FALSE(swStep.get_transfer().empty());
    auto storing = swStep.get_transfer().back();
    EXPECT_EQ(storing.get_storing(), SoftwarePackageStoringEnum::kUcm);
    ASSERT_FALSE(storing.get_software_package().empty());
    auto swp = storing.get_software_package().back();
    EXPECT_EQ(swp.get_name(), "SWP_B");
    EXPECT_EQ(swp.get_size(), 42.0);
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
