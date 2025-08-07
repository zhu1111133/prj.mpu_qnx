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

#ifndef _CBASESOCKETFACTORY_H_
#define _CBASESOCKETFACTORY_H_

#include <list>
#include <string>
#include "CSocketImp.h"

namespace ipc {
namespace fdbus {
struct CFdbInterfaceTable
{
public:
    struct IfDesc
    {
        std::string mIpAddr;
        std::string mMask;
        std::string mIfName;
    };
    typedef std::list<IfDesc> tIpAddressTbl;
    tIpAddressTbl mAddrTbl;
    const IfDesc *findByIp(const char *ip_addr) const
    {
        for (auto it = mAddrTbl.begin(); it != mAddrTbl.end(); ++it)
        {
            if (it->mIpAddr == ip_addr)
            {
                return &(*it);
            }
        }
        return 0;
    }
    const IfDesc *findByName(const char *name) const
    {
        for (auto it = mAddrTbl.begin(); it != mAddrTbl.end(); ++it)
        {
            if (it->mIfName == name)
            {
                return &(*it);
            }
        }
        return 0;
    }
};

class CBaseSocketFactory
{
public:
    static CClientSocketImp *createClientSocket(const CFdbSocketAddr &addr);
    static CClientSocketImp *createClientSocket(const char *url);
    static CServerSocketImp *createServerSocket(const CFdbSocketAddr &addr);
    static CServerSocketImp *createServerSocket(const char *url);
    static CUDPSocketImp *createUDPSocket(const CFdbSocketAddr &addr, const tFdbIpV4 &mcast_ip = FDB_IP_INVALID,
                                            bool bind_any = true);
    static CUDPSocketImp *createUDPSocket(const char *url, const tFdbIpV4 &mcast_ip = FDB_IP_INVALID,
                                            bool bind_any = true);
    static bool parseUrl(const char *url, CFdbSocketAddr &addr);
    static bool getIpAddress(CFdbInterfaceTable &addr_tbl);
    static void buildUrl(std::string &url, const char *ip_addr, const char *port, bool secure, EFdbSocketType type);
    static void buildUrl(std::string &url, const char *ip_addr, int32_t port, bool secure, EFdbSocketType type);
    static void buildUrl(std::string &url, const tFdbIpV4 &ip_addr, int32_t port, bool secure, EFdbSocketType type);
    static void buildUrl(std::string &url, uint32_t uds_id, const char *ipc_path = 0);
    static void buildUrl(std::string &url, const char *svc_name,
                         FdbInstanceId_t instance_id = FDB_DEFAULT_INSTANCE);
    static bool sameSubnet(const char *ip1, const char *ip2, const char *mask);
    static void *createSSL(const char *public_key,
                           const char *private_key,
                           const char *root_ca,
                           bool is_client,
                           uint32_t verify_type);
    static void *createSSL(const char *public_key,
                           const char *private_key,
                           const char *root_ca,
                           bool is_client);
    static void *createSSL(const char *public_key,
                           const char *private_key,
                           bool is_client);
    static void *createSSL(const char *root_ca,
                           uint32_t verify_type,
                           bool is_client);
    static void *createSSL(const char *root_ca,
                           bool is_client);
    static bool isValidIpAddr(const char *addr);
    static bool sameTcpAddress(const tFdbIpV4 &ip1, int32_t port1, const tFdbIpV4 &ip2, int32_t port2);
    static bool sameUdpAddress(const tFdbIpV4 &ip1, int32_t port1, const tFdbIpV4 &ip2, int32_t port2);
    static bool sameAddress(const CFdbSocketAddr &addr1, const CFdbSocketAddr &addr2);

private:
    static int32_t buildINetAddress(const char *host_addr, CFdbSocketAddr &addr);
    static int32_t buildIPCAddress(const char *addr_str, CFdbSocketAddr &addr);
    static int32_t buildSvcAddress(const char *host_name, CFdbSocketAddr &addr);
};

}
}
#endif
