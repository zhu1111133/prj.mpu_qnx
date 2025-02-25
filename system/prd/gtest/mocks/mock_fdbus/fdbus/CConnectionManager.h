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

#ifndef __CCONNECTIONMANAGER_H__
#define __CCONNECTIONMANAGER_H__

#include <vector>
#include "common_defs.h"
#include "CEntityContainer.h"
#include "CSocketImp.h"

namespace ipc {
namespace fdbus {
class CBaseConnection;
class CBaseEndpoint;
class CGenericSession;
struct CFdbSocketAddr;
class CGenericSocket;
class CTCPConnection;
class CUDPConnection;
struct CConnectionInfo;

typedef std::vector<CBaseConnection *> tConnectionTbl;

class CConnectionManager
{
public:
    typedef CEntityContainer<FdbConnectionId_t, CBaseConnection *> tConnectionContainer;
    CConnectionManager(CBaseEndpoint *endpoint);

    void registerConnection(CBaseConnection *connection);
    CBaseConnection *getConnection(FdbConnectionId_t conn_id);
    CBaseConnection *getConnection(CGenericSession *session);
    bool sessionInUse(CGenericSession *session);
    void unlinkConnection(FdbConnectionId_t conn_id);
    void deleteConnection(FdbConnectionId_t conn_id);
    void deleteConnection(tConnectionContainer *container);

    CTCPConnection *linkTCPConnection(CGenericSession *session);
    CUDPConnection *linkUDPConnection(CGenericSession *session,
                                      const tFdbIpV4 &peer_ip,
                                      int32_t peer_port,
                                      ESocketRole role);
    CUDPConnection *linkUDPConnection(CGenericSession *session, ESocketRole role);
    void deleteConnectionBySession(CGenericSession *session);
    int32_t connectionCount() const;
    int32_t userConnectionCount() const;
    tConnectionContainer &getConnectionContainer()
    {
        return mConnectionContainer;
    }
    CBaseEndpoint *getEndpoint() const
    {
        return mEndpoint;
    }

    void getConnectedConnections(const CFdbSocketAddr &addr,
                                 tConnectionTbl &connected_tbl,
                                 tConnectionTbl &pending_tbl,
                                 FdbProtocol_t protocol,
                                 const CConnectionInfo *conn_info = 0);
    bool getConnectedConnections(const CFdbSocketAddr &addr,
                                 tConnectionTbl &conn_tbl,
                                 FdbProtocol_t protocol,
                                 const CConnectionInfo *conn_info = 0);
    CBaseConnection *getConnectionForSession(const CFdbSocketAddr &addr, CGenericSession *session);
    bool getBoundConnections(const CFdbSocketAddr &addr, tConnectionTbl *conn_tbl);

    void handleUdpPeerReboot(FdbProtocol_t protocol);

    void markConnectionValid(FdbProtocol_t protocol, bool valid);
    void clearObsoletedConnections(FdbProtocol_t protocol);

    void getConnectionBySocket(CGenericSocket *socket, tConnectionTbl &conn_tbl);
    bool peerEndpointConnected(FdbEndpointId_t peer_epid, FdbProtocol_t protocol);

private:
    tConnectionContainer mConnectionContainer;
    CBaseEndpoint *mEndpoint;
    int32_t mInternalConnectionCount;
};
}
}
#endif
