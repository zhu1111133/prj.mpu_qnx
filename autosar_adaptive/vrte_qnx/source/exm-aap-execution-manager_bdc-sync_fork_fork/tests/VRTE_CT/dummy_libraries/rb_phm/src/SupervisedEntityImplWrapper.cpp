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

#include <iostream>
#include <fstream>

uint32_t g_reportCheckpoint_call_count = 0U;

namespace ara
{
namespace phm
{

SupervisedEntityImplWrapper::SupervisedEntityImplWrapper(
    const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(true) 
{
    (void)f_instanceSpecifier_r;
    g_reportCheckpoint_call_count = 0U;
}

SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() noexcept(true)
{
    // nothing to do
}

void SupervisedEntityImplWrapper::ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true)
{
    (void)f_checkpointId;
    if((g_reportCheckpoint_call_count % 10) == 0)
    {
        std::ofstream call_count_file("/tmp/reportCheckpoint_call_count_" + std::to_string(g_reportCheckpoint_call_count));
    }

    if(g_reportCheckpoint_call_count <= 30)
    {
        g_reportCheckpoint_call_count++;
    }
}

}  // namespace phm
}  // namespace ara

