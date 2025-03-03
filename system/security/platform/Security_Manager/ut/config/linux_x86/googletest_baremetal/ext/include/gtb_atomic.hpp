//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Author(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
//-----------------------------------------------------------------------------

#ifndef GTB_ATOMIC_HPP_INCLUDED
#define GTB_ATOMIC_HPP_INCLUDED

#if !defined(GTEST_HAS_ATOMIC) || GTEST_HAS_ATOMIC

#include <atomic>
namespace gtb
{
    template <typename T>
    using atomic = std::atomic<T>;

    using memory_order = std::memory_order;
}

#else

namespace gtb
{
    typedef enum memory_order
    {
        memory_order_relaxed,
        memory_order_consume,
        memory_order_acquire,
        memory_order_release,
        memory_order_acq_rel,
        memory_order_seq_cst
    } memory_order;

    // WARNING: this is just a placeholder!
    template<typename T>
    class atomic
    {
        private:
            T val;
        public:
            atomic(T initializer)
            {
                val = initializer;
            }

            T fetch_add(const T& value, gtb::memory_order order = gtb::memory_order_seq_cst) noexcept
            {
                T old = val;
                val += value;
                return old;
            }

            T fetch_sub(const T& value, gtb::memory_order order = gtb::memory_order_seq_cst) noexcept
            {
                T old = val;
                val -= value;
                return old;
            }

            T fetch_and(const T& value, gtb::memory_order order = gtb::memory_order_seq_cst) noexcept
            {
                T old = val;
                val &= value;
                return old;
            }

            T fetch_or(const T&  value, gtb::memory_order order = gtb::memory_order_seq_cst) noexcept
            {
                T old = val;
                val |= value;
                return old;
            }

            T fetch_xor(const T& value, gtb::memory_order order = gtb::memory_order_seq_cst) noexcept
            {
                T old = val;
                val ^= value;
                return old;
            }
    };
}

#endif

#endif // GTB_ATOMIC_HPP_INCLUDED
