#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/pub_sub/SubscriberPublicState.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;

SharedBarrier Barrier{"barrier_3_procs", 3};
session::ProviderId TopicA{1, 2, 3};
transport::Port PublisherCtrlPort = PIPC_MAX_STATIC_PORTS;
