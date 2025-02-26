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
/// @file      IpcAraComConfigParams.cpp
/// @brief     header containing constants used in crypto ipc ara::com flavor
/// @author    VRTE security team
/// @copyright 2019
#ifndef __IPCARACOMCONFIGPARAMS_H__
#define __IPCARACOMCONFIGPARAMS_H__

#include "ara/com/types.h"
namespace ara
{
namespace crypto
{
namespace ipc
{
constexpr std::size_t kFixedPartCryptoSize = sizeof(CryptoDataType) - sizeof(BuffInOut_t);

constexpr std::size_t kAraComMaxSize =
    1216; // a number  fixed for now based on current limitations of ara::com , change in future

constexpr char kInstanceId[]{"56"}; // check service instance manifest to configure it

constexpr uint8_t kHandshakeTimeoutinSeconds = 4;
constexpr uint8_t kMethodResTimeoutinSeconds = 4;

constexpr uint8_t kReqWaitTimeoutInSeconds = 3;
constexpr uint8_t kResWaitTimeoutInSeconds = 2;

const ara::com::InstanceIdentifier kCryptoInstanceIdentifier{kInstanceId};

constexpr char kDaemonRuntimeInstance[]{"/App_sec_server"};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif // __IPCARACOMCONFIGPARAMS_H__
