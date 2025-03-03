/* PRQA S 1-9999 EOF # test process, do not include any feature */
#include "Test.h"
#include <iostream>
#include "DiagUtilities.h"
#include "DiagType.h"
#include "DiagLog.h"

TestEvent::TestEvent()
    : m_SocEventData_Proxy(nullptr)
    , m_SocFidDataProxy(nullptr)
    , m_ShadowModeProxy(nullptr)
    , m_Einc_Proxy(nullptr)
{

    if (m_SocEventData_Proxy == nullptr)
    {
        ara::com::InstanceIdentifier l_instance("1");
        auto serviceHandlesResult = rb::diag::proxy::Svi_SocEventDataProxy::FindService(l_instance);
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size())
        {
            DIAG_LOG_I << "[Svi_SocEventDataProxy] Init():service found";
            m_SocEventData_Proxy = std::unique_ptr<rb::diag::proxy::Svi_SocEventDataProxy>(
                new rb::diag::proxy::Svi_SocEventDataProxy(serviceHandles[0]));
        }
        else
        {
            DIAG_LOG_I << "[Svi_SocEventDataProxy] Init():service list size is 0";
        }
    }

    if (m_SocFidDataProxy == nullptr)
    {
        ara::com::InstanceIdentifier l_instance1("1");
        auto serviceHandlesResult1 = rb::diag::proxy::Svi_SocFidDataProxy::FindService(l_instance1);
        auto serviceHandles1 = serviceHandlesResult1.Value();

        if (0 != serviceHandles1.size())
        {
            DIAG_LOG_I << "[m_SocFidDataProxy] Init():service found";
            m_SocFidDataProxy = std::unique_ptr<rb::diag::proxy::Svi_SocFidDataProxy>(
                new rb::diag::proxy::Svi_SocFidDataProxy(serviceHandles1[0]));

            m_SocFidDataProxy->ReactionIdList_Data.Subscribe(1);
            m_SocFidDataProxy->ReactionIdList_Data.SetReceiveHandler(
                static_cast<ara::com::EventReceiveHandler>([this](){receiveIncMsg();}));
        }
        else
        {
            DIAG_LOG_I << "[m_SocFidDataProxy] Init():service list size is 0";
        }
    }

    if(nullptr == m_ShadowModeProxy)
    {
        #ifdef VRTE_R2408
        ara::com::InstanceIdentifier l_instance_sdm("1");
        #else
        ara::com::InstanceIdentifier l_instance_sdm("shadowmode");
        #endif

        auto serviceHandlesResultsdm = shadow::mode::data::proxy::Svi_ShadowModeDataTransferProxy::FindService(l_instance_sdm);
        auto serviceHandlessdm = serviceHandlesResultsdm.Value();

        if(0 != serviceHandlessdm.size())
        {
            DIAG_LOG_I << "[m_ShadowModeProxy] init(): service found";
            m_ShadowModeProxy = std::make_unique<shadow::mode::data::proxy::Svi_ShadowModeDataTransferProxy>(serviceHandlessdm[0]);
        }
        else
        {
            DIAG_LOG_E << "[m_ShadowModeProxy] init(): service list size is 0";
        }
    }

    // DIAG_LOG_I(m_logger) << "[TestEvent] Sync method send 2,1";
    // auto rest1 = m_SocEventData_Proxy->reporteventstatusSync(2U,1U);

    // std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    // auto a = rest1.get();
    // DIAG_LOG_D(m_logger) << "[TestEvent] Sync method return " << a.status;

    // // uint8_t id = 0;
    // // while(id < 100)
    // // {
    // //     DIAG_LOG_I(m_logger) << "[TestEvent] Async method";
    // //     m_SocInc_Proxy->reporteventstatusAsync(1U,id);
    // //     std::this_thread::sleep_for(std::chrono::nanoseconds(10));
    // //     id++;
    // // }
}

TestEvent &TestEvent::getInstance()
{
    static TestEvent s_Instance;
    return s_Instance;
}

void TestEvent::receiveIncMsg()
{
    // DIAG_LOG_I(m_logger) << "enter receiveIncMsg";

    auto result = m_SocFidDataProxy->ReactionIdList_Data.GetNewSamples(
        [this](const ara::com::SamplePtr<ReactionIdListItem> l_samples) {
            (void) (l_samples);
            // log the inc data
            // DIAG_LOG_I(m_logger) << "Received Inc data : ";
            // DIAG_LOG_D(m_logger) << "received data from evm " << bin2hexstr(l_samples->REACTION_ID_STATUS, false);
            // DIAG_LOG_D(m_logger) << "received data from evm " << static_cast<int32_t>(l_samples->REACTION_ID_COM_STATUS);
            // DIAG_LOG_D(m_logger) << "received data from evm " << static_cast<uint8_t>(l_samples->REACTION_ID_ENABLE_CONDITON);
        });

    if (!result.HasValue())
    {
        DIAG_LOG_E << "No Inc data samples received!";
    }
}

void TestEvent::setFidSatetyEvent(uint8_t status)
{
    if (m_SocFidDataProxy != nullptr)
    {
        DIAG_LOG_I << "set fid safety status " << status;
        m_SocFidDataProxy->setEplStatus(static_cast<eplStatus_type>(status));
    }
}

void TestEvent::setEventStatus(uint16_t eventId, uint8_t eventStatus)
{
    uint16_t evtid = eventId;
    uint8_t evtStatus = eventStatus;
    DIAG_LOG_D << "eventid:" << evtid;
    DIAG_LOG_D << "eventStatus:" << evtStatus;
    m_SocEventData_Proxy->setEventStatus(static_cast<EventID_type>(evtid), static_cast<EventStatus_type>(evtStatus));
}

void TestEvent::setEventStatusVector(Vector_EventListItem& event_data)
{
    if(m_SocEventData_Proxy!=nullptr)
    {
        m_SocEventData_Proxy->setEventStatusVector(event_data);
        DIAG_LOG_D << "setEventStatusVector:" ;
    }
    DIAG_LOG_D << "setEventStatusVector:" ;
}

void TestEvent::checkItcMsgStatus(void)
{
    if(nullptr != m_ShadowModeProxy)
    {
        m_ShadowModeProxy->checkItcMsgStatus();
        DIAG_LOG_D << "checkItcMsgStatus";
    }

}

void TestEvent::setEventToMcu(uint16_t eventId, uint8_t eventStatus)
{
    uint16_t evtid = eventId;
    uint8_t evtStatus = eventStatus;
    std::vector<uint8_t> msg_data;
    msg_data.push_back(static_cast<uint8_t>((evtid >> 8) & 0xFFu));
    msg_data.push_back(static_cast<uint8_t>(evtid & 0xFFu));
    msg_data.push_back(static_cast<uint8_t>(evtStatus));
    
    if(findAndSubscribeToEinc())
    {
        m_Einc_Proxy->MethodSendIncDataAsync(MASTER_MCU, "FM", EVENT_STATUS_REPORT, msg_data);
    }

}

bool TestEvent::findAndSubscribeToEinc()
{
    DIAG_LOG_I << "enter findAndSubscribeToEinc.";
    bool ret{false};

    if (m_Einc_Proxy == nullptr)
    {
        ara::com::InstanceIdentifier insIden("106");
        // TODO will give true id
        auto serviceHandlesResult = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_Einc_Proxy = std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(
                    new com::bosch::wave3::einc::proxy::EincInterfaceProxy(serviceHandles[0U]));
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

    return ret;
}