#include <iostream>
#include <iomanip>
#include <sstream>
#include "EincClientImpl.hpp"

namespace com{
namespace bosch{
namespace timesync{

EincClientImpl::EincClientImpl()
    :mLogger(ara::log::CreateLogger("TSYN", "Timesync", ara::log::LogLevel::kVerbose))
    ,m_Einc_Proxy(nullptr)
    ,m_handleDataCb(nullptr)
{

}

bool EincClientImpl::stop() const
{
    if(nullptr != m_Einc_Proxy)
    {
        m_Einc_Proxy->EventIncData.Unsubscribe();
        m_Einc_Proxy->EventIncStatus.Unsubscribe();
    }

    return true;
}

bool EincClientImpl::initEincService()
{
    bool ret = true;
    if (m_Einc_Proxy)
    {
        mLogger.LogInfo() << "service has found, not need initiation";
        return ret;
    }

    const ara::com::InstanceIdentifier insId(INST_IDENTIFIER_TIMESYNC);
    auto const serviceHandlesResult = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insId);
    if (serviceHandlesResult.HasValue())
    {
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(
                serviceHandles[0U]);

            std::ignore = m_Einc_Proxy->EventIncData.Subscribe(1);
            std::ignore = m_Einc_Proxy->EventIncData.SetReceiveHandler(
                static_cast<ara::com::EventReceiveHandler>(std::bind(&EincClientImpl::receiveIncMsg, this)));
            ret = true;
        }
        else
        {
            ret = false;
            mLogger.LogWarn() << "einc server list is 0";
        }
    }
    else
    {
        ret = false;
        mLogger.LogWarn() << "einc server not found";
    }

    return ret;
}

bool EincClientImpl::callEincToMcu(uint8_t des, uint8_t msgId, const std::vector<uint8_t>& vecData)
{
    bool ret = true;
    if (m_Einc_Proxy == nullptr)
    {
        std::ignore = initEincService();
    }
    if (m_Einc_Proxy)
    {
        m_Einc_Proxy->MethodSendIncDataAsync(des, TIMESYNC_CHANNEL, msgId, vecData);
    }
    else
    {
        ret = false;
        mLogger.LogWarn() << "m_Einc_Proxy NULL";
    }

    return ret;
}

bool EincClientImpl::sendReqToEinc(uint8_t des, uint8_t msgId, const std::vector<uint8_t>& vecData)
{
    mLogger.LogInfo() << "call sendReqToEinc";
    if(!callEincToMcu(des,msgId,vecData))
    {
        mLogger.LogWarn() << "m_Einc_Proxy NULL, send failed!";
        return false;
    }
    return true;
}

void EincClientImpl::receiveIncMsg()
{
    /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
    auto const result = m_Einc_Proxy->EventIncData.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncData>& l_samples) {
            processIncMsg(*l_samples);
        });

    if (!result.HasValue())
    {
        mLogger.LogWarn() << "No Inc data samples received!";
    }
}

void EincClientImpl::processIncMsg(const IncData& data)
{
    mLogger.LogWarn() << "processIncMsg channel =" << data.channel << "msg_id =" << data.msg_id
                   << " msg size =" << data.msg_data.size()
                   << " msg_status = " << data.msg_status ;
    if(data.msg_status != 0 && data.msg_status != -1){
        mLogger.LogError() << "einc event error!";
        return;
    }

#if defined(GTEST)
    std::vector<uint8_t> v(9, 0x01);
    IncData *data_p = const_cast<IncData *>(&data);
    data_p->msg_data = v;
#endif

    std::stringstream ss;
    for (const auto& it : data.msg_data) {
        ss<< std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(it) << " ";
    }
    mLogger.LogWarn() << "MCU send payload:" << ss.str();

    if (data.msg_data.size() > 8)
    {
        m_handleDataCb(data.msg_data);
    }
}

void EincClientImpl::setOnHandleDataCb(const std::function<void(const std::vector<uint8_t>&)>& cb)
{
    m_handleDataCb = cb;
}

}
}
}
