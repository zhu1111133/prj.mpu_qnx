#include"HsmClient.hpp"
#include "mizar_api.h"
#include <ara/log/logger.h>

class HsmClientImpl
{
protected:
    ara::log::Logger &myLogger;

public:
    HsmClientImpl();
    virtual ~HsmClientImpl() = default;
    virtual uint8_t HsmStatus(void);

};


HsmClientImpl::HsmClientImpl()
    :myLogger { ara::log::CreateLogger("DVDIAG", "HsmClientImpl",
                                       ara::log::LogLevel::kVerbose) }
{

}

#ifdef WAVE3_3S
uint8_t HsmClientImpl::HsmStatus(void)
{
    return 0;
}
#else
uint8_t HsmClientImpl::HsmStatus(void)
{
    mizar_uint32 ret = 0;
    mizar_uint32 state = 0;
    char version[256] = {0};
    ret = MizarSetCfgPath("/opt/vrte/lib");
    if (ret)
    {
        myLogger.LogError() << "MizarSetCfgPath failed: " << std::to_string(ret);
        return -1;
    }
    ret = MizarSdkInit(1, "123456");
    if (ret)
    {
        myLogger.LogError() << "MizarSdkInit failed: "<< std::to_string(ret);
        return -1;
    }
    ret = MizarVerifyPin("123456");
    if (ret)
    {
        myLogger.LogError() << "MizarVerifyPin failed: "<< std::to_string(ret);
        return -1;
    }
    ret = MizarGetState(&state, version);
    if(state == 1)
    {
        myLogger.LogError() << "Mizar in state: algorithm falut!";
        return state;
    }
    else if(state==2)
    {
        myLogger.LogError() << "Mizar in state: Chip not inited, FW version is" << version;
        return state;
    }

    myLogger.LogInfo() << "Mizar in state: Normal, FW version is:" << version;

    return state;

    return 0;
}
#endif

HsmClient::HsmClient()
{
    mHsmClientImplPtr = std::make_shared<HsmClientImpl>();
}

uint8_t HsmClient::HsmStatus(void)
{
    return mHsmClientImplPtr->HsmStatus();

}
