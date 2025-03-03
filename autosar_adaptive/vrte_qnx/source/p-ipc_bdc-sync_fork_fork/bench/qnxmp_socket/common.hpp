#include "SharedBarrier.hpp"
#include "nop.hpp"
#include "qnx/NodeSndrQnx.hpp"
#include "pipc/shmem/MappedPtr.hpp"

#include <atomic>

#define N_WORK_NOPS 100
#define QNX_CHANNEL_NAME "qnxmp_bm"

struct MyHeader
{
    struct _pulse pulse;
};

template<size_t N>
struct MyMsg
{
    /** @brief QNX pulse information. */
    MyHeader header;
    /** @brief Sender's process id (required for responses) */
    uint8_t payload[N];
};

/** @brief Barrier for synchronization. */
SharedBarrier Barrier{"barrier_2_procs", 2};

/** @brief A Structure in shmem to exchange status information. */
struct StatusExchange
{
    /** @brief Flag to check whether the subscriber is subscribed. */
    alignas(64) std::atomic<bool> subscribed{false};
    /** @brief Counter variable which gets decremented by the subscriber. */
    alignas(64) std::atomic<size_t> cnt{0};
    /** @brief Flag to check whether the subscriber shall start. */
    alignas(64) std::atomic<bool> start{false};
    /** @brief Flag to check whether the subscriber shall stop. */
    alignas(64) std::atomic<bool> stop{false};
    /** @brief Mode for the server to run (0 msg, 1 pulse, 2 none). */
    alignas(64) std::atomic<int> mode{0};
    /** @brief Flag to check whether the subscriber shall quit. */
    alignas(64) std::atomic<bool> quit{false};
};

/** @brief A mem-mapped pointer to it. */
shmem::MappedPtr<StatusExchange> statusExchange{pipc::utils::StringView{"stat_exchange"}};
