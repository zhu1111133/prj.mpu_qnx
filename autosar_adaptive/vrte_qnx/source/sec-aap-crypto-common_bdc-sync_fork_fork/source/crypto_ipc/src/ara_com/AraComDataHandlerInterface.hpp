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
/// @brief     Interface for a class to hold reference to data and signal message reception and
/// transmission
/// @author    VRTE security team
/// @copyright 2019

#ifndef __ARACOMDATAHANDLERINTERFACE_H__
#define __ARACOMDATAHANDLERINTERFACE_H__
#include "IpcCommonTypes.hpp"
#include <memory>

namespace ara
{
namespace crypto
{
namespace ipc
{
class AraComDataHandlerInterface : public std::enable_shared_from_this<AraComDataHandlerInterface>

{
public:
    AraComDataHandlerInterface() = default;
    virtual ~AraComDataHandlerInterface() = default;
    AraComDataHandlerInterface(const AraComDataHandlerInterface&) = delete;
    AraComDataHandlerInterface& operator=(const AraComDataHandlerInterface&) = delete;

    virtual ara::crypto::ipc::CryptoDataType* GetTargetMem() const = 0;
    virtual bool PostIncomingRequest(const uint16_t request) = 0;
    virtual bool PostOutgoingResponse(const uint16_t response) = 0;
    virtual uint16_t WaitForIncomingRequest() = 0;
    virtual uint16_t WaitForResponse() = 0;

private:
};
} // namespace ipc
} // namespace crypto
} // namespace ara
#endif // __ARACOMDATAHANDLERINTERFACE_H__