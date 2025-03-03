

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

/// @file         tests/SWUP_UT/Ucmm/Components/stepmgr_UT.cpp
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
#include "stepmgr.hpp"
#include "persistence.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::ucmm::mnf_parser;
using namespace bosch::bsw::swupdate::per;

class StepMgr_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        dataMgr.reset();
        logger.reset();
        stepMgr.reset();
        persistence.reset();
        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        dataMgr = std::make_shared<DataMgr>(logger);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        stepMgr = std::make_shared<StepMgr>(*parameterRef);
    }
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
};

TEST_F(StepMgr_Test, SetRolloutStep)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);

    stepMgr->setRolloutStep(steps);

    EXPECT_TRUE(stepMgr->m_running);
    EXPECT_EQ(stepMgr->m_vehicleRolloutSteps.size(), 1);
}

TEST_F(StepMgr_Test, SetRolloutStep_empty_steps)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    stepMgr->setRolloutStep(steps);

    EXPECT_FALSE(stepMgr->m_running);
    EXPECT_EQ(stepMgr->m_vehicleRolloutSteps.size(), 0);
}

TEST_F(StepMgr_Test, SetVehicleDriverNotification)
{
    mnf_parser::VehicleDriverNotificationEnum phase{VehicleDriverNotificationEnum::kTransfer};
    bool required{true};
    stepMgr->setVehicleDriverNotification(phase, required);

    EXPECT_EQ(stepMgr->m_vehicleDriverNotification.size(), 1);
    EXPECT_EQ(stepMgr->m_vehicleDriverNotification[VehicleDriverNotificationEnum::kTransfer], true);
}

TEST_F(StepMgr_Test, GetVehicleDriverNotification)
{
    mnf_parser::VehicleDriverNotificationEnum phase{VehicleDriverNotificationEnum::kTransfer};
    bool required{true};
    stepMgr->setVehicleDriverNotification(phase, required);
    std::tuple<bool, bool> expected_result = std::make_tuple(true, true);

    auto result = stepMgr->getVehicleDriverNotification(phase);

    EXPECT_EQ(result, expected_result);
}

TEST_F(StepMgr_Test, GetVehicleDriverNotification_approvalReq_false)
{
    mnf_parser::VehicleDriverNotificationEnum phase{VehicleDriverNotificationEnum::kTransfer};
    std::tuple<bool, bool> expected_result = std::make_tuple(false, false);

    auto result = stepMgr->getVehicleDriverNotification(phase);

    EXPECT_EQ(result, expected_result);
}

TEST_F(StepMgr_Test, GetSafetyConditions)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    auto& result = stepMgr->getSafetyConditions();

    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "Policy 1");
}

TEST_F(StepMgr_Test, GetSafetyConditions_empty)
{
    auto& result = stepMgr->getSafetyConditions();

    EXPECT_EQ(result.size(), 0);
}

TEST_F(StepMgr_Test, GetXferList)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    auto result = stepMgr->getXferList();

    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "Package 1");
}

TEST_F(StepMgr_Test, GetProcList)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    auto result = stepMgr->getProcList();

    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "Process 1");
}

TEST_F(StepMgr_Test, GetUcmStepTransferList)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    String ucm_id{"UCM 1"};

    auto result = stepMgr->getUcmStepTransferList(ucm_id);
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "Package 1");
}

TEST_F(StepMgr_Test, GetUcmStepTransferList_empty)
{
    String ucm_id{"UCM 1"};
    auto result = stepMgr->getUcmStepTransferList(ucm_id);
    EXPECT_EQ(result.size(), 0);
}

TEST_F(StepMgr_Test, GetUcmStepProcessList)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    String ucm_id{"UCM 1"};

    auto result = stepMgr->getUcmStepProcessList(ucm_id);

    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "Process 1");
}

TEST_F(StepMgr_Test, GetUcmStepProcessList_empty)
{
    String ucm_id{"UCM 1"};
    auto result = stepMgr->getUcmStepProcessList(ucm_id);
    EXPECT_EQ(result.size(), 0);
}

#if 0
TEST_F(StepMgr_Test, isVehicleRolloutStepCompleted)
{
    mnf_parser::VehicleRolloutStep step;
    Bool result = stepMgr->isVehicleRolloutStepCompleted(step);
    EXPECT_TRUE(result);
}
#endif

TEST_F(StepMgr_Test, isAllStepDone)
{
    Bool result = stepMgr->isAllStepDone();
    EXPECT_TRUE(result);

    stepMgr->m_running = 1;
    result = stepMgr->isAllStepDone();
    EXPECT_FALSE(result);
}

TEST_F(StepMgr_Test, isUcmStepCompletedForStepCheck_m_vehicleRolloutSteps_swname_error)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    String ucm_id{"UCM 1"};
    SoftwarePackageName packageName{"not package 1"};
    bool result = stepMgr->isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, ucm_id, packageName);
    ASSERT_FALSE(result);
}

TEST_F(StepMgr_Test, isUcmStepCompletedForStepCheck_m_vehicleRolloutSteps_kProcDone_swname_error)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    String ucm_id{"UCM 1"};
    SoftwarePackageName packageName{"not package 1"};
    bool result = stepMgr->isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kProcDone, ucm_id, packageName);
    ASSERT_FALSE(result);
}

TEST_F(StepMgr_Test, isUcmStepCompletedForStepCheck_m_vehicleRolloutSteps_StepCheck_error)
{
    Vector<mnf_parser::VehicleRolloutStep> steps;
    mnf_parser::VehicleRolloutStep step;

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
    steps.push_back(step);
    stepMgr->setRolloutStep(steps);

    String ucm_id{"UCM 1"};
    SoftwarePackageName packageName{"not package 1"};
    bool result = stepMgr->isUcmStepCompletedForStepCheck(static_cast<StepMgr::StepCheck>(10), ucm_id, packageName);
    ASSERT_FALSE(result);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch