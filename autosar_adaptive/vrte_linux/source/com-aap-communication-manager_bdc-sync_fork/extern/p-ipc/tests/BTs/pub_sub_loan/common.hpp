#include "pipc/Config.hpp"
#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/pub_sub/SubscriberPublicState.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>
/** @brief No. of messages the publisher sends. */
#define N_MSGS (PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS / 4)

using namespace pipc;

SharedBarrier Barrier{"barrier_3_procs", 3};
session::ProviderId TopicA{1, 2, 3};
transport::Port PublisherPort = PIPC_MAX_STATIC_PORTS;
