// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/log/message.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_
#define UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/types.h"
#include "ucm/lib/ctx/profiler.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Message : virtual protected ucm::mock::Sequence
{
public:
    explicit Message(ara::ARATypes::LogLevelType,
                     const ctx::Profiler::Data&,
                     std::size_t) noexcept
    {}

    Message(Message&&) noexcept   = default;
    Message& operator=(Message&&) = default;

    Message(const Message&)            = default;
    Message& operator=(const Message&) = default;

    ~Message() = default;

    bool valid() const noexcept;

    bool sloc_valid() const noexcept;

    const auto& level() const noexcept;

    const char* text() const noexcept;

    const ctx::Profiler::Data& context() const noexcept;

    std::size_t sequence_number() const noexcept;

    const timestamp_type& timestamp() const noexcept;

    const fun::source_location& source_location() const noexcept;

    const char* level_str() const noexcept;

    Message& operator=(const char*) noexcept;

    Message& operator=(const ctx::Profiler::Data&) noexcept;

    Message& operator=(const fun::source_location&) noexcept;

    Message& operator=(const ara::ARATypes::LogLevelType&) noexcept;
};

inline bool Message::valid() const noexcept
{
    return pop<bool>();
}

inline bool Message::sloc_valid() const noexcept
{
    return pop<bool>();
}

inline const auto& Message::level() const noexcept
{
    return pop<ara::ARATypes::LogLevelType const&>();
}

inline const char* Message::text() const noexcept
{
    return pop<const char*>();
}

inline const ctx::Profiler::Data& Message::context() const noexcept
{
    return pop<ctx::Profiler::Data const&>();
}

inline std::size_t Message::sequence_number() const noexcept
{
    return pop<std::size_t>();
}

inline const fun::source_location& Message::source_location() const noexcept
{
    return pop<fun::source_location const&>();
}

inline const timestamp_type& Message::timestamp() const noexcept
{
    return pop<timestamp_type const&>();
}

inline Message& Message::operator=(const char*) noexcept
{
    return pop<Message&>();
}

inline Message& Message::operator=(const ctx::Profiler::Data&) noexcept
{
    return pop<Message&>();
}

inline Message& Message::operator=(const fun::source_location&) noexcept
{
    return pop<Message&>();
}

inline Message& Message::operator=(const ara::ARATypes::LogLevelType&) noexcept
{
    return pop<Message&>();
}

inline const char* Message::level_str() const noexcept
{
    return pop<const char*>();
}


}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_
