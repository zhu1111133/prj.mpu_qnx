#ifndef DIAG_VM_STATE_CLIENT_H
#define DIAG_VM_STATE_CLIENT_H

#include <string>
#include "ara/sm/triggerinout_vmstate_proxy.h"

namespace Diag
{

using DiagVMStateNotify = std::function<bool()>;

class DiagVMStateClient
{
public:
    static DiagVMStateClient& getInstance(const std::string& appName);
    void registVMClient(const std::string& clientName, const uint8_t val);
    void reportVMClientState(const std::string& clientName, ara::sm::VMClientReportType reportType);
    void processVMStateData(ara::sm::VMServerNotifyData data);
    /**
     * @description : set current vm state
     * @param        {VMStateType} type: see VMStateType
     * @return       {void}
     */
    void setVMState(ara::sm::VMStateType vmsType);

    /**
     * @description : get current vm state
     * @return       {VMStateType} see VMStateType
     */
    ara::sm::VMStateType getVMState() const;

    // functions to listener
    bool subscribeLcm(DiagVMStateNotify init, DiagVMStateNotify deinit);
    bool notify();
    void unsubscribevmtate() const;

private:
    DiagVMStateClient(const std::string& appName); //PRQA S 2203 #RB_DEVIATION_PJ-W3_qacpp_2203
    bool findAndSubscribeToLcm();
    void receiveNotifyVMStateData();

    ara::sm::VMStateType mVMSType;
    std::unique_ptr<ara::sm::proxy::TriggerInOut_VmStateProxy> m_VMState_Proxy;
    std::vector<DiagVMStateNotify> mVecVMInitStateNotifiers;
    std::vector<DiagVMStateNotify> mVecVMDeInitStateNotifiers;
    std::string mClientName;
};

}   // end of namespace Diag

#endif // DIAG_VM_STATE_CLIENT_H
