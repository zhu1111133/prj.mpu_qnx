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

#ifndef _CBASECLIENT_H_
#define _CBASECLIENT_H_

#include <string>
#include <functional>
#include "common_defs.h"
#include "CBaseEndpoint.h"
#include "CMethodJob.h"

namespace ipc {
namespace fdbus {
class CBaseWorker;
class CBaseConnection;
class CFdbBaseContext;
class FdbMsgAddressList;

enum ConnectStatus
{
    CONNECTED,
    CONNECTING,
    TIMEOUT,
    FAILURE
};

struct CServerInfo
{
    const std::string *mServiceName;
    FdbInstanceId_t mInstanceId;
    const std::string *mEndpointName;
    const std::string *mHostName;
    const std::string *mDomainName;
    bool mIsLocal;
};

typedef std::function<bool(const CServerInfo &info)> tConnectionEnableFn;

class CBaseClient : public CBaseEndpoint
{
public:
    CBaseClient(const char *name = 0,
                CBaseWorker *worker = 0,
                CFdbBaseContext *context = 0,
                FdbEndpointId_t service_id = FDB_INVALID_ID,
                FdbEndpointId_t client_id = FDB_INVALID_ID);
    virtual ~CBaseClient();
    /*
     * Connect a client to an address
     * @iparam client: the client to be connected with the address
     * @iparam address: the address to be connected; if not specified,
     *     svc://server_name is used, where server_name is the string passed
     *     when creating CBaseClient
     * @return: the session the client is established with server. To check
     *     the return value, using isValidFdbId();
     *     Note that for "SVC://", isValidFdbId() always return false
     *
     * The supported address format is:
     * tcp://ip address:port number
     * ipc://directory to unix domain socket
     * svc://server name: own server name and get address dynamically
     *     allocated by name server
     */
    ConnectStatus connect(const char *url = 0, int32_t timeout = -1);

    ConnectStatus connect(const char *url, const CConnectionInfo &conn_info, int32_t timeout = -1);
    /*
     * Disconnect the client with server.
     * @iparam sckt_id: don't specify for now
     */
    void disconnect(FdbSocketId_t sckt_id = FDB_INVALID_ID);

    bool local()
    {
        return mIsLocal;
    }

    bool hostConnected(const char *host_name);

    void prepareDestroy();

    const std::string *token() const
    {
        // for client, actually only one token is available
        auto it = mTokens.begin();
        if (it != mTokens.end())
        {
            return &(*it);
        }
        return 0;
    }
    void setConnectionEnableCallback(tConnectionEnableFn callback)
    {
        mConnectionEnableFn = callback;
    }

    void markConnectionValid(const CFdbSocketAddr &addr, const CConnectionInfo &conn_info, bool valid);

    void ready(bool active);
    bool ready();

protected:
    CBaseConnection *doConnect(const CFdbSocketAddr &addr, const CConnectionInfo *conn_info = 0);
    CBaseConnection *doConnect(const char *url, const CConnectionInfo *conn_info = 0);
    void doDisconnect(FdbSocketId_t sckt_id = FDB_INVALID_ID);
    /*
     * Check whether connection is allowed for the host.
     * Warning!!! It is running in the context of FDB_CONTEXT!!!
     */
    virtual bool connectionEnabled(const CServerInfo &conn_info)
    {
        return mConnectionEnableFn ? mConnectionEnableFn(conn_info) : true;
    }

    virtual void onServiceOfferred()
    {}

private:
    bool mIsLocal;
    std::string mConnectedHostName;
    
    typedef std::list<CBaseJob::Ptr> tConnectJobList;
    tConnectJobList mConnectJobList;
    tConnectionEnableFn mConnectionEnableFn;

    void cbConnect(CMethodJob<CBaseClient> *job, CBaseJob::Ptr &ref);
    void cbDisconnect(CMethodJob<CBaseClient> *job, CBaseJob::Ptr &ref);

    void local(bool is_local)
    {
        mIsLocal = is_local;
    }
    void updateSecurityLevel(CBaseConnection *connection);
    void notifyConnectReady(ConnectStatus status);
    void setConnectedHost(const char *name)
    {
        if (name)
        {
            mConnectedHostName = name;
        }
    }
	void doReady(bool active);

    friend class CDefaultContext;
    friend class CConnectClientJob;
    friend class CDisconnectClientJob;
    friend class CIntraNameProxy;
    friend class CBaseHostProxy;
    friend class CIntraHostProxy;
    friend class CNameServer;
    friend class CDataPool;
    friend class CSOMEIPSDParser;
    friend class CEpSocketManager;
};

}
}
#endif
