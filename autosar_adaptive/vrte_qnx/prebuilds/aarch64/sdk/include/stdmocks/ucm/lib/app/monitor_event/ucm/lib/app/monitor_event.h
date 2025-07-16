// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================
#
/// @file         ucm/lib/app/monitor_event.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Anna Paola Musio
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__LIB_APP__MONITOR_EVENT_H_
#define UCM_AAP_LIBRARY__LIB_APP__MONITOR_EVENT_H_

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class MonitorEvent final : virtual protected ucm::mock::Sequence
{
public:
    enum class Type : unsigned
    {
        kNone,
        kShutdown,
        kLastEnum
    };

    MonitorEvent(MonitorEvent&&)            = delete;
    MonitorEvent& operator=(MonitorEvent&&) = delete;

    MonitorEvent(const MonitorEvent&)            = delete;
    MonitorEvent& operator=(const MonitorEvent&) = delete;

    explicit MonitorEvent(Type) {}

    ~MonitorEvent() = default;

    inline Type type() const noexcept { return pop<Type>(); }
};
}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__LIB_APP__MONITOR_EVENT_H_
