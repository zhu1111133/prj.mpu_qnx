#ifndef MOTIONCTL_FAULTEVENT_TYPE_HPP
#define MOTIONCTL_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define MOTIONCTL_FAULTEVENT_MAXSIZE 14

namespace Degrade
{
    struct MotionCtlFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, MOTIONCTL_FAULTEVENT_MAXSIZE> m_MotionCtlFaultEventList;
    };
}

#endif // MOTIONCTL_FAULTEVENT_TYPE_HPP
