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
/// @file      SecServImpl.cpp
/// @brief     Class implementation for the ARA::COM implementation
/// @author    VRTE security team
/// @copyright 2019

#include "SecServerImpl.hpp"
#include "CryptoLog.hpp"
#include <algorithm>
#include <iostream>

#include "IpcAraComConfigParams.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
SecServerImpl::~SecServerImpl() noexcept
{
}

uint32_t SecServerImpl::s_latest_client_id = 0;

SecServerImpl::SecServerImpl(const ara::com::InstanceIdentifier& f_instance,
                             ConnectionHandler handler) noexcept:
    bosch::vrte::sec::crypto::skeleton::SecCryptoServiceSkeleton{f_instance},
    m_connection_handler{handler},
    m_instance{f_instance},
    m_crypto_data{nullptr}
{
}

ara::core::Future<bosch::vrte::sec::crypto::OutputprocessRequest>
SecServerImpl::processRequest(const uint16_t input0,
                              const uint32_t input1,
                              const InOutStruct input2) // not const& asspecified in com api ref doc
                                                        // cannot move from const  need to copy
{
    CLOG_INFO("processreq called , Req ID : %d , ClientID : %d ", input0, input1);

    ara::core::Promise<bosch::vrte::sec::crypto::OutputprocessRequest> promise;

    struct bosch::vrte::sec::crypto::OutputprocessRequest result;
    {
        const std::lock_guard<std::mutex> ara_guard(m_ara_com_mutex);
        auto crypt = m_client_map[input1]->GetTargetMem();
        char* temp_array = (char*)crypt;
        auto& size1 = input2.firstsize;
        auto& size2 = input2.secondsize;
        crypt->buffType.inOutSz_1 = size1;
        crypt->buffType.inOutSz_2 = size2;

        //------------------------------------------------------------------------
        {
            std::size_t source_offset = kFixedPartCryptoSize;
            std::copy(input2.databuf.begin(),
                      input2.databuf.end(),
                      temp_array); // todo : double copy, this is ugly, but there is no other
                                   // way, untill we remodel the datatypes
            if (size1 > 0)
            {
                std::copy(input2.databuf1.begin(),
                          input2.databuf1.end(),
                          std::begin(crypt->buffType.inOut_1));
            }
            if (size2 > 0)
            {
                std::copy(input2.databuf2.begin(),
                          input2.databuf2.end(),
                          std::begin(crypt->buffType.inOut_2));
            }
        }
        //-------------------------------------------------------------------------
        m_client_map[input1]->PostIncomingRequest(input0);
        //------------------------------------------------------ recv
        auto respcode = m_client_map[input1]->WaitForResponse();
        result.returnCode = respcode;
        crypt = m_client_map[input1]->GetTargetMem();
        result.ret.firstsize = crypt->buffType.inOutSz_1;
        result.ret.secondsize = crypt->buffType.inOutSz_2;

        std::size_t flex_size = result.ret.firstsize + result.ret.secondsize;
        std::size_t actual_size = kFixedPartCryptoSize + flex_size;

        if (kAraComMaxSize < (actual_size))
        {
            CLOG_ERROR("data size is more than what underlying transport could support!: ",
                       result.ret.firstsize,
                       "  : ",
                       result.ret.secondsize);
            result.returnCode = 0;
        }

        temp_array = (char*)crypt; // c style cast not allowed !!!!

        //------------------------------------------------------------------------
        {
            std::size_t source_offset = kFixedPartCryptoSize;
            std::copy(temp_array,
                      temp_array + +source_offset - 1,
                      result.ret.databuf
                          .begin()); // todo : double copy, this is ugly, but there is no other
            // way, untill we remodel the datatypes
            if (crypt->buffType.inOutSz_1 > 0)
            {
                // result.ret.databuf1.reserve( crypt->buffType.inOutSz_1);
                std::copy(std::begin(crypt->buffType.inOut_1),
                          std::begin(crypt->buffType.inOut_1) + crypt->buffType.inOutSz_1,
                          result.ret.databuf1.begin());
            }
            if (crypt->buffType.inOutSz_2 > 0)
            {
                //   result.ret.databuf2.reserve( crypt->buffType.inOutSz_2);
                std::copy(std::begin(crypt->buffType.inOut_2),
                          std::begin(crypt->buffType.inOut_2) + crypt->buffType.inOutSz_2,
                          result.ret.databuf2.begin());
            }
        }
        //-------------------------------------------------------------------------
    }

    promise.set_value(result);
    return promise.get_future();
}

ara::core::Future<bosch::vrte::sec::crypto::OutputcryptoHandshake>
SecServerImpl::cryptoHandshake(const uint16_t input0, const uint16_t input1)
{
    CLOG_INFO("handshake method called : req ID %d , Provider %d", input0, input1);

    ara::core::Promise<bosch::vrte::sec::crypto::OutputcryptoHandshake> promise;
    struct bosch::vrte::sec::crypto::OutputcryptoHandshake result;

    // happy case
    result.returnCode = IPCReturnCode::NO_ERROR;

    ReqID req = static_cast<ReqID>(input0);
    auto data_sptr =
        std::make_shared<AraComDataHandler>(m_crypto_data); // new used because parameter to ctr
                                                            // has to be raw ptr for compatibility
    auto conn_ptr =
        Connection::Uptr(new ConnectionServerAraCom(s_latest_client_id,
                                                    req,
                                                    static_cast<crypto_providers::CryptoProviderId>(input1),
                                                    data_sptr,
                                                    0)); // c++11 , change to make_unique in c++14
    std::thread newthread{m_connection_handler, std::move(conn_ptr)};
    m_ctx_threads.push_back(std::move(newthread));
    {
        const std::lock_guard<std::mutex> ara_guard(m_ara_com_mutex);
        result.clientID = ++s_latest_client_id;
        m_client_map[result.clientID] = data_sptr;
    }
    promise.set_value(result);
    return promise.get_future();
}

//----------------------- this is used to show how to send only required data not used for actual
// crypto operations in this iteration ------------//
void SecServerImpl::setKey(const uint16_t input0, const uint32_t input1, const guidstruct input2)
{
    CLOG_INFO("SetKey called reqID %d , client id: %d , guid1 : %d , guid2 : %d :\n",
              input0,
              input1,
              input2.QwordMs,
              input2.QwordLs);
    {
        const std::lock_guard<std::mutex> ara_guard(m_ara_com_mutex);
        m_client_map[input1]->GetTargetMem()->Guid_1.mQwordLs = input2.QwordLs;
        m_client_map[input1]->GetTargetMem()->Guid_1.mQwordMs = input2.QwordMs;
        m_client_map[input1]->PostIncomingRequest(input0);
    }
}

void SecServerImpl::Stop()
{
    // have this function , because , doubtful about whether its safe to join threads from dtr()!
    std::for_each(
        m_ctx_threads.begin(),
        m_ctx_threads.end(),
        std::mem_fn(
            &std::thread::join)); // todo : check joinable before joining ,
                                  // not needed at the moment as we are not joining or detaching
}

bool SecServerImpl::Init()
{
    m_crypto_data = std::make_shared<ara::crypto::ipc::CryptoDataType>();
    if (nullptr == m_crypto_data)
    {
        return false;
    }
    return true;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
