/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "variantIncHandler.h"

variantIncHandler::variantIncHandler()
    : m_logger(ara::log::CreateLogger("VAR", "Variant Inc", ara::log::LogLevel::kVerbose))
    , m_Einc_Proxy(nullptr)
    , m_incStatus(0)
    , m_cbk_v()
{
    m_logger.LogInfo() << "VariantIncHandler Construct called.";

    std::ignore = init();
}

int32_t variantIncHandler::init()
{
    std::ignore = findAndSubscribeToEinc();
    return 0;
}
/*PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
bool variantIncHandler::findAndSubscribeToEinc()
{
    m_logger.LogInfo() << "enter findAndSubscribeToEinc.";
    bool ret{false};
    if (m_Einc_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden(wave3::einc::INST_IDENTIFIER_SYSTEM_INFO);
        // TODO will give true id
        const auto serviceHandlesResult = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(serviceHandles[0U]);

                //m_Einc_Proxy->EventIncData.Subscribe(1);
                //m_Einc_Proxy->EventIncData.SetReceiveHandler(
                //static_cast<ara::com::EventReceiveHandler>(std::bind(&variantIncHandler::receiveIncMsg, this)));
                std::ignore = m_Einc_Proxy->EventIncData.Subscribe(5);
                std::ignore = m_Einc_Proxy->EventIncData.SetReceiveHandler([this]() { variantIncHandler::receiveIncMsg(); }); /*PRQA S 3881 EOF*/

                //m_Einc_Proxy->EventIncData.Subscribe(1);
                //m_Einc_Proxy->EventIncData.SetReceiveHandler(
                //static_cast<ara::com::EventReceiveHandler>(std::bind(&variantIncHandler::receiveIncStatus, this)));
                std::ignore = m_Einc_Proxy->EventIncStatus.Subscribe(5);
                std::ignore = m_Einc_Proxy->EventIncStatus.SetReceiveHandler([this]() { variantIncHandler::receiveIncStatus(); });

                const ara::com::SubscriptionState subscriptionState = m_Einc_Proxy->EventIncData.GetSubscriptionState();
                if(subscriptionState == ara::com::SubscriptionState::kNotSubscribed) {
                    m_logger.LogInfo() << "service found substate: 'kNotSubscribed'";
                } else if (subscriptionState == ara::com::SubscriptionState::kSubscriptionPending) {
                    m_logger.LogInfo() << "service found substate: 'kSubscriptionPending'";
                } else {
                    m_logger.LogInfo() << "service(TriggerInOut_SocComRequest) found substate: 'kSubscribed'";
                }

                ret = true;
            }
            else
            {
                ret = false;
                m_logger.LogInfo() << "einc server list is 0";
            }
        }
        else
        {
            ret = false;
            m_logger.LogInfo() << "einc server not found";
        }
    }

    return ret;
}
/*PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009*/
void variantIncHandler::receiveIncMsg()
{
    const auto result = m_Einc_Proxy->EventIncData.GetNewSamples([this](const ara::com::SamplePtr<const IncData> l_samples) {
        // log the inc data
        m_logger.LogInfo() << "Received Inc data : ";
        processIncMsg(*l_samples);
    });

    if (!result.HasValue())
    {
        m_logger.LogError() << "No Inc data samples received!";
    }
}

void variantIncHandler::receiveIncStatus()
{
    const auto result = m_Einc_Proxy->EventIncStatus.GetNewSamples([this](const ara::com::SamplePtr<const IncStatus> l_samples) {
        // log the inc status
        m_logger.LogDebug() << "Received Inc status : " << l_samples->inc_status;
    });

    if (!result.HasValue())
    {
        m_logger.LogError() << "No Inc status samples received!";
    }
}

void variantIncHandler::processIncMsg(IncData data)
{
    m_logger.LogInfo() << "enter processIncMsg";
    m_logger.LogDebug() << "origin : " << data.origin << ", channel : " << data.channel
                       << ", msg_status : " << data.msg_status << ", msg_id : " << data.msg_id
                        << ", msg size : " << data.msg_data.size();
    //  msg status:
    //  0: NO ERROR
    // -1: EINC COUNTER ERROR
    // -2: E2E CRC ERROR
    // -3: EINC LINK ERROR
    // -4: EINC SEND/REC ERROR
    // -5: SYSTEM ERROR
    if(data.msg_status != 0 && data.msg_status != -1)
    {
        m_logger.LogError() << "error from einc, status: " << data.msg_status;
        return;
    }
    for(auto& i: m_cbk_v)
    {
        i(data);
    }
    m_logger.LogInfo() << "exit processIncMsg";
}

variantIncHandler& variantIncHandler::getInstance()
{
    static variantIncHandler s_Instance;  /* PRQA S 2328 EOF #RB_DEVIATION_PJ-W3_qacpp_2328 */
    return s_Instance;
}

bool variantIncHandler::sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, const std::string& channel)
{
    bool ret{false};

    if (0 == m_incStatus && m_Einc_Proxy != nullptr)
    {
        if (async)
        {
            m_logger.LogInfo() << "send inc msg Async";
            m_Einc_Proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data);
            ret = true;
        }
        else
        {
            m_logger.LogInfo() << "send inc msg Sync";
            auto result = m_Einc_Proxy->MethodSendIncDataSync(dest, channel, msg_id, msg_data);
            const auto output = result.get(); /*PRQA S 0469 EOF*/
            if (output.res == 0)
            {
                ret = true;
            }
            else
            {
                m_logger.LogError() << "Inc send sync failed , res = " << output.res;
            }
        }
    }
    else
    {
        m_logger.LogError() << "Inc error, inc_status = " << m_incStatus;
        ret = false;
    }

    return ret;
}
void variantIncHandler::registDataCallback(const eincDataCallback_t& cbk)
{
    m_cbk_v.push_back(cbk);
}
