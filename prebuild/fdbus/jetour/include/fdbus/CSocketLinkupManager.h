/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CSOCKETLINKUPMANAGER_H__
#define __CSOCKETLINKUPMANAGER_H__

#include "CBaseEndpoint.h"
#include "CSocketImp.h"
#include <list>
#include "CMethodLoopTimer.h"

namespace ipc {
namespace fdbus {

class CClientSocketImp;
class CSocketConnector;
class CBaseWorker;
class CSocketImp;

#define CONFIG_RECONNECTION_INTERVAL 1000

class CSocketConnector
{
public:
    CSocketConnector(const CFdbSocketAddr &sckt_addr,
                     FdbSocketId_t sckt_id,
                     const CBaseSocket::CSocketParams &params,
                     CFdbBaseContext *context,
                     FdbEndpointId_t peer_epid,
                     bool share_socket,
                     FdbEndpointId_t epid = FDB_INVALID_ID)
        : mConnCount(4)
        , mConnInterval(CONFIG_RECONNECTION_INTERVAL)
        , mAddr(sckt_addr)
        , mScktId(sckt_id) // pass-through
        , mParams(params)
        , mSocketImp(0) // output
        , mClientSocket(0) // output
        , mPeerEpid(peer_epid) // pass-through
        , mShareSocket(share_socket) // pass-through
        , mEpid(epid) // pass-through
    {
    }
    void notifyReady();

    int32_t mConnCount;
    int32_t mConnInterval;
    CFdbSocketAddr mAddr;
    FdbSocketId_t mScktId;
    CBaseSocket::CSocketParams mParams;
    CFdbBaseContext *mContext;
    CSocketImp *mSocketImp;
    CClientSocketImp *mClientSocket;
    FdbEndpointId_t mPeerEpid;
    bool mShareSocket;
    FdbEndpointId_t mEpid;
};

class CSocketLinkupManager
{
public:
    static CSocketLinkupManager *getInstance();
    void submitForConnection(CSocketConnector *connector);
    void check(int32_t interval);
private:
    std::list<CSocketConnector *>mSocketTbl;
    CBaseWorker *mWorker;
    CSocketLinkupManager()
        : mWorker(0)
        , mTimer(this)
    {}
    void callCheckReconnection(CMethodLoopTimer<CSocketLinkupManager> *timer);

    class CReconnectionTimer : public CMethodLoopTimer<CSocketLinkupManager>
    {
    public:
        CReconnectionTimer(CSocketLinkupManager *linkup_manager)
            : CMethodLoopTimer<CSocketLinkupManager>(100,
                                                true,
                                                linkup_manager,
                                                &CSocketLinkupManager::callCheckReconnection)
        {
        }
    };
    CReconnectionTimer mTimer;
};

}
}

#endif

