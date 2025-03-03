#ifndef PARKINGMAP_FAULTEVENT_TYPE_HPP
#define PARKINGMAP_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define PARKINGMAP_FAULTEVENT_MAXSIZE 11

namespace Degrade
{
    struct ParkingMapFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, PARKINGMAP_FAULTEVENT_MAXSIZE> m_ParkingMapFaultEventList;
    };
}

#endif // PARKINGMAP_FAULTEVENT_TYPE_HPP
