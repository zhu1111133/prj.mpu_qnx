#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"
#include "pipc/utils/Optional.hpp"

using namespace pipc;

static SharedBarrier Barrier{"barrier_3_procs", 3};
static session::ProviderId NegotiationProviderId{1, 2, 3};
static const transport::Port ServerPort = PIPC_MAX_STATIC_PORTS;
