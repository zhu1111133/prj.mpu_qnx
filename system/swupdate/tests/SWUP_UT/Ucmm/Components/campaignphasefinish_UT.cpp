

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

/// @file         tests/SWUP_UT/Ucmm/Components/campaignphasefinish_UT.cpp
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
#include "campaignphasefinish.hpp"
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

class UcmReqMgrTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmReqMgrTester>;

    UcmReqMgrTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kPmFinish,
                              [this](Message& msg) {
                                  UcmFinishReq* rmsg = dynamic_cast<UcmFinishReq*>(&msg);
                                  WarnL << "UcmFinishReq seq id : " << rmsg->getSeqId() << " UcmId: " << rmsg->getUcmId();
                                  m_ucmid = rmsg->getUcmId();
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    String m_ucmid;
};

class VsmTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VsmTester>;

    VsmTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kVsmVehicleCheck,
                              [this](Message& msg) {
                                  VsmVehicleCheckRes* rmsg = dynamic_cast<VsmVehicleCheckRes*>(&msg);
                                  WarnL << "VsmVehicleCheckRes seq id : " << rmsg->getSeqId();
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

// Test fixture for CampaignPhaseFinish class
class CampaignPhaseFinishTest : public ::testing::Test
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

        ucmReqMgrTester = std::make_unique<UcmReqMgrTester>(*paraRef, std::make_unique<Event>(EventId::EventUcmRequesterMgr));
        ucmReqMgrTester->start();

        vsmTester = std::make_unique<VsmTester>(*paraRef, std::make_unique<Event>(EventId::EventVsmProvider));
        vsmTester->start();

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));

        finish = std::make_unique<CampaignPhaseFinish>(*paraRef, functionManager->getEvent(), pkgMgr, *stepMgr, *subMgr);
        functionManager->start();
    }

    void TearDown() override
    {
        STUB;
        // Clean up any objects or variables
        vsmTester->stop();
        ucmReqMgrTester->stop();
        functionManager->stop();
        vdaProvider->stop();
        ucmReqMgrTester.reset();
        dataMgr.reset();
        logger.reset();
        pkgMgr.reset();
        stepMgr.reset();
        subMgr.reset();
        persistence.reset();
        functionManager.reset();
        vdaProvider.reset();
        vsmTester.reset();
        delete paraRef;
    }

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    std::shared_ptr<StepMgr> stepMgr{nullptr};
    std::shared_ptr<SubMgr> subMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    std::unique_ptr<CampaignPhaseFinish> finish{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};
    UcmReqMgrTester::Ptr ucmReqMgrTester{nullptr};
    VsmTester::Ptr vsmTester{nullptr};

    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
};

TEST_F(CampaignPhaseFinishTest, proc_no_handler)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferVehiclePackageRes msg(std::move(tid));
    PhaseId phaseId = finish->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseFinishTest, proc_common_handler)
{
    ARATypes::CampaignHistoryType history;
    UcmGetHistoryRes msg(std::move(history));
    PhaseId phaseId = finish->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, proc_idle_handler)
{
    ActivateDoneInd msg;
    PhaseId phaseId = finish->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, getSeqIdCnt)
{
    finish->setSeqIdCnt(0);
    finish->setSeqIdCnt(1);
    finish->setSeqIdCnt(1);

    int16_t seqid0 = finish->getSeqIdCnt(0);
    ASSERT_EQ(seqid0, 0);

    int16_t seqid1 = finish->getSeqIdCnt(1);
    ASSERT_EQ(seqid1, 1);
}

TEST_F(CampaignPhaseFinishTest, setNotIdle)
{
    finish->setNotIdle("UCM1");
    finish->setNotIdle("UCM2");
    ASSERT_TRUE(finish->m_notIdleMap["UCM1"]);
    ASSERT_TRUE(finish->m_notIdleMap["UCM2"]);
}

TEST_F(CampaignPhaseFinishTest, finishProc)
{
    subMgr->regSub("UCM1");
    subMgr->regSub("UCM2");
    finish->finishProc();
    ASSERT_TRUE(finish->m_notIdleMap["UCM1"]);
    ASSERT_TRUE(finish->m_notIdleMap["UCM2"]);
    sleep(2);
    ASSERT_EQ(ucmReqMgrTester->m_ucmid, "UCM2");
}

TEST_F(CampaignPhaseFinishTest, cancelProc)
{
    // for ut 100% coverage
    finish->cancelProc(0, true);
}

TEST_F(CampaignPhaseFinishTest, vsmVehicleCheck)
{
    VsmVehicleCheckReq reqMsg{true};
    PhaseId phase = finish->vsmVehicleCheck(reqMsg);
    sleep(2);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_TRUE(vsmTester->m_recRes);
}

TEST_F(CampaignPhaseFinishTest, vsmVehicleCheck_wrong_msg_type)
{
    // wrong message type
    VehicleCheckDoneInd rmsg{false};
    PhaseId phase = finish->vsmVehicleCheck(rmsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, vsmVehicleCheck_errormsg)
{
    bool solution{false};
    VsmVehicleCheckReq reqMsg{std::move(solution)};
    reqMsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = finish->vsmVehicleCheck(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, vehicleCheckDone)
{
    VehicleCheckDoneInd rmsg{true};
    PhaseId phase = finish->vehicleCheckDone(rmsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, vehicleCheckDone_wrong_msg_type)
{
    // wrong message type
    bool solution{false};
    VsmVehicleCheckReq reqMsg{std::move(solution)};
    PhaseId phase = finish->vehicleCheckDone(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, vehicleCheckDone_check_failed)
{
    VehicleCheckDoneInd rmsg{false};
    PhaseId phase = finish->vehicleCheckDone(rmsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, rollbackDone_wrong_msg_type)
{
    // wrong message type
    VehicleCheckDoneInd reqMsg{true};
    PhaseId phase = finish->rollbackDone(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, rollbackDone)
{
    RollbackDoneInd reqMsg{true};
    PhaseId phase = finish->rollbackDone(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, rollbackDone_false)
{
    RollbackDoneInd reqMsg{false};
    PhaseId phase = finish->rollbackDone(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, pmFinishRes)
{
    finish->setNotIdle("UCM1");
    finish->setNotIdle("UCM2");
    UcmFinishRes resMsg{"UCM1"};
    PhaseId phase = finish->pmFinishRes(resMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, pmFinishRes_wrong_msg_type)
{
    // wrong message type
    VehicleCheckDoneInd reqMsg{true};
    PhaseId phase = finish->pmFinishRes(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, pmFinishRes_msgerror)
{
    UcmFinishRes resMsg{"UCM1"};
    resMsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = finish->pmFinishRes(resMsg);
    ASSERT_EQ(finish->m_finishErrorCode, ErrorCode::InsufficientMemory);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, vpmCancel)
{
    ARATypes::TransferIdType tid{{1}};
    VpmCancelReq reqMsg(std::move(tid));
    PhaseId phase = finish->vpmCancel(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseFinishTest, pmCurrentStatusIdle_wrong_msg_type)
{
    // wrong message type
    VehicleCheckDoneInd reqMsg{true};
    PhaseId phase = finish->pmCurrentStatusIdle(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, pmCurrentStatusIdle)
{
    finish->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    UcmCurrentStatusInd reqMsg{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    PhaseId phase = finish->pmCurrentStatusIdle(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);

    ASSERT_EQ(finish->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

#if 0
TEST_F(CampaignPhaseFinishTest, pmCurrentStatus_wrong_msg_type)
{
    // wrong message type
    VehicleCheckDoneInd reqMsg{true};
    PhaseId phase = finish->pmCurrentStatus(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(finish->m_stsId, CampaignPhaseFinish::StsId::kIdle);
}

TEST_F(CampaignPhaseFinishTest, pmCurrentStatus)
{
    finish->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    UcmCurrentStatusInd reqMsg{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    PhaseId phase = finish->pmCurrentStatus(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);

    ASSERT_EQ(finish->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}
#endif
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
