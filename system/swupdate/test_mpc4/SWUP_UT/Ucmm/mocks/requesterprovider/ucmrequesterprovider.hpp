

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

/// @file         tests/SWUP_UT/Ucmm/Mocks/requesterprovider/ucmrequesterprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCMREQUESTERPROVIDER_HPP
#define UCMREQUESTERPROVIDER_HPP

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
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/PkgFunctionManager/inc/functionmanager.hpp
#include "Ucm/Components/PkgFunctionManager/inc/functionmanager.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_fun.hpp
#include "Ucm/Common/message_fun.hpp"
#include "monkey.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_ucm.hpp
#include "Ucm/Common/message_ucm.hpp"

///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/datamgr.hpp
#include "Ucm/Components/PkgFunctionManager/inc/datamgr.hpp"
#include "persistence.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/componentParameterRef.hpp
#include "Ucm/Common/componentParameterRef.hpp"
#include "ucmpath.hpp"
#include "eventservice.hpp"


namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{

using namespace bosch::bsw::ucm;
//using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;


class UcmProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmProviderTester>;

    UcmProviderTester(ucm::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr), "UcmProvidTester")
        , m_paraRef{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create UcmProviderTester";
        registerEventCallback(MsgId::kPmTransferStartProxy,
                              [this](Message& msg) {
                                Log_Info(m_paraRef.log) << "----- UCM provider proxy TransferStart to UCM FucM -----";
                               getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmTransferStartReq>());
                               recvRes = true;
                              });
        registerEventCallback(MsgId::kPmTransferStart,
                                [this](Message& msg) {
                                  Log_Info(m_paraRef.log) << "----- UCM provider kPmTransferStart res -----";
                                  recvRes = true;
                                });

        registerEventCallback(MsgId::kFuncTransferSoftwarePackageDataProxy,
                                [this](Message& msg) {
                                Log_Info(m_paraRef.log) << "----- UCM provider proxy TransferData to UCM FucM -----";
      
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
                                auto msgPtr = std::make_unique<ucm::UcmTransferDataReq>(std::move(blockdata), std::move(counter));
                                getEvent().sendEvent(EventId::EventFunctionManager_UCM, std::move(msgPtr));


                                //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmTransferDataReq>());
                                recvRes = true;
                                });                                

        //kFuncTransferSoftwarePackageDataProxy
        registerEventCallback(MsgId::kPmTransferData,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "----- UCM provider kPmTransferData res -----";
                                recvRes = true;
                              });
        //kPmTransferExitProxy
        registerEventCallback(MsgId::kPmTransferExitProxy,
                              [this](Message& msg) {

                              Log_Info(m_paraRef.log) << "----- UCM provider proxy TransferExit to UCM FucM -----";
                              getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmTransferExitReq>());

                              recvRes = true;
          });      

        registerEventCallback(MsgId::kPmTransferExit,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "----- UCM provider kPmTransferExit res -----";

                                  recvRes = true;
                              });

        //kPmProcessSwPackageProxy
        registerEventCallback(MsgId::kPmProcessSwPackageProxy,
          [this](Message& msg) {

            Log_Info(m_paraRef.log) << "----- UCM provider proxy ProcessSwPackage to UCM FucM -----";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmProcessSwPackageReq>());
              recvRes = true;
          });

        //kPmAcitveProxy
        registerEventCallback(MsgId::kPmAcitveProxy,
          [this](Message& msg) {

            Log_Info(m_paraRef.log) << "----- UCM provider proxy kPmAcitveProxy to UCM FucM -----";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmActivateReq>());
              recvRes = true;
          });
        #if 0
        registerEventCallback(MsgId::kPmProcessSwPackage,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmProcessSwPackage";
                                  if (!processedApp1) {
                                      processedApp1 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<ucm::UcmProcessSwPackageRes> resMsg = std::make_unique<ucm::UcmProcessSwPackageRes>(String("UCM1"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::move(resMsg));
                                  }
                                  else {
                                      processedApp2 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<ucm::UcmProcessSwPackageRes> resMsg = std::make_unique<ucm::UcmProcessSwPackageRes>(String("UCM2"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::move(resMsg));
                                  }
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
    ucm::ComponentParameterRef& m_paraRef;
};








class DriveUpdaterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DriveUpdaterTester>;

    DriveUpdaterTester(ucm::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr), "DriveUpdateP")
        , m_paraRef{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create UcmProviderTester";
        registerEventCallback(MsgId::kFuncStartUpdating,
                              [this](Message& msg) {
                                Log_Info(m_paraRef.log) << "----- UCM Drive updater start update -----";

                                sleep(1);
                                Log_Info(m_paraRef.log) << "----- UCM Drive updater deploy success-----";

                                Log_Info(m_paraRef.log) << "----- UCM Drive set next boot chain succeed -----";
                                auto seqId = msg.getSeqId();
                                auto artifactType = ArtifactType::kMasterSoc;
                               getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::FuncStartUpdatingRes>(seqId,artifactType,true));
                               recvRes = true;
                              });
        registerEventCallback(MsgId::kFuncStartActivating,
                                [this](Message& msg) {
                                  Log_Info(m_paraRef.log) << "----- UCM Drive updater start activating -----";
                                  // need check deploy and boot chain update status here
                                  auto artifactType = ArtifactType::kMasterSoc;
                                  //std::unique_ptr<FuncStartActivatingRes> resMsg = std::make_unique<FuncStartActivatingRes>(rmsg->getArtifact().artifactType, ret);
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::FuncStartActivatingRes>(artifactType,true));
                                  recvRes = true;
                                });

        registerEventCallback(MsgId::kFuncStartFinishing,
                                [this](Message& msg) {
                                Log_Info(m_paraRef.log) << "----- UCM Drive updater start Finishing -----";
      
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
                                auto msgPtr = std::make_unique<ucm::UcmTransferDataReq>(std::move(blockdata), std::move(counter));
                                getEvent().sendEvent(EventId::EventFunctionManager_UCM, std::move(msgPtr));


                                //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmTransferDataReq>());
                                recvRes = true;
                                });                                
//kFuncStartActivating
#if 0
        //kFuncTransferSoftwarePackageDataProxy
        registerEventCallback(MsgId::kPmTransferData,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "----- UCM provider kPmTransferData res -----";
                                recvRes = true;
                              });
        //kPmTransferExitProxy
        registerEventCallback(MsgId::kPmTransferExitProxy,
                              [this](Message& msg) {

                              Log_Info(m_paraRef.log) << "----- UCM provider proxy TransferExit to UCM FucM -----";
                              getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmTransferExitReq>());

                              recvRes = true;
          });      

        registerEventCallback(MsgId::kPmTransferExit,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "----- UCM provider kPmTransferExit res -----";

                                  recvRes = true;
                              });

        //kPmProcessSwPackageProxy
        registerEventCallback(MsgId::kPmProcessSwPackageProxy,
          [this](Message& msg) {

            Log_Info(m_paraRef.log) << "----- UCM provider proxy ProcessSwPackage to UCM FucM -----";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::make_unique<ucm::UcmProcessSwPackageReq>());
              recvRes = true;
          });


        registerEventCallback(MsgId::kPmProcessSwPackage,
                              [this](Message& msg) {
                                Log_Debug(m_paraRef.log) << "kPmProcessSwPackage";
                                  if (!processedApp1) {
                                      processedApp1 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<ucm::UcmProcessSwPackageRes> resMsg = std::make_unique<ucm::UcmProcessSwPackageRes>(String("UCM1"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::move(resMsg));
                                  }
                                  else {
                                      processedApp2 = true;
                                      // sleep 3 seconds for UT to get progress and result
                                      sleep(3);
                                      std::unique_ptr<ucm::UcmProcessSwPackageRes> resMsg = std::make_unique<ucm::UcmProcessSwPackageRes>(String("UCM2"));
                                      getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager_UCM, std::move(resMsg));
                                  }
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
    ucm::ComponentParameterRef& m_paraRef;
};






}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch

#endif