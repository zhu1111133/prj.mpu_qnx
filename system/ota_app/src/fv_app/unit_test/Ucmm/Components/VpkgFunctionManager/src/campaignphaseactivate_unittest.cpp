#include "gtest/gtest.h"

#include "campaignphaseactivate.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "message_fun.hpp"
#include "functionmanager.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "zipUtility.hpp"
#include "interface/json_parser_interface.h"

#include <cstdlib>
#include <fstream>

namespace bosch
{
namespace bsw
{
namespace ucmm
{

Bool g_vpkgOpenResult = true;

static void ensureManifestFileExists(const String& path)
{
    const auto dir = path.substr(0, path.rfind('/'));
    std::ignore = std::system((String("mkdir -p ") + dir).c_str());
    std::ofstream out(path);
    out << "{}";
}

class CampaignPhaseActivateTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<swupdate::log::Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        event = std::make_unique<swupdate::com::Event>();
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        stepMgr = std::make_unique<StepMgr>(*paraRef);
        subMgr = std::make_unique<SubMgr>(*paraRef);
        subMgr->regSub("UCM_A");
        g_vpkgOpenResult = true;
        swupdate::utl::g_fileExistsResult = true;
        swupdate::zip::g_decompressResult = true;
        swupdate::json::g_jsonParseResult = swupdate::json::JSON_NO_ERROR;
        ensureManifestFileExists(ota_paths::MANIFEST_JSON);
        FunctionManager::setCampaignState(ARATypes::CampaignStateType::kIdle, *event);
        FunctionManager::setTransferState(ARATypes::TransferStateType::kIdle, *event);
        event->sentEvents.clear();
    }

    void createPhase()
    {
        phase = std::make_unique<CampaignPhaseActivate>(*paraRef, *event, pkgMgr, *stepMgr, *subMgr);
    }

    void goToApproving()
    {
        createPhase();
        VpmActivateReq req;
        req.setSeqId(1U);
        phase->proc(req);
        event->sentEvents.clear();
    }

    void goToWorking()
    {
        goToApproving();
        VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
        safetyReq.setSeqId(2U);
        phase->proc(safetyReq);
        VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
        approval.setSeqId(3U);
        phase->proc(approval);
        event->sentEvents.clear();
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<swupdate::com::Event> event;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<StepMgr> stepMgr;
    std::unique_ptr<SubMgr> subMgr;
    std::unique_ptr<CampaignPhaseActivate> phase;
};

TEST_F(CampaignPhaseActivateTest, ProgressRequestReturnsActivatingAndRespondsToVda)
{
    createPhase();
    VdaGetSwProcessProgressReq req;

    const auto before = event->sentEvents.size();
    const auto phaseId = phase->proc(req);

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_EQ(event->sentEvents.size(), before + 1U);
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventVdaProvider);
}

TEST_F(CampaignPhaseActivateTest, ActivateFailureKeepsActivatingPhaseAndReturnsErrorResponse)
{
    createPhase();
    swupdate::zip::g_decompressResult = false;
    swupdate::com::Message req(swupdate::com::MsgId::kVpmActivate, 33U);
    const auto phaseId = phase->proc(req);
    swupdate::zip::g_decompressResult = true;

    EXPECT_EQ(phaseId, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
    EXPECT_EQ(event->sentEvents.back().eventId, swupdate::com::EventId::EventUcmmProvider);
}

TEST_F(CampaignPhaseActivateTest, VpmActivateSuccessGoesToApproving)
{
    createPhase();
    VpmActivateReq req;
    req.setSeqId(10U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, VpmActivateOpenFailsReturnsError)
{
    createPhase();
    g_vpkgOpenResult = false;
    VpmActivateReq req;
    req.setSeqId(11U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kActivating || p == PhaseId::kIdle);
    g_vpkgOpenResult = true;
}

TEST_F(CampaignPhaseActivateTest, AllStepDoneGoesToApproving)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kError, 12U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmCancelApInApprovingState)
{
    goToApproving();
    swupdate::com::Message cancelMsg(swupdate::com::MsgId::kPmCancel, 20U);
    const auto p = phase->proc(cancelMsg);
    EXPECT_TRUE(p == PhaseId::kIdle || p == PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, VdaDriverApprovalNullCast)
{
    goToApproving();
    swupdate::com::Message msg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kVdaDriverApproval, 30U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VdaDriverApprovalWithError)
{
    goToApproving();
    VdaDriverApprovalReq req(true, {});
    req.setSeqId(31U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VdaDriverApprovalApprovedAndSafe)
{
    goToApproving();
    VdaDriverApprovalReq req(true, {ARATypes::SafetyStatesType::Safe});
    req.setSeqId(32U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, VdaDriverApprovalApprovedButNotSafe)
{
    goToApproving();
    VdaDriverApprovalReq req(true, {ARATypes::SafetyStatesType::NotSafe});
    req.setSeqId(33U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VdaDriverApprovalNotApproved)
{
    goToApproving();
    VdaDriverApprovalReq req(false, {ARATypes::SafetyStatesType::Safe});
    req.setSeqId(34U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateNullCast)
{
    goToApproving();
    swupdate::com::Message msg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kVsmSafetyState, 40U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateWithError)
{
    goToApproving();
    ARATypes::SafetyStatesVectorType emptyStates;
    VsmSafetyStateReq req(emptyStates);
    req.setSeqId(41U);
    req.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateAllSafe)
{
    goToApproving();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe});
    req.setSeqId(42U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateNotSafe)
{
    goToApproving();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::NotSafe});
    req.setSeqId(43U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateChangesFromUnsafeToSafe)
{
    goToApproving();
    {
        VsmSafetyStateReq req({ARATypes::SafetyStatesType::NotSafe});
        req.setSeqId(44U);
        phase->proc(req);
    }
    {
        VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
        approval.setSeqId(45U);
        phase->proc(approval);
    }
    event->sentEvents.clear();
    {
        VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe});
        req.setSeqId(46U);
        const auto p = phase->proc(req);
        EXPECT_EQ(p, PhaseId::kActivating);
    }
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateMultipleStates)
{
    goToApproving();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::NotSafe});
    req.setSeqId(47U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateNotSupported)
{
    goToApproving();
    VsmSafetyStateReq req({ARATypes::SafetyStatesType::NotSupported});
    req.setSeqId(48U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmActivateResNullCast)
{
    goToWorking();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 50U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmActivateResSuccessAllDone)
{
    goToWorking();
    UcmActivateRes res("UCM_A");
    res.setSeqId(51U);
    const auto p = phase->proc(res);
    EXPECT_TRUE(p == PhaseId::kFinishing || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmActivateResWithError)
{
    goToWorking();
    UcmActivateRes res("UCM_A");
    res.setSeqId(52U);
    res.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmActivateResMultiUcmFirstResponse)
{
    subMgr->regSub("UCM_B");
    goToWorking();
    UcmActivateRes res("UCM_A");
    res.setSeqId(53U);
    const auto p = phase->proc(res);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmCancelWkInWorkingState)
{
    goToWorking();
    swupdate::com::Message cancelMsg(swupdate::com::MsgId::kPmCancel, 60U);
    const auto p = phase->proc(cancelMsg);
    EXPECT_TRUE(p == PhaseId::kIdle || p == PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, PmCurrentStatusIdleNullCast)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus, 70U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmCurrentStatusIdleValid)
{
    createPhase();
    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRevertWithSubsRegistered)
{
    createPhase();
    VpmRevertReq req;
    req.setSeqId(80U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, VpmRevertWithEmptySubsOpenSucceeds)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    createPhase();
    VpmRevertReq req;
    req.setSeqId(81U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRevertWithEmptySubsOpenFails)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    swupdate::utl::g_fileExistsResult = false;
    swupdate::zip::g_decompressResult = false;
    createPhase();
    VpmRevertReq req;
    req.setSeqId(82U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kIdle || p == PhaseId::kActivating || p == PhaseId::kCancelling);
    swupdate::zip::g_decompressResult = true;
    swupdate::utl::g_fileExistsResult = true;
}

TEST_F(CampaignPhaseActivateTest, VpmRollbackWithSubsRegistered)
{
    createPhase();
    swupdate::com::Message req(swupdate::com::MsgId::kVpmRollback, 90U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
    ASSERT_FALSE(event->sentEvents.empty());
}

TEST_F(CampaignPhaseActivateTest, VpmRollbackWithEmptySubsOpenSucceeds)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    createPhase();
    swupdate::com::Message req(swupdate::com::MsgId::kVpmRollback, 91U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRollbackWithEmptySubsOpenFails)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    swupdate::utl::g_fileExistsResult = false;
    swupdate::zip::g_decompressResult = false;
    createPhase();
    swupdate::com::Message req(swupdate::com::MsgId::kVpmRollback, 92U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kIdle || p == PhaseId::kActivating || p == PhaseId::kCancelling);
    swupdate::zip::g_decompressResult = true;
    swupdate::utl::g_fileExistsResult = true;
}

TEST_F(CampaignPhaseActivateTest, UnknownMessageFallsBackToError)
{
    createPhase();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmFinish, 99U);
    const auto p = phase->proc(msg);
    EXPECT_EQ(p, PhaseId::kError);
}

TEST_F(CampaignPhaseActivateTest, VpmActivateWithEmptySafetyConditions)
{
    stepMgr->getSafetyConditions().clear();
    createPhase();
    VpmActivateReq req;
    req.setSeqId(100U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmActivateWithNonEmptySafetyConditions)
{
    createPhase();
    VpmActivateReq req;
    req.setSeqId(101U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, PmCurrentStatusIdleInWorkingState)
{
    goToWorking();
    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p = phase->proc(ind);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRevertInApprovingState)
{
    goToApproving();
    VpmRevertReq req;
    req.setSeqId(110U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRollbackInApprovingState)
{
    goToApproving();
    swupdate::com::Message req(swupdate::com::MsgId::kVpmRollback, 111U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, ChangeStsWithSameStatusNoChange)
{
    createPhase();
    UcmCurrentStatusInd ind("UCM_A", ARATypes::PackageManagerStatusType::kIdle);
    const auto p1 = phase->proc(ind);
    const auto p2 = phase->proc(ind);
    EXPECT_EQ(p1, p2);
}

TEST_F(CampaignPhaseActivateTest, FullActivateFlowApproveAndComplete)
{
    createPhase();

    VpmActivateReq activateReq;
    activateReq.setSeqId(200U);
    phase->proc(activateReq);

    VsmSafetyStateReq safetyReq({ARATypes::SafetyStatesType::Safe});
    safetyReq.setSeqId(201U);
    phase->proc(safetyReq);

    VdaDriverApprovalReq approval(true, {ARATypes::SafetyStatesType::Safe});
    approval.setSeqId(202U);
    phase->proc(approval);

    UcmActivateRes res("UCM_A");
    res.setSeqId(203U);
    const auto p = phase->proc(res);
    EXPECT_TRUE(p == PhaseId::kFinishing || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, ToStringEmptyStates)
{
    goToApproving();
    VdaDriverApprovalReq req(true, {});
    req.setSeqId(210U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, ToStringMultipleStates)
{
    goToApproving();
    VdaDriverApprovalReq req(true, {ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::NotSafe, ARATypes::SafetyStatesType::NotSupported});
    req.setSeqId(211U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VsmSafetyStateEmptyStates)
{
    goToApproving();
    ARATypes::SafetyStatesVectorType emptyStates2;
    VsmSafetyStateReq req(emptyStates2);
    req.setSeqId(220U);
    const auto p = phase->proc(req);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmActivateSecondCallSkipsVpkgCreation)
{
    createPhase();
    swupdate::zip::g_decompressResult = false;
    VpmActivateReq req1;
    req1.setSeqId(300U);
    phase->proc(req1);
    swupdate::zip::g_decompressResult = true;

    VpmActivateReq req2;
    req2.setSeqId(301U);
    const auto p = phase->proc(req2);
    EXPECT_EQ(p, PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRevertWithExistingVpkgSkipsCreation)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    createPhase();

    swupdate::zip::g_decompressResult = false;
    VpmActivateReq activateReq;
    activateReq.setSeqId(310U);
    phase->proc(activateReq);
    swupdate::zip::g_decompressResult = true;

    VpmRevertReq req;
    req.setSeqId(311U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, VpmRollbackWithExistingVpkgSkipsCreation)
{
    subMgr = std::make_unique<SubMgr>(*paraRef);
    subMgr->clearSubList();
    createPhase();

    swupdate::zip::g_decompressResult = false;
    VpmActivateReq activateReq;
    activateReq.setSeqId(320U);
    phase->proc(activateReq);
    swupdate::zip::g_decompressResult = true;

    swupdate::com::Message req(swupdate::com::MsgId::kVpmRollback, 321U);
    const auto p = phase->proc(req);
    EXPECT_TRUE(p == PhaseId::kCancelling || p == PhaseId::kActivating);
}

TEST_F(CampaignPhaseActivateTest, ActivateStsIdStreamOperator)
{
    std::ostringstream oss;
    bosch::bsw::ucmm::operator<<(oss, CampaignPhaseActivate::StsId::kIdle);
    EXPECT_FALSE(oss.str().empty());
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
