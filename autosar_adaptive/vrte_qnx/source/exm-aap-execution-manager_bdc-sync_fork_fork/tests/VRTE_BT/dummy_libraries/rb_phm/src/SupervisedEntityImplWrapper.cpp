// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      SupervisedEntityImplWrapper.cpp
/// @brief     dummy SupervisedEntityImplWrapper implementation
/// @copyright DENSO Corporation 2024
/// @author    Hiroki Seki
//=============================================================================

#include "ara/phm/SupervisedEntityImplWrapper.h"

#include "ara/phm/supervised_entity.h"

#include "pipc_sa/pimp/Socket.hpp"

#include <iostream>

constexpr uint8_t tPayload = 255;
constexpr std::uint16_t tMaxNumberElements = 512U;
pipc_sa::pimp::Socket<tPayload, tMaxNumberElements, true>  t_IpcClient;
bool isInitialize = false;

struct CheckpointBuffer
{
    uint64_t tTimestamp{0U};     ///< Timestamp
    uint32_t tCheckpointId{0U};  ///< Checkpoint ID
};

namespace ara
{
namespace phm
{

SupervisedEntityImplWrapper::SupervisedEntityImplWrapper(
    const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(true) 
{
    std::cout << "SupervisedEntityImplWrapper::SupervisedEntityImplWrapper() start\n";

    (void)f_instanceSpecifier_r;

    // IPC Connect
    if (t_IpcClient.connect("SE_ALIVE_EXM") == pipc_sa::ReturnCode::kOk)
    {
        std::cout << "SE_ALIVE_EXM socket connect OK\n";
        isInitialize = true;
    } 
   
    std::cout << "SupervisedEntityImplWrapper::SupervisedEntityImplWrapper() end\n";
}

SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() noexcept(true)
{
    std::cout << "SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() start\n";

    if (isInitialize)
    {
        t_IpcClient.close();
    }

    std::cout << "SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() end\n";
}

void SupervisedEntityImplWrapper::ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true)
{
    // Send data set
    struct CheckpointBuffer message;
    timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);

    uint64_t microSec;

    microSec = (static_cast<uint64_t>(tp.tv_nsec) / 1000U);
    microSec += (static_cast<uint64_t>(tp.tv_sec) * 1000000U);

    message.tTimestamp = microSec;
    message.tCheckpointId = f_checkpointId; 

    if (isInitialize)
    {
        std::cout << "send Checkpoint to PHM Daemon\n";
        t_IpcClient.trySend(message);    
    }
}

}  // namespace phm
}  // namespace ara

