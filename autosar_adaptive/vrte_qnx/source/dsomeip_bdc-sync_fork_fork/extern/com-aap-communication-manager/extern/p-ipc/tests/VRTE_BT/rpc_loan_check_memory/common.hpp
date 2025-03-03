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

#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/utils/Optional.hpp"

#define MAX_LOANS (PIPC_MAX_CONCURRENT_CLIENT_REQUESTS / 2)

using namespace pipc;

static SharedBarrier Barrier{"barrier_4_procs", 4};
static session::ProviderId NegotiationProviderIdA{1, 2, 3};
static session::ProviderId NegotiationProviderIdB{4, 5, 6};
static const transport::Port ServerPort = PIPC_MAX_STATIC_PORTS;
