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

#ifndef _CSOCKETIMP_H_
#define _CSOCKETIMP_H_

#include <stdint.h>
#include <string>
#include "common_defs.h"

namespace ipc {
namespace fdbus {

#define FDB_IP_INVALID ::ipc::fdbus::gInvalidIp
#define FDB_VALID_IP(_ip) _ip.isValid()
#define FDB_IP_ALL_INTERFACE "0"
#define FDB_LOCAL_HOST "127.0.0.1"
#define FDB_LOCAL_HOST_DIGIT 0x0100007F

#define FDB_INET_PORT_INVALID -2
#define FDB_INET_PORT_AUTO  0
#define FDB_VALID_PORT(_port) ((_port) > FDB_INET_PORT_AUTO)

enum EFdbSocketType
{
    FDB_SOCKET_TCP,
    FDB_SOCKET_UDP,
    FDB_SOCKET_IPC,
    FDB_SOCKET_SVC,
    FDB_SOCKET_MAX
};

enum ESocketRole
{
    FDB_SOCKET_ROLE_CLIENT,
    FDB_SOCKET_ROLE_SERVER,
    FDB_SOCKET_ROLE_BOTH,
    FDB_SOCKET_ROLE_UNKNOWN
};

enum class ESpecialIpType : uint8_t
{
    FDB_IP_ALL_ADDRESS,
    FDB_IP_INVALID_ADDRESS,
    FDB_IP_NORMAL_ADDRESS
};

class tFdbIpV4
{
public:
    tFdbIpV4()
        : mIsIpV6(false)
        , mAddressType(ESpecialIpType::FDB_IP_INVALID_ADDRESS)
    {
    }
    tFdbIpV4(ESpecialIpType type, bool is_ipv6)
        : mIsIpV6(is_ipv6)
        , mAddressType(type)
    {
    }
    tFdbIpV4(uint32_t ipv4_addr) // for IPv4
    {
        setIpV4Addr(ipv4_addr);
    }

    tFdbIpV4(const uint8_t *ipv6_addr) // for IPv6
    {
        setIpV6Addr(ipv6_addr);
    }

    tFdbIpV4(const char *addr) // for IPv4 & IPv6
    {
        fromString(addr);
    }

    tFdbIpV4(const tFdbIpV4 &origin)
    {
        setAddr(origin);
    }
    
    bool isValid() const
    {
        return mAddressType != ESpecialIpType::FDB_IP_INVALID_ADDRESS;
    }
    void invalid()
    {
        mAddressType = ESpecialIpType::FDB_IP_INVALID_ADDRESS;
    }
    bool isAnyInterface() const;
    void setAnyInterface(bool is_ipv6)
    {
        mIsIpV6 = is_ipv6;
        mAddressType = ESpecialIpType::FDB_IP_ALL_ADDRESS;
    }
    bool isLocalHost() const;
    void setLocalHost(bool is_ipv6);

    bool isIpV6() const
    {
        return mIsIpV6;
    }

    const char *getLocalHostStr() const;
    const char *getAllAddressStr() const;

    uint32_t getIpV4Addr() const;
    void setIpV4Addr(uint32_t ipv4_addr);

    const uint8_t *getIpV6Addr() const;
    uint8_t *getIpV6Addr();
    void setIpV6Addr(const uint8_t *ipv6_addr);

    void setAddr(const tFdbIpV4 &right);

    bool fromString(const char *addr);
    bool toString(std::string &str) const;
    
    bool operator==(const tFdbIpV4 &right) const;
    bool operator!=(const tFdbIpV4 &right) const;

    tFdbIpV4 &operator=(const tFdbIpV4 &right); // for IPv4 & IPv6
    tFdbIpV4 &operator=(uint32_t right); // for IPv4
    tFdbIpV4 &operator=(const char *right); // for IPv4 & IPv6
    tFdbIpV4 &operator=(const uint8_t *right); // for IPV6
private:
    bool mIsIpV6;
    ESpecialIpType mAddressType;
    union
    {
        // valid upon !mIsIpV6
        uint32_t mV4Address;
        // valid upon mIsIpV6
        uint8_t mV6Address[16];
    };
};

extern tFdbIpV4 gInvalidIp;

struct CFdbSocketAddr
{
    CFdbSocketAddr()
        : mType(FDB_SOCKET_MAX)
        , mPort(FDB_INET_PORT_INVALID)
        , mSecure(false)
    {}
    void buildUrl();
    void updateIp(const char *addr);
    void updateIp(const tFdbIpV4 &addr);
    void updatePort(int32_t port);
    void updateSecure(bool secure);
    std::string mUrl;
    EFdbSocketType mType;
    std::string mAddr;
    tFdbIpV4 mAddrDigit;
    int32_t mPort;
    bool mSecure;
};

struct CFdbSocketCredentials
{
    uint32_t pid;
    uint32_t gid;
    uint32_t uid;
};

struct CFdbSocketConnInfo
{
    tFdbIpV4 mPeerIp;
    int32_t mPeerPort;
    CFdbSocketAddr mSelfAddress;
};

class CBaseSocket
{
public:
    struct CSocketParams
    {
        bool mBlockMode;
        int32_t mKeepAliveInterval;
        int32_t mKeepAliveRetry;
        void *mSSLContext;
        tFdbIpV4 mInterfaceIp; // for TCP client to select an interface ip
        int32_t mInterfacePort; // for TCP client to specify the interface port
        CSocketParams(bool block_mode,
                      int32_t ka_interval,
                      int32_t ka_retry,
                      void *ssl_ctx,
                      const tFdbIpV4 &interface_ip = FDB_IP_INVALID,
                      int32_t interface_port = FDB_INET_PORT_INVALID)
            : mBlockMode(block_mode)
            , mKeepAliveInterval(ka_interval)
            , mKeepAliveRetry(ka_retry)
            , mSSLContext(ssl_ctx)
            , mInterfaceIp(interface_ip)
            , mInterfacePort(interface_port)
        {
        }
        CSocketParams()
            : mBlockMode(true)
            , mKeepAliveInterval(0)
            , mKeepAliveRetry(0)
            , mSSLContext(0)
            , mInterfaceIp(FDB_IP_INVALID)
            , mInterfacePort(FDB_INET_PORT_INVALID)
        {}
    };
    CBaseSocket()
    {
        mCred.pid = UINT32_MAX;
        mCred.gid = UINT32_MAX;
        mCred.uid = UINT32_MAX;
        mConn.mPeerPort = FDB_INET_PORT_INVALID;
        mConn.mSelfAddress.mType = FDB_SOCKET_MAX;
        mConn.mSelfAddress.mAddrDigit = FDB_IP_INVALID;
        mConn.mSelfAddress.mPort = FDB_INET_PORT_INVALID;
        mAbnormal = false;
    }

    CBaseSocket(const CFdbSocketAddr &addr)
    {
        mCred.pid = UINT32_MAX;
        mCred.gid = UINT32_MAX;
        mCred.uid = UINT32_MAX;
        // for server, this is incorrect but not used; for client,
        // this is correct.
        mConn.mPeerPort = addr.mPort;
        mConn.mPeerIp = addr.mAddrDigit;
        mConn.mSelfAddress = addr;
        mAbnormal = false;
    }

    virtual ~CBaseSocket()
    {
    }

    const CFdbSocketCredentials &getPeerCredentials()
    {
        return mCred;
    }
    const CFdbSocketConnInfo &getConnectionInfo()
    {
        return mConn;
    }
    const CFdbSocketAddr &getAddress()
    {
        return mConn.mSelfAddress;
    }

    virtual int getFd()
    {
        return -1;
    }

    virtual bool isSecure() const
    {
        return mConn.mSelfAddress.mSecure;
    }

    virtual bool isMulticast() const
    {
        return false;
    }

    virtual tFdbIpV4 getMCastInterface() const
    {
        return FDB_IP_INVALID;
    }

    virtual void setAbnormal(bool isabnormal)
    {
	mAbnormal = isabnormal;
    }

    virtual bool isAbnormal() const
    {
        return mAbnormal;
    }

    CFdbSocketCredentials mCred;
    CFdbSocketConnInfo mConn;
    bool mAbnormal;
};

class CSocketImp : public CBaseSocket
{
public:
    CSocketImp()
        : CBaseSocket()
    {
    }

    CSocketImp(const CFdbSocketAddr &addr)
        : CBaseSocket(addr)
    {
    }

    virtual int32_t send(const uint8_t *data, int32_t size)
    {
        return -1;
    }

    virtual int32_t send(const uint8_t *data, int32_t size, const tFdbIpV4 &ip, int32_t port)
    {
        return -1;
    }

    virtual int32_t sendMCast(const uint8_t *data, int32_t size)
    {
        return -1;
    }

    virtual int32_t recv(uint8_t *data, int32_t size)
    {
        return -1;
    }
    virtual int32_t recv(uint8_t *data, int32_t size, tFdbIpV4 &ip, int32_t &port)
    {
        return -1;
    }
    virtual bool createSSL(void *ctx, bool server)
    {
        return false;
    }
    void forgetPeerAddress()
    {
        mConn.mPeerIp.invalid();
        mConn.mPeerPort = FDB_INET_PORT_INVALID;
    }
};

class CClientSocketImp : public CBaseSocket
{
public:
    CClientSocketImp()
        : CBaseSocket()
    {
    }

    CClientSocketImp(const CFdbSocketAddr &addr)
        : CBaseSocket(addr)
    {
    }

    virtual CSocketImp *connect(const CSocketParams &params)
    {
        return 0;
    }
};

class CServerSocketImp : public CBaseSocket
{
public:
    CServerSocketImp()
        : CBaseSocket()
    {
    }

    CServerSocketImp(const CFdbSocketAddr &addr)
        : CBaseSocket(addr)
    {
    }

    virtual bool bind()
    {
        return false;
    }

    virtual CSocketImp *accept(const CSocketParams &params)
    {
        return 0;
    }
};

class CUDPSocketImp : public CBaseSocket
{
public:
    CUDPSocketImp()
        : CBaseSocket()
        , mMCastInterface(FDB_IP_INVALID)
    {
    }

    CUDPSocketImp(const CFdbSocketAddr &addr, const tFdbIpV4 &mcast_interface = FDB_IP_INVALID,
                    bool bind_any = true)
        : CBaseSocket(addr)
        , mMCastInterface(mcast_interface)
        , mBindAny(bind_any)
    {
    }

    virtual CSocketImp *bind()
    {
        return 0;
    }

    bool isMulticast() const
    {
        return FDB_VALID_IP(mMCastInterface);
    }

    tFdbIpV4 getMCastInterface() const
    {
        return mMCastInterface;
    }
protected:
    tFdbIpV4 mMCastInterface;
    bool mBindAny;
};

}
}
#endif
