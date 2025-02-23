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

#ifndef _CBASEENDPOINT_H_
#define _CBASEENDPOINT_H_

#include <string>
#include "common_defs.h"
#include "CEntityContainer.h"
#include "CFdbBaseObject.h"
#include "CMethodJob.h"
#include "CFdbToken.h"
#include "CFdbEventRouter.h"
#include "CSocketManager.h"
#include "CConnectionManager.h"

namespace ipc {
namespace fdbus {
class CBaseWorker;
class CFdbMessage;
struct CFdbSocketAddr;
class CGenericSession;
class CApiSecurityConfig;
class CFdbBaseContext;
class FdbMsgEndpointInfo;
class E2EProtectorBase;
class CGenericSocket;

struct CBaseLinkInfo
{
    CBaseLinkInfo()
        : mIfid(FDB_IFID_AUTO)
        , mProtocol(FDB_PROTO_FDBUS)
        , mDiscType(FDB_DISC_FDBUS)
        , mSocketId(FDB_INVALID_ID)
        , mAsyncRead(true)
        , mNewlyCreated(false)
    {}
    CBaseLinkInfo(FdbInterfaceId_t ifid,
              FdbProtocol_t protocol,
              EDiscoveryType disc_type,
              FdbSocketId_t socket_id = FDB_INVALID_ID,
              bool async_read = true)
        : mIfid(ifid)
        , mProtocol(protocol)
        , mDiscType(disc_type)
        , mSocketId(socket_id)
        , mAsyncRead(async_read)
        , mNewlyCreated(false)
    {}
    FdbInterfaceId_t mIfid;
    FdbProtocol_t mProtocol;
    EDiscoveryType mDiscType;
    FdbSocketId_t mSocketId;
    bool mAsyncRead;
    bool mNewlyCreated; // output
};

struct CConnectionInfo : CBaseLinkInfo
{
    CConnectionInfo()
        : CBaseLinkInfo()
        , mPeerEpid(FDB_INVALID_ID)
        , mInterfaceIp(FDB_IP_INVALID)
        , mInterfacePort(FDB_INET_PORT_INVALID)
    {}
    CConnectionInfo(const char *host_name,
                    FdbEndpointId_t epid,
                    FdbInterfaceId_t ifid,
                    FdbProtocol_t protocol,
                    EDiscoveryType disc_type,
                    FdbSocketId_t socket_id = FDB_INVALID_ID,
                    bool async_read = true,
                    const tFdbIpV4 &interface_ip = FDB_IP_INVALID,
                    int32_t interface_port = FDB_INET_PORT_INVALID)
        : CBaseLinkInfo(ifid, protocol, disc_type, socket_id, async_read)
        , mHostName(host_name ? host_name : "")
        , mPeerEpid(epid)
        , mInterfaceIp(interface_ip)
        , mInterfacePort(interface_port)
    {}
    std::string mHostName;
    FdbEndpointId_t mPeerEpid;
    tFdbIpV4 mInterfaceIp;
    int32_t mInterfacePort;
};

struct CBindInfo : CBaseLinkInfo
{
    CBindInfo()
        : CBaseLinkInfo()
        , mMCastInterface(FDB_IP_INVALID)
    {}
    CBindInfo(FdbInterfaceId_t ifid,
              FdbProtocol_t protocol,
              EDiscoveryType disc_type,
              FdbSocketId_t socket_id = FDB_INVALID_ID,
              const tFdbIpV4 &multicast_ip = FDB_IP_INVALID,
              bool async_read = true)
        : CBaseLinkInfo(ifid, protocol, disc_type, socket_id, async_read)
        , mMCastInterface(multicast_ip)
    {}
    tFdbIpV4 mMCastInterface;
};

struct CProtoCapabilities
{
    CProtoCapabilities()
        : mAllowTCPNormal(false)
        , mAllowTCPSecure(false)
        , mAllowUDPNormal(false)
        , mAllowUDPSecure(false)
        , mAllowLocal(false)
    {}
    bool mAllowTCPNormal;
    bool mAllowTCPSecure;
    bool mAllowUDPNormal;
    bool mAllowUDPSecure;
    bool mAllowLocal;
};

typedef CProtoCapabilities ProtoCaps_t[FDB_PROTO_MAX];
typedef ProtoCaps_t DiscoverableCaps_t[FDB_DISC_MAX];

class CBaseEndpoint : public CFdbBaseObject
{
public:
    typedef CEntityContainer<FdbObjectId_t, CFdbBaseObject *> tObjectContainer;

#define FDB_EP_RECONNECT_ENABLED        (1 << 16)
#define FDB_EP_RECONNECT_ACTIVATED      (1 << 17)
#define FDB_EP_READY                    (1 << 18)
#define FDB_EP_TCP_BLOCKING_MODE        (1 << 19)
#define FDB_EP_IPC_BLOCKING_MODE        (1 << 20)
#define FDB_EP_READ_ASYNC               (1 << 21)
#define FDB_EP_WRITE_ASYNC              (1 << 22)
#define FDB_EP_VALID_SVC_NAME           (1 << 25)
#define FDB_EP_ENABLE_WATCHDOG          (1 << 26)

    CBaseEndpoint(const char *name = 0,
                  CBaseWorker *worker = 0,
                  CFdbBaseContext *context = 0,
                  EObjectRole role = FDB_OBJECT_ROLE_UNKNOWN,
                  FdbEndpointId_t service_id = FDB_INVALID_ID,
                  FdbEndpointId_t client_id = FDB_INVALID_ID);
    ~CBaseEndpoint();

    const std::string &nsName() const
    {
        return mNsName;
    }

    virtual bool ready();

    virtual void ready(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_READY;
        }
        else
        {
            mFlag &= ~FDB_EP_READY;
        }
    }

    /*
     * Kick out a session (usually called by server to kick out a client)
     */
    void kickOut(FdbConnectionId_t cid);
    uint32_t getConnectionCount() const;
    bool connected();

    FdbEndpointId_t getServiceId() const;
    void setServiceId(FdbEndpointId_t svc_id);

    FdbEndpointId_t getClientId() const;
    void setClientId(FdbEndpointId_t svc_id);

    // client & server: self id if not set
    FdbEndpointId_t getEndpointId() const;
    void setEndpointId(FdbEndpointId_t epid);

    FdbEndpointId_t getPeerEpid() const;

    void enableReconnect(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_RECONNECT_ENABLED;
        }
        else
        {
            mFlag &= ~FDB_EP_RECONNECT_ENABLED;
        }
    }

    bool reconnectEnabled() const
    {
        return ((mFlag & (FDB_EP_RECONNECT_ENABLED | FDB_EP_RECONNECT_ACTIVATED)) ==
                         (FDB_EP_RECONNECT_ENABLED | FDB_EP_RECONNECT_ACTIVATED));
    }

    void activateReconnect(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_RECONNECT_ACTIVATED;
        }
        else
        {
            mFlag &= ~FDB_EP_RECONNECT_ACTIVATED;
        }
    }

    bool reconnectActivated() const
    {
        return !!(mFlag & FDB_EP_RECONNECT_ACTIVATED);
    }

    void enableTcpBlockingMode(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_TCP_BLOCKING_MODE;
        }
        else
        {
            mFlag &= ~FDB_EP_TCP_BLOCKING_MODE;
        }
    }

    bool enableTcpBlockingMode() const
    {
        return !!(mFlag & FDB_EP_TCP_BLOCKING_MODE);
    }

    void enableIpcBlockingMode(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_IPC_BLOCKING_MODE;
        }
        else
        {
            mFlag &= ~FDB_EP_IPC_BLOCKING_MODE;
        }
    }

    bool enableIpcBlockingMode() const
    {
        return !!(mFlag & FDB_EP_IPC_BLOCKING_MODE);
    }

    void enableAysncWrite(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_WRITE_ASYNC;
        }
        else
        {
            mFlag &= ~FDB_EP_WRITE_ASYNC;
        }
    }

    bool enableAysncWrite() const
    {
        return !!(mFlag & FDB_EP_WRITE_ASYNC);
    }

    void enableAysncRead(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_READ_ASYNC;
        }
        else
        {
            mFlag &= ~FDB_EP_READ_ASYNC;
        }
    }
    bool enableAysncRead() const
    {
        return !!(mFlag & FDB_EP_READ_ASYNC);
    }

    void enableBlockingMode(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_IPC_BLOCKING_MODE | FDB_EP_TCP_BLOCKING_MODE;
            mFlag &= ~(FDB_EP_WRITE_ASYNC | FDB_EP_READ_ASYNC);
        }
        else
        {
            mFlag &= ~(FDB_EP_IPC_BLOCKING_MODE | FDB_EP_TCP_BLOCKING_MODE);
            mFlag |= FDB_EP_WRITE_ASYNC | FDB_EP_READ_ASYNC;
        }
    }

    int32_t exportableLevel() const
    {
        return mExportableLevel;
    }

    void setExportableLevel(int32_t level)
    {
        mExportableLevel = level;
    }

    bool validSvcName() const
    {
        return !!(mFlag & FDB_EP_VALID_SVC_NAME);
    }
    void validSvcName(bool valid)
    {
        if (valid)
        {
            mFlag |= FDB_EP_VALID_SVC_NAME;
        }
        else
        {
            mFlag &= ~FDB_EP_VALID_SVC_NAME;
        }
    }

    void enableWatchdog(bool active)
    {
        if (active)
        {
            mFlag |= FDB_EP_ENABLE_WATCHDOG;
        }
        else
        {
            mFlag &= ~FDB_EP_ENABLE_WATCHDOG;
        }
    }

    void prepareDestroy();

    void addPeerRouter(const char *peer_router_name)
    {
        mEventRouter.addPeer(peer_router_name);
    }

    CFdbBaseContext *context() const
    {
        return mContext;
    }

    tObjectContainer &getObjectContainer()
    {
        return mObjectContainer;
    }

    // Internal use only!!!
    CBaseConnection *getConnection(FdbConnectionId_t conn_id);
    void deleteConnection(FdbConnectionId_t conn_id);

    void keepAlive(int32_t interval, int32_t retries)
    {
        mKeepAliveInterval = interval;
        mKeepAliveRetries = retries;
    }

    int32_t getKeepAliveInterval() const
    {
        return mKeepAliveInterval;
    }

    int32_t getKeepAliveRetries() const
    {
        return mKeepAliveRetries;
    }
    bool createSSL(const char *public_key,
                   const char *private_key,
                   const char *root_ca,
                   uint32_t verify_type);
    bool createSSL(const char *public_key,
                   const char *private_key,
                   const char *root_ca);
    bool createSSL(const char *public_key,
                   const char *private_key);
    bool createSSL(const char *root_ca,
                   uint32_t verify_type);
    bool createSSL(const char *root_ca);

    bool checkOnlineChannel(EFdbSecureType type, const CFdbOnlineInfo &channel_info);
    void regularHouseKeeping(int32_t interval);

    void setContext(CFdbBaseContext *ctx = 0);

    FdbInstanceId_t instanceId() const
    {
        return mInstanceId;
    }

    void setInstanceId(FdbInstanceId_t id)
    {
        mInstanceId = id;
    }

    CEpSocketManager &getSocketManager()
    {
        return mSocketManager;
    }

    CConnectionManager &getConnectionManager()
    {
        return mConnectionManager;
    }
    void startWatchdog(int32_t interval = 0, int32_t max_retries = 0);
    void stopWatchdog();

    void setConnectionCapabilities(const DiscoverableCaps_t &caps);
    void enableTCPNormal(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableTCPSecure(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableUDPNormal(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableUDPSecure(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableLocal(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableAllConnections(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);
    void enableNormalConnections(EDiscoveryType disc_type, FdbProtocol_t proto, bool enable = true);

    bool TCPNormalEnabled(EDiscoveryType disc_type, FdbProtocol_t proto);
    bool TCPSecureEnabled(EDiscoveryType disc_type, FdbProtocol_t proto);
    bool UDPNormalEnabled(EDiscoveryType disc_type, FdbProtocol_t proto);
    bool UDPSecureEnabled(EDiscoveryType disc_type, FdbProtocol_t proto);
    bool LocalEnabled(EDiscoveryType disc_type, FdbProtocol_t proto);

    const DiscoverableCaps_t &getProtoCaps()
    {
        return mProtoCaps;
    }

    void setVersion(uint32_t major, uint32_t minor)
    {
        mMajorVersion = major;
        mMinorVersion = minor;
    }

    void getVersion(uint32_t &major, uint32_t &minor) const
    {
        major = mMajorVersion;
        minor = mMinorVersion;
    }

    uint32_t getInterfaceVersion() const
    {
        return mMajorVersion;
    }

    void setProtocolVersion(uint32_t version)
    {
        mProtocolVersion = version;
    }

    uint32_t getProtocolVersion() const
    {
        return mProtocolVersion;
    }

    void setTTL(int32_t ttl)
    {
        mTTL = ttl;
    }
    int32_t getTTL() const
    {
        return mTTL;
    }
    void setInitRepetitionsBaseDelay(int32_t interval)
    {
        mInitRepetitionsBaseDelay = interval;
    }
    int32_t getInitRepetitionsBaseDelay()
    {
        return mInitRepetitionsBaseDelay;
    }

    void setOfferCyclicDelay(int32_t interval)
    {
        mOfferCyclicDelay = interval;
    }

    int32_t getOfferCyclicDelay()
    {
        return mOfferCyclicDelay;
    }

    void setInitRepetitionsMax(int32_t interval)
    {
        mInitRepetitionsMax = interval;
    }

    int32_t getInitRepetitionsMax()
    {
        return mInitRepetitionsMax;
    }

    bool checkAddressAllowed(const CFdbSocketAddr &addr, EDiscoveryType disc_type, FdbProtocol_t proto);
    void getEndpointInfo(FdbMsgEndpointInfo &ep_tbl);

    E2EProtectorBase *getRequestProtector(FdbMsgCode_t method_id);
    E2EProtectorBase *getResponseProtector(FdbMsgCode_t method_id);
    E2EProtectorBase *getEventProtector(FdbMsgCode_t event_id);
    E2EProtectorBase *getEventProtectorNoGroup(FdbMsgCode_t event_id);
    void resetProtector();

    void addRequestProtector(FdbMsgCode_t method_id, E2EProtectorBase *protector);
    void addResponseProtector(FdbMsgCode_t method_id, E2EProtectorBase *protector);
    void addEventProtector(FdbMsgCode_t event_id, E2EProtectorBase *protector);

    void unsubscribeAllEvents();

protected:
    std::string mNsName;
    CFdbToken::tTokenList mTokens;
    CFdbBaseContext *mContext;
    DiscoverableCaps_t mProtoCaps;

    void deleteSocket(FdbSocketId_t skid = FDB_INVALID_ID);
    void getDefaultSvcUrl(std::string &url);

    bool requestServiceAddress(const char *server_name = 0, FdbInstanceId_t instance_id = FDB_DEFAULT_INSTANCE);
    bool releaseServiceAddress();
    void onSidebandInvoke(CBaseJob::Ptr &msg_ref);
    void onSidebandReply(CBaseJob::Ptr &msg_ref);

    virtual bool onMessageAuthentication(CFdbMessage *msg, CBaseConnection *connection);
    virtual bool onGetEventAuthentication(CFdbMessage *msg, CBaseConnection *connection);
    virtual bool onSetEventAuthentication(CFdbMessage *msg, CBaseConnection *connection);
    virtual bool onPublishAuthentication(CFdbMessage *msg, CBaseConnection *connection);

    void setNsName(const char *name)
    {
        if (name)
        {
            mNsName = name;
            if (mName.empty())
            {
                mName = mNsName;
            }
        }
    }
    void onPublish(CBaseJob :: Ptr &msg_ref);
    void *getSSLContext() const
    {
        return mSSLContext;
    }
    void getDroppedProcesses(CFdbMsgProcessList &process_list);

    virtual void onKickDog(CBaseJob::Ptr &msg_ref);
    virtual void onBark(CBaseConnection *connection);

    virtual bool sidebandEnabled(FdbProtocol_t protocol, CBaseConnection *connection)
    {
        return false;
    }
    virtual bool socketEnabled(const CFdbSocketAddr &addr,
                               CGenericSocket *socket,
                               const CBaseLinkInfo &link_info)
    {
        return true;
    }

    virtual bool onCreateSocket(CFdbSocketAddr &addr,
                                CBaseSocket::CSocketParams &params,
                                CBaseLinkInfo *link_info)
    {
        return false; // don't share the socket with others by default
    }

private:
    typedef std::map<FdbMsgCode_t, E2EProtectorBase *> tE2EProtectorTbl;
    tObjectContainer mObjectContainer;
    FdbObjectId_t mSnAllocator;
    FdbEndpointId_t mClientId;  // only used during communication between endpoints
    FdbEndpointId_t mServiceId; // only used by someip to identify server
    FdbEndpointId_t mEndpointId; // used as unique id of the endpoint; also as
                                 // mClientId if it is not set
    CFdbEventRouter mEventRouter;

    int32_t mKeepAliveInterval;
    int32_t mKeepAliveRetries;
    std::string mRootCA;
    std::string mPublicKey;
    std::string mPrivateKey;
    void *mSSLContext;
    int32_t mExportableLevel;
    FdbInstanceId_t mInstanceId;
    CEpSocketManager mSocketManager;
    CConnectionManager mConnectionManager;

    int32_t mSDState;
    int32_t mSDCount;
    int32_t mSDInterval;
    int32_t mInitRepetitionsBaseDelay;
    int32_t mOfferCyclicDelay;
    int32_t mInitRepetitionsMax;

    uint32_t mMajorVersion;
    uint32_t mMinorVersion;
    uint32_t mProtocolVersion;
    int32_t mTTL;
    tE2EProtectorTbl mRequestProtectorTbl;
    tE2EProtectorTbl mResponseProtectorTbl;
    tE2EProtectorTbl mEventProtectorTbl;
    
    CBaseConnection *preferredPeer(FdbControlFlag_t ctrl_flag);
    void checkAutoRemove();
    FdbObjectId_t addObject(CFdbBaseObject *obj);
    void removeObject(CFdbBaseObject *obj);
    CFdbBaseObject *getObject(FdbObjectId_t obj_id, bool server_only);
    void unsubscribeConnection(CBaseConnection *connection);
    bool activateConnection(CBaseConnection *connection);
    bool addConnection(CBaseConnection *connection);
    void deactivateConnection(CBaseConnection *connection);
    void removeConnection(CBaseConnection *connection);

    void destroySelf(bool prepare);
    void callDestroyEndpoint(CMethodJob<CBaseEndpoint> *job, CBaseJob::Ptr &ref);
    CFdbBaseObject *findObject(FdbObjectId_t obj_id, bool server_only);
    bool importTokens(const CFdbParcelableArray<std::string> &in_tokens);
    int32_t checkSecurityLevel(const char *token);
    void updateSecurityLevel();
    void updateConnectionInfo(CBaseConnection *connection);
    //bool getConnectedSockets(const CFdbSocketAddr &addr, tSocketTbl &socket_tbl, FdbProtocol_t protocol);
    virtual const CApiSecurityConfig *getApiSecurityConfig()
    {
        return 0;
    }

    void callKickOutSession(CMethodJob<CBaseEndpoint> *job, CBaseJob::Ptr &ref);
    void callWatchdogAction(CMethodJob<CBaseEndpoint> *job, CBaseJob::Ptr &ref);
    bool kickDog(CBaseConnection *connection);
    E2EProtectorBase *getProtector(tE2EProtectorTbl &protector_tbl, FdbMsgCode_t data_id);
    void addProtector(tE2EProtectorTbl &protector_tbl, FdbMsgCode_t data_id,
                        E2EProtectorBase *protector);

    friend class CBaseConnection;
    friend class CUDPConnection;
    friend class CTCPConnection;
    friend class CConnectionManager;
    friend class CFdbMessage;
    friend class CFdbBaseContext;
    friend class CBaseServer;
    friend class CBaseClient;
    friend class CIntraNameProxy;
    friend class CIntraHostProxy;
    friend class CInterHostProxy;
    friend class CFdbEventRouter;
    friend class CFdbBaseObject;
    friend class CDestroyJob;
    friend class CLogProducer;
    friend class CKickOutSessionJob;
    friend class CEpSocketManager;
    friend class CFDBusParser;
    friend class CBaseSocketHandle;
    friend class CSOMEIPParser;
    friend class CConnectionWatchdog;
    friend class CWatchdogJob;
    friend class CSOMEIPSDParser;
    friend class CSOMEIPSvcFinder;
    friend class CSOMEIPSvcOffer;
    friend class CFDBusMessage;
    friend class CSOMEIPMessage;
};

}
}
#endif
