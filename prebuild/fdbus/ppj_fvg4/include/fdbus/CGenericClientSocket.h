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

#ifndef __CGENERICCLIENTSOCKET_H__
#define __CGENERICCLIENTSOCKET_H__

#include <fdbus/CGenericSocket.h>
#include <fdbus/CMethodLoopTimer.h>

namespace ipc {
namespace fdbus {
class CGenericSession;
class CSocketImp;

class CGenericClientSocket : public CGenericSocket
{
public:
    CGenericClientSocket(ISocketEventHandle *event_handle = 0,
                         int32_t reconn_interval = 0,
                         bool enable_async_read = false,
                         bool enable_reconnect = false);
    CGenericSession *connect(const CFdbSocketAddr &addr,
                             CBaseWorker *worker = 0,
                             const tFdbIpV4 &interface_ip = FDB_IP_INVALID,
                             int32_t interface_port = FDB_INET_PORT_INVALID);
    CGenericSession *connect(const char *url,
                             CBaseWorker *worker = 0,
                             const tFdbIpV4 &interface_ip = FDB_IP_INVALID,
                             int32_t interface_port = FDB_INET_PORT_INVALID);
 
    void onPeerOffline(CGenericSession *session);
    void enableReconnect(bool enb)
    {
        mEnableReconnect = enb;
    }
    bool bound(const CFdbSocketAddr &addr);
    bool connected(const CFdbSocketAddr &addr);

    bool reconnecting() const;

    ESocketRole role() const
    {
        return FDB_SOCKET_ROLE_CLIENT;
    }

    CGenericSession *createSession(CSocketImp *socket_imp, CBaseSocket *client_socket = 0);

protected:
    CGenericSession *onCreateSession(CSocketImp *sock_imp);
private:
    class CConnectTimer : public CMethodLoopTimer<CGenericClientSocket>
    {
    public:
        CConnectTimer(CGenericClientSocket *client, int32_t interval = 0);
    };
    CConnectTimer mConnectTimer;
    bool mEnableReconnect;

    void onConnectTimer(CMethodLoopTimer<CGenericClientSocket> *timer);
    CGenericSession *doConnect();
};

}
}
#endif
