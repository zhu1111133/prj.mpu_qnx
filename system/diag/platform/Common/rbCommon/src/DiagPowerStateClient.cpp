#include "DiagPowerStateClient.h"
#include "DiagLog.h"
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
namespace diag {
namespace rbcommon {
namespace proxy {

std::unique_ptr<ara::sm::proxy::TriggerOut_Power_StateProxy> DiagPowerStateClient::m_PowerState_Proxy = nullptr;

DiagPowerStateClient::DiagPowerStateClient()
    : mVecPowerStateNotifiers()
{
    mVecPowerStateNotifiers.clear();
    std::ignore = findAndSubscribeToPowerState();      // observer needs to find service at construction
}

DiagPowerStateClient::~DiagPowerStateClient()
{
    if (m_PowerState_Proxy != nullptr)
    {
        m_PowerState_Proxy = nullptr;
    }
}

void DiagPowerStateClient::receiveNotifyPowerStateData()
{
    const auto result = m_PowerState_Proxy->Notifier.GetNewSamples(
        [this](const ara::com::SamplePtr<const ara::sm::PowerStateType> l_samples)        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        {
            processPowerStateData(*l_samples);
        });
    if (!result.HasValue())
    {
        DIAG_LOG_I << "no data samples received";
    }
}

void DiagPowerStateClient::processPowerStateData(ara::sm::PowerStateType state)
{
    DIAG_LOG_W << "PowerStateType="<< static_cast<uint8_t>(state);
    for(auto &cbk : mVecPowerStateNotifiers)
    {
        cbk(state);
    }
    DIAG_LOG_W << "DiagPowerStateClient notify complete";
}

bool DiagPowerStateClient::findAndSubscribeToPowerState()
{
    DIAG_LOG_I << "enter findAndSubscribeToPowerState";
    bool ret{false};
    if (nullptr == m_PowerState_Proxy)
    {
        const ara::com::InstanceIdentifier insId("1");
        const auto serviceHandlesResult = ara::sm::proxy::TriggerOut_Power_StateProxy::FindService(insId);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandle = serviceHandlesResult.Value();
            if (0 != serviceHandle.size())
            {
                m_PowerState_Proxy = std::make_unique<ara::sm::proxy::TriggerOut_Power_StateProxy>(serviceHandle[0U]);
                std::ignore = m_PowerState_Proxy->Notifier.Subscribe(1U);
                std::ignore = m_PowerState_Proxy->Notifier.SetReceiveHandler(static_cast<ara::com::EventReceiveHandler>(
                    std::bind(&DiagPowerStateClient::receiveNotifyPowerStateData, this)));
                ret = true;
                DIAG_LOG_I << "findAndSubscribeToPowerState success";
            }
            else
            {
                ret = false;
                DIAG_LOG_W << "service list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_W << "service not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToPowerState(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeToPowerState";
    return ret;
}

bool DiagPowerStateClient::subscribePowerState(DiagPowerStateNotify cbk)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    if(nullptr == cbk)
    {
        return false;
    }
    // in the future needs to check whether cbk exists in list
    mVecPowerStateNotifiers.push_back(cbk);
    DIAG_LOG_I << "subscribePowerState() cbk register successful";
    return true;
}

void DiagPowerStateClient::unsubscribePowerStateService() const
{
    if(nullptr != m_PowerState_Proxy)
    {
        m_PowerState_Proxy->Notifier.Unsubscribe();
        std::ignore = m_PowerState_Proxy->Notifier.UnsetReceiveHandler();
    }
}

DiagPowerStateClient& DiagPowerStateClient::getInstance()
{
    static DiagPowerStateClient sInstance;
    return sInstance;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
