#ifndef _DIAG_OSM_STATE_CLIENT_H_
#define _DIAG_OSM_STATE_CLIENT_H_  /*PRQA S 5003 ++*/

#include <cstdint>
#include "gmock/gmock.h"

using DiagOSMStateNotify = std::function<void(bool _flag)>;

class DiagOSMStateClient
{
public:
    static DiagOSMStateClient& getInstance()
    {
        static DiagOSMStateClient sInstance;
        return sInstance;
    }

    // functions to listener
    bool subscribeOsmState(DiagOSMStateNotify cbk);
    void unsubscribevmtate()
    {

    }

private:
    DiagOSMStateClient();

    std::vector<DiagOSMStateNotify> mVecOsmStateNotifiers;
};

#endif // _DIAG_OSM_STATE_CLIENT_H_
