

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

/// @file         tests/SWUP_UT/Ucmm/Components/campaignphaseactivate_UT.cpp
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
#include "campaignphaseactivate.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "funccampaign.hpp"
#include "requesterprovider.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::per;

// Test fixture for CampaignPhaseActivate class
class CampaignPhaseActivateTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // prepare vehiclepackage file
        if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
            swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
        }

        swupdate::utl::createPath(vpkgfile.c_str());
        swupdate::utl::copyFile(srcfile.c_str(), vpkgfile.c_str());

        // Set up any necessary objects or variables
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        paraRef = new ComponentParameterRef{logger, persistence, dataMgr};
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        stepMgr = std::make_shared<StepMgr>(*paraRef);
        subMgr = std::make_shared<SubMgr>(*paraRef);

        vdaProvider = std::make_unique<VdaProviderTester>(*paraRef, std::make_unique<Event>(EventId::EventVdaProvider));
        vdaProvider->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));

        activate = std::make_unique<CampaignPhaseActivate>(*paraRef, functionManager->getEvent(), pkgMgr, *stepMgr, *subMgr);
        functionManager->start();
    }

    void TearDown() override
    {
        STUB;
        // Clean up any objects or variables
        functionManager->stop();
        vdaProvider->stop();
        dataMgr.reset();
        logger.reset();
        pkgMgr.reset();
        stepMgr.reset();
        subMgr.reset();
        persistence.reset();
        delete paraRef;
    }

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    std::unique_ptr<CampaignPhaseActivate> activate{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};

    const String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    const String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
};

TEST_F(CampaignPhaseActivateTest, proc_nohandler)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferVehiclePackageRes msg(std::move(tid));
    PhaseId phaseId = activate->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kError);
}

#if 0
TEST_F(CampaignPhaseActivateTest, setSeqIdCnt)
{
    activate->setSeqIdCnt(0);
    activate->setSeqIdCnt(1);

    ASSERT_EQ(activate->m_seqIdCntMap.size(), 2);
}

TEST_F(CampaignPhaseActivateTest, getSeqIdCnt)
{
    activate->setSeqIdCnt(0);
    activate->setSeqIdCnt(1);
    activate->setSeqIdCnt(1);

    int16_t seqid0 = activate->getSeqIdCnt(0);
    ASSERT_EQ(seqid0, 0);

    int16_t seqid1 = activate->getSeqIdCnt(1);
    ASSERT_EQ(seqid1, 1);
}
#endif

TEST_F(CampaignPhaseActivateTest, approveProc_safeToUpdate_true)
{
    // for ut 100% coverage
    // call vpmActivate to load the vpkg file
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    // to make m_safeToUpdate is ture
    activate->m_stepMgr.m_vehicleRolloutSteps.clear();
    activate->approveProc();
}

TEST_F(CampaignPhaseActivateTest, vpmActivate_no_vpkg)
{
    swupdate::utl::deleteFile(vpkgfile);
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmActivate(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_EQ(activate->m_stsId, CampaignPhaseActivate::StsId::kIdle);
}

TEST_F(CampaignPhaseActivateTest, vpmActivate_m_vpkg_not_null)
{
    // for ut 100% coverage
    TransferIdType transferId{};
    activate->m_vpkg = std::make_unique<VPkg>(*paraRef, pkgMgr, *stepMgr, *subMgr, transferId, 0, 0, 0);
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmActivate(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, pmActivateRes_msg_type_error)
{
    // not UcmActivateRes message
    VpmActivateReq reqMsg{};
    PhaseId phase = activate->pmActivateRes(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, pmActivateRes_msgerror)
{
    UcmActivateRes resMsg{"UCM1"};
    resMsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = activate->pmActivateRes(resMsg);
    ASSERT_EQ(activate->m_activateErrorCode, ErrorCode::InsufficientMemory);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vpmRevert_no_vpkg)
{
    swupdate::utl::deleteFile(vpkgfile);
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmRevert(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vpmRevert_getSubList_not_empty)
{
    // for ut 100% coverage
    // call vpmActivate to load the vpkg file
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    VpmActivateReq reqMsg;
    phase = activate->vpmRevert(reqMsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivateTest, vpmRevert_m_vpkg_not_null)
{
    // for ut 100% coverage
    // call vpmActivate to load the vpkg file
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    // to make getSubList empty
    activate->m_subMgr.m_campaignSubList.clear();

    VpmActivateReq reqMsg;
    phase = activate->vpmRevert(reqMsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivateTest, vpmRollback_no_vpkg)
{
    swupdate::utl::deleteFile(vpkgfile);
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmRollback(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vpmRollback_getSubList_not_empty)
{
    // for ut 100% coverage
    // call vpmActivate to load the vpkg file
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    VpmActivateReq reqMsg;
    phase = activate->vpmRollback(reqMsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivateTest, Rollback_m_vpkg_not_null)
{
    // for ut 100% coverage
    // call vpmActivate to load the vpkg file
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    // to make getSubList empty
    activate->m_subMgr.m_campaignSubList.clear();

    VpmActivateReq reqMsg;
    phase = activate->vpmRollback(reqMsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseActivateTest, vpmCancelAp)
{
    ARATypes::TransferIdType tid{{1}};
    VpmCancelReq reqMsg(std::move(tid));
    PhaseId phase = activate->vpmCancelAp(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vpmCancelWk)
{
    ARATypes::TransferIdType tid{{1}};
    VpmCancelReq reqMsg(std::move(tid));
    PhaseId phase = activate->vpmCancelWk(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, pmCurrentStatusIdle_msg_type_error)
{
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    // wrong message type
    VpmActivateReq reqMsg2;
    phase = activate->pmCurrentStatusIdle(reqMsg2);
    ASSERT_EQ(phase, PhaseId::kActivating);

    ASSERT_NE(activate->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseActivateTest, pmCurrentStatusIdle)
{
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    UcmCurrentStatusInd reqMsg2{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    phase = activate->pmCurrentStatusIdle(reqMsg2);
    ASSERT_EQ(phase, PhaseId::kActivating);

    ASSERT_EQ(activate->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

#if 0
TEST_F(CampaignPhaseActivateTest, pmCurrentStatus_wrong_msg_type)
{
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    // wrong message type
    VpmActivateReq reqMsg2;
    phase = activate->pmCurrentStatus(reqMsg2);
    ASSERT_EQ(phase, PhaseId::kActivating);

    ASSERT_NE(activate->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseActivateTest, pmCurrentStatus)
{
    VpmActivateReq reqMsg1;
    PhaseId phase = activate->vpmActivate(reqMsg1);
    ASSERT_EQ(phase, PhaseId::kActivating);

    UcmCurrentStatusInd reqMsg2{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    phase = activate->pmCurrentStatus(reqMsg2);
    ASSERT_EQ(phase, PhaseId::kActivating);

    ASSERT_EQ(activate->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}
#endif

TEST_F(CampaignPhaseActivateTest, vdaDriverApproval_wrong_msg_type)
{
    // wrong message type
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vdaDriverApproval(reqMsg);

    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vdaDriverApproval_msgerror)
{
    bool approval_status = true;
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe};
    auto msgPtr = std::make_unique<VdaDriverApprovalReq>(std::move(approval_status), std::move(safety_states));
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    activate->vdaDriverApproval(*msgPtr);
    sleep(2);
    ASSERT_TRUE(vdaProvider->recvRes);
    ASSERT_TRUE(vdaProvider->isErrorMsg);
}

TEST_F(CampaignPhaseActivateTest, vdaGetSwProcessProgress)
{
    std::unique_ptr<VdaGetSwProcessProgressReq> msgPtr = std::make_unique<VdaGetSwProcessProgressReq>();
    PhaseId result = activate->vdaGetSwProcessProgress(*msgPtr);

    ASSERT_EQ(result, PhaseId::kActivating);
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->progress, 0x64);
}

TEST_F(CampaignPhaseActivateTest, vsmSafetyState_wrong_msg_type)
{
    // wrong message type
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vsmSafetyState(reqMsg);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vsmSafetyState_mesgerror)
{
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = activate->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, vsmSafetyState_isSuspended_false)
{
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmActivate(reqMsg);
    ASSERT_EQ(activate->m_stepMgr.getSafetyConditions().size(), 3);

    activate->m_safeToUpdate = false;
    activate->m_approved = true;
    ASSERT_TRUE(activate->isSuspended());
    ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    phase = activate->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_FALSE(activate->isSuspended());
}

TEST_F(CampaignPhaseActivateTest, vsmSafetyState_isSuspended_true)
{
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmActivate(reqMsg);
    ASSERT_EQ(activate->m_stepMgr.getSafetyConditions().size(), 3);

    activate->m_safeToUpdate = true;
    activate->m_approved = true;
    ASSERT_FALSE(activate->isSuspended());
    ARATypes::SafetyStatesVectorType safety_states{};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    phase = activate->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_TRUE(activate->isSuspended());
}

TEST_F(CampaignPhaseActivateTest, vsmSafetyState_ToString_empty)
{
    VpmActivateReq reqMsg;
    PhaseId phase = activate->vpmActivate(reqMsg);
    ASSERT_EQ(activate->m_stepMgr.getSafetyConditions().size(), 3);

    activate->m_safeToUpdate = false;
    activate->m_approved = true;
    ASSERT_TRUE(activate->isSuspended());
    ARATypes::SafetyStatesVectorType safety_states{};

    auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
    phase = activate->vsmSafetyState(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_TRUE(activate->isSuspended());
}

TEST_F(CampaignPhaseActivateTest, campaignStateReq_approving)
{
    activate->campaignStateReq(true);
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->campaignState, CampaignStateType::kActivateApproving);
}

TEST_F(CampaignPhaseActivateTest, campaignStateReq_activating)
{
    activate->campaignStateReq(false);
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->campaignState, CampaignStateType::kActivating);
}

#if 0
TEST_F(CampaignPhaseActivateTest, cleanupLastUpdateStatus)
{
    // just for making ut 100%
    activate->cleanupLastUpdateStatus();
}
#endif

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch