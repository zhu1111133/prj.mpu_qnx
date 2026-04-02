#include "gtest/gtest.h"

#include "stepmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace
{
Vector<mnf_parser::VehicleRolloutStep> makeRollout()
{
    mnf_parser::SoftwarePackage swpA;
    swpA.set_name("SWP_A");
    swpA.set_size(10.0);
    mnf_parser::SoftwarePackage swpB;
    swpB.set_name("SWP_B");
    swpB.set_size(20.0);
    mnf_parser::SoftwarePackage swpC;
    swpC.set_name("SWP_C");
    swpC.set_size(30.0);

    mnf_parser::SoftwarePackageStoring storingA;
    storingA.set_storing(mnf_parser::SoftwarePackageStoringEnum::kUcm);
    storingA.set_software_package(swpA);
    storingA.set_software_package(swpB);

    mnf_parser::SoftwarePackageStoring storingB;
    storingB.set_storing(mnf_parser::SoftwarePackageStoringEnum::kUcmMaster);
    storingB.set_software_package(swpC);

    mnf_parser::SoftwarePackageStep stepA;
    stepA.set_process("PROC_A");
    stepA.set_transfer(storingA);

    mnf_parser::SoftwarePackageStep stepB;
    stepB.set_process("PROC_B");
    stepB.set_transfer(storingB);

    mnf_parser::UcmStep ucmA;
    ucmA.set_ucm("UCM_A");
    ucmA.set_software_package_step(stepA);

    mnf_parser::UcmStep ucmB;
    ucmB.set_ucm("UCM_B");
    ucmB.set_software_package_step(stepB);

    mnf_parser::VehicleRolloutStep rollout;
    rollout.set_safety_policy("policy-A");
    rollout.set_ucm_processing(ucmA);
    rollout.set_ucm_processing(ucmB);

    return {rollout};
}

Vector<mnf_parser::VehicleRolloutStep> makeSingleStepRollout()
{
    mnf_parser::SoftwarePackage swp;
    swp.set_name("SWP_ONLY");
    swp.set_size(1.0);

    mnf_parser::SoftwarePackageStoring storing;
    storing.set_storing(mnf_parser::SoftwarePackageStoringEnum::kUcm);
    storing.set_software_package(swp);

    mnf_parser::SoftwarePackageStep step;
    step.set_process("PROC_ONLY");
    step.set_transfer(storing);

    mnf_parser::UcmStep ucm;
    ucm.set_ucm("UCM_ONLY");
    ucm.set_software_package_step(step);

    mnf_parser::VehicleRolloutStep rollout;
    rollout.set_safety_policy("policy-ONLY");
    rollout.set_ucm_processing(ucm);

    return {rollout};
}
}  // namespace

TEST(StepMgrProductionTest, QueriesExposeCurrentRolloutContent)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);

    mgr.setVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kActivate, true);
    mgr.setRolloutStep(makeRollout());

    const auto activateNotification = mgr.getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kActivate);
    EXPECT_TRUE(std::get<0>(activateNotification));
    EXPECT_TRUE(std::get<1>(activateNotification));

    const auto processNotification = mgr.getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kProcess);
    EXPECT_FALSE(std::get<0>(processNotification));
    EXPECT_FALSE(std::get<1>(processNotification));

    const auto safety = mgr.getSafetyConditions();
    ASSERT_EQ(safety.size(), 1U);
    EXPECT_EQ(safety[0], "policy-A");

    const auto xferList = mgr.getXferList();
    EXPECT_EQ(xferList, (Vector<SoftwarePackageName>{"SWP_A", "SWP_B", "SWP_C"}));

    const auto procList = mgr.getProcList();
    EXPECT_EQ(procList, (Vector<SoftwarePackageName>{"PROC_A", "PROC_B"}));

    EXPECT_EQ(mgr.getUcmStepTransferList("UCM_A"), (Vector<SoftwarePackageName>{"SWP_A", "SWP_B"}));
    EXPECT_EQ(mgr.getUcmStepProcessList("UCM_B"), (Vector<SoftwarePackageName>{"PROC_B"}));
}

TEST(StepMgrProductionTest, CompletionChecksMutateCurrentStepAndTrackAllDone)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_FALSE(mgr.isAllStepDone());
    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_ONLY", "SWP_ONLY"));
    EXPECT_TRUE(mgr.getUcmStepTransferList("UCM_ONLY").empty());
    EXPECT_FALSE(mgr.isAllStepDone());

    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kProcDone, "UCM_ONLY", "PROC_ONLY"));
    EXPECT_TRUE(mgr.getUcmStepProcessList("UCM_ONLY").empty());
    EXPECT_TRUE(mgr.isAllStepDone());
}

TEST(StepMgrProductionTest, EmptyRolloutReturnsEmptyLists)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);

    Vector<mnf_parser::VehicleRolloutStep> emptySteps{};
    mgr.setRolloutStep(emptySteps);

    EXPECT_TRUE(mgr.getProcList().empty());
    EXPECT_TRUE(mgr.getXferList().empty());
    EXPECT_TRUE(mgr.getUcmStepTransferList("ANY").empty());
    EXPECT_TRUE(mgr.getUcmStepProcessList("ANY").empty());

    auto& safety = mgr.getSafetyConditions();
    EXPECT_TRUE(safety.empty());

    EXPECT_TRUE(mgr.isAllStepDone());
}

TEST(StepMgrProductionTest, CurrentStepCheckReturnsCompletedAndRemovesStep)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kCurrent, "UCM_ONLY", ""));
}

TEST(StepMgrProductionTest, XferDoneWithNonMatchingNameDoesNotRemove)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_ONLY", "WRONG_NAME"));
    EXPECT_FALSE(mgr.getUcmStepTransferList("UCM_ONLY").empty());
}

TEST(StepMgrProductionTest, ProcDoneWithNonMatchingNameReturnsFalse)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kProcDone, "UCM_ONLY", "WRONG_PROC"));
    EXPECT_FALSE(mgr.getUcmStepProcessList("UCM_ONLY").empty());
}

TEST(StepMgrProductionTest, NonMatchingUcmIdReturnsNotCompleted)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "NO_UCM", "SWP_ONLY"));
}

TEST(StepMgrProductionTest, PartialXferDoneRemovesOnlyMatchingSWP)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeRollout());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_A", "SWP_A"));
    auto remaining = mgr.getUcmStepTransferList("UCM_A");
    ASSERT_EQ(remaining.size(), 1U);
    EXPECT_EQ(remaining[0], "SWP_B");
}

TEST(StepMgrProductionTest, MultiUcmStepCompletionTracksRunningCount)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeRollout());

    EXPECT_FALSE(mgr.isAllStepDone());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_A", "SWP_A"));
    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_A", "SWP_B"));
    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kProcDone, "UCM_A", "PROC_A"));

    EXPECT_FALSE(mgr.isAllStepDone());

    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kXferDone, "UCM_B", "SWP_C"));
    EXPECT_TRUE(mgr.isUcmStepCompletedForStepCheck(StepMgr::StepCheck::kProcDone, "UCM_B", "PROC_B"));

    EXPECT_TRUE(mgr.isAllStepDone());
}

TEST(StepMgrProductionTest, UnknownStepCheckTypeDoesNotModifyState)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    StepMgr mgr(paraRef);
    mgr.setRolloutStep(makeSingleStepRollout());

    EXPECT_FALSE(mgr.isUcmStepCompletedForStepCheck(static_cast<StepMgr::StepCheck>(99), "UCM_ONLY", "SWP_ONLY"));
    EXPECT_FALSE(mgr.getUcmStepTransferList("UCM_ONLY").empty());
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
