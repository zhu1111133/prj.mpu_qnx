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

#ifndef __CGENERICUDPSESSION_H__
#define __CGENERICUDPSESSION_H__

#include "CGenericSession.h"

namespace ipc {
namespace fdbus {
class CGenericUdpSession : public CGenericSession
{
public:
    CGenericUdpSession(CGenericSocket *parent_socket, CSocketImp *sock_imp)
        : CGenericSession(parent_socket, sock_imp)
    {}
    int32_t sendSync(const uint8_t *data, int32_t size)
    {
        return -1;
    }
    int32_t sendSync(const uint8_t *data, int32_t size, const tFdbIpV4 &ip, int32_t port)
    {
        return -1;
    }

    int32_t recvSync(uint8_t *data, int32_t size)
    {
        return -1;
    }
    int32_t recvSync(uint8_t *data, int32_t size, tFdbIpV4 &ip, int32_t &port)
    {
        return -1;
    }

    void onDataError()
    {
    }

    void onReadError()
    {
    }

    void onWriteError()
    {
    }

    bool join(const tFdbIpV4 &mcast_ip);
    bool drop();
    bool isMulticast() const;

    bool bound(const CFdbSocketAddr &addr);

protected:
    void onError()
    {}
    void onHup()
    {}
};

}
}
#endif

