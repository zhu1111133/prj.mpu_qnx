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

#ifndef __CFDINTERFACENAMESERVER_H__
#define __CFDINTERFACENAMESERVER_H__

#include <string>
#include <list>
#include <string.h>
#include <fdbus/CFdbSimpleSerializer.h>
#include <fdbus/CFdbIfMsgTokens.h>
#include <fdbus/CBaseSysDep.h>
#include <fdbus/CFdbToken.h>
#include <fdbus/CSocketImp.h>
#include <fdbus/CBaseEndpoint.h>

namespace ipc {
namespace fdbus {

enum FdbNsMsgCode
{
    REQ_ALLOC_SERVICE_ADDRESS = 0,
    REQ_REGISTER_SERVICE = 1,
    REQ_UNREGISTER_SERVICE = 2,

    REQ_QUERY_SERVICE = 3,
    REQ_QUERY_SERVICE_INTER_MACHINE = 4,

    REQ_QUERY_HOST_LOCAL = 5,
    REQ_NS_QUERY_EXPORTABLE_SERVICE = 6,

    NTF_HOST_ONLINE_LOCAL = 1,
    NTF_HOST_INFO = 2,

    NTF_WATCHDOG = 3
};

enum FdbHsMsgCode
{
    REQ_REGISTER_LOCAL_HOST = 0,
    REQ_UNREGISTER_LOCAL_HOST = 1,
    REQ_QUERY_HOST = 2,
    REQ_HEARTBEAT_OK = 3,
    REQ_LOCAL_HOST_READY = 4,
    REQ_EXTERNAL_HOST_READY = 5,
    REQ_POST_LOCAL_SVC_ADDRESS = 7,
    REQ_POST_DOMAIN_SVC_ADDRESS = 8,
    REQ_REGISTER_EXTERNAL_DOMAIN = 9,
    REQ_UNREGISTER_EXTERNAL_DOMAIN = 10,
    REQ_HS_QUERY_EXPORTABLE_SERVICE = 11,

    NTF_HOST_ONLINE = 0,
    NTF_HEART_BEAT = 1,
    NTF_EXPORT_SVC_ADDRESS_EXTERNAL = 2,
    NTF_EXPORT_SVC_ADDRESS_INTERNAL = 3,
};

class FdbMsgAddressItem : public IFdbParcelable
{
public:
    FdbMsgAddressItem()
        : mIsSecure(false)
    {
    }
    std::string &tcp_ipc_address()
    {
        return mTCPIPCAddress;
    }
    void set_tcp_ipc_address(const char *addr)
    {
        mTCPIPCAddress = addr;
    }
    void set_tcp_ipc_address(const std::string &addr)
    {
        mTCPIPCAddress = addr;
    }
    int32_t tcp_port() const
    {
        return mTCPPort;
    }
    void set_tcp_port(int32_t port)
    {
        mTCPPort = port;
    }
    EFdbSocketType address_type()
    {
        return mType;
    }
    void set_address_type(EFdbSocketType type)
    {
        mType = type;
    }
    std::string &tcp_ipc_url()
    {
        return mTCPIPCUrl;
    }
    void set_tcp_ipc_url(const char *url)
    {
        mTCPIPCUrl = url;
    }
    void set_tcp_ipc_url(const std::string &url)
    {
        mTCPIPCUrl = url;
    }
    bool is_secure() const
    {
        return mIsSecure;
    }
    void set_secure(bool secure)
    {
        mIsSecure = secure;
    }
    void fromSocketAddress(const CFdbSocketAddr &sckt_addr)
    {
        mTCPIPCAddress = sckt_addr.mAddr;
        mTCPPort = sckt_addr.mPort;
        mType = sckt_addr.mType;
        mTCPIPCUrl = sckt_addr.mUrl;
        mIsSecure = sckt_addr.mSecure;
    }
    void toSocketAddress(CFdbSocketAddr &sckt_addr)
    {
        sckt_addr.mAddr = mTCPIPCAddress;
        sckt_addr.mPort = mTCPPort;
        sckt_addr.mType = mType;
        sckt_addr.mUrl = mTCPIPCUrl;
        sckt_addr.mSecure = mIsSecure;
    }
    int32_t exportable_level() const
    {
        return mExportableLevel;
    }
    void set_exportable_level(int32_t level)
    {
        mExportableLevel = level;
    }
    FdbInterfaceId_t interface_id() const
    {
        return mInterfaceId;
    }
    void set_interface_id(FdbInterfaceId_t id)
    {
        mInterfaceId = id;
    }
    
    FdbProtocol_t protocol() const
    {
        return mProtocol;
    }
    void set_protocol(FdbProtocol_t protocol)
    {
        mProtocol = protocol;
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mTCPIPCAddress
                   << mTCPPort
                   << (uint8_t)mType
                   << mTCPIPCUrl
                   << mIsSecure
                   << mExportableLevel
                   << mInterfaceId
                   << mProtocol;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        uint8_t type;
        deserializer >> mTCPIPCAddress
                     >> mTCPPort
                     >> type
                     >> mTCPIPCUrl
                     >> mIsSecure
                     >> mExportableLevel
                     >> mInterfaceId
                     >> mProtocol;
        mType = (EFdbSocketType)type;
    }
private:
    std::string mTCPIPCAddress;
    int32_t mTCPPort;
    EFdbSocketType mType;
    std::string mTCPIPCUrl;
    bool mIsSecure;
    int32_t mExportableLevel;
    FdbInterfaceId_t mInterfaceId;
    FdbProtocol_t mProtocol;
};

class FdbMsgAddressList : public IFdbParcelable
{
public:
    FdbMsgAddressList()
        : mIsLocal(true)
        , mOptions(0)
    {}
    std::string &service_name()
    {
        return mServiceName;
    }
    void set_service_name(const std::string &name)
    {
        mServiceName = name;
    }
    void set_service_name(const char *name)
    {
        mServiceName = name;
    }
    std::string &host_name()
    {
        return mHostName;
    }
    void set_host_name(const std::string &name)
    {
        mHostName = name;
    }
    void set_host_name(const char *name)
    {
        mHostName = name;
    }
    std::string &endpoint_name()
    {
        return mEndpointName;
    }
    void set_endpoint_name(const std::string &name)
    {
        mEndpointName = name;
    }
    void set_endpoint_name(const char *name)
    {
        mEndpointName = name;
    }
    std::string &domain_name()
    {
        return mDomainName;
    }
    void set_domain_name(const std::string &name)
    {
        mDomainName = name;
    }
    void set_domain_name(const char *name)
    {
        mDomainName = name;
    }
    FdbInstanceId_t instance_id()
    {
        return mInstanceId;
    }
    void set_instance_id(FdbInstanceId_t id)
    {
        mInstanceId = id;
    }
    FdbEndpointId_t endpoint_id()
    {
        return mEndpointId;
    }
    void set_endpoint_id(FdbEndpointId_t id)
    {
        mEndpointId = id;
    }
    bool is_local() const
    {
        return mIsLocal;
    }
    void set_is_local(bool local)
    {
        mIsLocal = local;
    }
    CBASE_tProcId pid() const
    {
        return (CBASE_tProcId)mPid;
    }
    void set_pid(CBASE_tProcId pid)
    {
        mPid = pid;
    }
    CFdbParcelableArray<FdbMsgAddressItem> &address_list()
    {
        return mAddressList;
    }
    FdbMsgAddressItem *add_address_list()
    {
        return mAddressList.Add();
    }
    FdbMsgTokens &token_list()
    {
        mOptions |= mMaskTokenList;
        return mTokenList;
    }
    bool has_token_list() const
    {
        return !!(mOptions & mMaskTokenList);
    }

    void populateTokens(const CFdbToken::tTokenList &tokens)
    {
        mTokenList.clear_tokens();
        mOptions |= mMaskTokenList;
        for (auto it = tokens.begin(); it != tokens.end(); ++it)
        {
            mTokenList.add_tokens(*it);
        }
    }

    void dumpTokens(CFdbToken::tTokenList &tokens)
    {
        const auto &t = mTokenList.tokens();
        for (auto it = t.pool().begin(); it != t.pool().end(); ++it)
        {
            tokens.push_back(*it);
        }
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mServiceName
                   << mHostName
                   << mEndpointName
                   << mDomainName
                   << mInstanceId
                   << mEndpointId
                   << mIsLocal
                   << (uint32_t)mPid
                   << mAddressList
                   << mOptions;
        if (mOptions & mMaskTokenList)
        {
            serializer << mTokenList;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        uint32_t pid;
        deserializer >> mServiceName
                     >> mHostName
                     >> mEndpointName
                     >> mDomainName
                     >> mInstanceId
                     >> mEndpointId
                     >> mIsLocal
                     >> pid
                     >> mAddressList
                     >> mOptions;
        if (mOptions & mMaskTokenList)
        {
            deserializer >> mTokenList;
        }
        mPid = (CBASE_tProcId)pid;
    }
private:
    std::string mServiceName;
    std::string mHostName;
    std::string mEndpointName;
    std::string mDomainName;
    FdbInstanceId_t mInstanceId;
    FdbEndpointId_t mEndpointId;
    bool mIsLocal;
    CBASE_tProcId mPid;
    CFdbParcelableArray<FdbMsgAddressItem> mAddressList;
    FdbMsgTokens mTokenList;
    uint8_t mOptions;
        static const uint8_t mMaskTokenList = 1 << 0;
};

class FdbAddrBindStatus : public IFdbParcelable
{
public:
    const std::string &request_address() const
    {
        return mRequestAddr;
    }
    void request_address(const std::string &addr)
    {
        mRequestAddr = addr;
    }
    const std::string &bind_address() const
    {
        return mBindAddr;
    }
    void set_bind_address(const std::string &addr)
    {
        mBindAddr = addr;
    }
    FdbInterfaceId_t interface_id() const
    {
        return mInterfaceId;
    }
    void set_interface_id(FdbInterfaceId_t id)
    {
        mInterfaceId = id;
    }
    
    FdbProtocol_t protocol() const
    {
        return mProtocol;
    }
    void set_protocol(FdbProtocol_t protocol)
    {
        mProtocol = protocol;
    }
protected:
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mRequestAddr
                   << mBindAddr
                   << mInterfaceId
                   << mProtocol;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mRequestAddr
                     >> mBindAddr
                     >> mInterfaceId
                     >> mProtocol;
    }

private:
    std::string mRequestAddr;
    std::string mBindAddr;
    FdbInterfaceId_t mInterfaceId;
    FdbProtocol_t mProtocol;
};

class FdbMsgAddrBindResults : public IFdbParcelable 
{
public:
    const std::string &service_name() const
    {
        return mServiceName;
    }
    void set_service_name(const std::string &name)
    {
        mServiceName = name;
    }
    CFdbParcelableArray<FdbAddrBindStatus> &address_list()
    {
        return mAddrList;
    }
    FdbAddrBindStatus *add_address_list()
    {
        return mAddrList.Add();
    }
    FdbInstanceId_t instance_id() const
    {
        return mInstanceId;
    }
    void set_instance_id(FdbInstanceId_t id)
    {
        mInstanceId = id;
    }
    FdbEndpointId_t endpoint_id() const
    {
        return mEndpointId;
    }
    void set_endpoint_id(FdbEndpointId_t id)
    {
        mEndpointId = id;
    }
protected:
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mServiceName
                   << mAddrList
                   << mInstanceId
                   << mEndpointId;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mServiceName
                     >> mAddrList
                     >> mInstanceId
                     >> mEndpointId;
    }
private:
    std::string mServiceName;
    CFdbParcelableArray<FdbAddrBindStatus> mAddrList;
    FdbInstanceId_t mInstanceId;
    FdbEndpointId_t mEndpointId;
};

class FdbMsgServerName : public IFdbParcelable
{
public:
    FdbMsgServerName()
        : mExportableLevel(FDB_EXPORTABLE_NODE_INTERNAL)
        , mInstanceId(FDB_DEFAULT_INSTANCE)
    {
        memset(mProtoCaps, 0, sizeof(mProtoCaps));
    }

#define FDB_NS_ALLOW_LOCAL              (1 << 0)
#define FDB_NS_ALLOW_TCP_NORMAL         (1 << 1)
#define FDB_NS_ALLOW_TCP_SECURE         (1 << 2)
#define FDB_NS_ALLOW_UDP_NORMAL         (1 << 3)
#define FDB_NS_ALLOW_UDP_SECURE         (1 << 4)
    std::string &name()
    {
        return mName;
    }
    void set_name(const std::string &n)
    {
        mName = n;
    }
    void set_name(const char *n)
    {
        mName = n;
    }
    std::string &endpoint_name()
    {
        return mEndpointName;
    }
    void set_endpoint_name(const std::string &n)
    {
        mEndpointName = n;
    }
    void set_endpoint_name(const char *n)
    {
        mEndpointName = n;
    }

    void from_proto_caps(const ProtoCaps_t &caps)
    {
        for (auto i = 0; i < Fdb_Num_Elems(caps); ++i)
        {
            if (caps[i].mAllowTCPNormal)
            {
                mProtoCaps[i] |= FDB_NS_ALLOW_TCP_NORMAL;
            }
            if (caps[i].mAllowTCPSecure)
            {
                mProtoCaps[i] |= FDB_NS_ALLOW_TCP_SECURE;
            }
            if (caps[i].mAllowUDPNormal)
            {
                mProtoCaps[i] |= FDB_NS_ALLOW_UDP_NORMAL;
            }
            if (caps[i].mAllowUDPSecure)
            {
                mProtoCaps[i] |= FDB_NS_ALLOW_UDP_SECURE;
            }
            if (caps[i].mAllowLocal)
            {
                mProtoCaps[i] |= FDB_NS_ALLOW_LOCAL;
            }
        }
    }

    void to_proto_caps(ProtoCaps_t &caps) const
    {
        for (auto i = 0; i < Fdb_Num_Elems(caps); ++i)
        {
            caps[i].mAllowTCPNormal = (mProtoCaps[i] & FDB_NS_ALLOW_TCP_NORMAL) ? true : false;
            caps[i].mAllowTCPSecure = (mProtoCaps[i] & FDB_NS_ALLOW_TCP_SECURE) ? true : false;
            caps[i].mAllowUDPNormal = (mProtoCaps[i] & FDB_NS_ALLOW_UDP_NORMAL) ? true : false;
            caps[i].mAllowUDPSecure = (mProtoCaps[i] & FDB_NS_ALLOW_UDP_SECURE) ? true : false;
            caps[i].mAllowLocal = (mProtoCaps[i] & FDB_NS_ALLOW_LOCAL) ? true : false;
        }
    }

    int32_t exportable_level() const
    {
        return mExportableLevel;
    }
    void set_exportable_level(int32_t level)
    {
        mExportableLevel = level;
    }

    FdbInstanceId_t instance_id() const
    {
        return mInstanceId;
    }

    void set_instance_id(FdbInstanceId_t id)
    {
        mInstanceId = id;
    }

    FdbEndpointId_t endpoint_id() const
    {
        return mEndpointId;
    }

    void set_endpoint_id(FdbEndpointId_t id)
    {
        mEndpointId = id;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mName
                   << mEndpointName
                   << mExportableLevel
                   << mInstanceId
                   << mEndpointId;
        for (int32_t i = 0; i < Fdb_Num_Elems(mProtoCaps); ++i)
        {
            serializer << mProtoCaps[i];
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mName
                     >> mEndpointName
                     >> mExportableLevel
                     >> mInstanceId
                     >> mEndpointId;
        for (int32_t i = 0; i < Fdb_Num_Elems(mProtoCaps); ++i)
        {
            deserializer >> mProtoCaps[i];
        }
    }
private:
    std::string mName;
    std::string mEndpointName;
    uint8_t mProtoCaps[FDB_PROTO_MAX];
    int32_t mExportableLevel;
    FdbInstanceId_t mInstanceId;
    FdbEndpointId_t mEndpointId;
};

class FdbMsgExportableSvcAddress : public IFdbParcelable
{
public:
    CFdbParcelableArray<FdbMsgAddressList> &svc_address_list()
    {
        return mSvcAddrList;
    }
    FdbMsgAddressList *add_svc_address_list()
    {
        return mSvcAddrList.Add();
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mSvcAddrList;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mSvcAddrList;
    }
private:
    CFdbParcelableArray<FdbMsgAddressList> mSvcAddrList;
};

class FdbMsgHostRegisterReq : public IFdbParcelable
{
public:
    FdbMsgHostRegisterReq()
        : mOptions(0)
    {}
    std::string &ip_address()
    {
        return mIpAddress;
    }
    void set_ip_address(const std::string &address)
    {
        mIpAddress = address;
    }
    void set_ip_address(const char *address)
    {
        mIpAddress = address;
    }
    std::string &host_name()
    {
        return mHostName;
    }
    void set_host_name(const std::string &name)
    {
        mHostName = name;
    }
    void set_host_name(const char *name)
    {
        mHostName = name;
    }
    void set_cred(const char *cred)
    {
        mCred = cred;
        mOptions |= mMaskCred;
    }
    std::string &cred()
    {
        return mCred;
    }
    bool has_cred() const
    {
        return !!(mOptions & mMaskCred);
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mIpAddress
                   << mHostName
                   << mOptions;
        if (mOptions & mMaskCred)
        {
            serializer << mCred;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mIpAddress
                     >> mHostName
                     >> mOptions;
        if (mOptions & mMaskCred)
        {
            deserializer >> mCred;
        }
    }
private:
    std::string mIpAddress;
    std::string mHostName;
    std::string mCred;
    uint8_t mOptions;
        static const uint8_t mMaskCred = 1 << 0;
};

class FdbMsgHostAddress : public IFdbParcelable
{
public:
    FdbMsgHostAddress()
        : mOptions(0)
    {}
    std::string &ip_address()
    {
        return mIpAddress;
    }
    void set_ip_address(const std::string &address)
    {
        mIpAddress = address;
    }
    void set_ip_address(const char *address)
    {
        mIpAddress = address;
    }
    CFdbParcelableArray<FdbMsgAddressItem> &address_list()
    {
        return mAddressList;
    }
    FdbMsgAddressItem *add_address_list()
    {
        return mAddressList.Add();
    }
    std::string &host_name()
    {
        return mHostName;
    }
    void set_host_name(const std::string &name)
    {
        mHostName = name;
    }
    void set_host_name(const char *name)
    {
        mHostName = name;
    }
    FdbMsgTokens &token_list()
    {
        mOptions |= mMaskTokenList;
        return mTokenList;
    }
    bool has_token_list() const
    {
        return !!(mOptions & mMaskTokenList);
    }
    FdbMsgExportableSvcAddress &export_svc_address()
    {
        return mSvcAddrList;
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mIpAddress
                   << mHostName
                   << mAddressList
                   << mSvcAddrList
                   << mOptions;
        if (mOptions & mMaskTokenList)
        {
            serializer << mTokenList;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mIpAddress
                     >> mHostName
                     >> mAddressList
                     >> mSvcAddrList
                     >> mOptions;
        if (mOptions & mMaskTokenList)
        {
            deserializer >> mTokenList;
        }
    }
private:
    std::string mIpAddress;
    std::string mHostName;
    CFdbParcelableArray<FdbMsgAddressItem> mAddressList;
    FdbMsgTokens mTokenList;
    FdbMsgExportableSvcAddress mSvcAddrList;
    uint8_t mOptions;
        static const uint8_t mMaskTokenList = 1 << 0;
};

class FdbMsgDomainRegisterReq : public IFdbParcelable
{
public:
    FdbMsgDomainRegisterReq()
        : mOptions(0)
    {}
    std::string &domain_name()
    {
        return mDomainName;
    }
    void set_domain_name(const std::string &name)
    {
        mDomainName = name;
    }
    void set_domain_name(const char *name)
    {
        mDomainName = name;
    }
    void set_cred(const char *cred)
    {
        mCred = cred;
        mOptions |= mMaskCred;
    }
    std::string &cred()
    {
        return mCred;
    }
    bool has_cred() const
    {
        return !!(mOptions & mMaskCred);
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mDomainName
                   << mOptions;
        if (mOptions & mMaskCred)
        {
            serializer << mCred;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mDomainName 
                     >> mOptions;
        if (mOptions & mMaskCred)
        {
            deserializer >> mCred;
        }
    }
private:
    std::string mDomainName;
    std::string mCred;
    uint8_t mOptions;
        static const uint8_t mMaskCred = 1 << 0;
};


class FdbMsgDomainAddress : public IFdbParcelable
{
public:
    FdbMsgDomainAddress()
        : mOptions(0)
    {}
    FdbMsgExportableSvcAddress &export_svc_address()
    {
        return mSvcAddrList;
    }
    std::string &domain_name()
    {
        return mDomainName;
    }
    void set_domain_name(const std::string &name)
    {
        mDomainName = name;
    }
    void set_domain_name(const char *name)
    {
        mDomainName = name;
    }
    FdbMsgTokens &token_list()
    {
        mOptions |= mMaskTokenList;
        return mTokenList;
    }
    bool has_token_list() const
    {
        return !!(mOptions & mMaskTokenList);
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mDomainName
                   << mSvcAddrList
                   << mOptions;
        if (mOptions & mMaskTokenList)
        {
            serializer << mTokenList;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mDomainName 
                     >> mSvcAddrList
                     >> mOptions;
        if (mOptions & mMaskTokenList)
        {
            deserializer >> mTokenList;
        }
    }
private:
    std::string mDomainName;
    FdbMsgExportableSvcAddress mSvcAddrList;
    FdbMsgTokens mTokenList;
    uint8_t mOptions;
        static const uint8_t mMaskTokenList = 1 << 0;
};

class FdbMsgHostRegisterAck : public IFdbParcelable
{
public:
    FdbMsgHostRegisterAck()
        : mOptions(0)
    {}
    std::string &domain_name()
    {
        return mDomainName;
    }
    void set_domain_name(const char *dn)
    {
        if (dn)
        {
            mDomainName = dn;
        }
    }
    void set_domain_name(const std::string &dn)
    {
        mDomainName = dn;
    }
    FdbMsgTokens &token_list()
    {
        mOptions |= mMaskTokenList;
        return mTokenList;
    }
    bool has_token_list() const
    {
        return !!(mOptions & mMaskTokenList);
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mDomainName
                   << mOptions;
        if (mOptions & mMaskTokenList)
        {
            serializer << mTokenList;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mDomainName
                     >> mOptions;
        if (mOptions & mMaskTokenList)
        {
            deserializer >> mTokenList;
        }
    }
private:
    std::string mDomainName;
    FdbMsgTokens mTokenList;
    uint8_t mOptions;
        static const uint8_t mMaskTokenList = 1 << 0;
};

class FdbMsgHostInfo : public IFdbParcelable
{
public:
    std::string &name()
    {
        return mName;
    }
    void set_name(const std::string &n)
    {
        mName = n;
    }
    void set_name(const char *n)
    {
        mName = n;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mName;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mName;
    }
private:
    std::string mName;
};

class FdbMsgHostAddressList : public IFdbParcelable
{
public:
    CFdbParcelableArray<FdbMsgHostAddress> &address_list()
    {
        return mAddressList;
    }
    FdbMsgHostAddress *add_address_list()
    {
        return mAddressList.Add();
    }
    FdbMsgExportableSvcAddress &export_svc_address()
    {
        return mSvcAddrList;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mAddressList
                   << mSvcAddrList;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mAddressList
                     >> mSvcAddrList;
    }
private:
    CFdbParcelableArray<FdbMsgHostAddress> mAddressList;
    FdbMsgExportableSvcAddress mSvcAddrList;
};

class FdbMsgServiceInfo : public IFdbParcelable
{
public:
    FdbMsgAddressList &service_addr()
    {
        return mServiceAddr;
    }
    FdbMsgHostAddress &host_addr()
    {
        return mHostAddr;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mServiceAddr
                   << mHostAddr;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mServiceAddr
                     >> mHostAddr;
    }
private:
   FdbMsgAddressList mServiceAddr;
   FdbMsgHostAddress mHostAddr;
};

class FdbMsgServiceTable : public IFdbParcelable
{
public:
    CFdbParcelableArray<FdbMsgServiceInfo> &service_tbl()
    {
        return mServiceTbl;
    }
    FdbMsgServiceInfo *add_service_tbl()
    {
        return mServiceTbl.Add();
    }

    FdbMsgExportableSvcAddress &exported_service_tbl()
    {
        return mExportedSvcTbl;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mServiceTbl
                   << mExportedSvcTbl
                   ;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mServiceTbl
                     >> mExportedSvcTbl
                     ;
    }
private:
    CFdbParcelableArray<FdbMsgServiceInfo> mServiceTbl;
    FdbMsgExportableSvcAddress mExportedSvcTbl;
};

class FdbMsgStatisticsData : public IFdbParcelable
{
public:
    FdbMsgStatisticsData()
        : mSyncRequest(0)
        , mSyncReply(0)
        , mAsyncRequest(0)
        , mAsyncReply(0)
        , mBroadcast(0)
        , mPublish(0)
        , mSend(0)
        , mGetEvent(0)
        , mReturnEvent(0)
        , mSyncStatus(0)
        , mAsyncStatus(0)
    {}
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mSyncRequest
                   << mSyncReply
                   << mAsyncRequest
                   << mAsyncReply
                   << mBroadcast
                   << mPublish
                   << mSend
                   << mGetEvent
                   << mReturnEvent
                   << mSyncStatus
                   << mAsyncStatus
                   ;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mSyncRequest
                     >> mSyncReply
                     >> mAsyncRequest
                     >> mAsyncReply
                     >> mBroadcast
                     >> mPublish
                     >> mSend
                     >> mGetEvent
                     >> mReturnEvent
                     >> mSyncStatus
                     >> mAsyncStatus
                     ;
    }
    uint32_t mSyncRequest;
    uint32_t mSyncReply;
    uint32_t mAsyncRequest;
    uint32_t mAsyncReply;
    uint32_t mBroadcast;
    uint32_t mPublish;
    uint32_t mSend;
    uint32_t mGetEvent;
    uint32_t mReturnEvent;
    uint32_t mSyncStatus;
    uint32_t mAsyncStatus;
};

enum FdbMsgDogStatus
{
    FDB_DOG_ST_DIE = -1,
    FDB_DOG_ST_OK = 0,
    FDB_DOG_ST_NON_EXIST = 1
};

class FdbMsgConnectionInfo : public IFdbParcelable
{
public:
    const std::string &peer_name() const
    {
        return mPeerName;
    }
    void set_peer_name(const char *name)
    {
        mPeerName = name;
    }
    const std::string &peer_address() const
    {
        return mPeerAddress;
    }
    void set_peer_address(const char *address)
    {
        mPeerAddress = address;
    }
    int32_t security_level() const
    {
        return mSecurityLevel;
    }
    void set_security_level(int32_t sec_level)
    {
        mSecurityLevel = sec_level;
    }
    FdbMsgDogStatus dog_status() const
    {
        return mDogStatus;
    }
    void set_dog_status(FdbMsgDogStatus dog_status)
    {
        mDogStatus = dog_status;
    }
    CBASE_tProcId pid() const
    {
        return (CBASE_tProcId)mPid;
    }
    void set_pid(CBASE_tProcId pid)
    {
        mPid = pid;
    }
    FdbMsgStatisticsData &tcp_tx_statistics()
    {
        return mTcpTxStatistics;
    }
    FdbMsgStatisticsData &tcp_rx_statistics()
    {
        return mTcpRxStatistics;
    }
    FdbControlFlag_t ctrl_flag() const
    {
        return mCtrlFlag;
    }
    void set_ctrl_flag(FdbControlFlag_t ctrl_flag)
    {
        mCtrlFlag = ctrl_flag;
    }
    FdbConnectionId_t cid() const
    {
        return mConnId;
    }
    void set_cid(FdbConnectionId_t id)
    {
        mConnId = id;
    }
    uint32_t tx_queue_size() const
    {
        return mTxQueueSize;
    }
    void set_tx_queue_size(uint32_t size)
    {
        mTxQueueSize = size;
    }
    FdbProtocol_t protocol() const
    {
        return mProtocol;
    }
    void set_protocol(FdbProtocol_t proto)
    {
        mProtocol = proto;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mPeerName
                   << mPeerAddress
                   << mSecurityLevel
                   << (int8_t)mDogStatus
                   << (uint32_t)mPid
                   << mTcpTxStatistics
                   << mTcpRxStatistics
                   << mCtrlFlag
                   << mConnId
                   << mTxQueueSize
                   << mProtocol
                   ;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        int8_t dog_status;
        uint32_t pid;
        deserializer >> mPeerName
                     >> mPeerAddress
                     >> mSecurityLevel
                     >> dog_status
                     >> pid
                     >> mTcpTxStatistics
                     >> mTcpRxStatistics
                     >> mCtrlFlag
                     >> mConnId
                     >> mTxQueueSize
                     >> mProtocol
                     ;
        mDogStatus = (FdbMsgDogStatus)dog_status;
        mPid = (CBASE_tProcId)pid;
    }
private:
    std::string mPeerName;
    std::string mPeerAddress;
    int32_t mSecurityLevel;
    FdbMsgDogStatus mDogStatus;
    CBASE_tProcId mPid;
    FdbMsgStatisticsData mTcpTxStatistics;
    FdbMsgStatisticsData mTcpRxStatistics;
    FdbControlFlag_t mCtrlFlag;
    FdbConnectionId_t mConnId;
    uint32_t mTxQueueSize;
    FdbProtocol_t mProtocol;
};

class FdbMsgEndpointInfo : public IFdbParcelable
{
public:
    FdbMsgEndpointInfo()
        : mContextJobQueueSize(0)
        , mWorkerJobQueueSize(0)
        , mOption(0)
    {
    }
    const std::string &endpoint_name() const
    {
        return mEndpointName;
    }
    void set_endpoint_name(const char *endpoint)
    {
        mEndpointName = endpoint;
    }
    const std::string &server_name() const
    {
        return mServerName;
    }
    void set_server_name(const char *name)
    {
        mServerName = name;
    }
    CFdbParcelableArray<FdbMsgConnectionInfo> &endpoint_tbl()
    {
        return mConnectionTbl;
    }
    FdbMsgConnectionInfo *add_client_tbl()
    {
        return mConnectionTbl.Add();
    }
    uint32_t context_job_queue_size() const
    {
        return mContextJobQueueSize;
    }
    void set_context_job_queue_size(uint32_t size)
    {
        mContextJobQueueSize = size;
        mOption |= mMaskHasContext;
    }
    bool has_context_job_queue_size() const
    {
        return !!(mOption & mMaskHasContext);
    }
    uint32_t worker_job_queue_size() const
    {
        return mWorkerJobQueueSize;
    }
    void set_worker_job_queue_size(uint32_t size)
    {
        mWorkerJobQueueSize = size;
        mOption |= mMaskHasWorker;
    }
    bool has_worker_job_queue_size() const
    {
        return !!(mOption & mMaskHasWorker);
    }
    FdbInstanceId_t instance_id()
    {
        return mInstanceId;
    }
    void set_instance_id(FdbInstanceId_t id)
    {
        mInstanceId = id;
    }
    FdbEndpointId_t endpoint_id()
    {
        return mEndpointId;
    }
    void set_endpoint_id(FdbEndpointId_t id)
    {
        mEndpointId = id;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mEndpointName
                   << mServerName 
                   << mConnectionTbl
                   << mInstanceId
                   << mEndpointId
                   << mOption;
        if (mOption & mMaskHasContext)
        {
            serializer << mContextJobQueueSize;
        }
        if (mOption & mMaskHasWorker)
        {
            serializer << mWorkerJobQueueSize;
        }
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mEndpointName
                     >> mServerName 
                     >> mConnectionTbl
                     >> mInstanceId
                     >> mEndpointId
                     >> mOption;
        if (mOption & mMaskHasContext)
        {
            deserializer >> mContextJobQueueSize;
        }
        if (mOption & mMaskHasWorker)
        {
            deserializer >> mWorkerJobQueueSize;
        }
    }
private:
    std::string mEndpointName;
    std::string mServerName;
    uint32_t mContextJobQueueSize;
    uint32_t mWorkerJobQueueSize;
    CFdbParcelableArray<FdbMsgConnectionInfo> mConnectionTbl;
    FdbInstanceId_t mInstanceId;
    FdbEndpointId_t mEndpointId;
    uint8_t mOption;
        static const uint8_t mMaskHasContext = 1 << 0;
        static const uint8_t mMaskHasWorker = 1 << 1;
};

class FdbMsgContextInfo : public IFdbParcelable
{
public:
    std::string mContextName;
    CFdbParcelableArray<FdbMsgEndpointInfo> mEndpointInfoTbl;

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mContextName
                   << mEndpointInfoTbl;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mContextName
                     >> mEndpointInfoTbl;
    }
};

class FdbMsgAppInfo : public IFdbParcelable
{
public:
    std::string mAppName;
    CFdbParcelableArray<FdbMsgContextInfo> mContextInfoTbl;
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mAppName
                   << mContextInfoTbl;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mAppName
                     >> mContextInfoTbl;
    }
};

class FdbMsgQueryPeerInfo : public IFdbParcelable
{
public:
    FdbConnectionId_t cid() const
    {
        return mConnId;
    }
    void set_cid(FdbConnectionId_t id)
    {
        mConnId = id;
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mConnId;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mConnId;
    }
private:
    FdbConnectionId_t mConnId;
};

class FdbMsgEventCacheItem : public IFdbParcelable
{
public:
    int32_t event() const
    {
        return mEvent;
    }
    void set_event(int32_t event)
    {
        mEvent = event;
    }
    const std::string &topic() const
    {
        return mTopic;
    }
    void set_topic(const char *topic)
    {
        mTopic = topic;
    }
    int32_t size() const
    {
        return mSize;
    }
    void set_size(int32_t size)
    {
        mSize = size;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mEvent 
                   << mTopic 
                   << mSize;
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mEvent 
                     >> mTopic 
                     >> mSize;
    }
private:
    int32_t mEvent;
    std::string mTopic;
    int32_t mSize;
};

class FdbMsgEventCache : public IFdbParcelable
{
public:
    CFdbParcelableArray<FdbMsgEventCacheItem> &cache()
    {
        return mCache;
    }
    FdbMsgEventCacheItem *add_cache()
    {
        return mCache.Add();
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mCache; 
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mCache; 
    }
    
private:
    CFdbParcelableArray<FdbMsgEventCacheItem> mCache;
};

class FdbMsgAllExportableService : public IFdbParcelable
{
public:
    FdbMsgExportableSvcAddress &upstream_table()
    {
        return mUpstreamTable;
    }
    FdbMsgExportableSvcAddress &local_table()
    {
        return mLocalTable;
    }
    FdbMsgExportableSvcAddress &downstream_table()
    {
        return mDownstreamTable;
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << mUpstreamTable
                   << mLocalTable
                   << mDownstreamTable
                   ; 
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer >> mUpstreamTable
                     >> mLocalTable
                     >> mDownstreamTable
                     ; 
    }
private:
    FdbMsgExportableSvcAddress mUpstreamTable;
    FdbMsgExportableSvcAddress mLocalTable;
    FdbMsgExportableSvcAddress mDownstreamTable;
};

}
}

#endif

