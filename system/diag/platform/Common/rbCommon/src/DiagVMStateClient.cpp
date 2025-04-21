#include "DiagVMStateClient.h"
#include "DiagLog.h"
#include <stdint.h>
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
using Diag::DiagVMStateClient;

DiagVMStateClient::DiagVMStateClient(const std::string& appName)
    : mVMSType{ara::sm::VMStateType::NVDVMS_MAX}
    , m_VMState_Proxy{nullptr}
    , mVecVMInitStateNotifiers()
    , mVecVMDeInitStateNotifiers()
    , mClientName("")
{
    std::ignore = appName;
    mVecVMInitStateNotifiers.clear();
    mVecVMDeInitStateNotifiers.clear();
    std::ignore = findAndSubscribeToLcm();
}

void DiagVMStateClient::registVMClient(const std::string& clientName, const uint8_t val)
{
    std::ignore = val;
    if(nullptr == m_VMState_Proxy)
    {
        std::ignore = findAndSubscribeToLcm();
    }
    if(m_VMState_Proxy)
    {
        m_VMState_Proxy->registVMClient(clientName, 1); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
        DIAG_LOG_I << "begin registVMClient";
        mClientName = clientName;
        // set NVDVMS_INIT as default state and notify observers manually
        setVMState(ara::sm::VMStateType::NVDVMS_INIT);
    }
    else
    {
        DIAG_LOG_I << "m_VMState_Proxy == nullptr, registVMClient failed";
    }
}

void DiagVMStateClient::reportVMClientState(const std::string& clientName, ara::sm::VMClientReportType reportType)
{
    if(nullptr == m_VMState_Proxy)
    {
        std::ignore = findAndSubscribeToLcm();
    }
    if(m_VMState_Proxy)
    {
        m_VMState_Proxy->reportVMClientState(clientName, reportType); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
        DIAG_LOG_I << "reportVMClientState ="<< static_cast<uint8_t>(reportType);
    }
    else
    {
        DIAG_LOG_I << "m_VMState_Proxy == nullptr, reportVMClientState failed";
    }
}



void DiagVMStateClient::receiveNotifyVMStateData()
{
    const auto result = m_VMState_Proxy->Ev_NotifyVMStates.GetNewSamples(
        [this](const ara::com::SamplePtr<const ara::sm::VMServerNotifyData> l_samples)      /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        {
            processVMStateData(*l_samples);
        });
    if (!result.HasValue())
    {
        DIAG_LOG_I << "no data samples received";
    }
}

void DiagVMStateClient::processVMStateData(ara::sm::VMServerNotifyData data)
{
    DIAG_LOG_I << "data.notify_vm_state="<< static_cast<uint8_t>(data.notify_vm_state);
    switch (data.notify_vm_state) //PRQA S 4018 #RB_DEVIATION_PJ-W3_qacpp_4018
    {
    case ara::sm::VMStateType::NVDVMS_OPERATIONAL:
    case ara::sm::VMStateType::NVDVMS_DEINIT_PREPARE:
        {
            setVMState(data.notify_vm_state);
            break;
        }
    default:
        {
            break;
        }
    }
}

void DiagVMStateClient::setVMState(ara::sm::VMStateType vmsType)
{
    if(mVMSType != vmsType)
    {
        mVMSType = vmsType;
        std::ignore = notify();
    }
}

ara::sm::VMStateType DiagVMStateClient::getVMState() const
{
    return mVMSType;
}

bool DiagVMStateClient::findAndSubscribeToLcm()
{
    DIAG_LOG_I << "enter findAndSubscribeToLcm";
    bool ret{false};
    if (nullptr == m_VMState_Proxy)
    {
        const ara::com::InstanceIdentifier insId("1");
        const auto serviceHandlesResult = ara::sm::proxy::TriggerInOut_VmStateProxy::FindService(insId);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandle = serviceHandlesResult.Value();
            if (0 != serviceHandle.size())
            {
                m_VMState_Proxy = std::make_unique<ara::sm::proxy::TriggerInOut_VmStateProxy>(serviceHandle[0U]);
                std::ignore = m_VMState_Proxy->Ev_NotifyVMStates.Subscribe(1U);
                std::ignore = m_VMState_Proxy->Ev_NotifyVMStates.SetReceiveHandler(static_cast<ara::com::EventReceiveHandler>(
                    std::bind(&DiagVMStateClient::receiveNotifyVMStateData, this)));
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

bool DiagVMStateClient::subscribeLcm(DiagVMStateNotify init, DiagVMStateNotify deinit)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{

    if(nullptr == init || nullptr == deinit)
    {
        return false;
    }
    // in the future needs to check whether init or deinit exists in list
    mVecVMInitStateNotifiers.push_back(init);
    mVecVMDeInitStateNotifiers.push_back(deinit);
    return true;

}

bool DiagVMStateClient::notify()
{
    bool ret = true;
    DIAG_LOG_I << "enter  DiagVMStateClient notify";
    if(ara::sm::VMStateType::NVDVMS_DEINIT_PREPARE == mVMSType)
    {
        DIAG_LOG_I << "DiagVMStateClient report deinit done1";
        for(auto &deinit : mVecVMDeInitStateNotifiers)
        {
            static int32_t a = 2;
            DIAG_LOG_I << "DiagVMStateClient report deinit done1" << a++; // PRQA S 3361 #RB_DEVIATION_PJ-W3_qacpp_3361
            ret  = (deinit() && ret);
        }
        DIAG_LOG_I << "DiagVMStateClient report deinit done";
        reportVMClientState(mClientName, ara::sm::VMClientReportType::NVDVMS_DEINIT_DONE);
    }
    else if(ara::sm::VMStateType::NVDVMS_INIT == mVMSType)
    {
        for(auto &init : mVecVMInitStateNotifiers)
        {
            ret  = (init() && ret);
        }
        reportVMClientState(mClientName, ara::sm::VMClientReportType::NVDVMS_INIT_DONE);
    }
    else
    {
        // do nothing
    }

    return ret;
}

void DiagVMStateClient::unsubscribevmtate() const
{
    if(nullptr != m_VMState_Proxy)
    {
        m_VMState_Proxy->Ev_NotifyVMStates.Unsubscribe();
        std::ignore = m_VMState_Proxy->Ev_NotifyVMStates.UnsetReceiveHandler();
    }
}

DiagVMStateClient& DiagVMStateClient::getInstance(const std::string& appName)
{
    static DiagVMStateClient sInstance(appName);
    return sInstance;
}
