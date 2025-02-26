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
/// @file      tests/VRTE_UT/mocks/ara/com/mock_types.hpp
/// @brief     Mock implementation of ara::com types
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCKTYPES_HPP_INCLUDED
#define MOCKTYPES_HPP_INCLUDED

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace ara
{
namespace com
{
enum class SubscriptionState : std::uint8_t
{
    kSubscribed,
    kNotSubscribed,
    kSubscriptionPending
};

template <typename T> using SamplePtr = std::unique_ptr<T>;

template <typename T> using SampleAllocateePtr = std::unique_ptr<T>;

template <typename T> using ServiceHandleContainer = std::vector<T>;

using FindServiceHandle              = uint32_t;
using SubscriptionStateChangeHandler = std::function<void(SubscriptionState)>;
using EventReceiveHandler            = std::function<void(void)>;

template <typename T> using FindServiceHandler = std::function<void(ServiceHandleContainer<T>, FindServiceHandle)>;

namespace e2e
{
enum class SMState : uint8_t
{
    kValid,
    kNoData,
    kInit,
    kInvalid,
    kStateMDisabled
};
}  // namespace e2e

/**
 * \brief Request processing modes for the service implementation side
 * (skeleton).
 *
 * \remark
 * @ID{[SWS_CM_00301]}
 */

enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

}  // namespace com

}  // namespace ara

#endif  // MOCKTYPES_HPP_INCLUDED
