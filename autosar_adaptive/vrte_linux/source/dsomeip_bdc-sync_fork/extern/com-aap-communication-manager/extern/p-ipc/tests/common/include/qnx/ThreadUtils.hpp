#ifndef TESTS_COMMON_QNX_THREAD_UTILS_HPP
#define TESTS_COMMON_QNX_THREAD_UTILS_HPP

#include <sys/neutrino.h>

/**
 * @brief Set the cpu affinity of the currently running thread.
 *
 * In case we want to either provoke single-core scenarios or
 * do measurements of context switches without thread migrations to
 * another CPU, we can set the thread runmask here.
 */
int CurrentThreadSetRunmask(unsigned int cpu)
{
    using ThreadRunmask = struct ///< Internal type used for manipulating the QNX inherit mask
    {
        int size;
        unsigned int runmask[1U];
        unsigned int inherit_mask[1U];
    };

    // Prepare the inherit runmask for the new thread, it is used by QNX during pthread_create to set the runmask of the
    // created thread. Hint: Below code only works for up to 32 CPUs, but that should be sufficient for our use case. For
    // more information check:
    // http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.lib_ref/topic/t/threadctl.html#threadctl___NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT
    ThreadRunmask runmask    = {1, 0U, 0U};
    runmask.runmask[0U]      = cpu;
    runmask.inherit_mask[0U] = cpu;

    return (ThreadCtl_r(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, reinterpret_cast<void*>(&runmask)));
}

#endif // TESTS_COMMON_QNX_THREAD_UTILS_HPP