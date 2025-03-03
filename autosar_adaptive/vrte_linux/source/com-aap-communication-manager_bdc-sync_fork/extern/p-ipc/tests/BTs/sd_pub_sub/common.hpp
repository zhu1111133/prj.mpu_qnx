#ifndef COMMON_HPP
#define COMMON_HPP

#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;

session::ProviderId publisherId{12, 10, 1};
SharedBarrier endTestBarrier{"end_barrier_2_procs", 2};

#endif
