//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COMMON_HPP
#define COMMON_HPP

#include "DataContainer.hpp"
#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;

session::ProviderId publisherId{12, 10, 1};
SharedBarrier endTestBarrier{"end_barrier_2_procs", 2};
static const uid_t providerUID{1234};
static const uid_t subscriberUID{2345};

#endif
