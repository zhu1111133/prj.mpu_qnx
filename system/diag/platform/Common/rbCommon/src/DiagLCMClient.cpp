/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagLCMClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"
namespace diag {
namespace rbcommon {
namespace proxy {

std::unique_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> DiagLCMClient::m_SysMode_Proxy = nullptr;
std::unique_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> DiagLCMClient::m_EcuState_Proxy = nullptr;
std::unique_ptr<ara::sm::fastsleep_request::proxy::TriggerInOut_FastSleepRequestProxy> DiagLCMClient::m_fastSleepMode_Proxy = nullptr;
std::unique_ptr<ara::sm::proxy::TriggerIn_Diag_Active_RequestProxy> DiagLCMClient::m_DiagRequestActive_Proxy = nullptr;
DiagLCMClient::DiagLCMClient()
    : mVecSysModeNotifiers()
{
}

DiagLCMClient::~DiagLCMClient()
{
    if(m_SysMode_Proxy != nullptr)
    {
        m_SysMode_Proxy = nullptr;
    }

    if(m_EcuState_Proxy != nullptr)
    {
        m_EcuState_Proxy = nullptr;
    }

    if(m_fastSleepMode_Proxy != nullptr)
    {
        m_fastSleepMode_Proxy = nullptr;
    }

    if(m_DiagRequestActive_Proxy != nullptr)
    {
        m_DiagRequestActive_Proxy = nullptr;
    }
}

void DiagLCMClient::receiveSysModeNotify()
{
    const auto result = m_EcuState_Proxy->EcuModeTriggerOut.GetNewSamples(
        [this](const ara::com::SamplePtr<const ara::sm::EcuModeType> l_samples)        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        {
            processSysMode(*l_samples);
        });
    if (!result.HasValue())
    {
        DIAG_LOG_I << "no data samples received";
    }
}

void DiagLCMClient::processSysMode(const ara::sm::EcuModeType& ecuState)
{
    DIAG_LOG_D << "receive sys mode notify. sys mode size is " << ecuState.SysModes.size();
    std::vector<uint8_t> mode{};
    for (auto& sysState : ecuState.SysModes)
    {
        mode.push_back(static_cast<uint8_t>(sysState));
    }
    DIAG_LOG_D << "ecu mode: " << Diag::bin2hexstr(mode, true);
    for(auto &cbk : mVecSysModeNotifiers)
    {
        cbk(ecuState);
    }
}

bool DiagLCMClient::findAndSubscribeSysMode(void)
{
    DIAG_LOG_I << "enter findAndSubscribeSysMode";
    bool ret{false};

    if (m_SysMode_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeSysMode(): Get proxy";
                m_SysMode_Proxy = std::make_unique<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeSysMode(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeSysMode(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeSysMode(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeSysMode";
    return ret;
}

bool DiagLCMClient::findAndSubscribeEcuState(void)
{
    DIAG_LOG_I << "enter findAndSubscribeEcuState";
    bool ret{false};

    if (m_EcuState_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            ara::sm::proxy::TriggerOut_EcuStateNotifierProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeEcuState(): Get proxy";
                m_EcuState_Proxy = std::make_unique<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy>(serviceHandles[0U]);
                std::ignore = m_EcuState_Proxy->EcuModeTriggerOut.Subscribe(1U);
                std::ignore = m_EcuState_Proxy->EcuModeTriggerOut.SetReceiveHandler(static_cast<ara::com::EventReceiveHandler>(
                    std::bind(&DiagLCMClient::receiveSysModeNotify, this)));
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeEcuState(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeEcuState(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeEcuState(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeEcuState";
    return ret;
}

bool DiagLCMClient::findAndSubscribeFastSleepMode(void)
{
    DIAG_LOG_I << "enter findAndSubscribeFastSleepMode";
    bool ret{false};

    if (m_fastSleepMode_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            ara::sm::fastsleep_request::proxy::TriggerInOut_FastSleepRequestProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeFastSleepMode(): Get proxy";
                m_fastSleepMode_Proxy = std::make_unique<ara::sm::fastsleep_request::proxy::TriggerInOut_FastSleepRequestProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeFastSleepMode(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeFastSleepMode(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeFastSleepMode(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeFastSleepMode";
    return ret;
}

bool DiagLCMClient::findAndSubscribeKeepAlive()
{
    bool ret{false};

    if (m_DiagRequestActive_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            ara::sm::proxy::TriggerIn_Diag_Active_RequestProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeKeepAlive(): Get proxy";
                m_DiagRequestActive_Proxy = std::make_unique<ara::sm::proxy::TriggerIn_Diag_Active_RequestProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_E << "findAndSubscribeKeepAlive(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_E << "findAndSubscribeKeepAlive(): server not found";
        }
    }
    else
    {
        ret = true;
    }

    return ret;
}

bool DiagLCMClient::subscribeSysMode(DiagSysModeNotify cbk)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    if(!findAndSubscribeEcuState())
    {
        DIAG_LOG_E << "[DiagLCMClient] can not find service : LcmInterface ";
        return false;
    }

    if(nullptr == cbk)
    {
        return false;
    }
    // in the future needs to check whether cbk exists in list
    mVecSysModeNotifiers.push_back(cbk);
    return true;
}

void DiagLCMClient::unsubscribeSysMode() const
{
    if(nullptr != m_EcuState_Proxy)
    {
        m_EcuState_Proxy->EcuModeTriggerOut.Unsubscribe();
        std::ignore = m_EcuState_Proxy->EcuModeTriggerOut.UnsetReceiveHandler();
    }
}

bool DiagLCMClient::checkModeResult(const ara::sm::EcuModeType& ecuState, ara::sm::SysModeType& targetState) const
{
    DIAG_LOG_I << "enter checkModeResult";
    bool ret = false;
    if (ecuState.SysModes.size() != 0)
    {
        // check soc sys mode
        const ara::sm::SysModeType socState = ecuState.SysModes[0];
        std::string sysModeStr = std::to_string(static_cast<uint8_t>(socState));
        bool socCheckReuslt = true;
        for (uint8_t i = 1; i < ecuState.SysModes.size(); i++)
        {
            sysModeStr = sysModeStr + " " + std::to_string(static_cast<uint8_t>(ecuState.SysModes[i]));
            if (ecuState.SysModes[i] != socState)
            {
                socCheckReuslt = false;
            }
        }
        DIAG_LOG_D << "checkModeResult() SOC sys mode: " << sysModeStr;
        if (socCheckReuslt)
        {
            DIAG_LOG_I<< "checkModeResult(): soc state is mached";
            ret = true;
            targetState = socState;

        }
        else
        {
            DIAG_LOG_E << "checkModeResult() SysModes is not identical";
        }
    }
    else
    {
        DIAG_LOG_E << "checkModeResult() SysModes is empty";
    }
    return ret;
}

bool DiagLCMClient::getSystemMode(uint8_t& mode)
{
    if (!findAndSubscribeEcuState())
    {
        DIAG_LOG_E << "[DiagLCMClient] read() can not find service : LcmInterface ";
        return false;
    }

    auto ecuStateFuture = m_EcuState_Proxy->EcuModeTriggerOut.Get();
    ara::sm::EcuModeType output;
    if(getFutureResult(output, std::move(ecuStateFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto res = std::move(output);
        ara::sm::SysModeType ecuState = ara::sm::SysModeType::kSysModeReserved;
        if (checkModeResult(res, ecuState))
        {
            mode = static_cast<uint8_t>(ecuState);
            DIAG_LOG_D << "Read() EcuModeTriggerOut get success: " << mode;
            return true;
        }
        else
        {
            DIAG_LOG_I << "Read() result of sys mode is not match";
        }
    }
    else
    {
        DIAG_LOG_E << "EcuModeTriggerOut get failed";
    }
    return false;
}

bool DiagLCMClient::setSystemMode(const uint8_t mode)
{
    bool ret = false;

    if (!findAndSubscribeSysMode())
    {
        DIAG_LOG_E << "[DiagLCMClient] can not find service : LcmInterface ";
        return ret;
    }

    if (mode <= static_cast<uint8_t>(ara::sm::SysModeType::kSysModeEOL))
    {
        DIAG_LOG_D << "RequestData is valid: " << mode;
        const ara::sm::SysModeType req_mode = static_cast<ara::sm::SysModeType>(mode);

        if (ara::sm::SysModeType::kSysModeSWUpdate == req_mode)
        {
            DIAG_LOG_E << "Write(): could not set update mode";
            ret = false;
        }
        else
        {
            auto setModeFuture = m_SysMode_Proxy->SysModeRequest.Set(req_mode);
            ara::sm::SysModeType output = ara::sm::SysModeType::kSysModeReserved;
            if(getFutureResult(output, std::move(setModeFuture), 20000)) /*PRQA S 3228 ++*/
            {
                const ara::sm::SysModeType res = output;
                if (res == req_mode)
                {
                    DIAG_LOG_I << "Write(): SysModeRequest set success";
                    ret = true;
                }
                else
                {
                    DIAG_LOG_E << "Write(): SysModeRequest set failure";
                    ret = false;
                }
            }
            else
            {
                DIAG_LOG_E << "SysModeRequest get timeout";
                ret = false;
            }
        }
    }
    else
    {
        DIAG_LOG_E << "Write(): RequestData is invalid: " << mode;
        ret = false;
    }

    return ret;
}

void DiagLCMClient::getEachDamainSystemMode(std::vector<uint8_t>& mode)
{
    if (!findAndSubscribeEcuState())
    {
        DIAG_LOG_E << "[DiagLCMClient] can not find service : LcmInterface ";
        return;
    }

    auto ecuStateFuture = m_EcuState_Proxy->EcuModeTriggerOut.Get();
    ara::sm::EcuModeType output;
    if(getFutureResult(output, std::move(ecuStateFuture), 20000)) /*PRQA S 3228 ++*/
    {
        DIAG_LOG_D << "soc mode size is " << output.SysModes.size();
        mode.clear();
        for (auto& socState : output.SysModes)
        {
            mode.push_back(static_cast<uint8_t>(socState));
        }
        DIAG_LOG_D << "ecu mode: " << Diag::bin2hexstr(mode, true);
    }
    else
    {
        DIAG_LOG_E << "EcuModeTriggerOut get failed";
    }       
}

uint8_t DiagLCMClient::setFastSleepMode()
{
    uint8_t ret = 0xFF;

    if (!findAndSubscribeFastSleepMode())
    {
        DIAG_LOG_E << "[DiagLCMClient] can not find service : LcmInterface ";
        return ret;
    }

    const auto mode = ara::sm::FastSleepType::kFastSleepEntry;
    auto fastSleepFuture = m_fastSleepMode_Proxy->FastSleepRequest.Set(mode);
    ara::sm::FastSleepType output = ara::sm::FastSleepType::kFastSleepReserved;
    if(getFutureResult(output, std::move(fastSleepFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const ara::sm::FastSleepType res = output;
        if(ara::sm::FastSleepType::kFastSleepEntry == res)
        {
            DIAG_LOG_D << "FastSleepRequest res: " << (static_cast<uint8_t>(res));
            ret = 0;//correct result
        }
        else
        {
            DIAG_LOG_D << "FastSleepRequest res: " << (static_cast<uint8_t>(res));
            ret = 1;//incorrect result
        }
    }
    else
    {
        DIAG_LOG_E << "GetPortLinkStatus failed";
    }

    return ret;
}

void DiagLCMClient::DiagActiveRequest()
{
    if (!findAndSubscribeKeepAlive())
    {
        DIAG_LOG_E << "[DiagLCMClient] can not find service : findAndSubscribeKeepAlive ";
        return; 
    }

    m_DiagRequestActive_Proxy->DiagActiveRequest(); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
}
} // namespace proxy
} // namespace rbcommon
} // namespace diag
