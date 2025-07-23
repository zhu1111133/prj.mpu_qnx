#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/rte/ProviderId.hpp"

//#define DATA_CONTAINER DataContainer<16>

/** @brief Name of the socket. */
#define SOCKET_NAME "/my_pimp_socket"

/** @brief ProviderId for our topic. */
rte::ProviderId TopicA{1, 2, 3};
