#include "SharedBarrier.hpp"
#include "nop.hpp"
#include "qnx/NodeSndrQnx.hpp"
#include "pipc/shmem/MappedPtr.hpp"

#include <atomic>

#define N_WORK_NOPS 100
#define QNX_CHANNEL_NAME "qnxmp_bm"

/** @brief Barrier for synchronization. */
SharedBarrier Barrier{"barrier_2_procs", 2};

/** @brief A Structure in shmem to exchange status information. */
struct StatusExchange
{
    /** @brief Counter variable which gets decremented by the subscriber. */
    alignas(64) std::atomic<size_t> cnt{0};
};

/** @brief A mem-mapped pointer to it. */
shmem::MappedPtr<StatusExchange> statusExchange{pipc::utils::StringView{"stat_exchange"}};
