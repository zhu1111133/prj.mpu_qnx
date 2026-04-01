#include "gtest/gtest.h"

#include "jsonstore.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{

TEST(JsonStorerTest, DriverNotificationObjectFlowStoresValues)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);
    auto config = ConfigStorer::get_instance();
    const auto before = config->get_driver_notification().size();

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("driverNotification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("notificationState", "cancel"));
    EXPECT_TRUE(storer.AddBoolToObject("approvalRequired", true));
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());

    ASSERT_EQ(config->get_driver_notification().size(), before + 1U);
    const auto& item = config->get_driver_notification().back();
    EXPECT_EQ(item.get_notification_state(), VehicleDriverNotificationEnum::kCancel);
    EXPECT_TRUE(item.get_approval_required());
}

TEST(JsonStorerTest, NestedRolloutObjectsPopulateConfigStorer)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);
    auto config = ConfigStorer::get_instance();
    const auto before = config->get_vehicle_rollout_step().size();

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("rolloutQualification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("safetyPolicy"));
    EXPECT_TRUE(storer.AddStringToArray("policy-json"));
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucmProcessing"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("ucm", "UCM_JSON"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("softwarePackageStep"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("process", "proc-json"));
    EXPECT_TRUE(storer.AddBoolToObject("activationSwitch", true));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("transfer"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("storing", "ucmMaster"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("softwarePackage"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("name", "SW_JSON"));
    EXPECT_TRUE(storer.AddDoubleToObject("size", 64.5));
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());

    ASSERT_EQ(config->get_vehicle_rollout_step().size(), before + 1U);
    auto rollout = config->get_vehicle_rollout_step().back();
    ASSERT_FALSE(rollout.get_ucm_processing().empty());
    auto ucmStep = rollout.get_ucm_processing().back();
    EXPECT_EQ(ucmStep.get_ucm(), "UCM_JSON");
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
