//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <cstddef>
#include <cstdint>
#include <iostream>
#ifdef __QNXNTO__
// NOTE: QNX Neutrino does not conform to POSIX (PTHREAD_STACK_MIN is not defined in file pthread.h)!
#    include <limits.h>
#endif
#include <list>
#include <pthread.h>
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/rb_ted_global.hpp"

#define PTHREAD_STACK_MIN 0

#if PTHREAD_STACK_MIN < 4096
#    define RB_TED_STACK_SIZE_MIN  4096
#else
#    define RB_TED_STACK_SIZE_MIN  PTHREAD_STACK_MIN
#endif

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void * CPlugin::doThread(void *f_arg_p)
{
    CThread *thread_p = static_cast<CThread *>(f_arg_p);

    // Call "main" function of thread
    (void)thread_p->m_main_pfn(thread_p->m_state_u8, thread_p->m_data_p);
    // Shutdown thread
    shutdownThread(thread_p);

    return nullptr;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
uint8_t CPlugin::startThread(void *(* f_function_pfn)(uint8_t &, void *), void *f_threadData_p,
                             size_t f_stackSize, pthread_t &f_threadId_r)
{
    int result_i;
    CThread threadNew;
    CThread *thread_p;
    pthread_attr_t attribute;
    size_t stackSize;
    uint8_t retCode_u8;

    if (f_function_pfn != nullptr)
    {
        // Set state of new created thread to "running"
        threadNew.m_state_u8 = 1U;
        threadNew.m_main_pfn = f_function_pfn;
        threadNew.m_data_p = f_threadData_p;

        // Add element at the end of the list of thread information objects
        m_threads.push_back(threadNew);
        thread_p = &m_threads.back();
        // Set thread attributes (joinable, schedule policy is same as main thread, default stack size
        // thread is not suspended after creation)
        (void)pthread_attr_init(&attribute);
        stackSize = f_stackSize > RB_TED_STACK_SIZE_MIN? f_stackSize : static_cast<size_t>(RB_TED_STACK_SIZE_MIN);
        // Set stack size thread attribute to the specified size but at least to RB_TED_STACK_SIZE_MIN bytes
        (void)pthread_attr_setstacksize(&attribute, stackSize);
        // Create thread
        result_i = pthread_create(&(thread_p->m_threadId), &attribute, doThread, (void *)thread_p);
        if (result_i != 0)
        {
            // *** Thread creation failed

            // Erase element from list again
            m_threads.pop_back();
            retCode_u8 = 1U;
        }
        else
        {
            // *** Thread creation was successfull

            f_threadId_r = thread_p->m_threadId;
            retCode_u8 = 0U;
        }
    }
    else
    {
        // *** Thread cannot be created due to missing function

        retCode_u8 = 1U;
    }

    return retCode_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// \todo Make this more efficient
// *************************************************************************************************
uint8_t CPlugin::requestShutdownThread(pthread_t f_threadId)
{
    int result_i;
    uint8_t retCode_u8 = 1U;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        result_i = pthread_equal(itr->m_threadId, f_threadId);
        if (result_i != 0)
        {
            // *** Thread IDs are equal

            if (0xFEu > itr->m_state_u8)
            {
                // *** Thread is in state "running"

                // Signalize that thread should perform a shutdown
                itr->m_state_u8 = 0xFEu;
                retCode_u8 = 0U;
                // Leave loop immediately
                break;
            }
        }
    }

    return retCode_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
uint8_t CPlugin::requestShutdownAllThreads(void)
{
    uint8_t count_u8 = 0U;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        if (0xFEu > itr->m_state_u8)
        {
            // *** Thread is in state "running"

            // Signalize that thread should perform a shutdown
            itr->m_state_u8 = 0xFEu;
            count_u8++;
        }
    }

    return count_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CPlugin::shutdownThread(CThread *f_thread_p)
{
    // Change thread state to "shutdown" -> signalize that the thread can be cleaned up
    f_thread_p->m_state_u8 = 0xFFu;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// \todo Make this more efficient
// *************************************************************************************************
uint8_t CPlugin::cleanupThread(pthread_t f_threadId, void **f_threadData_p)
{
    int result_i;
    uint8_t retCode_u8 = 1U;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        result_i = pthread_equal(itr->m_threadId, f_threadId);
        if (result_i != 0)
        {
            // *** Thread IDs are equal

            if (0xFEu <= itr->m_state_u8)
            {
                // *** Thread is in state "shutdown" or "shutdown requested"

                std::cout << "Wait for join with thread with ID " << itr->m_threadId << std::endl;
                // Try to join the thread
                // NOTE: This is a blocking call!
                result_i = pthread_join(itr->m_threadId, nullptr);
                if ((0 == result_i) || (EBUSY == result_i) || (EDEADLK == result_i))
                {
                    // *** Join with thread was successfull or already done

                    std::cout << "Thread with ID " << itr->m_threadId << " joined" << std::endl;
                    if ((f_threadData_p != nullptr) && (*f_threadData_p != nullptr))
                    {
                        // Pass back the tread data buffer
                        *f_threadData_p = itr->m_data_p;
                    }
                    // Erase element from list
                    (void)m_threads.erase(itr);
                    retCode_u8 = 0U;
                }
                // Leave loop immediately
                break;
            }
        }
    }

    return retCode_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// \todo Make this more efficient
// *************************************************************************************************
uint8_t CPlugin::cleanupNextThread(pthread_t &f_threadId, void **f_threadData_p)
{
    int result_i;
    uint8_t retCode_u8 = 1U;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        if (0xFEu <= itr->m_state_u8)
        {
            // *** Thread is in state "shutdown" or "shutdown requested"

            // Try to join the thread
            result_i = pthread_join(itr->m_threadId, nullptr);
            if ((0 == result_i) || (EBUSY == result_i) || (EDEADLK == result_i))
            {
                // *** Join with thread was successfull or already done

                std::cout << "Thread with ID " << itr->m_threadId << " joined" << std::endl;
                if ((f_threadData_p != nullptr) && (*f_threadData_p != nullptr))
                {
                    // Pass back the tread data buffer
                    *f_threadData_p = itr->m_data_p;
                }
                f_threadId = itr->m_threadId;
                // Erase element from list
                (void)m_threads.erase(itr);
                retCode_u8 = 0U;
            }
            // Leave loop immediately
            break;
        }
    }

    return retCode_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// \todo Make this more efficient
// *************************************************************************************************
bool CPlugin::isThreadExisting(pthread_t f_threadId)
{
    int result_i;
    bool existing_b = false;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        result_i = pthread_equal(itr->m_threadId, f_threadId);
        if (result_i != 0)
        {
            // *** Thread IDs are equal -> thread is existing

            existing_b = true;
            // Leave loop immediately because thread was found
            break;
        }
    }

    return existing_b;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
uint8_t CPlugin::getNumberOfThreads(void)
{
    uint8_t count_u8;

    count_u8 = static_cast<uint8_t>(m_threads.size());

    return count_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// \todo Make this more efficient
// *************************************************************************************************
uint8_t CPlugin::getThreadData(pthread_t f_threadId, void **f_threadData_p)
{
    int result_i;
    uint8_t retCode_u8 = 1U;

    // Loop over all threads
    for (std::list<CThread>::iterator itr = m_threads.begin(); itr != m_threads.end(); itr++)
    {
        result_i = pthread_equal(itr->m_threadId, f_threadId);
        if (result_i != 0)
        {
            // *** Thread IDs are equal

            *f_threadData_p = itr->m_data_p;
            retCode_u8 = 0U;
            // Leave loop immediately because thread was found
            break;
        }
    }

    return retCode_u8;
}

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch
