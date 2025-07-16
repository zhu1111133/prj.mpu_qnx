#ifndef COMMON_HPP
#define COMMON_HPP

#include "DataContainer.hpp"
#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#define DATA_CONTAINER DataContainer<16>

/** @brief No. of messages the publisher sends. */
#define N_MSGS (PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS / 4)

using namespace pipc;

session::ProviderId publisherId{12, 10, 1};

#endif
