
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
/// @brief     Class definition for Ara com data handler -- a class to hold reference to data and
/// signal message reception and transmission
/// @author    VRTE security team
/// @copyright 2019

#ifndef __ARACOMDATAHANDLER_H__
#define __ARACOMDATAHANDLER_H__

#include "AraComDataHandlerInterface.hpp"
#include "IpcCommonTypes.hpp"
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
namespace ara
{
namespace crypto
{
namespace ipc
{
class AraComDataHandler : public AraComDataHandlerInterface

{
public:
    AraComDataHandler(std::shared_ptr<ara::crypto::ipc::CryptoDataType> crypto_data);
    ~AraComDataHandler();
    AraComDataHandler(const AraComDataHandler&) = delete;
    AraComDataHandler& operator=(const AraComDataHandler&) = delete;

    ara::crypto::ipc::CryptoDataType* GetTargetMem() const override;
    bool PostIncomingRequest(const uint16_t request) override;
    bool PostOutgoingResponse(const uint16_t response) override;
    uint16_t WaitForIncomingRequest() override;
    uint16_t WaitForResponse() override;

private:
    std::shared_ptr<ara::crypto::ipc::CryptoDataType> m_crypto_data;
    uint16_t m_req;
    uint16_t m_res;
    std::mutex m_response_mutex;
    std::condition_variable m_response_cv;

    std::mutex m_request_mutex;
    std::condition_variable m_request_cv;
};
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif // __ARACOMDATAHANDLER_H__