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

#ifndef __CBASECONNECTION_H__
#define __CBASECONNECTION_H__

#include "common_defs.h"
#include "CBaseFdWatch.h"
#include "CFdbMessage.h"
#include "CBaseSysDep.h"
#include "CEntityContainer.h"
#include "CSocketImp.h"
#include "CConnectionWatchdog.h"

namespace ipc {
namespace fdbus {
class CGenericSession;
class CConnectionManager;
class CBaseEndpoint;
class CSocketImp;
class ISocketEventHandle;
class tFdbIpV4;

struct CFdbSocketInfo
{
    CFdbSocketAddr const *mAddress;
};

struct CFdbSessionInfo
{
    CFdbSocketInfo mContainerSocket;
    CFdbSocketCredentials const *mCred;
    CFdbSocketConnInfo const *mConn;
};

class CBaseConnection
{
public:
    typedef CEntityContainer<FdbMsgSn_t, CBaseJob::Ptr> PendingMsgTable_t;
    struct CStatisticsData
    {
        uint32_t mSyncRequest;
        uint32_t mSyncReply;
        uint32_t mAsyncRequest;
        uint32_t mAsyncReply;
        uint32_t mBroadcast;
        uint32_t mPublish;
        uint32_t mSend;
        uint32_t mGetEvent;
        uint32_t mSetEvent;
        uint32_t mReturnEvent;
        uint32_t mSyncStatus;
        uint32_t mAsyncStatus;
        CStatisticsData()
            : mSyncRequest(0)
            , mSyncReply(0)
            , mAsyncRequest(0)
            , mAsyncReply(0)
            , mBroadcast(0)
            , mPublish(0)
            , mSend(0)
            , mGetEvent(0)
            , mSetEvent(0)
            , mReturnEvent(0)
            , mSyncStatus(0)
            , mAsyncStatus(0)
        {
        }
    };
    struct CStatistics
    {
        CStatisticsData mTx;
        CStatisticsData mRx;
    };
    enum EStatType
    {
        STAT_TX,
        STAT_RX
    };
    CBaseConnection(CGenericSession *session);
    virtual ~CBaseConnection();
    CSocketImp *getSocket();
    FdbConnectionId_t getConnId() const
    {
        return mConnId;
    }
    void setConnId(FdbConnectionId_t cid)
    {
        mConnId = cid;
    }
    const std::string &senderName() const
    {
        return mSenderName;
    }
    void senderName(const char *name)
    {
        mSenderName = name;
    }

    bool isSecure() const;

    const CStatistics &getStatistics()
    {
        return mStatistics;
    }

    virtual bool sendMessageRef(CBaseJob::Ptr &ref);
    virtual bool sendMessage(CFdbMessage* msg) { return false; }
    virtual void onPeerNoResponse(){}
    void terminateMessage(FdbMsgSn_t msg, int32_t status, const char *reason = 0);
    CFdbMessage *peepPendingMessage(FdbMsgSn_t sn);
    void getSessionInfo(CFdbSessionInfo &info);
    EFdbSocketType getSocketType() const;
    
    bool hostIp(tFdbIpV4 &host_ip);
    bool peerIp(tFdbIpV4 &peer_ip);

    #define FDB_CTRLFLAG_NORMAL     0
    #define FDB_CTRLFLAG_CHANID     1
    FdbControlFlag_t getCtrlFlag(int32_t type = FDB_CTRLFLAG_NORMAL);
    void regularHouseKeeping(int32_t interval);

    void securityLevel(int32_t level)
    {
        mSecurityLevel = level;
    }
    int32_t securityLevel() const
    {
        return mSecurityLevel;
    }
    void token(const char *token)
    {
        mToken = token;
    }
    const std::string &token()
    {
        return mToken;
    }

    CBASE_tProcId pid() const
    {
        return mPid;
    }
    void pid(CBASE_tProcId pid)
    {
        mPid = pid;
    }

    bool setProtocolHandle(ISocketEventHandle *handle);
    CGenericSession *getSession() const
    {
        return mSession;
    }

    // check if the connected peer address matches the address
    virtual bool connected(const CFdbSocketAddr &addr)
    {
        return false;
    }

    virtual bool bound(const CFdbSocketAddr &addr);

    virtual bool validateDestination(const CFdbSocketAddr &addr)
    {
        return false;
    }

    virtual bool pendingForConnection()
    {
        return false;
    }

    virtual bool pendingForConnection(const CFdbSocketAddr &addr)
    {
        return false;
    }

    PendingMsgTable_t &getPendingMsgTable()
    {
        return mPendingMsgTable;
    }

    void setPeerEpid(FdbEndpointId_t epid)
    {
        mPeerEpid = epid;
    }

    FdbEndpointId_t getPeerEpid() const
    {
        return mPeerEpid;
    }

    const CFdbSocketAddr &getSelfAddress() const;

    void terminateMessage(CBaseJob::Ptr &job, int32_t status, const char *reason);
    bool sendMessageSync(CBaseJob::Ptr &ref, CFdbMessage *msg);
    void doStatistics(EFdbMessageType msg_type, bool no_reply, bool sync, EStatType stat_type);
    virtual CBaseEndpoint *getEndpoint() const;
    virtual void setEndpoint(CBaseEndpoint *endpoint);
    FdbProtocol_t getProtocol();
    FdbInterfaceId_t getIfId();

    bool isLocalHost();
    int32_t rank(FdbControlFlag_t ctrl_flag);

    CConnectionWatchdog &getKeepAliveWatchdog()
    {
        return mKeepAliveWatchdog;
    }

    virtual void getPeerAddr(tFdbIpV4 &peer_ip, int32_t &peer_port)
    {
        peer_ip = FDB_IP_INVALID;
        peer_port = FDB_INET_PORT_INVALID;
    }

    CConnectionManager *getConnectionManager()
    {
        return mConnectionManager;
    }

    void discardPendingMessages();

    virtual ESocketRole role() const;

    void markValid(bool active)
    {
        mValidConnection = active;
    }

    bool isValidConnection() const
    {
        return mValidConnection;
    }

    bool isInternalUseOnly() const;

    void enableSideband(bool active)
    {
        mEnableSideband = active;
    }

    bool sidebandEnabled() const
    {
        return mEnableSideband;
    }

protected:
    std::string mSenderName;
    CStatistics mStatistics;
    FdbConnectionId_t mConnId;
    PendingMsgTable_t mPendingMsgTable;
    CGenericSession *mSession;

private:
    int32_t mSecurityLevel;
    std::string mToken;
    CBASE_tProcId mPid;
    static const int32_t mMaxPendingMsg = 1000;

    FdbEndpointId_t mPeerEpid;
    CConnectionManager *mConnectionManager;
    CConnectionWatchdog mKeepAliveWatchdog;

    bool mValidConnection;
    bool mEnableSideband;
};
}
}
#endif
