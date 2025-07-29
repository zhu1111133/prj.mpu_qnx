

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
/// @file      SecServImpl.hpp
/// @brief     Class implementation for Ara com data handler -- a class to hold reference to data
/// and signal message reception and transmission
/// @author    VRTE security team
/// @copyright 2019

#include "AraComDataHandler.hpp"
#include "CryptoLog.hpp"
#include "IpcAraComConfigParams.hpp"
namespace ara
{
namespace crypto
{
namespace ipc
{
AraComDataHandler::AraComDataHandler(std::shared_ptr<ara::crypto::ipc::CryptoDataType> crypto_data):
    m_crypto_data{std::move(crypto_data)}
{
    m_crypto_data->buffType.inOutSz_1 = 0;
    m_crypto_data->buffType.inOutSz_2 = 0; // initially zero unless set
}

AraComDataHandler::~AraComDataHandler()
{
}

ara::crypto::ipc::CryptoDataType* AraComDataHandler::GetTargetMem() const
{
    return m_crypto_data.get();
}

bool AraComDataHandler::PostIncomingRequest(const uint16_t request)
{
    m_req = request;
    m_request_cv.notify_one(); // todo : check about notify one vs all

    return true;
}

bool AraComDataHandler::PostOutgoingResponse(const uint16_t response)
{
    m_res = response;
    m_response_cv.notify_one(); // todo : check about notify one vs all
    return true;
}

uint16_t AraComDataHandler::WaitForIncomingRequest()
{
    std::unique_lock<std::mutex> lk(m_request_mutex);
    if (std::cv_status::timeout ==
        m_request_cv.wait_for(lk, std::chrono::seconds(kReqWaitTimeoutInSeconds)))
    { // todo : take care spurious wakeups
        // timed out
        LOG_ERROR << "Error: waiting for incoming request timed out";
        m_req = 0;
    }
    return m_req;
}

uint16_t AraComDataHandler::WaitForResponse()
{
    std::unique_lock<std::mutex> lk(m_response_mutex);

    if (std::cv_status::timeout ==
        m_response_cv.wait_for(lk, std::chrono::seconds(kResWaitTimeoutInSeconds)))
    { // todo : take care spurious wakeups
        // timed out
        LOG_ERROR << "Error: waiting for response timed out";
        m_res = static_cast<uint16_t>(ipc::IPCReturnCode::DAEMON_REQ_FAILED);
    }

    return m_res;
}

} // namespace ipc
} // namespace crypto
} // namespace ara
