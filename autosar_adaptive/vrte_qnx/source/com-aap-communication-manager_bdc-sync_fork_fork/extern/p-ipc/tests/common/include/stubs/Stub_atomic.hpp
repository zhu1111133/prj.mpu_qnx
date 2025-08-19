//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef STUB_ATOMIC_HPP
#define STUB_ATOMIC_HPP

#include <atomic>
#include <iostream>

namespace std
{
/**
 * @brief Stub class for std::atomic
 *
 * This stub is implemented to modify the return values and variable read values of the atomic class
 * compare_exchange_weak/compare_exchange_strong.
 *
 * 1. compare_exchange_weak/compare_exchange_strong is called multiple times within a do-while statement unless the
 *    return value is true.
 *    To test this, we need to return the return value as false.
 *
 * 2. Queue FULL/EMPTY judgment is made by reading the stored number of queues (variable).
 *    For judgments other than FULL/EMPTY, reading is performed multiple times by re-judging the do-while statement.
 *    To test this, we need to change the readout value.
 *
 */
template<class T>
class Stub_atomic
{
public:
    Stub_atomic(T f_data) noexcept
    {
        data_ = f_data;

        testCompareExchangeWeak        = true;
        testCompareExchangeStrong      = true;
        testLoadTimingCount            = 0;
        testLoadCounter                = 0;
        testCompareExchangeWeakCounter = 0;
    }

    bool compare_exchange_weak(T& f_1, T f_2)
    {
        bool* compareExchangeWeak = (bool*)&testCompareExchangeWeak;
        bool ret                  = true;

        if (*compareExchangeWeak == false)
        {
            f_1                  = data_;
            *compareExchangeWeak = true;
            ret                  = false;
        }
        else
        {
            data_ = f_2;
        }
        return ret;
    }

    bool compare_exchange_weak(T& f_1, T f_2, std::memory_order, std::memory_order)
    {
        bool* compareExchangeWeak = (bool*)&testCompareExchangeWeak;
        bool ret                  = true;
        testCompareExchangeWeakCounter++;

        if (*compareExchangeWeak == false)
        {
            f_1                  = data_;
            *compareExchangeWeak = true;
            ret                  = false;
        }
        else
        {
            data_ = f_2;
        }
        return ret;
    }

    bool compare_exchange_strong(T& f_1, T f_2)
    {
        bool* compareExchangeStrong = (bool*)&testCompareExchangeStrong;
        bool ret                    = true;

        if (*compareExchangeStrong == false)
        {
            f_1                    = data_;
            *compareExchangeStrong = true;
            ret                    = false;
        }
        else
        {
            data_ = f_2;
        }
        return ret;
    }

#ifndef ATOMIC_MOCK_LOAD_WITHOUT_TIMING_COUNT
    T load(memory_order = memory_order_relaxed) const
    {
        if (testLoadTimingCount == 0)
        {
            return data_;
        }
        else
        {
            testLoadCounter++;

            if (testLoadCounter == testLoadTimingCount)
            {
                testLoadTimingCount = 0;
                testLoadCounter     = 0;
                return data_ + 1;
            }
            else
            {
                return data_;
            }
        }
    }
#else
    T load(memory_order = memory_order_relaxed) const
    {
        return data_;
    }
#endif

    void store(T f_data, memory_order = memory_order_relaxed)
    {
        data_ = f_data;
    }

    T operator=(T f_data) noexcept
    {
        data_ = f_data;
        return data_;
    }
    T operator|=(T f_data) noexcept
    {
        data_ |= f_data;
        return data_;
    }
    bool operator==(T f_data) const
    {
        return (data_ == f_data);
    }

    operator T() const
    {
        return data_;
    }

    T data_;

    bool testCompareExchangeWeak;
    bool testCompareExchangeStrong;
    mutable int testLoadTimingCount;
    mutable int testLoadCounter;
    mutable int testCompareExchangeWeakCounter;
};
} // namespace std

#endif // STUB_ATOMIC_HPP
