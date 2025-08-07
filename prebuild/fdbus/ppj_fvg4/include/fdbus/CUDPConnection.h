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

#ifndef __CUDPCONNECTION_H__
#define __CUDPCONNECTION_H__

#include <string>
#include "CBaseConnection.h"

namespace ipc {
namespace fdbus {

class CBaseEndpoint;
struct CFdbSocketAddr;

class CUDPConnection : public CBaseConnection
{
public:
    CUDPConnection(CGenericSession *session, ESocketRole role)
        : CBaseConnection(session)
        , mPeerIp(FDB_IP_INVALID)
        , mPeerPort(FDB_INET_PORT_INVALID)
        , mRole(role)
    {}
    bool sendMessage(CFdbMessage* msg);
    void setPeerAddr(const char *ip_addr, int32_t port);
    bool addConnection(CBaseEndpoint *endpoint, const char *ip_addr, int32_t port);
    bool addConnection(CBaseEndpoint *endpoint, const tFdbIpV4 &ip_addr, int32_t port);
    void getPeerAddr(tFdbIpV4 &peer_ip, int32_t &peer_port);

    bool connected(const CFdbSocketAddr &addr);
    bool validateDestination(const CFdbSocketAddr &addr);
    bool pendingForConnection();
    bool pendingForConnection(const CFdbSocketAddr &addr);
    void onPeerNoResponse();

    ESocketRole role() const
    {
        return mRole;
    }
private:
    tFdbIpV4 mPeerIp;
    int32_t mPeerPort;
    ESocketRole mRole;
};
}
}
#endif

