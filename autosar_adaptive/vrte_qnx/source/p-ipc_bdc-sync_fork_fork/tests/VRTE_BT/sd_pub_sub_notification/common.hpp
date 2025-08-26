//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "SharedBarrier.hpp"
#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#define DATA_CONTAINER DataContainer<16>

/** @brief No. of messages the publisher sends. */
#define N_MSGS (PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS / 4)

using namespace pipc;

SharedBarrier Barrier{"barrier_2_procs", 2};
session::ProviderId publisherId{12, 10, 1};

#endif
