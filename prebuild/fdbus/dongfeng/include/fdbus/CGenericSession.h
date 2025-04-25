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

#ifndef __CGENERICSESSION_H__
#define __CGENERICSESSION_H__

#include "CBaseFdWatch.h"

namespace ipc {
namespace fdbus {
class CGenericSocket;
class CSocketImp;
class CBaseWorker;
class CGenericData;
struct CFdbSocketAddr;
class CFdbBaseContext;
class tFdbIpV4;

#define FdbSessionDropped(_session) (!(_session).get() || ((_session).use_count() <= 1))

class CGenericSession : public CBaseFdWatch
{
public:
    CGenericSession(CGenericSocket *parent_socket, CSocketImp *sock_imp);
    CSocketImp *getSocket()
    {
        return mSocketImp;
    }
    // TCP: retry until data is sent;
    // UDP: not supported
    virtual int32_t sendSync(const uint8_t *data, int32_t size);
    // TCP: retry until data is sent; ip and port are ignored
    // UDP: not supported
    virtual int32_t sendSync(const uint8_t *data, int32_t size, const tFdbIpV4 &ip, int32_t port);
    // TCP: send as much as possible without blocking
    // UDP: not supported
    virtual int32_t sendAsync(const uint8_t *data, int32_t size);
    // TCP: send as much as possible without blocking; ip and port are ignored
    // UDP: send and forget; no retry
    virtual int32_t sendAsync(const uint8_t *data, int32_t size, const tFdbIpV4 &ip, int32_t port);
    // Only supported by UDP multicast
    virtual int32_t sendMCast(const uint8_t *data, int32_t size);
    // TCP: receive until all data is available;
    // UDP: not supported
    virtual int32_t recvSync(uint8_t *data, int32_t size);
    // TCP: receive until all data is available;
    // UDP: not supported
    virtual int32_t recvAsync(uint8_t *data, int32_t size);
    // TCP: receive until all data is available; ip and port are ignored
    // UDP: not supported
    virtual int32_t recvSync(uint8_t *data, int32_t size, tFdbIpV4 &ip, int32_t &port);
    // TCP: receive until all data is available; ip and port are ignored
    // UDP: receive as many as possible and return immediately
    virtual int32_t recvAsync(uint8_t *data, int32_t size, tFdbIpV4 &ip, int32_t &port);
    
    ~CGenericSession();

    CGenericSocket *getParentSocket() const
    {
        return mParentSocket;
    }
    CBaseWorker *getWorker() const;

    void autoRemoveParentSocket(bool active)
    {
        mAutoRemoveParentSocket = active;
    }

    CGenericData *getPrivateData()
    {
        return mPrivateData;
    }

    void setPrivateData(CGenericData *priv)
    {
        mPrivateData = priv;
    }

    // for UDP session, return false (since UDP is not able to figure out)
    // for TCP session, return true if peer address matches
    virtual bool connected(const CFdbSocketAddr &addr)
    {
        return false;
    }

    // for UDP session, return false if it doesn't bind to any port;
    // otherwise return true if the bound address matches
    virtual bool bound(const CFdbSocketAddr &addr);

    CFdbBaseContext *getContext() const;

protected:
    CGenericSocket *mParentSocket;
    CSocketImp *mSocketImp;
    CGenericData *mPrivateData;

    void onInput();
    void onOutput();
    void onError();
    void onHup();
    int32_t onInputReady();

    int32_t writeStream(const uint8_t *data, int32_t size);
    int32_t readStream(uint8_t *data, int32_t size);

private:
    bool mAutoRemoveParentSocket;
};
}
}
#endif
