#include "common.hpp"
#include "pipc/queue/SpScOvQueue.hpp"
#include "pipc/queue/SpScQueue.hpp"

/**
 * @brief Wrappers required to match benchmark_template arguments.
 *
 * Last parameter is the cache line alignment, can also be deactivated
 * here if desired.
 */
template<typename T, size_t N>
using MySpScQueue = SpScQueue<T, N, true>;
template<typename T, size_t N>
using MySpScOvQueue = SpScOvQueue<T, N, true>;

REGISTER_QUEUE_NORMAL(MySpScQueue);
REGISTER_QUEUE_OV(MySpScOvQueue);
