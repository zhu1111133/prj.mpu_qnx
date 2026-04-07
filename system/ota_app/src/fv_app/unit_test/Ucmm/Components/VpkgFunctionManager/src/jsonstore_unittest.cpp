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

TEST(JsonStorerTest, ToStringForDefinedStates)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_TRUE(storer.AddStringToArray("ucm_value"));
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
}

TEST(JsonStorerTest, UcmmFallbackArray)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucmMasterFallback"));
    EXPECT_TRUE(storer.AddStringToArray("fallback_value"));
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
}

TEST(JsonStorerTest, CreateAndEnterSubnodeArrayToObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("driverNotification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_FALSE(storer.CreateAndEnterSubnodeArrayToObject("unknown_in_notification"));
}

TEST(JsonStorerTest, CreateAndEnterSubnodeObjectToArrayWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("driverNotification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_FALSE(storer.CreateAndEnterSubnodeObjectToArray());
}

TEST(JsonStorerTest, AddStringToArrayWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("driverNotification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_FALSE(storer.AddStringToArray("wrong_state"));
}

TEST(JsonStorerTest, AddStringToObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_FALSE(storer.AddStringToObject("name", "value"));
}

TEST(JsonStorerTest, AddBoolToObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_FALSE(storer.AddBoolToObject("flag", true));
}

TEST(JsonStorerTest, AddDoubleToObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_FALSE(storer.AddDoubleToObject("size", 1.0));
}

TEST(JsonStorerTest, AddInt32ToObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_FALSE(storer.AddInt32ToObject("size", 42));
}

TEST(JsonStorerTest, CloseArrayWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("driverNotification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_FALSE(storer.CloseArrayAndLeaveSubnode());
}

TEST(JsonStorerTest, CloseObjectWrongState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucm"));
    EXPECT_FALSE(storer.CloseObjectAndLeaveSubnode());
}

TEST(JsonStorerTest, AddStringToObjectInPrefixState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.AddStringToObject("minimumSupportedUcmMasterVersion", "1.0"));
    EXPECT_TRUE(storer.AddStringToObject("maximumSupportedUcmMasterVersion", "2.0"));
}

TEST(JsonStorerTest, AddDoubleToObjectInPrefixState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.AddDoubleToObject("estimatedDurationOfCampaign", 300.0));
}

TEST(JsonStorerTest, AddInt32ToObjectInSoftwarePackageState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("rolloutQualification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucmProcessing"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("softwarePackageStep"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("transfer"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("softwarePackage"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddInt32ToObject("size", 1024));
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
}

TEST(JsonStorerTest, CreateObjectToArrayInPrefixState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
}

TEST(JsonStorerTest, CloseObjectInPrefixState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
}

TEST(JsonStorerTest, CloseArrayInPrefixState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
}

TEST(JsonStorerTest, TransferObjectNestedTransferArray)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    JsonStorer storer(paraRef);

    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("rolloutQualification"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("ucmProcessing"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("softwarePackageStep"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("process", "test_process"));
    EXPECT_TRUE(storer.AddBoolToObject("activationSwitch", false));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("transfer"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeObjectToArray());
    EXPECT_TRUE(storer.AddStringToObject("storing", "testStoring"));
    EXPECT_TRUE(storer.CreateAndEnterSubnodeArrayToObject("transfer"));
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(storer.CloseArrayAndLeaveSubnode());
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
