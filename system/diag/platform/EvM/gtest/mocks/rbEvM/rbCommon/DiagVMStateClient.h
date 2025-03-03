#ifndef _DIAG_VM_STATE_CLIENT_H_
#define _DIAG_VM_STATE_CLIENT_H_

#include <cstdint>
#include "gmock/gmock.h"

using DiagVMStateNotify = std::function<bool()>;

enum VMStateType : uint8_t
{
    NVDVMS_INIT = 0,
    NVDVMS_DEINIT_PREPARE
};

class DiagVMStateClient
{
public:
    static DiagVMStateClient& getInstance(std::string appName)
    {
        static DiagVMStateClient sInstance("mock_vmstateClient");
        return sInstance;
    }
    // MOCK_METHOD(void, registVMClient, (const std::string& clientName, const uint8_t val));
    // MOCK_METHOD(void, reportVMClientState, (const std::string& clientName, ara::sm::VMClientReportType reportType));
    // MOCK_METHOD(void, processVMStateData, (ara::sm::VMServerNotifyData data));
    // MOCK_METHOD(void, setVMState, (ara::sm::VMStateType vmsType));
    // MOCK_METHOD(ara::sm::VMStateType, getVMState, ());

    // functions to listener
    // MOCK_METHOD(bool, subscribeLcm, (DiagVMStateNotify init, DiagVMStateNotify deinit));
    // MOCK_METHOD0(unsubscribevmtate, void());
    void unsubscribevmtate(){}
    bool subscribeLcm(DiagVMStateNotify init, DiagVMStateNotify deinit)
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
    bool notify(VMStateType _VMSType)
    {
        bool ret = true;
        if(VMStateType::NVDVMS_DEINIT_PREPARE == _VMSType)
        {
            for(auto &deinit : mVecVMDeInitStateNotifiers)
            {
                ret  = (deinit() && ret);
            }
        }
        else if(VMStateType::NVDVMS_INIT == _VMSType)
        {
            for(auto &init : mVecVMInitStateNotifiers)
            {
                ret  = (init() && ret);
            }
        }
        return ret;
    }

private:
    DiagVMStateClient(std::string appName)
    :mClientName(appName)
    {
        mVecVMInitStateNotifiers.clear();
        mVecVMDeInitStateNotifiers.clear();
    };
    std::vector<DiagVMStateNotify> mVecVMInitStateNotifiers;
    std::vector<DiagVMStateNotify> mVecVMDeInitStateNotifiers;
    std::string mClientName;
};


#endif // _DIAG_VM_STATE_CLIENT_H_