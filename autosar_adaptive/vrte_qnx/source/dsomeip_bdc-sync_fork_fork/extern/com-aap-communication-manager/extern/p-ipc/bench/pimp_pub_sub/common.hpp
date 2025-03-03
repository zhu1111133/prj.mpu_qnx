#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/rte/ProviderId.hpp"
#include "pipc/shmem/MappedPtr.hpp"

#include <atomic>

//#define DATA_CONTAINER DataContainer<16>

/** @brief Name of the socket. */
#define SOCKET_NAME "/my_pimp_socket"

/** @brief Barrier for synchronization. */
SharedBarrier Barrier{"barrier_2_procs", 2};

/** @brief ProviderId for our topic. */
rte::ProviderId TopicA{1, 2, 3};

/** @brief A Structure in shmem to exchange status information. */
struct StatusExchange
{
    /** @brief Flag to check whether the subscriber is subscribed. */
    alignas(64) std::atomic<bool> subscribed{false};
    /** @brief Counter variable which gets decremented by the subscriber. */
    alignas(64) std::atomic<size_t> cnt{0};
    /** @brief Flag to check whether the subscriber shall quit. */
    alignas(64) std::atomic<bool> quit{false};
};

/** @brief A mem-mapped pointer to it. */
shmem::MappedPtr<StatusExchange> statusExchange{pipc::utils::StringView{"stat_exchange"}};
