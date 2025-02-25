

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

/// @file         tests/SWUP_UT/Ucmm/Mocks/requesterprovider/requesterprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef REQUESTERPROVIDER_HPP
#define REQUESTERPROVIDER_HPP

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include <thread>
#include <chrono>
#include <fstream>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "aratypes.hpp"
#include "message_ucm.hpp"
#include "message_vda.hpp"
#include "message_vpm.hpp"
#include "message_vsm.hpp"
#include "datamgr.hpp"
#include "persistence.hpp"
#include "componentParameterRef.hpp"
#include "ucmmpath.hpp"
#include "eventservice.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::ucmm::ARATypes;

class UcmmProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmmProviderTester>;

    UcmmProviderTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kVpmTransferVehiclePackage,
                              [this](Message& msg) {
                                  WarnL << "kVpmTransferVehiclePackage";
                                  VpmTransferVehiclePackageRes& vpmres = static_cast<VpmTransferVehiclePackageRes&>(msg);
                                  if (!vpmres.isError()) {
                                      transferId = vpmres.getTransferId();
                                  }
                                  else {
                                      isErrorMsg = true;
                                      errorCode = msg.getErrCode();
                                  }
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmTransferStart,
                              [this](Message& msg) {
                                  WarnL << "kVpmTransferStart";
                                  VpmTransferStartRes& vpmres = static_cast<VpmTransferStartRes&>(msg);
                                  recvRes = true;
                                  if (!vpmres.isError()) {
                                      transferId = vpmres.getTransferId();
                                  }
                                  else {
                                      isErrorMsg = true;
                                      errorCode = msg.getErrCode();
                                  }
                              });
        registerEventCallback(MsgId::kVpmTransferData,
                              [this](Message& msg) {
                                  WarnL << "kVpmTransferData";
                                  recvRes = true;
                                  VpmTransferDataRes& vpmres = static_cast<VpmTransferDataRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmTransferExit,
                              [this](Message& msg) {
                                  WarnL << "kVpmTransferExit";
                                  recvRes = true;
                                  VpmTransferExitRes& vpmres = static_cast<VpmTransferExitRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmTransferState,
                              [this](Message& msg) {
                                  WarnL << "kVpmTransferState";
                                  VpmTransferStateReq& reqMsg = static_cast<VpmTransferStateReq&>(msg);
                                  transferState = reqMsg.GetTransferState();
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmDeleteTransfer,
                              [this](Message& msg) {
                                  WarnL << "kVpmDeleteTransfer";
                                  recvRes = true;
                                  VpmDeleteTransferRes& vpmres = static_cast<VpmDeleteTransferRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmSafetyConditions,
                              [this](Message& msg) {
                                  WarnL << "kVpmSafetyConditions";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmRequestedPackage,
                              [this](Message& msg) {
                                  WarnL << "kVpmRequestedPackage";
                                  recvRes = true;
                                  VpmRequestedPackageReq& vpmreq = static_cast<VpmRequestedPackageReq&>(msg);
                                  if (requestedPackage1.empty()) {
                                      requestedPackage1 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  else if (requestedPackage2.empty()) {
                                      requestedPackage2 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  else {
                                      requestedPackage3 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  WarnL << "requested package: " << vpmreq.GetRequestedPackage().Name;
                              });
        registerEventCallback(MsgId::kVsmSafetyState,
                              [this](Message& msg) {
                                  WarnL << "kVsmSafetyState";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmGetUpgradeResult,
                              [this](Message& msg) {
                                  WarnL << "kVpmGetUpgradeResult";
                                  VpmGetUpgradeResultRes& vpmres = static_cast<VpmGetUpgradeResultRes&>(msg);
                                  upgradeResults = vpmres.getResults();
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmActivate,
                              [this](Message& msg) {
                                  WarnL << "kVpmActivate";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmCancel,
                              [this](Message& msg) {
                                  WarnL << "kVpmCancel";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmRevert,
                              [this](Message& msg) {
                                  WarnL << "kVpmRevert";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmRollback,
                              [this](Message& msg) {
                                  WarnL << "kVpmRollback";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmGetCampaignHistory,
                              [this](Message& msg) {
                                  WarnL << "kVpmGetCampaignHistory";
                                  recvRes = true;
                              });
    }

    bool recvRes{false};
    bool isErrorMsg{false};
    ErrorCode errorCode{ErrorCode::Ok};
    TransferIdType transferId{0};
    TransferStateType transferState{TransferStateType::kIdle};
    ARATypes::UpgradeResultVectorType upgradeResults;
    String requestedPackage1;
    String requestedPackage2;
    String requestedPackage3;

private:
    ComponentParameterRef& m_paraRef;
};

class UcmRequesterMgrTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmRequesterMgrTester>;

    UcmRequesterMgrTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kPmTransferStart,
                              [this](Message& msg) {
                                  WarnL << "kPmTransferStart";
                                  if (app1.empty()) {
                                      app1 = "app1";
                                      m_stream.open((ota_paths::UCMM_WORK_DIRECTORY + "/app1").c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
                                      TransferIdType tid{{1}};
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferStartRes>(String("UCM1"), std::move(tid)));
                                  }
                                  else {
                                      app2 = "app2";
                                      m_stream.open((ota_paths::UCMM_WORK_DIRECTORY + "/app2").c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
                                      TransferIdType tid{{2}};
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferStartRes>(String("UCM2"), std::move(tid)));
                                  }
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmTransferData,
                              [this](Message& msg) {
                                  WarnL << "kPmTransferData";
                                  UcmTransferDataReq* ucmTransferDataReq = dynamic_cast<UcmTransferDataReq*>(&msg);
                                  auto& vec = ucmTransferDataReq->getData();
                                  m_stream.write(reinterpret_cast<const char*>(vec.data()), vec.size());
                                  if (app2.empty()) {
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferDataRes>(String("UCM1")));
                                  }
                                  else {
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferDataRes>(String("UCM2")));
                                  }
                              });
        registerEventCallback(MsgId::kPmTransferExit,
                              [this](Message& msg) {
                                  WarnL << "kPmTransferExit";
                                  m_stream.close();
                                  if (app2.empty()) {
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferExitRes>(String("UCM1")));
                                  }
                                  else {
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferExitRes>(String("UCM2")));
                                  }
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmProcessSwPackage,
                              [this](Message& msg) {
                                  WarnL << "kPmProcessSwPackage";
                                  if (!processedApp1) {
                                      processedApp1 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(String("UCM1"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
                                  }
                                  else {
                                      processedApp2 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(String("UCM2"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
                                  }
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmRevertProcessedSwPackages,
                              [this](Message& msg) {
                                  WarnL << "kPmRevertProcessedSwPackages";
                                  UcmRevertProcessedSwPackagesReq* ucmreq = dynamic_cast<UcmRevertProcessedSwPackagesReq*>(&msg);
                                  if (ucmreq->getUcmId() == "UCM1") {
                                      revertedApp1 = true;
                                  }
                                  else if (ucmreq->getUcmId() == "UCM2") {
                                      revertedApp2 = true;
                                  }
                                  std::unique_ptr<UcmRevertProcessedSwPackagesRes> resmsg = std::make_unique<UcmRevertProcessedSwPackagesRes>(ucmreq->getUcmId());
                                  resmsg->setSeqId(ucmreq->getSeqId());
                                  getEvent().sendEvent(EventId::EventFunctionManager, std::move(resmsg));
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmRollback,
                              [this](Message& msg) {
                                  WarnL << "kPmRollback";
                                  UcmRollbackReq* ucmreq = dynamic_cast<UcmRollbackReq*>(&msg);
                                  WarnL << ucmreq->getUcmId();
                                  if (ucmreq->getUcmId() == "UCM1") {
                                      rollbackedApp1 = true;
                                  }
                                  else if (ucmreq->getUcmId() == "UCM2") {
                                      rollbackedApp2 = true;
                                  }
                                  std::unique_ptr<UcmRollbackRes> resmsg = std::make_unique<UcmRollbackRes>(ucmreq->getUcmId());
                                  resmsg->setSeqId(ucmreq->getSeqId());
                                  getEvent().sendEvent(EventId::EventFunctionManager, std::move(resmsg));
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmActivate,
                              [this](Message& msg) {
                                  WarnL << "kPmActivate";
                                  UcmActivateReq* ucmreq = dynamic_cast<UcmActivateReq*>(&msg);
                                  WarnL << ucmreq->getUcmId();
                                  if (ucmreq->getUcmId() == "UCM1") {
                                      activatedApp1 = true;
                                  }
                                  else if (ucmreq->getUcmId() == "UCM2") {
                                      activatedApp2 = true;
                                  }
                                  std::unique_ptr<UcmActivateRes> resmsg = std::make_unique<UcmActivateRes>(ucmreq->getUcmId());
                                  resmsg->setSeqId(ucmreq->getSeqId());
                                  getEvent().sendEvent(EventId::EventFunctionManager, std::move(resmsg));
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmFinish,
                              [this](Message& msg) {
                                  WarnL << "kPmFinish";
                                  UcmFinishReq* ucmreq = dynamic_cast<UcmFinishReq*>(&msg);
                                  std::unique_ptr<UcmFinishRes> resmsg = std::make_unique<UcmFinishRes>(ucmreq->getUcmId());
                                  resmsg->setSeqId(ucmreq->getSeqId());
                                  getEvent().sendEvent(EventId::EventFunctionManager, std::move(resmsg));
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kPmGetHistory,
                              [this](Message& msg) {
                                  UcmGetHistoryReq* ucmreq = dynamic_cast<UcmGetHistoryReq*>(&msg);
                                  ARATypes::CampaignHistoryType history;
                                  std::unique_ptr<UcmGetHistoryRes> resMsg = std::make_unique<UcmGetHistoryRes>(std::move(history));
                                  WarnL << "kPmGetHistory";
                                  getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
                                  recvRes = true;
                              });

        registerEventCallback(MsgId::kPmGetUpgradeResult,
                              [this](Message& msg) {
                                  WarnL << "kPmGetUpgradeResult";
                                  ARATypes::UpgradeResultVectorType results;
                                  if (processedApp1 || processedApp2) {
                                      results.push_back(ARATypes::UpgradeResultType::kInstalling);
                                      results.push_back(ARATypes::UpgradeResultType::kInstalling);
                                  }
                                  else if (!app1.empty() || !app2.empty()) {
                                      results.push_back(ARATypes::UpgradeResultType::kTransferring);
                                      results.push_back(ARATypes::UpgradeResultType::kTransferring);
                                  }
                                  else {
                                      results.push_back(ARATypes::UpgradeResultType::kIdle);
                                      results.push_back(ARATypes::UpgradeResultType::kIdle);
                                  }
                                  std::unique_ptr<UcmGetUpgradeResultRes> resMsg = std::make_unique<UcmGetUpgradeResultRes>(std::move(results));
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmGetCampaignHistory,
                              [this](Message& msg) {
                                  recvRes = true;
                              });
    }

    bool recvRes{false};
    std::ofstream m_stream{};
    String app1;
    String app2;
    Bool processedApp1{false};
    Bool processedApp2{false};
    Bool activatedApp1{false};
    Bool activatedApp2{false};
    Bool revertedApp1{false};
    Bool revertedApp2{false};
    Bool rollbackedApp1{false};
    Bool rollbackedApp2{false};

private:
    ComponentParameterRef& m_paraRef;
};

class VdaProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VdaProviderTester>;

    VdaProviderTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kVdaCancelCampaign,
                              [this](Message& msg) {
                                  WarnL << "kVdaCancelCampaign";
                              });
        registerEventCallback(MsgId::kVdaAllowCampaign,
                              [this](Message& msg) {
                                  WarnL << "kVdaAllowCampaign";
                              });
        registerEventCallback(MsgId::kVdaDriverApproval,
                              [this](Message& msg) {
                                  WarnL << "kVdaDriverApproval";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVdaGetCampaignHistory,
                              [this](Message& msg) {
                                  WarnL << "kVdaGetCampaignHistory";
                              });
        registerEventCallback(MsgId::kVdaGetSwProcessProgress,
                              [this](Message& msg) {
                                  WarnL << "kVdaGetSwProcessProgress";
                                  VdaGetSwProcessProgressRes& resMsg = static_cast<VdaGetSwProcessProgressRes&>(msg);
                                  progress = resMsg.getProgress();
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVdaApprovalRequired,
                              [this](Message& msg) {
                                  WarnL << "kVdaApprovalRequired";
                                  bool approval_status = true;
                                  ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe};
                                  auto msgPtr = std::make_unique<VdaDriverApprovalReq>(std::move(approval_status), std::move(safety_states));
                                  getEvent().setMsgId(*msgPtr.get());
                                  getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
                              });
        registerEventCallback(MsgId::kVdaCampaignState,
                              [this](Message& msg) {
                                  recvRes = true;
                                  VdaCampaignStateReq& reqMsg = static_cast<VdaCampaignStateReq&>(msg);
                                  campaignState = reqMsg.GetCampaignState();
                                  WarnL << "kVdaCampaignState";

                                  // The *Approving states are removed from the spec. Basically, we should not have this "if" at all.
                                  if ((campaignState != CampaignStateType::kTransferApproving) && (campaignState != CampaignStateType::kProcessApproving) && (campaignState != CampaignStateType::kActivateApproving)) {
                                      if (campaignState == CampaignStateType::kVehicleChecking) {
                                          WarnL << "kVdaCampaignState 1";
                                          bool vehicle_res = true;
                                          std::unique_ptr<VsmVehicleCheckReq> msgPtr = std::make_unique<VsmVehicleCheckReq>(std::move(vehicle_res));
                                          getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
                                      }
                                  }
                              });
        registerEventCallback(MsgId::kVdaSafetyConditions,
                              [this](Message& msg) {
                                  WarnL << "kVdaSafetyConditions";
                              });
        registerEventCallback(MsgId::kVsmSafetyState,
                              [this](Message& msg) {
                                  WarnL << "kVsmSafetyState";
                              });
    }

    bool recvRes{false};
    bool isErrorMsg{false};
    ErrorCode errorCode{ErrorCode::Ok};
    UInt32 progress{0};
    CampaignStateType campaignState;

private:
    ComponentParameterRef& m_paraRef;
};

class VsmProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VsmProviderTester>;

    VsmProviderTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kVsmSafetyState,
                              [this](Message& msg) {
                                  WarnL << "kVsmSafetyState";
                              });
        registerEventCallback(MsgId::kVsmVehicleCheck,
                              [this](Message& msg) {
                                  WarnL << "kVsmVehicleCheck";
                              });
        registerEventCallback(MsgId::kVsmSafetyConditions,
                              [this](Message& msg) {
                                  WarnL << "kVsmSafetyConditions";
                                  VsmSafetyConditionsReq& Vsmreq = static_cast<VsmSafetyConditionsReq&>(msg);
                                  ARATypes::SafetyStatesVectorType safety_states{ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe, ARATypes::SafetyStatesType::Safe};
                                  ARATypes::SafetyStatesVectorType safety_states_vda = safety_states;
                                  ARATypes::SafetyStatesVectorType safety_states_vpm = safety_states;

                                  auto msgPtr = std::make_unique<VsmSafetyStateReq>(std::move(safety_states));
                                  SeqId id = getEvent().setMsgId(*msgPtr.get());
                                  getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
                                  getEvent().sendEvent(id, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vda))));
                                  getEvent().sendEvent(id, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateReq>(std::move(safety_states_vpm))));
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch

#endif