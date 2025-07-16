#include "SharedBarrier.hpp"

SharedBarrier ConnectBarrier{"connect_barrier_4_procs", 4};
SharedBarrier StartTestBarrier{"start_barrier_4_procs", 4};

static constexpr uint32_t nrOfSendValues = 1000000;
