#include "DiagOSMStateClient.h"
#include "DiagLog.h"
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
using Diag::DiagOSMStateClient;

DiagOSMStateClient::DiagOSMStateClient()
    : m_OSMState_Proxy{nullptr}
    , mVecOsmStateNotifiers()
{
    mVecOsmStateNotifiers.clear();
    std::ignore = findAndSubscribeToLcm();
}

void DiagOSMStateClient::receiveNotifyOsmStateData()
{
    const auto result = m_OSMState_Proxy->Notifier.GetNewSamples(
        [this](const ara::com::SamplePtr<const ara::sm::OsmStateType> l_samples)        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        {
            processOSMStateData(*l_samples);
        });
    if (!result.HasValue())
    {
        DIAG_LOG_I << "no data samples received";
    }
}

void DiagOSMStateClient::processOSMStateData(ara::sm::OsmStateType data)
{
    DIAG_LOG_I << "data.OsmStateType="<< static_cast<uint8_t>(data);
    switch (data)
    {
    case ara::sm::OsmStateType::kOsmPrepareShutdownEntered:
        {
            for(auto &cbk : mVecOsmStateNotifiers)
            {
                cbk(true);
            }
            DIAG_LOG_W << "DiagOSMStateClient kOsmPrepareShutdownEntered";
        }
        break;
    case ara::sm::OsmStateType::kOsmRunEntered:
        {
            for(auto &cbk : mVecOsmStateNotifiers)
            {
                cbk(false);
            }
            DIAG_LOG_I << "DiagOSMStateClient kOsmRunEntered";
        }
        break;
    default:
        {
            break;
        }
    }
}

bool DiagOSMStateClient::findAndSubscribeToLcm()
{
    DIAG_LOG_I << "enter findAndSubscribeToLcm";
    bool ret{false};
    if (nullptr == m_OSMState_Proxy)
    {
        const ara::com::InstanceIdentifier insId("1");
        const auto serviceHandlesResult = ara::sm::proxy::TriggerOut_OsmStateProxy::FindService(insId);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandle = serviceHandlesResult.Value();
            if (0 != serviceHandle.size())
            {
                m_OSMState_Proxy = std::make_unique<ara::sm::proxy::TriggerOut_OsmStateProxy>(serviceHandle[0U]);
                std::ignore = m_OSMState_Proxy->Notifier.Subscribe(1U);
                std::ignore = m_OSMState_Proxy->Notifier.SetReceiveHandler(static_cast<ara::com::EventReceiveHandler>(
                    std::bind(&DiagOSMStateClient::receiveNotifyOsmStateData, this)));
                ret = true;
                DIAG_LOG_I << "findAndSubscribeToLcm success";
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
        DIAG_LOG_I << "findAndSubscribeToLcm(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeToLcm";
    return ret;
}

bool DiagOSMStateClient::subscribeOsmState(DiagOSMStateNotify cbk)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{

    if(nullptr == cbk)
    {
        return false;
    }
    // in the future needs to check whether cbk exists in list
    mVecOsmStateNotifiers.push_back(cbk);
    return true;

}

void DiagOSMStateClient::unsubscribeOsmState() const
{
    if(nullptr != m_OSMState_Proxy)
    {
        m_OSMState_Proxy->Notifier.Unsubscribe();
        std::ignore = m_OSMState_Proxy->Notifier.UnsetReceiveHandler();
    }
}

DiagOSMStateClient& DiagOSMStateClient::getInstance()
{
    static DiagOSMStateClient sInstance;
    return sInstance;
}
