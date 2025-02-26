#ifndef TESTS_COMMON_THREAD_UTILS_HPP
#define TESTS_COMMON_THREAD_UTILS_HPP

#ifdef __QNX__
#    include "qnx/ThreadUtils.hpp"
#else
// TODO: Introduce function to set thread affinity for linux
int CurrentThreadSetRunmask(unsigned int cpu)
{
    static_cast<void>(cpu);
    return 0;
}
#endif

#endif // TESTS_COMMON_THREAD_UTILS_HPP