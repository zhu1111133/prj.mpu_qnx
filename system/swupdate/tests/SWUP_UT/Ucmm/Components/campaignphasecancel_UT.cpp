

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

/// @file         tests/SWUP_UT/Ucmm/Components/campaignphasecancel_UT.cpp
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
#include "campaignphasecancel.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "funccampaign.hpp"
#include "requesterprovider.hpp"
#include "stub.hpp"
#include "aratypes.hpp"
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

ARATypes::PackageManagerStatusType revertProc_stub(void* obj, UCMIdentifierType& ucmid)
{
    return PackageManagerStatusType::kIdle;
}

ARATypes::PackageManagerStatusType rollbackProc_stub(void* obj, UCMIdentifierType& ucmid)
{
    return PackageManagerStatusType::kIdle;
}

// Test fixture for CampaignPhaseCancel class
class CampaignPhaseCancelTest : public ::testing::Test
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

        cancel = std::make_unique<CampaignPhaseCancel>(*paraRef, functionManager->getEvent(), *stepMgr, *subMgr);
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
    std::unique_ptr<CampaignPhaseCancel> cancel{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};

    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};
};

TEST_F(CampaignPhaseCancelTest, proc_no_handler)
{
    ARATypes::TransferIdType tid{{1}};
    VpmTransferVehiclePackageRes msg(std::move(tid));
    PhaseId phaseId = cancel->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseCancelTest, proc_common_handler)
{
    ARATypes::CampaignHistoryType history;
    UcmGetHistoryRes msg(std::move(history));
    PhaseId phaseId = cancel->proc(msg);
    ASSERT_EQ(phaseId, PhaseId::kCancelling);
}

#if 0
TEST_F(CampaignPhaseCancelTest, cancelProc)
{
    // for ut 100% covering
    bool result = cancel->cancelProc("UCM1");
    ASSERT_TRUE(result);
}

TEST_F(CampaignPhaseCancelTest, cancelProc_not_newseqid)
{
    // for ut 100% covering
    cancel->m_seqid = 1;
    bool result = cancel->cancelProc("UCM1");
    ASSERT_TRUE(result);
}

TEST_F(CampaignPhaseCancelTest, cancelProc_getNotIdle_false)
{
    // for ut 100% covering
    cancel->setNotIdle("UCM1");
    cancel->setNotIdle("UCM2");
    cancel->m_seqid = 1;
    bool result = cancel->cancelProc("UCM1");
    ASSERT_FALSE(result);
}
#endif

TEST_F(CampaignPhaseCancelTest, cancelAsRevert_revertProc)
{
    cancel->m_notIdleMap["UCM1"] = false;
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    CancelAsRevertInd reqMsg;
    reqMsg.setSeqId(1);
    PhaseId phase = cancel->cancelAsRevert(reqMsg);
    ASSERT_TRUE(cancel->m_notIdleMap["UCM1"]);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRevert);
}

TEST_F(CampaignPhaseCancelTest, cancelAsRevert_revertProc_kIdle)
{
    Stub stub;
    typedef bosch::bsw::ucmm::ARATypes::PackageManagerStatusType(CampaignPhaseCancel::*fptr)(const UCMIdentifierType & ucmid) const;
    fptr myRevertProc = &bosch::bsw::ucmm::CampaignPhaseCancel::revertProc;
    stub.set(myRevertProc, revertProc_stub);

    cancel->m_notIdleMap["UCM1"] = false;
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    CancelAsRevertInd reqMsg;
    reqMsg.setSeqId(1);
    PhaseId phase = cancel->cancelAsRevert(reqMsg);
    ASSERT_FALSE(cancel->m_notIdleMap["UCM1"]);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRevert);
}

TEST_F(CampaignPhaseCancelTest, cancelAsRollback_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    reqMsg.setSeqId(1);
    PhaseId phase = cancel->cancelAsRollback(reqMsg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRollback);
}

TEST_F(CampaignPhaseCancelTest, cancelAsRollback_rollbackProc)
{
    cancel->m_notIdleMap["UCM1"] = false;
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    CancelAsRollbackInd reqMsg{true};
    reqMsg.setSeqId(1);
    PhaseId phase = cancel->cancelAsRollback(reqMsg);
    ASSERT_TRUE(cancel->m_notIdleMap["UCM1"]);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRollback);
}

TEST_F(CampaignPhaseCancelTest, cancelAsRollback_rollbackProc_newseqid)
{
    cancel->m_notIdleMap["UCM1"] = false;
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    CancelAsRollbackInd reqMsg{false};
    PhaseId phase = cancel->cancelAsRollback(reqMsg);
    ASSERT_TRUE(cancel->m_notIdleMap["UCM1"]);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRollback);
}

TEST_F(CampaignPhaseCancelTest, cancelAsRollback_rollbackProc_kIdle)
{
    Stub stub;
    typedef bosch::bsw::ucmm::ARATypes::PackageManagerStatusType(CampaignPhaseCancel::*fptr)(const UCMIdentifierType & ucmid) const;
    fptr myRollbackProc = &bosch::bsw::ucmm::CampaignPhaseCancel::rollbackProc;
    stub.set(myRollbackProc, rollbackProc_stub);

    cancel->m_notIdleMap["UCM1"] = false;
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    CancelAsRollbackInd reqMsg{true};
    reqMsg.setSeqId(1);
    PhaseId phase = cancel->cancelAsRollback(reqMsg);
    ASSERT_FALSE(cancel->m_notIdleMap["UCM1"]);
    ASSERT_EQ(phase, PhaseId::kCancelling);
    ASSERT_EQ(cancel->m_stsId, CampaignPhaseCancel::StsId::kRollback);
}

TEST_F(CampaignPhaseCancelTest, pmRevertRes_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    PhaseId phase = cancel->pmRevertRes(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmRevertRes_msgerror)
{
    UcmRevertProcessedSwPackagesRes resMsg{"UCM1"};
    resMsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = cancel->pmRevertRes(resMsg);
    ASSERT_EQ(cancel->m_errorCode, ErrorCode::InsufficientMemory);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseCancelTest, pmRollbackRes_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    PhaseId phase = cancel->pmRollbackRes(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmRollbackRes_msgerror)
{
    UcmRollbackRes resMsg{"UCM1"};
    resMsg.setErrCode(ErrorCode::InsufficientMemory);
    PhaseId phase = cancel->pmRollbackRes(resMsg);
    ASSERT_EQ(cancel->m_errorCode, ErrorCode::InsufficientMemory);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseCancelTest, pmFinishRes)
{
    // for ut 100% covering
    UcmFinishRes resmsg{"UCM1"};
    PhaseId phase = cancel->pmFinishRes(resmsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmCurrentStatusIdle_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    PhaseId phase = cancel->pmCurrentStatusIdle(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmCurrentStatusIdle)
{
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    UcmCurrentStatusInd reqMsg{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    PhaseId phase = cancel->pmCurrentStatusIdle(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);

    ASSERT_EQ(cancel->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

#if 0
TEST_F(CampaignPhaseCancelTest, pmCurrentStatusRv_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    PhaseId phase = cancel->pmCurrentStatusRv(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmCurrentStatusRv)
{
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    UcmCurrentStatusInd reqMsg{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    PhaseId phase = cancel->pmCurrentStatusRv(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);

    ASSERT_EQ(cancel->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}

TEST_F(CampaignPhaseCancelTest, pmCurrentStatusRb_wrong_msg_type)
{
    // wrong msg type
    CancelAsRevertInd reqMsg;
    PhaseId phase = cancel->pmCurrentStatusRb(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignPhaseCancelTest, pmCurrentStatusRb)
{
    cancel->m_subMgr.m_campaignSubList["UCM1"] = ARATypes::PackageManagerStatusType::kBusy;
    UcmCurrentStatusInd reqMsg{"UCM1", ARATypes::PackageManagerStatusType::kActivated};
    PhaseId phase = cancel->pmCurrentStatusRb(reqMsg);
    ASSERT_EQ(phase, PhaseId::kFinishing);

    ASSERT_EQ(cancel->m_subMgr.getState("UCM1"), ARATypes::PackageManagerStatusType::kActivated);
}
#endif

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
