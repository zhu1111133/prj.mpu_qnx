#include "common.hpp"
#include "pipc/stack/MpMcStack.hpp"

/**
 * @brief Wrappers required to match benchmark_template arguments.
 *
 * Last parameter is the cache line alignment, can also be deactivated
 * here if desired.
 */
template<typename T, size_t N>
class MyMpMcStack : public MpMcStack<T, N, true>
{
};

REGISTER_QUEUE_BM_SIZES(MyMpMcStack);
// REGISTER_QUEUE_BM_SIZES(MpScInverseProtected);

// REGISTER_QUEUE_BM_MULTITHREADING(MpMcStack);
// REGISTER_QUEUE_BM_MULTITHREADING(MpScInverseProtected);
