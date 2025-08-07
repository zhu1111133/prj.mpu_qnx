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

#ifndef __CSOCKETMANAGER_H__
#define __CSOCKETMANAGER_H__

#include <list>
#include <vector>
#include "CGenericSocket.h"

namespace ipc {
namespace fdbus {
class CGenericSocket;
class CGenericSession;
class CBaseConnection;
class CBaseEndpoint;
class CFdbBaseContext;
struct CBindInfo;
struct CConnectionInfo;
class CTCPConnection;
class CUDPConnection;
class CSocketConnector;
class CGenericClientSocket;

#define getSocketProtocol(_sckt)    ((FdbProtocol_t) \
                                        ((CProtoSocketData *)(_sckt)->getPrivateData())->mProtocol)

struct CEpSocketItem
{
    CGenericSocket *mSocket;
    FdbEndpointId_t mPeerEpid;
};
typedef std::list<CEpSocketItem> tSocketList;
typedef std::vector<CGenericSocket *> tSocketTbl;

class CEpSocketManager
{
public:
    CEpSocketManager(CBaseEndpoint *endpoint)
        : mEndpoint(endpoint)
    {}
    virtual ~CEpSocketManager();
    void deleteAllSockets();
    bool deleteSocket(CGenericSocket *socket);
    void removeSocket(CGenericSocket *socket);
    bool getBoundSockets(const CFdbSocketAddr &addr, tSocketTbl &socket_tbl, const CBindInfo &bind_info);
    //bool getConnectedSockets(const CFdbSocketAddr &addr, tSocketTbl &socket_tbl, FdbProtocol_t protocol);
    bool hasSocket(CGenericSocket *socket);
    bool insertSocket(CGenericSocket *socket, FdbEndpointId_t peer_epid = FDB_INVALID_ID);
   FdbEndpointId_t getPeerEpid(CGenericSocket *socket);
   CGenericSocket *findSocket(FdbSocketId_t sckt_id);

    CBaseConnection *createClientSocket(const CFdbSocketAddr &addr,
                                        const CBaseSocket::CSocketParams &params,
                                        const CConnectionInfo &conn_info);
    CGenericSocket *createServerSocket(const CFdbSocketAddr &addr,
                                       const CBaseSocket::CSocketParams &params,
                                       const CBindInfo &bind_info);

    bool deleteSocketById(FdbSocketId_t id);
    const tSocketList &getSocketList()
    {
        return mSocketList;
    }
    void onSocketConnected(CSocketConnector *connector);

private:
    tSocketList mSocketList;
    CBaseEndpoint *mEndpoint;
    std::list<CGenericClientSocket *> mAsyncReconnectingTbl;

    CGenericSocket *findReconnectingSocket(FdbSocketId_t sckt_id);
};

class CCtxSocketManager
{
public:
    CCtxSocketManager(CFdbBaseContext *context)
        : mContext(context)
    {}
    bool hasClientSocket(CGenericSocket *socket);
    bool hasServerSocket(CGenericSocket *socket);

    CGenericSocket *findClientSocket(FdbSocketId_t sckt_id);
    CGenericSocket *findServerSocket(FdbSocketId_t sckt_id);

    void insertClientSocket(CGenericSocket *socket);
    void insertServerSocket(CGenericSocket *socket);
    
    void removeSocket(CGenericSocket *socket);

    CGenericSession *createClientSocket(const CFdbSocketAddr &addr,
                                        const CBaseSocket::CSocketParams &params,
                                        const CConnectionInfo &conn_info);
    
    CGenericSocket *createServerSocket(const CFdbSocketAddr &addr,
                                       const CBaseSocket::CSocketParams &params,
                                       const CBindInfo &bind_info);

    bool getBoundSockets(const CFdbSocketAddr &addr, tSocketTbl &socket_tbl, const CBindInfo &bind_info);
    bool getConnectedSockets(const CFdbSocketAddr &addr, tSocketTbl &socket_tbl,
                             const CConnectionInfo &conn_info);
    void onSocketConnected(CSocketConnector *connector);
private:
    typedef std::list<CGenericSocket *> tCtxSocketList;
    tCtxSocketList mClientSocketList;
    tCtxSocketList mServerSocketList;
    CFdbBaseContext *mContext;
    std::list<CGenericClientSocket *> mAsyncReconnectingTbl;

    bool hasSocket(const tCtxSocketList &sckt_list, CGenericSocket *socket);
    CGenericSocket *findSocket(const tCtxSocketList &sckt_list, FdbSocketId_t sckt_id);
    CGenericSocket *findReconnectingSocket(FdbSocketId_t sckt_id);
};
}
}
#endif

