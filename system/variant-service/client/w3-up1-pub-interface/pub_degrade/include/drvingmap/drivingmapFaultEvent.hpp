#ifndef DRIVINGMAP_FAULTEVENT_TYPE_HPP
#define DRIVINGMAP_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define DRIVINGMAP_FAULTEVENT_MAXSIZE 8

namespace Degrade
{
    struct DrivingMapFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, DRIVINGMAP_FAULTEVENT_MAXSIZE> m_DrivingMapFaultEventList;
    };
}

#endif // DRIVINGMAP_FAULTEVENT_TYPE_HPP
