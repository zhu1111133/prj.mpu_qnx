#ifndef DIAG_OSM_STATE_CLIENT_H
#define DIAG_OSM_STATE_CLIENT_H

#include <string>
#include "ara/sm/triggerout_osmstate_proxy.h"


namespace Diag
{

using DiagOSMStateNotify = std::function<void(bool _flag)>;

class DiagOSMStateClient
{
public:
    static DiagOSMStateClient& getInstance();
    void processOSMStateData(ara::sm::OsmStateType data);
    // functions to listener
    bool subscribeOsmState(DiagOSMStateNotify cbk);
    void unsubscribeOsmState() const;

private:
    DiagOSMStateClient();
    bool findAndSubscribeToLcm();
    void receiveNotifyOsmStateData();

    std::unique_ptr<ara::sm::proxy::TriggerOut_OsmStateProxy> m_OSMState_Proxy;
    std::vector<DiagOSMStateNotify> mVecOsmStateNotifiers;
};

}   // end of namespace Diag

#endif // DIAG_OSM_STATE_CLIENT_H
