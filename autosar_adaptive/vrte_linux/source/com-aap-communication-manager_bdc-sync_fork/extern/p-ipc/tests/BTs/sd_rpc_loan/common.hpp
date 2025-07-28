#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

using namespace pipc;

static SharedBarrier Barrier{"barrier_3_procs", 3};
static session::ProviderId NegotiationProviderId{1, 2, 3};
static const transport::Port ServerPort = PIPC_MAX_STATIC_PORTS;
