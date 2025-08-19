#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/rte/ProviderId.hpp"
#include "pipc/shmem/MappedPtr.hpp"
#include "pipc/transport/Listener.hpp"

#include <atomic>

/** @brief The payload to be sent. */
#define NBYTES 32U
using PAYLOAD_DATA = DataContainer<NBYTES>;

/**
 * @brief Size of the publisher's sample storage.
 *
 * We are using a bigger value for this benchmark, so the publisher has more
 * time to process the no. of restitute messages.
 */
#define PUBLISHER_MAX_SAMPLES 128U

/**
 * @brief Size of the subscriber's held samples.
 *
 * Must support the max no. of bursts we want to measure (10).
 */
#define SUBSCRIBER_MAX_SAMPLES 16U

/** @brief No. of NOPs used to reduce bus load during polling. */
#define N_POLL_NOPS 100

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
