//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/core/mock_promise.hpp
/// @brief     Mock ara::core::Promise
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PROMISE_HPP_INCLUDED
#define MOCK_PROMISE_HPP_INCLUDED

#include <ara/core/promise.h>
#include "ara/core/mock_future.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "ara/core/pmr/safe_memory_resource.h"

namespace ara
{
namespace core
{

template <typename T, typename E = ErrorCode, typename Alloc = ara::core::pmr::polymorphic_allocator<T>> class Mock_Promise
{
public:
    MOCK_METHOD1_T(set_value, void(T const&));
    MOCK_METHOD0_T(get_future, Mock_FutureDelegate<T, E, Alloc>());
};

template <typename T, typename E = ErrorCode, typename Alloc = ara::core::pmr::polymorphic_allocator<T>> class Mock_PromiseDelegate
{
public:
    static Mock_Promise<T>* mock;
    Mock_PromiseDelegate(){}
    Mock_PromiseDelegate(std::allocator_arg_t, ara::core::pmr::polymorphic_allocator<T>&){}

    void set_value(T const& value)
    {
        mock->set_value(value);
    }

    Mock_FutureDelegate<T, E, Alloc> get_future()
    {
        return Mock_FutureDelegate<T, E, Alloc>();
    }
};

}  // namespace core
}  // namespace ara

#endif  // MOCK_PROMISE_HPP_INCLUDED