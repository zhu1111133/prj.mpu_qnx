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

#ifndef _CFDBBASECONTEXT_H_
#define _CFDBBASECONTEXT_H_

#include <vector>
#include <string>
#include "common_defs.h"
#include "CEntityContainer.h"
#include "CBaseWorker.h"
#include "CMethodLoopTimer.h"
#include "CMethodJob.h"
#include "CSocketManager.h"
#include "CSOMEIPSvcFinder.h"
#include "CSOMEIPSvcOffer.h"

namespace ipc {
namespace fdbus {

class CBaseEndpoint;
class CFdbBaseObject;
class CGenericSession;
class CSOMEIPSDChannel;
class FdbMsgContextInfo;
class CSocketConnector;

class CFdbBaseContext : public CBaseWorker
{
public:
    typedef CEntityContainer<FdbEndpointId_t, CBaseEndpoint *> tEndpointContainer;
    typedef std::vector<CBaseEndpoint *> tEndpointTbl;

    CFdbBaseContext(const char *worker_name = "FDBusContext",
                    uint32_t flag = FDB_THREAD_DEFAULT);
    virtual ~CFdbBaseContext();
    static CFdbBaseContext *create(const char *worker_name = "FDBusContext",
                                   uint32_t flag = FDB_THREAD_DEFAULT);

    CBaseEndpoint *getEndpoint(FdbEndpointId_t epid);
    bool serverAlreadyRegistered(CBaseEndpoint *endpoint);
    tEndpointContainer &getEndpoints()
    {
        return mEndpointContainer;
    }
    FdbContextId_t ctxId() const
    {
        return mCtxId;
    }
    void ctxId(FdbContextId_t id)
    {
        mCtxId = id;
    }

    void startHosekeeping(int32_t interval = FDB_HOUSEKEEPING_INTRVAL);
    bool startSOMEIPSD(const tFdbIpV4 &mcast_interface = FDB_IP_INVALID,
                       const tFdbIpV4 &mcast_group = FDB_IP_INVALID,
                       int32_t sd_port = FDB_INET_PORT_INVALID);
    bool startSOMEIPSD(const char *mcast_interface = 0,
                       const char *mcast_group = 0,
                       int32_t sd_port = FDB_INET_PORT_INVALID);
    FdbEndpointId_t registerEndpoint(CBaseEndpoint *endpoint);
    void unregisterEndpoint(CBaseEndpoint *endpoint);
    CCtxSocketManager &getSocketManager()
    {
        return mSocketManager;
    }
    void getEndpointBySession(CGenericSession *session, tEndpointTbl &ep_tbl);
    bool sessionInUse(CGenericSession *session);
    bool socketInUse(CGenericSocket *socket, CBaseEndpoint *exclude_endpoint = 0);
    void removeSocket(CGenericSocket *socket);
    void linkTCPConnection(CGenericSession *session);
    void deleteConnectionBySession(CGenericSession *session);
    FdbSocketId_t allocateSocketId();

    void createClientSocket(const char *url, const CConnectionInfo &conn_info);
    void createUdpSocket(const CConnectionInfo &conn_info);
    void createServerSocket(const char *url, const CBindInfo &bind_info);

    void getClientsByServiceId(FdbEndpointId_t service_id,
                               FdbInstanceId_t instance_id,
                               tEndpointTbl &ep_tbl);
    CFdbBaseObject *getServerByServiceId(FdbEndpointId_t service_id,
                                        FdbObjectId_t obj_id,
                                        FdbInstanceId_t instance_id);
    CFdbBaseObject *getEndpointByClientId(FdbEndpointId_t client_id,
                                         FdbObjectId_t obj_id,
                                         bool is_server);

    CSOMEIPSDChannel *getSOMEIPSDChannel()
    {
        return mSDChannel;
    }

    void getContextInfo(FdbMsgContextInfo &ctx_info);
    void onSocketConnected(CSocketConnector *connector);
    void stopAllServices();
    CSOMEIPSvcFinder &getSvcFinder()
    {
        return mSvcFinder;
    }
    CSOMEIPSvcOffer &getSvcOffer()
    {
        return mSvcOffer;
    }

protected:
    FdbContextId_t mCtxId;
    bool tearup();
    void teardown();
    virtual void regularHouseKeeping(int32_t interval)
    {}

private:
    tEndpointContainer mEndpointContainer;
    void callRegularHouseKeeping(CMethodLoopTimer<CFdbBaseContext> *timer);
    class CHouseKeepingTimer : public CMethodLoopTimer<CFdbBaseContext>
    {
    public:
        CHouseKeepingTimer(CFdbBaseContext *endpoint)
            : CMethodLoopTimer<CFdbBaseContext>(FDB_HOUSEKEEPING_INTRVAL,
                                                true,
                                                endpoint,
                                                &CFdbBaseContext::callRegularHouseKeeping)
        {
        }
    };
    CHouseKeepingTimer mHoseKeepingTimer;
    CCtxSocketManager mSocketManager;
    FdbSocketId_t mSocketIdAllocator;
    CSOMEIPSvcFinder mSvcFinder;
    CSOMEIPSvcOffer mSvcOffer;
    CSOMEIPSDChannel *mSDChannel;

    FdbEndpointId_t doRegisterEndpoint(CBaseEndpoint *endpoint);
    void doUnregisterEndpoint(CBaseEndpoint *endpoint);
    void callRegisterEndpoint(CMethodJob<CFdbBaseContext> *job, CBaseJob::Ptr &ref);
    void callCreateClientSocket(CMethodJob<CFdbBaseContext> *job, CBaseJob::Ptr &ref);
    void callCreateServerSocket(CMethodJob<CFdbBaseContext> *job, CBaseJob::Ptr &ref);

    friend class CRegisterJob;
    friend class CBaseEndpoint;
    friend class CEpSocketManager;
    friend class CCreateClientSocketJob;
    friend class CCreateServerSocketJob;
};

}
}
#endif
