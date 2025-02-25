//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/com/mocktypes.h
/// @brief     Mock implementation of ara::com types
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCKTYPES_H_INCLUDED
#define MOCKTYPES_H_INCLUDED

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

#include "ara/com/mock_instanceidentifier.h"

namespace ara
{
namespace com
{

using EventReceiveHandler = std::function<void(void)>;

enum class SubscriptionState : std::uint8_t
{
    kSubscribed,
    kNotSubscribed,
    kSubscriptionPending
};
template <typename T> using SamplePtr = std::unique_ptr<T>;

template <typename T> using ServiceHandleContainer = std::vector<T>;

using FindServiceHandle = uint32_t;

template <typename T> using FindServiceHandler = std::function<void(ServiceHandleContainer<T>, FindServiceHandle)>;

template<typename MethodOutput_T, typename... TArgs>
class SkeletonMethod
{
public:
    /** \brief Default constructor */
    SkeletonMethod() = default;
};

}  // namespace com

}  // namespace ara



#endif  // MOCKTYPES_H_INCLUDED
