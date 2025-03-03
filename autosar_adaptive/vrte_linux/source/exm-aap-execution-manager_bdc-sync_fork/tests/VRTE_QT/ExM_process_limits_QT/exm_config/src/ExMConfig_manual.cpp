//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class MyLoader
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string>


#include "ldr/Loader.hpp"
#include "ldr/InstanceIf.hpp"
#include "log/Debug.hpp"
#include "utils/ProcessLimits.hpp"
#include "TestConfig.hpp"

namespace exm {
namespace ldr {


StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    // Create application instance limitTypeCPU
    InstanceIf* limitTypeCPU = reg.getNewInstance();
    if ( nullptr == limitTypeCPU ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeCPU->setTimeout(500, 500);
    if ( limitTypeCPU->init("LimitTypeCPU", "./process_limits") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeCPU->arguments.add_arg("ProcessLimits.LimitTypeCPU") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeCPU->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeCPU->reportsProcessState(true);
    limitTypeCPU->setOneShot();
    if ( reg.registerInstance(limitTypeCPU) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    utils::ProcessLimit tlimit_A(utils::ProcessLimit::LimitType::CPU, TEST_PARAM_CPU_LIMIT);
    if ( StdReturnType::OK != limitTypeCPU->SetProcessLimit(tlimit_A)) {return StdReturnType::GENERAL_ERROR; }

    // Create application instance limitTypeAdrSpace
    InstanceIf* limitTypeAdrSpace = reg.getNewInstance();
    if ( nullptr == limitTypeAdrSpace ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeAdrSpace->setTimeout(500, 500);
    if ( limitTypeAdrSpace->init("LimitTypeAdrSpace", "./process_limits") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeAdrSpace->arguments.add_arg("ProcessLimits.LimitTypeAdrSpace") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeAdrSpace->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeAdrSpace->reportsProcessState(true);
    limitTypeAdrSpace->setOneShot();
    if ( reg.registerInstance(limitTypeAdrSpace) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    if ( limitTypeAdrSpace->add_dependency(limitTypeCPU, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    utils::ProcessLimit tlimit_C(utils::ProcessLimit::LimitType::ADDRESSSPACE, TEST_PARAM_AS_LIMIT);
    if ( StdReturnType::OK != limitTypeAdrSpace->SetProcessLimit(tlimit_C)) {return StdReturnType::GENERAL_ERROR; }

    // Create application instance limitTypeHeap
    InstanceIf* limitTypeHeap = reg.getNewInstance();
    if ( nullptr == limitTypeHeap ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeHeap->setTimeout(500, 500);
    if ( limitTypeHeap->init("LimitTypeHeap", "./process_limits") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeHeap->arguments.add_arg("ProcessLimits.LimitTypeHeap") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeHeap->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeHeap->reportsProcessState(true);
    limitTypeHeap->setOneShot();
    if ( reg.registerInstance(limitTypeHeap) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    if ( limitTypeHeap->add_dependency(limitTypeAdrSpace, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    utils::ProcessLimit tlimit_H(utils::ProcessLimit::LimitType::HEAP, TEST_PARAM_HEAP_LIMIT);
    if ( StdReturnType::OK != limitTypeHeap->SetProcessLimit(tlimit_H)) {return StdReturnType::GENERAL_ERROR; }

    // Create application instance limitTypeAll
    InstanceIf* limitTypeAll = reg.getNewInstance();
    if ( nullptr == limitTypeAll ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeAll->setTimeout(500, 500);
    if ( limitTypeAll->init("LimitTypeAll", "./process_limits") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeAll->arguments.add_arg("ProcessLimits.*") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( limitTypeAll->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    limitTypeAll->reportsProcessState(true);
    limitTypeAll->setOneShot();
    if ( reg.registerInstance(limitTypeAll) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    if ( limitTypeAll->add_dependency(limitTypeHeap, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != limitTypeAll->SetProcessLimit(tlimit_A)) {return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != limitTypeAll->SetProcessLimit(tlimit_C)) {return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != limitTypeAll->SetProcessLimit(tlimit_H)) {return StdReturnType::GENERAL_ERROR; }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Don't change the scheduling parameters for the EM
    (void) sch_policy;
    (void) sch_param;
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
