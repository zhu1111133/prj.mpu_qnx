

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

/// @file         tests/SWUP_UT/Ucmm/Components/vehicle_package_minifest_UT.cpp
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
#include "vehicle_package_manifest_types.hpp"
#include "persistence.hpp"

#include <gtest/gtest.h>
#include "vehicle_package_manifest_types.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::ucmm::mnf_parser;

TEST(VehicleDriverNotificationTest, GetterAndSetterTest)
{
    VehicleDriverNotification notification;

    // Test default values
    EXPECT_FALSE(notification.get_approval_required());
    EXPECT_EQ(notification.get_notification_state(), VehicleDriverNotificationEnum::kTransfer);

    // Test setter and getter
    notification.set_approval_required(true);
    EXPECT_TRUE(notification.get_approval_required());

    notification.set_notification_state(VehicleDriverNotificationEnum::kProcess);
    EXPECT_EQ(notification.get_notification_state(), VehicleDriverNotificationEnum::kProcess);
}

TEST(SoftwarePackageTest, GetterAndSetterTest)
{
    SoftwarePackage package;

    // Test default values
    EXPECT_EQ(package.get_name(), "");
    EXPECT_EQ(package.get_size(), 0.0);

    // Test setter and getter
    package.set_name("Package 1");
    package.set_size(10.5);
    EXPECT_EQ(package.get_name(), "Package 1");
    EXPECT_EQ(package.get_size(), 10.5);
}

TEST(SoftwarePackageStoringTest, GetterAndSetterTest)
{
    SoftwarePackageStoring storing;

    // Test default values
    EXPECT_EQ(storing.get_storing(), SoftwarePackageStoringEnum::kNone);
    EXPECT_EQ(storing.get_software_package().size(), 0);

    // Test setter and getter
    storing.set_storing(SoftwarePackageStoringEnum::kUcmMaster);
    EXPECT_EQ(storing.get_storing(), SoftwarePackageStoringEnum::kUcmMaster);

    SoftwarePackage package;
    package.set_name("Package 1");
    package.set_size(10.5);
    storing.set_software_package(package);
    EXPECT_EQ(storing.get_software_package().size(), 1);
    EXPECT_EQ(storing.get_software_package()[0].get_name(), "Package 1");
    EXPECT_EQ(storing.get_software_package()[0].get_size(), 10.5);
}

TEST(SoftwarePackageStepTest, GetterAndSetterTest)
{
    SoftwarePackageStep step;

    // Test default values
    EXPECT_FALSE(step.get_activation_switch());
    EXPECT_EQ(step.get_process(), "");
    EXPECT_EQ(step.get_transfer().size(), 0);

    // Test setter and getter
    step.set_activation_switch(true);
    EXPECT_TRUE(step.get_activation_switch());

    step.set_process("Process 1");
    EXPECT_EQ(step.get_process(), "Process 1");

    SoftwarePackageStoring storing;
    storing.set_storing(SoftwarePackageStoringEnum::kUcmMaster);
    SoftwarePackage package;
    package.set_name("Package 1");
    package.set_size(10.5);
    storing.set_software_package(package);
    step.set_transfer(storing);
    EXPECT_EQ(step.get_transfer().size(), 1);
    EXPECT_EQ(step.get_transfer()[0].get_storing(), SoftwarePackageStoringEnum::kUcmMaster);
    EXPECT_EQ(step.get_transfer()[0].get_software_package().size(), 1);
    EXPECT_EQ(step.get_transfer()[0].get_software_package()[0].get_name(), "Package 1");
    EXPECT_EQ(step.get_transfer()[0].get_software_package()[0].get_size(), 10.5);
}

TEST(UcmStepTest, GetterAndSetterTest)
{
    UcmStep step;

    // Test default values
    EXPECT_EQ(step.get_ucm(), "");
    EXPECT_EQ(step.get_software_package_step().size(), 0);

    // Test setter and getter
    step.set_ucm("UCM 1");
    EXPECT_EQ(step.get_ucm(), "UCM 1");

    SoftwarePackageStep packageStep;
    packageStep.set_activation_switch(true);
    packageStep.set_process("Process 1");
    SoftwarePackageStoring storing;
    storing.set_storing(SoftwarePackageStoringEnum::kUcmMaster);
    SoftwarePackage package;
    package.set_name("Package 1");
    package.set_size(10.5);
    storing.set_software_package(package);
    packageStep.set_transfer(storing);
    step.set_software_package_step(packageStep);
    EXPECT_EQ(step.get_software_package_step().size(), 1);
    EXPECT_TRUE(step.get_software_package_step()[0].get_activation_switch());
    EXPECT_EQ(step.get_software_package_step()[0].get_process(), "Process 1");
    EXPECT_EQ(step.get_software_package_step()[0].get_transfer().size(), 1);
    EXPECT_EQ(step.get_software_package_step()[0].get_transfer()[0].get_storing(), SoftwarePackageStoringEnum::kUcmMaster);
    EXPECT_EQ(step.get_software_package_step()[0].get_transfer()[0].get_software_package().size(), 1);
    EXPECT_EQ(step.get_software_package_step()[0].get_transfer()[0].get_software_package()[0].get_name(), "Package 1");
    EXPECT_EQ(step.get_software_package_step()[0].get_transfer()[0].get_software_package()[0].get_size(), 10.5);
}

TEST(VehicleRolloutStepTest, GetterAndSetterTest)
{
    VehicleRolloutStep step;

    // Test default values
    EXPECT_TRUE(step.get_safety_policy().empty());
    EXPECT_TRUE(step.get_ucm_processing().empty());

    // Test setter and getter
    step.set_safety_policy("Policy 1");
    ASSERT_EQ(step.get_safety_policy().size(), 1);
    EXPECT_EQ(step.get_safety_policy()[0], "Policy 1");

    UcmStep ucmStep;
    ucmStep.set_ucm("UCM 1");
    SoftwarePackageStep packageStep;
    packageStep.set_activation_switch(true);
    packageStep.set_process("Process 1");
    SoftwarePackageStoring storing;
    storing.set_storing(SoftwarePackageStoringEnum::kUcmMaster);
    SoftwarePackage package;
    package.set_name("Package 1");
    package.set_size(10.5);
    storing.set_software_package(package);
    packageStep.set_transfer(storing);
    ucmStep.set_software_package_step(packageStep);
    step.set_ucm_processing(ucmStep);
    EXPECT_EQ(step.get_ucm_processing().size(), 1);
    EXPECT_EQ(step.get_ucm_processing()[0].get_ucm(), "UCM 1");
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step().size(), 1);
    EXPECT_TRUE(step.get_ucm_processing()[0].get_software_package_step()[0].get_activation_switch());
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_process(), "Process 1");
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_transfer().size(), 1);
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_transfer()[0].get_storing(), SoftwarePackageStoringEnum::kUcmMaster);
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_transfer()[0].get_software_package().size(), 1);
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_transfer()[0].get_software_package()[0].get_name(), "Package 1");
    EXPECT_EQ(step.get_ucm_processing()[0].get_software_package_step()[0].get_transfer()[0].get_software_package()[0].get_size(), 10.5);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch