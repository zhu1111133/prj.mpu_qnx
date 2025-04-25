/* PRQA S 4631 EOF #RB_DEVIATION_PJ-W3_qac_4631*/
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
#include "rbDiag.h"
#include "Dispatcher.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "DiagLCMClient.h"

namespace Diag
{
namespace MDiag
{

using diag::rbcommon::proxy::DiagLCMClient;

DiagServer* DiagServer::mDiagServicePtr = nullptr;

DiagServer::DiagServer(const ara::core::InstanceSpecifier& didSpecifier, 
                   const ara::core::InstanceSpecifier& ridSpecifer,
                   const ara::core::InstanceSpecifier& valSpecifer, 
                   const ara::core::InstanceSpecifier& udsSpecifer)
    : ara::diag::GenericDataIdentifier{didSpecifier}
    , ara::diag::GenericRoutine{ridSpecifer}
    , ara::diag::ServiceValidation{valSpecifer}
    , ara::diag::GenericUDSService{udsSpecifer}
    , invoked_28{false}
    , invoked_85{false}
{

}
DiagServer::~DiagServer()
{
    if(mDiagServicePtr != nullptr)
    {
        delete mDiagServicePtr; //PRQA S 1521 #RB_DEVIATION_PJ-W3_rcma_1521
    }

}
DiagServer* DiagServer::createInstance()
{
    if(nullptr == mDiagServicePtr)
    {
        mDiagServicePtr = new DiagServer(ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/rbDiag/PP_DIAG_DID"),
                                       ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/rbDiag/PP_DIAG_RID"),
                                       ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/rbDiag/PP_ServiceValidation"),
                                       ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/rbDiag/PP_UdsService"));
    }
    return mDiagServicePtr;
}

DiagServer* DiagServer::getInstance()
{
    return mDiagServicePtr;
}

void DiagServer::start()
{
    DIAG_LOG_I << "enter DiagServer::start()";
    if(nullptr != mDiagServicePtr)
    {
        std::ignore = mDiagServicePtr->ara::diag::GenericDataIdentifier::Offer();
        std::ignore = mDiagServicePtr->ara::diag::GenericRoutine::Offer();
        std::ignore = mDiagServicePtr->ara::diag::ServiceValidation::Offer();
        std::ignore = mDiagServicePtr->ara::diag::GenericUDSService::Offer();
        mDiagServicePtr->subscribeSessionNotifier();
    }
    else
    {
        DIAG_LOG_E << "start unexpect failed !";
    }
}

void DiagServer::stop()
{
    if(nullptr != mDiagServicePtr)
    {
        mDiagServicePtr->ara::diag::GenericDataIdentifier::StopOffer();
        mDiagServicePtr->ara::diag::GenericRoutine::StopOffer();
        mDiagServicePtr->ara::diag::ServiceValidation::StopOffer();
        mDiagServicePtr->ara::diag::GenericUDSService::StopOffer();
        DiagLCMClient::getInstance().unsubscribeSysMode();
    }
    else
    {
        DIAG_LOG_E <<"stop unexpect failed !";
    }

}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
DiagServer::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    DIAG_LOG_I << "Read() read did:" << ara::log::HexFormat(dataIdentifier);
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    uint8_t sid  = DIAG_SID_READ_DID_REQUEST;
    uint8_t ssid = SSID_UNUSED;
    uint16_t id = dataIdentifier;
    
    const auto messageID = std::make_tuple(sid, ssid, id);

    std::vector<uint8_t> vReq = {};
    std::vector<uint8_t> vResponse = {};

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        if(vResponse.empty())
        {
            DIAG_LOG_E << "vResponse size is 0";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            operationOutput.responseData.assign(vResponse.begin(), vResponse.end());
            promise.set_value(operationOutput);
        }
    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }

    return promise.get_future();
}

ara::core::Future<void>
DiagServer::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData,                /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                          const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)      /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    DIAG_LOG_I << "Write() Write did:" << ara::log::HexFormat(dataIdentifier);
    ara::core::Promise<void> promise;
    uint8_t sid  = DIAG_SID_WRITE_DID_REQUEST;
    uint8_t ssid = SSID_UNUSED;
    uint16_t id = dataIdentifier;
    
    const auto messageID = std::make_tuple(sid, ssid, id);

    std::vector<uint8_t> vReq(requestData.begin(), requestData.end());
    std::vector<uint8_t> vResponse;

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        DIAG_LOG_E << "vProcessMessage Successful";
        promise.set_value();
    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagServer::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,                 /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                          const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    DIAG_LOG_I << "Start() rid is " << ara::log::HexFormat(routineId);

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
    // Response data of positive respone message
    ara::diag::GenericRoutine::OperationOutput operationOutput{};

    uint8_t sid  = DIAG_SIDROUTINE_REQUEST;
    uint8_t ssid = SSID_ROUTINE_SUB_START;
    uint16_t id = routineId;
    
    const auto messageID = std::make_tuple(sid, ssid, id);

    std::vector<uint8_t> vReq(requestData.begin(),requestData.end());
    std::vector<uint8_t> vResponse = {};

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        operationOutput.responseData.assign(vResponse.begin(), vResponse.end());
        promise.set_value(operationOutput);

    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }

    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagServer::Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,                 /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                      const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    DIAG_LOG_I << "Stop() rid is " << ara::log::HexFormat(routineId);

    std::ignore = requestData;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
    // Response data of positive respone message
    ara::diag::GenericRoutine::OperationOutput operationOutput{};

    uint8_t sid  = DIAG_SIDROUTINE_REQUEST;
    uint8_t ssid = SSID_ROUTINE_SUB_STOP;
    uint16_t id = routineId;
    
    const auto messageID = std::make_tuple(sid, ssid, id);

    std::vector<uint8_t> vReq(requestData.begin(),requestData.end());
    std::vector<uint8_t> vResponse = {};

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        operationOutput.responseData.assign(vResponse.begin(), vResponse.end());
        promise.set_value(operationOutput);
    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }
    
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagServer::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,                /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                                   const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    DIAG_LOG_I << "RequestResults() rid is " << ara::log::HexFormat(routineId);

    std::ignore = requestData;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
    // Response data of positive respone message
    ara::diag::GenericRoutine::OperationOutput operationOutput{};
    uint8_t sid  = DIAG_SIDROUTINE_REQUEST;
    uint8_t ssid = SSID_ROUTINE_SUB_RESULT;
    uint16_t id = routineId;
    
    const auto messageID = std::make_tuple(sid, ssid, id);

    std::vector<uint8_t> vReq(requestData.begin(),requestData.end());
    std::vector<uint8_t> vResponse = {};

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        operationOutput.responseData.assign(vResponse.begin(), vResponse.end());
        promise.set_value(operationOutput);
    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }

    return promise.get_future();
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput>
DiagServer::HandleMessage(std::uint8_t sid,
                              ara::core::Span<const std::uint8_t> requestData,      /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                              const ara::diag::MetaInfo& metaInfo,
                              ara::diag::CancellationHandler cancellationHandler)   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    DIAG_LOG_I << "message received sid = " << ara::log::HexFormat(sid);

    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;
    // Response data of positive respone message
    ara::diag::GenericUDSService::OperationOutput operationOutput{};
    uint8_t vsid  = sid;
    uint8_t ssid = SSID_UNUSED;
    uint16_t id = DID_UNUSED;

    if(DIAG_SID_CommunicationCtrl == sid)
    {
        invoked_28.store(true); // request 0x28 service
    }
    
    if(DIAG_SID_ControlDTCSetting == sid)
    {
        invoked_85.store(true);// request 0x85 service
    }
    
    const auto messageID = std::make_tuple(vsid, ssid, id);

    std::vector<uint8_t> vReq(requestData.begin(),requestData.end());
    if (vsid != DIAG_SID_ClearDiagnosticInfo)
    {
        // if sid has sub-function, then set SPRMIB to FALSE
        vReq[0] = static_cast<uint8_t>(vReq[0] & 0x7fu);
    }

    std::vector<uint8_t> vResponse = {};
    vResponse.clear();

    const auto ret = vProcessMessage(messageID,vReq,vResponse);

    DIAG_LOG_I << "vProcessMessage ret" << ret;
    if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
    {
        if (vResponse.empty())
        {
            DIAG_LOG_E<< "HandleMessage() get value size is 0";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            if(0x7f == vResponse[0])
            {
                DIAG_LOG_E << "HandleMessage() receive negative resp from mcu" << bin2hexstr(vResponse, true);
                promise.SetError(static_cast<ara::diag::DiagUdsNrcErrc>(vResponse[2]));
            }
            else
            {
                DIAG_LOG_E << "HandleMessage() receive resp from mcu" << bin2hexstr(vResponse, true);
                if(sid == DIAG_SID_ClearDiagnosticInfo)// 14 service Resp Process
                {
                    operationOutput.responseData.assign(vResponse.begin() + 1, vResponse.end());
                    promise.set_value(operationOutput);
                }
                else
                {
                    operationOutput.responseData.assign(vResponse.begin(), vResponse.end());
                    promise.set_value(operationOutput);
                }
            }
        }
    }
    else
    {
        if(ret == static_cast<int32_t>(eDiaResult::DIA_FAILED))
        {
            DIAG_LOG_E << "vProcessMessage failed";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else
        {
            DIAG_LOG_E << "Out of range";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange); 
        }
    }
  
    DIAG_LOG_I << "exit HandleMessage";
    return promise.get_future();
}


ara::core::Future<void> DiagServer::Validate(ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo)   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qacpp_2009*/
{
    std::ignore = metaInfo;
    ara::core::Promise<void, ara::core::ErrorCode> promise;

    if ((0x3E != requestData[0])&&(0x36 != requestData[0]))
    {
        const std::vector<uint8_t> request(requestData.begin(), requestData.end());
        DIAG_LOG_W << "Validate() requestData is " << bin2hexstr(request, true);

        // check pre condition of required diag req
        uint8_t vsid  = requestData[0];
        uint8_t ssid = static_cast<uint8_t>(requestData[1]&0x7f);
        uint16_t id = DID_UNUSED;
        const auto msgId = std::make_tuple(vsid, ssid, id);

        bool checkReuslt = false;
        if (0 == conditionCheckFactories.count(msgId))
        {
            checkReuslt = true;
        }
        else
        {
            if (conditionCheckFactories[msgId] == nullptr)
            {
                DIAG_LOG_E << "factory not found";
            }
            else
            {
                const auto simpleInstance = conditionCheckFactories[msgId]->createInstance();

                if (simpleInstance == nullptr)
                {
                    DIAG_LOG_E << "object instantiation failed";
                }
                else
                {
                    simpleInstance->setMessageId(msgId);// set msg id to dispatcher
                    const std::vector<uint8_t> req = {};
                    std::vector<uint8_t> response = {};
                    const auto msgret = simpleInstance->IMessageIdHandler(req,response);
                    if(msgret == 0)
                    {
                        checkReuslt = true;
                    }
                    else
                    {
                        DIAG_LOG_E << "Condition check failed: "<< bin2hexstr(response, true);
                    }
                }
            }
        }
        if (checkReuslt)
        {
            promise.set_value();
        }
        else
        {
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
    }
    else
    {
        promise.set_value();
    }

    return promise.get_future();
}

ara::core::Future<void> DiagServer::Confirmation(ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo)
{
    std::ignore = metaInfo;
    DIAG_LOG_I << "enter Confirmation() status is " << static_cast<uint8_t>(status);

    ara::core::Promise<void, ara::core::ErrorCode> promise;
    DiagLCMClient::getInstance().DiagActiveRequest();
    promise.set_value();
    return promise.get_future();
}

int32_t DiagServer::vProcessMessage(const std::tuple<uint8_t, uint8_t, uint16_t>& msgId, std::vector<uint8_t>& req, std::vector<uint8_t>& response) //PRQA S 4283 #RB_DEVIATION_PJ-W3_qacpp_4283
{
    int32_t ret = static_cast<int32_t>(eDiaResult::DIA_FAILED);

    if (0 == T_factories.count(msgId))
    {
        DIAG_LOG_E << "MESSAGE-ID NOT FOUND";
        ret = static_cast<int32_t>(eDiaResult::DIA_INVALID);
    }
    else
    {
        if (T_factories[msgId] == nullptr)
        {
            DIAG_LOG_I << "factory not found";
            ret = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
        else
        {
            const auto simpleInstance = T_factories[msgId]->createInstance();

            if (simpleInstance == nullptr)
            {
                DIAG_LOG_E << "object instantiation failed";
                ret = static_cast<int32_t>(eDiaResult::DIA_FAILED);
            }
            else
            {
                simpleInstance->setMessageId(msgId);// set msg id to dispacther

                const auto msgret = simpleInstance->IMessageIdHandler(req,response);

                if(msgret == 0)
                {
                    ret = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
                    DIAG_LOG_I << "IMessageIdHandler ret" << bin2hexstr(response, true);
                }
                else
                {
                    DIAG_LOG_E << "IMessageIdHandler failed"<< bin2hexstr(response, true);
                    ret = static_cast<int32_t>(eDiaResult::DIA_FAILED);
                }
            }
        }
    }
    return ret;
}

void DiagServer::subscribeSessionNotifier()      /*PRQA S 4211 # RB_DEVIATION_PJ-W3_qac_4211*/
{
    // register 10 xx notifier to doip stack
    std::function<void(ara::diag::SessionControlType)> session_notifier = std::bind(&DiagServer::sessionChangedNotifier, this, std::placeholders::_1);
    auto conversations = ara::diag::Conversation::GetAllConversations();
    if (!conversations.empty())
    {
        const auto setSessionNotiRet = conversations[0].get().SetDiagnosticSessionNotifier(std::move(session_notifier));
        if (setSessionNotiRet.HasValue() == false)
        {
            const ara::core::ErrorCode error = setSessionNotiRet.Error();
            DIAG_LOG_E << "bringUpServices() SetDiagnosticSessionNotifier failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
    else
    {
        DIAG_LOG_I << "There are no conversations when initialized";
    }
}

void DiagServer::sessionChangedNotifier(ara::diag::SessionControlType type)
{
    DIAG_LOG_I << "sessionChanged to " << ara::log::HexFormat(static_cast<uint8_t>(type));

    if (ara::diag::SessionControlType::kDefaultSession == type)
    {
        if (invoked_28.load())
        {
            // send 28 00 03 if 28 req is processed before
            DIAG_LOG_I << "sessionChangedNotifier() send 28 request to master MCU";
            invoked_28.store(false);
            uint8_t vsid  = 0x28u;
            uint8_t ssid = SSID_UNUSED;
            uint16_t id = DID_UNUSED;
            std::vector<uint8_t> vReq28 = {0x00, 0x03};
            std::vector<uint8_t> vResponse28;
            const auto message28ID = std::make_tuple(vsid, ssid, id);
            
            const auto ret = vProcessMessage(message28ID,vReq28,vResponse28);

            if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
            {
                DIAG_LOG_E << "vProcessMessage Success"; 
            }
            else
            {
                DIAG_LOG_E << "vProcessMessage failed";
            }
        }

        if (invoked_85.load())
        {
            // send 85 01 if 85 req is processed before
            DIAG_LOG_I << "sessionChangedNotifier() send 85 request to master MCU";
            invoked_85.store(false);
            uint8_t vsid  = 0x85u;
            uint8_t ssid = SSID_UNUSED;
            uint16_t id = DID_UNUSED;
            std::vector<uint8_t> vReq85 = {0x01};
            std::vector<uint8_t> vResponse85;
            const auto message85ID = std::make_tuple(vsid, ssid, id);
            
            const auto ret = vProcessMessage(message85ID,vReq85,vResponse85);

            if(ret == static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
            {
                DIAG_LOG_E << "vProcessMessage Success"; 
            }
            else
            {
                DIAG_LOG_E << "vProcessMessage failed";
            }

        }
    }
}

}   // end of namespace MDiag
}   // end of namespace Diag
