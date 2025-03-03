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

namespace ara
{
namespace com
{
enum class SubscriptionState : std::uint8_t
{
    kSubscribed,
    kNotSubscribed,
    kSubscriptionPending,
    kerror
};

enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

using EventReceiveHandler = std::function<void(void)>;

template <typename T> using SamplePtr = std::unique_ptr<T>;

template <typename T> using ServiceHandleContainer = std::vector<T>;

/**
 * \brief Currently we take a simple string as Service identifier of
 * a given service.
 * Might be changed...
 */
using ServiceIdentifier = std::string;
/**
 * \brief Currently we take a simple string as Version identifier of
 * a given service.
 * Might be changed...
 */
using ServiceVersion = std::string;

using FindServiceHandle = uint32_t;

template <typename T> using FindServiceHandler = std::function<void(ServiceHandleContainer<T>, FindServiceHandle)>;

template<typename MethodOutput_T, typename... TArgs>
class SkeletonMethod
{
public:
    /** \brief Default constructor */
    SkeletonMethod() = default;
};

class InstanceIdentifier final {
public:
InstanceIdentifier(const std::string &str)
{
}
};

}  // namespace com

}  // namespace ara

#endif  // MOCKTYPES_H_INCLUDED
