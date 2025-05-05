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

#ifndef __CGENERICSOCKET_H__
#define __CGENERICSOCKET_H__

#include <fdbus/CSocketImp.h>
#include <memory>
#include <list>

namespace ipc {
namespace fdbus {
class CGenericSession;
struct CFdbSocketAddr;
class CBaseWorker;
class CGenericSocket;
class CGenericData;

typedef long SocketExtra_t;

typedef std::list<CGenericSession *> tSessionTbl;
class ISocketEventHandle
{
public:
    virtual ~ISocketEventHandle()
    {}
    virtual void onPeerInput(CGenericSession *session)
    {}
    virtual void onPeerOutput(CGenericSession *session)
    {}
    virtual void onPeerOnline(CGenericSession *session)
    {
    }
    virtual void onPeerOffline(CGenericSession *session)
    {}
    virtual int32_t onPeerInputReady(CGenericSession *session)
    {
        return 0;
    }
    virtual void onPreDeleteSocket(CGenericSocket *socket)
    {}
    virtual void onPostDeleteSocket(CGenericSocket *socket)
    {}

    virtual void onSessionError(CGenericSession *session)
    {}
};

class CGenericSocket : public ISocketEventHandle
{
public:
    CGenericSocket(ISocketEventHandle *event_handle = 0, bool enable_async_read = false)
        : mSocketImp(0)
        , mDefaultWorker(0)
        , mPrivateData(0)
        , mSocketEventHandle(event_handle)
        , mSkId(FDB_INVALID_ID)
        , mIfId(FDB_IFID_AUTO)
        , mEnableAsyncRead(enable_async_read)
        , mInternalUseOnly(false)
    {
    }

    ~CGenericSocket();
    void setEventHandle(ISocketEventHandle *event_handle)
    {
        mSocketEventHandle = event_handle;
    }
    void onPeerInput(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onPeerInput(session);
        }
    }
    void onPeerOutput(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onPeerOutput(session);
        }
    }
    void onPeerOnline(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onPeerOnline(session);
        }
    }
    void onPeerOffline(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onPeerOffline(session);
        }
    }
    int32_t onPeerInputReady(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            return mSocketEventHandle->onPeerInputReady(session);
        }
        return 0;
    }

    void onPreDeleteSocket(CGenericSocket *socket)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onPreDeleteSocket(socket);
        }
    }
    void onPostDeleteSocket(CGenericSocket *socket);
    
    void onSessionError(CGenericSession *session)
    {
        if (mSocketEventHandle)
        {
            mSocketEventHandle->onSessionError(session);
        }
    }

    tSessionTbl &getSessions()
    {
        return mSessionTbl;
    }
    void unregisterSession(CGenericSession *session);

    CBaseSocket *getSocket() const
    {
        return mSocketImp;
    }

    CBaseWorker *getWorker()
    {
        return mDefaultWorker;
    }

    void configParameters(const CBaseSocket::CSocketParams &params);
    // for server socket and UDP socket, return true if the address is bound;
    // for TCP client socket, return false (N/A for TCP client)
    virtual bool bound(const CFdbSocketAddr &addr)
    {
        return false;
    }

    // for server socket and UDP socket, return false (UDP is not able to figure out)
    // for TCP client socket, return true if the (server) address is connected
    virtual bool connected(const CFdbSocketAddr &addr)
    {
        return false;
    }

    FdbSocketId_t getSkid() const
    {
        return mSkId;
    }
    void setSkid(FdbSocketId_t id)
    {
        mSkId = id;
    }

    FdbInterfaceId_t getIfId() const
    {
        return mIfId;
    }
    void setIfId(FdbInterfaceId_t ifid)
    {
        mIfId = ifid;
    }

    CGenericData *getPrivateData()
    {
        return mPrivateData;
    }

    void setPrivateData(CGenericData *priv)
    {
        mPrivateData = priv;
    }

    virtual ESocketRole role() const
    {
        return FDB_SOCKET_ROLE_UNKNOWN;
    }

    void markInternalUseOnly(bool active)
    {
        mInternalUseOnly = active;
    }

    bool isInternalUseOnly() const
    {
        return mInternalUseOnly;
    }

protected:
    CBaseSocket::CSocketParams mScktParams;
    CBaseSocket *mSocketImp;
    CBaseWorker *mDefaultWorker;
    CGenericData *mPrivateData;
    tSessionTbl mSessionTbl;

    virtual CGenericSession *onCreateSession(CSocketImp *sock_imp)
    {
        return 0;
    }

    void registerSession(CGenericSession *session);

    bool allSessionDropped();

    bool asyncRead() const
    {
        return mEnableAsyncRead;
    }

    bool sameSocketAddress(const CFdbSocketAddr &addr);

private:
    ISocketEventHandle *mSocketEventHandle;
    FdbSocketId_t mSkId;
    FdbInterfaceId_t mIfId;
    bool mEnableAsyncRead;
    bool mInternalUseOnly;
};

}
}
#endif
