/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagIncHandler.h"
#include "DiagLog.h"
#include "DiagUtilities.h"
#include "DiagType.h"
#include "Dispatcher.h"

namespace Diag
{
namespace MDiag
{

DiagIncHandler::DiagIncHandler(/* args */)
    : m_Einc_Proxy{nullptr}
    , m_incStatus{0}
    , m_promise{}
    , m_sendStatus{SendIncStatus::FAILURE}
{
    DIAG_LOG_I<< "DiagIncHandler Construct called.";
    std::ignore = init();
}

int32_t DiagIncHandler::init()
{
    std::ignore = findAndSubscribeToEinc();

    return 0;
}

void DiagIncHandler::stop()
{
    if(nullptr != m_Einc_Proxy)
    {
        m_Einc_Proxy->EventIncStatus.Unsubscribe();
        auto unsetHandler_ret = m_Einc_Proxy->EventIncStatus.UnsetReceiveHandler();
        if (unsetHandler_ret.HasValue() == false)
        {
            const auto error = unsetHandler_ret.Error();
            DIAG_LOG_E << "~DiagIncHandler() EventIncStatus UnsetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
        m_Einc_Proxy->EventIncData.Unsubscribe();
        unsetHandler_ret = m_Einc_Proxy->EventIncData.UnsetReceiveHandler();
        if (unsetHandler_ret.HasValue() == false)
        {
            const auto error = unsetHandler_ret.Error();
            DIAG_LOG_E << "~DiagIncHandler() EventIncData UnsetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
}

bool DiagIncHandler::findAndSubscribeToEinc()
{
    DIAG_LOG_I << "enter findAndSubscribeToEinc.";
    bool ret{false};

    if (m_Einc_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden(INST_IDENTIFIER_DIAGNOSTIC);
        // TODO will give true id
        const auto serviceHandlesResult =
            com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(serviceHandles[0U]);
                auto subscribe_ret = m_Einc_Proxy->EventIncData.Subscribe(1);
                if (subscribe_ret.HasValue() == false)
                {
                    const auto error = subscribe_ret.Error();
                    DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData Subscribe failed: " << error.Message() << " [" << error.SupportData() << "]";
                }
                auto setHandler_ret = m_Einc_Proxy->EventIncData.SetReceiveHandler(
                    static_cast<ara::com::EventReceiveHandler>(std::bind(&DiagIncHandler::receiveIncMsg, this)));
                if (setHandler_ret.HasValue() == false)
                {
                    const auto error = setHandler_ret.Error();
                    DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData SetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
                }

                subscribe_ret = m_Einc_Proxy->EventIncStatus.Subscribe(1);
                if (subscribe_ret.HasValue() == false)
                {
                    const auto error = subscribe_ret.Error();
                    DIAG_LOG_E << "findAndSubscribeToEinc() EventIncStatus Subscribe failed: " << error.Message() << " [" << error.SupportData() << "]";
                }
                setHandler_ret = m_Einc_Proxy->EventIncStatus.SetReceiveHandler(
                    static_cast<ara::com::EventReceiveHandler>(std::bind(&DiagIncHandler::receiveIncStatus, this)));
                if (setHandler_ret.HasValue() == false)
                {
                    const auto error = setHandler_ret.Error();
                    DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData SetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
                }

                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "einc server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "einc server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToEinc(): server has found, not need to find";
    }

    return ret;
}

void DiagIncHandler::receiveIncMsg()
{
    DIAG_LOG_I << "enter receiveIncMsg";

    const auto result = m_Einc_Proxy->EventIncData.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncData> l_samples) {        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
            // log the inc data
            DIAG_LOG_I << "Received Inc data";
            processIncMsg(*l_samples);
        });

    if (!result.HasValue())
    {
        DIAG_LOG_E << "No Inc data samples received!";
    }
}

void DiagIncHandler::receiveIncStatus()
{
    const auto result = m_Einc_Proxy->EventIncStatus.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncStatus> l_samples) {      /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
            // log the inc status
            DIAG_LOG_D << "Received Inc status : " << l_samples->inc_status;
        });

    if (!result.HasValue())
    {
        DIAG_LOG_E << "No Inc status samples received!";
    }
}

void DiagIncHandler::processIncMsg(const IncData& data)
{
    DIAG_LOG_I  << "enter processIncMsg";
    DIAG_LOG_D  << "origin : " << data.origin << ", channel : " << data.channel
                        << ", msg_status : " << data.msg_status << ", msg_id : " << data.msg_id
                        << ", msg size : " << data.msg_data.size();

    if(data.msg_status != 0 && data.msg_status != -1)
    {
        DIAG_LOG_E << "error msg_status : " << data.msg_status;
        return;
    }

    if(data.msg_data.size() == 0)
    {
        DIAG_LOG_E << "error msg_status : " << data.msg_data.size();
        return; 
    }

    switch (data.msg_id)
    {
        case READ_DID_RESPONSE:
        case WRITE_DID_RESPONSE:
        {
            const uint16_t id = static_cast<uint16_t>((static_cast<uint16_t>(data.msg_data[0]) << 8) | static_cast<uint16_t>(data.msg_data[1]));    /*PRQA S 3133 ++*/

            DIAG_LOG_D  << "Resp DID is : " << ara::log::HexFormat(id);
            if (data.msg_data.size() >= 2) {
                const std::vector<uint8_t> dt(data.msg_data.begin() + 2, data.msg_data.end());
                m_sendStatus.store(SendIncStatus::POSITIVE_RESP);
                handleResponseFromMcu(dt);
            } 
            else 
            {
                DIAG_LOG_E << "Invalid data: msg_data has insufficient size.";
            }
            break;
        }
        case ROUTINE_RESPONSE:
        {
            const uint8_t sub_func = data.msg_data[0];
            const uint16_t id = static_cast<uint16_t>((static_cast<uint16_t>(data.msg_data[1]) << 8) | static_cast<uint16_t>(data.msg_data[2]));    /*PRQA S 3133 ++*/

            DIAG_LOG_D  << "sub function: " << ara::log::HexFormat(sub_func) << "Resp RID is : " << ara::log::HexFormat(id);
            if (data.msg_data.size() >= 3) {
                const std::vector<uint8_t> dt(data.msg_data.begin() + 3, data.msg_data.end());
                m_sendStatus.store(SendIncStatus::POSITIVE_RESP);
                handleResponseFromMcu(dt);
            }
            else
            {
                DIAG_LOG_E << "Invalid data: msg_data has insufficient size.";
            }
            break;
        }
        case DIAG_RSID_ClearDiagnosticInfo:
        case DIAG_RSID_reportDTCByStatusMask:
        case DIAG_RSID_CommunicationCtrl:
        case DIAG_RSID_ControlDTCSetting:
        case RB_SEC_RESPONSE:
        {
            if (data.msg_data.size() > 0) {
                const std::vector<uint8_t> dt(data.msg_data.begin(), data.msg_data.end());
                m_sendStatus.store(SendIncStatus::POSITIVE_RESP);
                handleResponseFromMcu(dt);
            }
            else
            {
                DIAG_LOG_E << "Invalid data: msg_data has insufficient size.";
            }
            break;
        }
        case DIAG_NegativeResponse:
        {
            std::vector<uint8_t> dt = {};
            dt.push_back(DIAG_NegativeResponse);
            std::ignore = dt.insert(dt.cend(), data.msg_data.cbegin(), data.msg_data.cend());
            m_sendStatus.store(SendIncStatus::NEGATIVE_RESP);
            handleResponseFromMcu(dt);
            break;
        }
        case DIAG_SID_READ_DID_REQUEST:
        case DIAG_SID_WRITE_DID_REQUEST:
        {
            if (data.msg_data.size() >= 2) {
                uint8_t sid = data.msg_id;
                uint8_t subid = SSID_UNUSED;
                uint16_t id = static_cast<uint16_t>((static_cast<uint16_t>(data.msg_data[0]) << 8) | static_cast<uint16_t>(data.msg_data[1]));
                const std::vector<uint8_t> dt(data.msg_data.begin() + 2, data.msg_data.end());
                handleRequestFromMcu(sid, subid, id, dt);
            }
            else
            {
                DIAG_LOG_E << "Invalid data: msg_data has insufficient size.";
            }
            break;
        }
        case DIAG_SIDROUTINE_REQUEST:
        {
            if (data.msg_data.size() >= 3) {
                uint8_t sid = data.msg_id;
                uint8_t subid = data.msg_data[0];
                uint16_t id = static_cast<uint16_t>((static_cast<uint16_t>(data.msg_data[1]) << 8) | static_cast<uint16_t>(data.msg_data[2]));
                DIAG_LOG_D  << "DIAG_SIDROUTINE_REQUEST id is : " << subid;
                DIAG_LOG_D  << "DIAG_SIDROUTINE_REQUEST id is : " << id;

                const std::vector<uint8_t> dt(data.msg_data.begin() + 3, data.msg_data.end());
                handleRequestFromMcu(sid, subid, id, dt);
            }
            else
            {
                DIAG_LOG_E << "Invalid data: msg_data has insufficient size.";
            }
            break;
        }
        default:
        {
            break;
        }
    }

    DIAG_LOG_I << "exit processIncMsg";
}

DiagIncHandler& DiagIncHandler::getInstance()
{
    static DiagIncHandler s_Instance;
    return s_Instance;
}

SendIncStatus DiagIncHandler::sendIncMsg(uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, std::vector<uint8_t>& responseData, const string channel)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    // Add mutex to ensure the request sequence is correct.
    static std::mutex s_IncMutex;
    std::lock_guard<std::mutex> lockGuard(s_IncMutex); /*PRQA S 4117 # RB_DEVIATION_PJ-W3_qac_4117*/
    m_sendStatus.store(SendIncStatus::FAILURE);

    if(!findAndSubscribeToEinc())
    {
        DIAG_LOG_E << "findAndSubscribeToEinc is failed!";
    }
    else
    {
        if (0 == m_incStatus)
        {
            DIAG_LOG_I<< "send Inc Msg to Mcu"<< bin2hexstr(msg_data, true);
            m_Einc_Proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/

            m_promise = PromiseNoException<std::vector<uint8_t>>();

            ara::core::Future<std::vector<uint8_t>> inc_future = m_promise.get_future();

            std::vector<uint8_t> output;

            if(getFutureResult(output, std::move(inc_future), 20000)) /*PRQA S 3228 ++*/
            {
                // get value
                DIAG_LOG_I << "mcu response value";
                responseData.assign(output.begin(), output.end());
            }
            else
            {
                DIAG_LOG_E << "mcu response wait timeout";
                m_sendStatus.store(SendIncStatus::FAILURE);
            }
        }
        else
        {
            DIAG_LOG_E << "Inc error, inc_status = " << m_incStatus;
            m_sendStatus.store(SendIncStatus::FAILURE);
        }
    }

    return m_sendStatus;
}

void DiagIncHandler::handleResponseFromMcu(const std::vector<uint8_t>& data)
{
    DIAG_LOG_I<< "handle Response From Mcu"<< bin2hexstr(data, true);
    m_promise.set_value(data);
}

void DiagIncHandler::handleRequestFromMcu(uint8_t& sid, uint8_t& subid, uint16_t& id, const std::vector<uint8_t>& data)
{
    const auto messageID = std::make_tuple(sid, subid, id);
    const std::vector<uint8_t> vReq(data.begin(), data.end());
    std::vector<uint8_t> vResponse;
    std::vector<uint8_t> dt;
    dt.clear();
    
    if (T_factories.find(messageID) == T_factories.end())
    {
        DIAG_LOG_E << "MESSAGE-ID NOT FOUND" ;
        dt.push_back(DIAG_NegativeResponse);
        dt.push_back(sid);
        dt.push_back(0x22u);

        if(m_Einc_Proxy != nullptr)
        {
            m_Einc_Proxy->MethodSendIncDataAsync(MASTER_MCU, CHAN_NAME_DIAGNOSTIC, DIAG_NegativeResponse, dt); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
        }
        else
        {
            DIAG_LOG_E <<"m_Einc_Proxy is nullptr";
        }
    }
    else
    {
        if (T_factories[messageID] == nullptr)
        {
            DIAG_LOG_E << "factory not found";
        }

        const auto simpleInstance = T_factories[messageID]->createInstance();

        if (simpleInstance == nullptr)
        {
            DIAG_LOG_E << "object instantiation failed";
        }
        else
        {
            simpleInstance->setMessageId(messageID);// set msg id to dispacther
            const auto ret = simpleInstance->IMessageIdHandler(vReq,vResponse);
            
            DIAG_LOG_I << "IMessageIdHandler" << ret;

            if(ret == 0)
            {   
                switch (sid)
                {
                case DIAG_SID_READ_DID_REQUEST:
                case DIAG_SID_WRITE_DID_REQUEST:
                {
                    dt.push_back(static_cast<uint8_t>((id >> 8) & 0xFFu));
                    dt.push_back(static_cast<uint8_t>(id & 0xFFu));
                    std::ignore = dt.insert(dt.cend(),vResponse.cbegin(),vResponse.cend());
                }
                break;
                case DIAG_SIDROUTINE_REQUEST:
                {
                    dt.push_back(static_cast<uint8_t>(subid & 0xFFu));
                    dt.push_back(static_cast<uint8_t>((id >> 8) & 0xFFu));
                    dt.push_back(static_cast<uint8_t>(id & 0xFFu));
                    std::ignore = dt.insert(dt.cend(),vResponse.cbegin(),vResponse.cend());
                }
                break;
                default:
                {
                   break;
                }
                }

                DIAG_LOG_I <<"response data" << bin2hexstr(dt, true);
                if(m_Einc_Proxy != nullptr)
                {
                    DIAG_LOG_I << "MethodSendIncDataAsync success";
                    m_Einc_Proxy->MethodSendIncDataAsync(MASTER_MCU, CHAN_NAME_DIAGNOSTIC, static_cast<uint8_t>(sid + 0x40u), std::move(dt)); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
                }
                else
                {
                    DIAG_LOG_E <<"m_Einc_Proxy is nullptr";
                }
            }
            else
            {
                dt.push_back(DIAG_NegativeResponse);
                dt.push_back(sid);
                dt.push_back(0x22u);
  
                if(m_Einc_Proxy != nullptr)
                {
                    m_Einc_Proxy->MethodSendIncDataAsync(MASTER_MCU, CHAN_NAME_DIAGNOSTIC, DIAG_NegativeResponse, dt); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
                }
                else
                {
                    DIAG_LOG_E <<"m_Einc_Proxy is nullptr";
                }
                DIAG_LOG_E << "IMessageIdHandler failed";
            }
        }

    }
 
}

}   // end of namespace MDiag
}   // end of namespace Diag
