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
/// @file      tests/VRTE_UT/mocks/ara/core/mock_future.hpp
/// @brief     Mock future
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FUTURE_HPP_INCLUDED
#define MOCK_FUTURE_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/pmr/safe_memory_resource.h"
#include <ara/core/result.h>

namespace ara
{
namespace core
{

template <typename T, typename E = ErrorCode, typename Alloc = ara::core::pmr::polymorphic_allocator<T>> class MockFuture
{
public:
    MOCK_METHOD1_T(set_value, void(T const&));
};

template <typename T, typename E = ErrorCode, typename Alloc = ara::core::pmr::polymorphic_allocator<T>> class Mock_FutureDelegate
{
public:
    static MockFuture<T>* mock;
};

}  // namespace core
}  // namespace ara

#endif  // MOCK_FUTURE_HPP_INCLUDED