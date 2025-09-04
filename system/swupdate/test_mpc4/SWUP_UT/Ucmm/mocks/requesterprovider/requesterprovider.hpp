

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
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp
#include "Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_fun.hpp
#include "Ucmm/Common/message_fun.hpp"
#include "monkey.hpp"
#include "aratypes.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_ucm.hpp
#include "Ucmm/Common/message_ucm.hpp"
#include "Ucmm/Common/message_vda.hpp"
#include "Ucmm/Common/message_vpm.hpp"
#include "Ucmm/Common/message_vsm.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/datamgr.hpp
#include "Ucmm/Components/VpkgFunctionManager/inc/datamgr.hpp"
#include "persistence.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/componentParameterRef.hpp
#include "Ucmm/Common/componentParameterRef.hpp"
#include "ucmmpath.hpp"
#include "eventservice.hpp"

//#include "eventbus.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/otaclient/Components/UcmmRequester/inc/ucmmrequester.hpp
#include "otaclient/Components/UcmmRequester/inc/ucmmrequester.hpp"

#include "Ucm/Common/message_ucm.hpp"
#include "ucmprovider.hpp"
#include "Ucm/Common/message_fun.hpp"
namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::ucm;
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::ucmm::ARATypes;
//using namespace bosch::bsw::ucmm::OtaPersistence;


inline SwNameVersionType swNameVersionTypeConvert2AraCom(const ARATypes::SwNameVersionType& source)
{
    SwNameVersionType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    return target;
}

class UcmmProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmmProviderTester>;

    UcmmProviderTester(ucmm::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr), "UcmmProvider")
        , m_paraRef{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create UcmmProviderTester";
        registerEventCallback(MsgId::kVpmTransferVehiclePackage,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmTransferVehiclePackage res";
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
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmTransferStart res";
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
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmTransferData res";
                                  recvRes = true;
                                  VpmTransferDataRes& vpmres = static_cast<VpmTransferDataRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmTransferExit,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmTransferExit res";
                                  recvRes = true;
                                  VpmTransferExitRes& vpmres = static_cast<VpmTransferExitRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmTransferState,
                              [this](Message& msg) {
                                
                                  VpmTransferStateReq& reqMsg = static_cast<VpmTransferStateReq&>(msg);
                                  transferState = reqMsg.GetTransferState();
                                  Log_Debug(m_paraRef.log) << "UcmmProvider set kVpmTransferState ";
                                  UInt8 value = 0x00;

                                  switch (transferState) {
                                  case TransferStateType::kIdle:
                                      value = 0x00;
                                      break;
                                  case TransferStateType::kSyncing:
                                      value = 0x01;
                                      break;
                                  case TransferStateType::kTransferring:
                                      value = 0x02;
                                      break;
                                  case TransferStateType::kUpdating:
                                      value = 0x03;
                                      break;
                                  case TransferStateType::kCancelling:
                                      value = 0x04;
                                      break;
                                  default:
                                      value = 0x05;
                                      break;
                                  }

                                  otaclient::OtaPersistence::setTransStateFlag(m_paraRef.persistence, value);

                                  
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmDeleteTransfer,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmDeleteTransfer res";
                                  recvRes = true;
                                  VpmDeleteTransferRes& vpmres = static_cast<VpmDeleteTransferRes&>(msg);
                                  isErrorMsg = vpmres.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmSafetyConditions,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmSafetyConditions res";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmRequestedPackage,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmRequestedPackage res";
                                  recvRes = true;
                                  VpmRequestedPackageReq& vpmreq = static_cast<VpmRequestedPackageReq&>(msg);
                                  SwNameVersionType m_requestedPackage{};  
                                  if (requestedPackage1.empty()) {
                                      requestedPackage1 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  else if (requestedPackage2.empty()) {
                                      requestedPackage2 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  else {
                                      requestedPackage3 = vpmreq.GetRequestedPackage().Name;
                                  }
                                  m_requestedPackage = swNameVersionTypeConvert2AraCom(vpmreq.GetRequestedPackage());
                                  //xbxb ucmm provider need update the field "RequestedPackage"
                                  otaclient::OtaPersistence::setRequestedPackage(m_paraRef.persistence, m_requestedPackage.Name);

                                  Log_Debug(m_paraRef.log) << "UcmmProvider requested package: " << m_requestedPackage.Name;
                              });
        registerEventCallback(MsgId::kVsmSafetyState,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVsmSafetyState res";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmGetUpgradeResult,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmGetUpgradeResult res";
                                  VpmGetUpgradeResultRes& vpmres = static_cast<VpmGetUpgradeResultRes&>(msg);
                                  upgradeResults = vpmres.getResults();
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmActivate,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmActivate res";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmCancel,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmCancel res";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmRevert,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmRevert res";
                                  recvRes = true;
                                  isErrorMsg = msg.isError();
                                  errorCode = msg.getErrCode();
                              });
        registerEventCallback(MsgId::kVpmRollback,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmRollback res";
                                  recvRes = true;
                              });
        registerEventCallback(MsgId::kVpmGetCampaignHistory,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "UcmmProvider kVpmGetCampaignHistory res";
                                  recvRes = true;
                              });
//-----------------------------------------------------------------------------------------------------
// simulate ucmm requester call ucmm provider proxy, ucmm requester received 'event', 
// send this event to provider and provider calll ucmm func manager
        //add for ucmm provider proxy, kFuncTransferVehiclePackage
        registerEventCallback(MsgId::kFuncTransferVehiclePackage,
            [this](Message& msg) {
              Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy TransferVehiclePackage";

              std::uint64_t pkgsize = 731;

              auto msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(std::move(pkgsize));
              getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr));
                recvRes = true;
            });
        //add for ucmm provide proxy, kFuncTransferVehiclePackageData
        registerEventCallback(MsgId::kFuncTransferVehiclePackageData,
            [this](Message& msg) {
                  Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy VPK TransferData";
                  const TransferIdType id = {0x00};
                  const ByteVectorType data = {
                    0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
                    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
                    0x0A, 0x1B, 0x2C, 0x3D
                };
                  const std::uint64_t blockCounter = 0x01;

                  TransferIdType tid = id;
                  ByteVectorType blockdata = data;
                  std::uint64_t counter = blockCounter;
                  auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(blockdata), std::move(counter));
                  //Log_Trace(m_paraRef.log) << "sendEvent for TransferData " << sid;
                  getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr));
                  //sleep(1);
                  Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy VPK TransferExit";
                  auto msgPtr_2 = std::make_unique<VpmTransferExitReq>(std::move(tid));
                  getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr_2));

                  recvRes = true;

                });

        //add for ucmm provider proxykFuncTransferSoftwarePackageData
        registerEventCallback(MsgId::kFuncTransferSoftwarePackageData,
            [this](Message& msg) {
              Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy SW TransferStart";

                const SwNameType softwarePackageName = "app_1";
                SwNameType name = softwarePackageName;
                auto msgPtr = std::make_unique<VpmTransferStartReq>(std::move(name));

                getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr));

                //sleep(1);
                recvRes = true;
            });

            //kFuncTransferSoftwarePackageDataProxy
        registerEventCallback(MsgId::kFuncTransferSoftwarePackageDataProxy,
            [this](Message& msg) {
              Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy SW TransferData";
              const TransferIdType id = {0x00};
              const ByteVectorType data = {
                0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
                0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
                0x0A, 0x1B, 0x2C, 0x3D
                };
              const std::uint64_t blockCounter = 0x01;

              TransferIdType tid = id;
              ByteVectorType blockdata = data;
              std::uint64_t counter = blockCounter;
              auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(blockdata), std::move(counter));
              //Log_Trace(m_paraRef.log) << "sendEvent for TransferData " << sid;
              getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr));
              //sleep(1);
                recvRes = true;
            });        

            //kFuncTransferSoftwarePackageExitProxy
        //add for ucmm provider transferexit
        registerEventCallback(MsgId::kFuncTransferSoftwarePackageExitProxy,
            [this](Message& msg) {
              Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy SW TransferExit";
              const TransferIdType id = {0x01};
              TransferIdType tid = id;
              auto msgPtr_2 = std::make_unique<VpmTransferExitReq>(std::move(tid));
              getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr_2));

              recvRes = true;
            });

        //kFuncActiveProxy
        registerEventCallback(MsgId::kFuncActiveProxy,
            [this](Message& msg) {
              Log_Debug(m_paraRef.log) << " --------- UcmmProvider proxy SW Activate";
              const TransferIdType id = {0x01};
              TransferIdType tid = id;
              auto msgPtr_2 = std::make_unique<VpmActivateReq>();
              getEvent().sendEvent(EventId::EventFunctionManager_UCMM, std::move(msgPtr_2));

              recvRes = true;
            });
    //Thread(&UcmmProviderTester::UcmmProvidersocserver, this, std::chrono::steady_clock::now(), 3600).detach();
    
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
    //new thread for socket server of UCMM requester
    //void UcmmProvidersocserver(void);

private:
    ucmm::ComponentParameterRef& m_paraRef;
};


class UcmRequesterMgrTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmRequesterMgrTester>;
//"UCMMRequester"
//    UcmRequesterMgrTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    UcmRequesterMgrTester(ucmm::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr), "UCMRequester")
        , m_paraRef{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create UcmRequesterMgrTester";
        registerEventCallback(MsgId::kPmTransferStart,
                              [this](Message& msg) {
                                Log_Info(m_paraRef.log) << "----- UCM Req Mgr call UCM provider proxy TransferStart -----";

                                  // in real ucm requester mgr, will call ucm proxy TransferStart
                                  // in UT, will call 

                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferStartReqProxy>(String("UCM1"), 1023));

                                  recvRes = true;
                              });

        registerEventCallback(MsgId::kPmTransferData,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmTransferData";
                                Log_Info(m_paraRef.log) << "----- UCM Req Mgr call UCM provider proxy TransferData -----";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferDataProxy>(String("UCM1"), 1023));

                                  //UcmTransferDataReq* ucmTransferDataReq = dynamic_cast<UcmTransferDataReq*>(&msg);
                                  //auto& vec = ucmTransferDataReq->getData();
                                  //m_stream.write(reinterpret_cast<const char*>(vec.data()), vec.size());
                                  //if (app2.empty()) {
                                  //    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferDataRes>(String("UCM1")));
                                  //}
                                  //else {
                                  //    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferDataRes>(String("UCM2")));
                                  //}
                              });

        registerEventCallback(MsgId::kPmTransferExit,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmTransferExit";
                                Log_Info(m_paraRef.log) << "----- UCM Req Mgr call UCM provider proxy TransferExit -----";
                                const TransferIdType id = {0x00};
                                TransferIdType tid = id;
                                //auto msgPtr = std::make_unique<UcmTransferExitReq>();

                                //getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));          
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferExitReqProxy>(String("UCM1")));  
                                Log_Info(m_paraRef.log) << "----- UCM Req Mgr send UcmTransferExitReq to UCMM Func M -----";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCMM, std::make_unique<ucmm::UcmTransferExitReq>(String("UCM1"),std::move(tid)));  
                                
                                  recvRes = true;
                              });



        registerEventCallback(MsgId::kPmProcessSwPackage,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmProcessSwPackage";
                                /*
                                in reqProcessSwPackageSerial will:
                                1. get ucm id
                                2. call proxy->ProcessSwPackage(ucmreq->getId());
                                    in this proxy will
                                    2.1 this porxy shared by ucm provider: Future<OutputProcessSwPackage> UCMProvider::ProcessSwPackage(const TransferIdType input0)
                                    2.2 ucm provide will send UcmProcessSwPackageReq to UCM FM

                                3. get res 
                                4. send res to 
                                */
                               Log_Debug(m_paraRef.log) << "UCM requester manager call proxy to ucm provider";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmProcessSwPackageReqProxy>(String("UCM1"))); 


                                // sleep 3 seconds for UT to get progress and result
                                  Log_Debug(m_paraRef.log) << "UCM requester manager wait 1s ";
                                  sleep(1);
                                  Log_Debug(m_paraRef.log) << "UCM requester manager wait 1s ";
                                  sleep(1);
                                  Log_Debug(m_paraRef.log) << "UCM requester manager wait 1s ";
                                  sleep(1);
                                  Log_Debug(m_paraRef.log) << "UCM requester manager wait 3s send res to UCMM FM ";

                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCMM, std::make_unique<ucmm::UcmProcessSwPackageRes>(String("UCM1"))); 
                                  recvRes = true;
                              });
                            
        registerEventCallback(MsgId::kPmActivate,
                                [this](Message& msg) {
                                    Log_Debug(m_paraRef.log) << "kPmActivate";
                                    ucmm::UcmActivateReq* ucmreq = dynamic_cast<ucmm::UcmActivateReq*>(&msg);
                                    Log_Debug(m_paraRef.log) << "UCM requester manager call UcmActiveProxy";
                                    //call ucm provider proxy UcmActiveProxy
                                    getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmActiveProxy>(String("UCM1"))); 
                                    sleep(1);
                                    Log_Debug(m_paraRef.log) << "UCM requester manager wait 1s send active res to UCMM FM ";
                                    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCMM, std::make_unique<ucmm::UcmActivateRes>(String("UCM1"))); 
                                    recvRes = true;
                                });                              
#if 0
        registerEventCallback(MsgId::kPmRevertProcessedSwPackages,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmRevertProcessedSwPackages";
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
                                Log_Debug(m_paraRef.log) << "kPmRollback";
                                  UcmRollbackReq* ucmreq = dynamic_cast<UcmRollbackReq*>(&msg);
                                  Log_Debug(m_paraRef.log) << ucmreq->getUcmId();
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

        registerEventCallback(MsgId::kPmFinish,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmFinish";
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
                                  Log_Debug(m_paraRef.log) << "kPmGetHistory";
                                  getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
                                  recvRes = true;
                              });

        registerEventCallback(MsgId::kPmGetUpgradeResult,
                              [this](Message& msg) {
                                  Log_Debug(m_paraRef.log) << "kPmGetUpgradeResult";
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
    #endif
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
    ucmm::ComponentParameterRef& m_paraRef;
};




}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch

#endif