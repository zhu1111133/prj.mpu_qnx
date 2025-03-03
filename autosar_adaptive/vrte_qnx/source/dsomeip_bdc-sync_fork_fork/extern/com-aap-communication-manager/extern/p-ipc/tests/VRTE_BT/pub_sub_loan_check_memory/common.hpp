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

#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/pub_sub/SubscriberPublicState.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>
/** @brief No. of messages the publisher sends. */
#define N_MSGS (PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS / 2)
#define MAX_LOANS (PIPC_MAX_CONCURRENT_CLIENT_REQUESTS / 2)

using namespace pipc;

SharedBarrier Barrier{"barrier_4_procs", 4};
session::ProviderId TopicA{1, 2, 3};
session::ProviderId TopicB{4, 5, 6};
transport::Port PublisherPort = PIPC_MAX_STATIC_PORTS;
