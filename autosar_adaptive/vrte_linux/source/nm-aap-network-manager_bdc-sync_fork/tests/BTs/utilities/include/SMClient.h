
#ifndef SMCLIENT_H
#define SMCLIENT_H

#include "CommonFuncs.h"
#include "UdpClient.h"
#include "ara/nm/networkstate_proxy.h"

#include <ara/log/logger.h>

extern int g_rx_killswitch;

class StateMgmtClient
{
public:
    StateMgmtClient(void);
    StateMgmtClient(std::string instanceId);
    StateMgmtClient(std::vector<std::string> instanceIdList);
    ~StateMgmtClient();
    ara::nm::proxy::NetworkStateProxy* subscribe(char* id = nullptr);
    NetworkStateType getState(char* id = nullptr);
    void requestState(const NetworkStateType value, char* id = nullptr);
    NetworkStateType getRequestedState(char* id = nullptr);
    void GetNewSamplesCurrentState(SmClientGetNewSamples getNew, char* id, bool bCap = false);
    void GetNewSamplesRequestedState(SmClientGetNewSamples getNew, char* id, bool bCap = false);
    void unSubscribe(char* id = nullptr);

private:
    std::map<std::string, ara::nm::proxy::NetworkStateProxy*> l_proxy;
    std::string instanceId;
};

#endif // SMCLIENT_H