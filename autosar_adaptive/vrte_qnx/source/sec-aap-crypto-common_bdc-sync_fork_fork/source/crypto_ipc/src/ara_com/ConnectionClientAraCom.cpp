//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      ConnectionClientAraCom.cpp
/// @brief     Class implementation for crypto IPC connection client for ara::com
/// @author    VRTE security team
/// @copyright 2019

#include "ConnectionClientAraCom.hpp"

#include "IpcCommonTypes.hpp"
#include <algorithm>
#include <chrono>
#include <string>
#include <unistd.h>

#include "CryptoLog.hpp"
#include "IpcAraComConfigParams.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
std::atomic<bool> ConnectionClientAraCom::s_runtime_init{false};
ConnectionClientAraCom::ConnectionClientAraCom(ReqID id, crypto_providers::CryptoProviderId provider) noexcept:
    m_CtxId{id},
    m_provider{provider},
    m_crypto_data{nullptr},
    m_current_request{ReqID::INVALID_REQ_ID}
{
}

ConnectionClientAraCom::~ConnectionClientAraCom() noexcept
{
}

ReqID ConnectionClientAraCom::GetCtxId() const
{
    return m_CtxId;
}

crypto_providers::CryptoProviderId ConnectionClientAraCom::GetServiceProvider() const
{
    return m_provider;
    ;
}

CryptoDataType* ConnectionClientAraCom::GetTargetMem() const
{
    return m_crypto_data.get();
}

std::uint64_t ConnectionClientAraCom::GetConnectionID() const
{
    return m_clientId;
}

bool ConnectionClientAraCom::GetPeerCredentials(PeerCredentials& credentials) const
{
    return false;
}

bool ConnectionClientAraCom::Send(const void* buf, size_t bufSize)
{
    bool ret{false};
    if (nullptr != m_proxyInst_p)
    {
        uint16_t reqID =
            static_cast<uint16_t>(((static_cast<const IPCRequest*>(buf))
                                       ->reqId)); // static cast is allowed as per Adaptive
                                                  // guidelines is used , instead of c style casts
        m_current_request = static_cast<ReqID>(reqID);

        bosch::vrte::sec::crypto::OutputprocessRequest output;
        auto& crypto_data = output.ret;

        // size could be variable , so always check for max limit and also limit the number of bytes
        // copied to required number
        output.ret.firstsize = m_crypto_data->buffType.inOutSz_1;
        output.ret.secondsize = m_crypto_data->buffType.inOutSz_2;
        std::size_t flex_size = output.ret.firstsize + output.ret.secondsize;
        std::size_t actual_size = kFixedPartCryptoSize + flex_size;

        if (kAraComMaxSize < (actual_size))
        {
            LOG_ERROR << "data size is more than what underlying transport could support!: " <<
                       m_crypto_data->buffType.inOutSz_1 <<
                       "  : " <<
                       m_crypto_data->buffType.inOutSz_2;
            ret = false;
        }
        char* temp_array = (char*)m_crypto_data.get(); // c style cast not allowed !!!!

        // CopyArray(temp_array, crypto_data.databuf.begin(), crypto_data.firstsize,
        // crypto_data.secondsize);
        //------------------------------------------------------------------------------------------------
        std::size_t source_offset = kFixedPartCryptoSize;
        std::size_t dest_offset = 0;
        std::copy(temp_array + dest_offset,
                  temp_array + source_offset - 1,
                  output.ret.databuf.begin()); // todo : double copy, this is ugly, but there is no
                                               // other way, untill we remodel the datatypes
        if (m_crypto_data->buffType.inOutSz_1 > 0)
        {
            //  output.ret.databuf1.reserve(m_crypto_data->buffType.inOutSz_1);
            std::copy(std::begin(m_crypto_data->buffType.inOut_1),
                      std::begin(m_crypto_data->buffType.inOut_1) +
                          m_crypto_data->buffType.inOutSz_1,
                      output.ret.databuf1.begin());
        }
        if (m_crypto_data->buffType.inOutSz_2 > 0)
        {
            // output.ret.databuf2.reserve(m_crypto_data->buffType.inOutSz_2);
            std::copy(std::begin(m_crypto_data->buffType.inOut_2),
                      std::begin(m_crypto_data->buffType.inOut_2) +
                          m_crypto_data->buffType.inOutSz_2,
                      output.ret.databuf2.begin());
        }
        //------------------------------------------------------------------------------------------------
        auto l_future = m_proxyInst_p->processRequest(reqID, m_clientId, output.ret);
        auto status = l_future.wait_for(std::chrono::seconds(kMethodResTimeoutinSeconds));
        if (status != ara::core::future_status::kReady)
        {
            LOG_ERROR << "Handshake timed out, no response from Daemon!";
            return false;
        }

        auto result = l_future.GetResult(); // no other way untill future.then works // todo : check
                                            // for possibility to copy to heap
        if (result.HasValue())
        { // error handling
            ret = true;
            m_output = result.Value();
        }
        else
        {
            ret = false;
            LOG_ERROR << " ara::com method returned error instead of value";
        }
    }

    else
    {
        LOG_ERROR << "send called too early,  proxy not built yet ";
        ret = false;
    }
    return ret;
}

bool ConnectionClientAraCom::Recv(void* buf, size_t& bufSize)
{
    bool ret{false};
    (static_cast<IPCResponse*>(buf))->returnCode =
        static_cast<ara::crypto::ipc::IPCReturnCode>(m_output.returnCode);
    IPCResponse rsp;
    LOG_INFO << "return code : " << m_output.returnCode << " " << m_output.ret.databuf2.size();

    if (nullptr != m_proxyInst_p)
    {
        {
            // logic for response from processrequest
            auto crypt = GetTargetMem();
            // CopyArray(m_output.ret.databuf.begin(), (char*)crypt, m_output.ret.firstsize,
            // m_output.ret.secondsize);
            //--------------------------------------------------------------------------------------------
            m_crypto_data->buffType.inOutSz_1 = m_output.ret.firstsize;
            m_crypto_data->buffType.inOutSz_2 = m_output.ret.secondsize;
            std::size_t source_offset = kFixedPartCryptoSize;
            std::copy(m_output.ret.databuf.begin(),
                      m_output.ret.databuf.end(),
                      (char*)crypt); // todo : double copy, this is ugly, but there is no other
                                     // way, untill we remodel the datatypes
            if (m_crypto_data->buffType.inOutSz_1 > 0)
            {
                std::copy(m_output.ret.databuf1.begin(),
                          m_output.ret.databuf1.end(),
                          std::begin(m_crypto_data->buffType.inOut_1));
            }

            if (m_crypto_data->buffType.inOutSz_2 > 0)
            {
                std::copy(m_output.ret.databuf2.begin(),
                          m_output.ret.databuf2.end(),
                          std::begin(m_crypto_data->buffType.inOut_2));
            }
            //--------------------------------------------------------------------------------------------
            ret = true;
        }
    }
    else
    {
        LOG_ERROR << "recv called too early,  proxy not built yet ";
        ret = false;
    }
    return ret;
}

bool ConnectionClientAraCom::Init()
{
    m_crypto_data = std::unique_ptr<CryptoDataType>(new CryptoDataType);
    m_crypto_data->buffType.inOutSz_1 = 0; // initially zero unless set
    m_crypto_data->buffType.inOutSz_2 = 0; // TODO : need for ctr for CryptoDataType?

    if (!s_runtime_init)
    {
        /* initialize runtime and connect to RouDi*/
        auto duration_in_microsec =
            std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::system_clock::now().time_since_epoch())
                .count(); // milli or micro, are there side effects of micro?
                          // micro seconds used to cover corner cases :)
        auto instance_param = std::string("/") + std::to_string(duration_in_microsec) +
                              std::string("_") + std::to_string(getpid());

        /* removing the retrun value ara::Runtime& runtime as per code review comment*/
        ara::Runtime& runtime = ara::Runtime::GetInstance(std::move(instance_param));
        static_cast<void>(runtime);
    }

    bool ret = false;

    ara::com::InstanceIdentifier instance_id(kInstanceId);

    auto serviceHandlesResult =
        bosch::vrte::sec::crypto::proxy::SecCryptoServiceProxy::FindService(instance_id);
    if (!serviceHandlesResult.HasValue())
    {
        LOG_ERROR << "FindProxyInTime - Error for instance " <<instance_id.ToString() << ", error code: " <<
                   serviceHandlesResult.Error();
    }
    else
    {
        auto service_list = serviceHandlesResult.Value();

        if (0 != service_list.size())
        {
            auto instance_match =
                [instance_id](
                    bosch::vrte::sec::crypto::proxy::SecCryptoServiceProxy::HandleType& handle) {
                    return (instance_id == handle.GetInstanceId());
                };

            if (service_list.end() !=
                std::find_if(service_list.begin(), service_list.end(), instance_match))
            {
                if (nullptr == m_proxyInst_p)
                {
                    m_proxyInst_p =
                        std::unique_ptr<bosch::vrte::sec::crypto::proxy::SecCryptoServiceProxy>(
                            new bosch::vrte::sec::crypto::proxy::SecCryptoServiceProxy(
                                instance_id));
                    // todo : use make_unique
                    if (nullptr != m_proxyInst_p)
                    {
                        ret = true;

                        auto l_future =
                            m_proxyInst_p->cryptoHandshake(static_cast<uint16_t>(m_CtxId),
                                                           static_cast<uint16_t>(m_provider));
                        LOG_INFO << " m_proxyInst_p->cryptoHandshake\n";

                        auto status =
                            l_future.wait_for(std::chrono::seconds(kHandshakeTimeoutinSeconds));
                        if (status != ara::core::future_status::kReady)
                        {
                            LOG_ERROR << "Handshake timed out, no response from Daemon!";
                            return false;
                        }
                        auto result =
                            l_future.GetResult(); // no other way untill future.then works // todo :
                                                  // check for possibility to copy to heap
                        if (result.HasValue())
                        { // error handling
                            ret = true;
                            auto handshake_resp = result.Value();
                            m_clientId =
                                handshake_resp
                                    .clientID; // check for return code  and return true / false
                            LOG_INFO << "handshake reply recvd,  client id : " << m_clientId;
                            LOG_INFO << "ret code : " << handshake_resp.returnCode;
                            ret = true;
                        }
                        else
                        {
                            ret = false;
                            LOG_ERROR << " ara::com method returned error instead of value";
                        }
                    }
                    else
                    {
                        ret = false;
                    }
                }
            }
            else
            {
                ret = false;
            }
        }

        else
        {
            ret = false;
            LOG_INFO << "No Instance available\n";
        }
    }
    return ret;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
