#ifndef DIAGLCMCLIENT_H__
#define DIAGLCMCLIENT_H__

#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_proxy.h"
#include "ara/sm/triggerout_ecustatenotifier_proxy.h"
#include "ara/sm/fastsleep_request/triggerinout_fastsleeprequest_proxy.h"
#include "ara/sm/triggerin_diag_active_request_proxy.h"


namespace diag {
namespace rbcommon {
namespace proxy {

using DiagSysModeNotify = std::function<void(const ara::sm::EcuModeType& ecustate)>;

class DiagLCMClient
{

public:
    void processSysMode(const ara::sm::EcuModeType& ecuState);
    // functions to listener
    bool subscribeSysMode(DiagSysModeNotify cbk);
    void unsubscribeSysMode() const;    
    static DiagLCMClient& getInstance()
    {
        static DiagLCMClient instance;
        return instance;
    }
    //DID
    bool getSystemMode(uint8_t& mode);
    bool setSystemMode(const uint8_t mode);
    void getEachDamainSystemMode(std::vector<uint8_t>& mode);
    //RID
    uint8_t setFastSleepMode();
    //heart beat
    void DiagActiveRequest();
private:

    DiagLCMClient();
    ~DiagLCMClient();
    DiagLCMClient(const DiagLCMClient& copy) = delete;
    DiagLCMClient& operator=(const DiagLCMClient& assign) = delete;
    bool findAndSubscribeSysMode(void);
    bool findAndSubscribeEcuState(void);
    bool findAndSubscribeFastSleepMode(void);
    bool findAndSubscribeKeepAlive(void);
    void receiveSysModeNotify();
    bool checkModeResult(const ara::sm::EcuModeType& ecuState, ara::sm::SysModeType& targetState) const;

    static std::unique_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> m_SysMode_Proxy;
    static std::unique_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> m_EcuState_Proxy;
    static std::unique_ptr<ara::sm::fastsleep_request::proxy::TriggerInOut_FastSleepRequestProxy> m_fastSleepMode_Proxy;
    static std::unique_ptr<ara::sm::proxy::TriggerIn_Diag_Active_RequestProxy> m_DiagRequestActive_Proxy;
    std::vector<DiagSysModeNotify> mVecSysModeNotifiers;

};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGLCMCLIENT_H__
