#include "common.hpp"
#include "pipc/queue/MpScQueue.hpp"

/**
 * @brief Wrappers required to match benchmark_template arguments.
 *
 * Last parameter is the cache line alignment, can also be deactivated
 * here if desired.
 */
// template <typename T, size_t N> using MyMpScQueue = MpScQueue<T, N, true>;

template<typename T, size_t N>
class MyMpScQueue : public MpScQueue<T, N, true>
{
};

REGISTER_QUEUE_BM_SIZES(MyMpScQueue);
// REGISTER_QUEUE_BM_SIZES(MpScInverseProtected);

REGISTER_QUEUE_BM_MULTITHREADING(MyMpScQueue);
// REGISTER_QUEUE_BM_MULTITHREADING(MpScInverseProtected);
