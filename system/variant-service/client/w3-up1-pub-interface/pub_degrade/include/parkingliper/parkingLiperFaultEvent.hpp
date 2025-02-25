#ifndef PARKING_LIPER_FAULTEVENT_TYPE_HPP
#define PARKING_LIPER_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define PARKING_LIPER_FAULTEVENT_MAXSIZE 3

namespace Degrade
{
    struct ParkingLiperFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, PARKING_LIPER_FAULTEVENT_MAXSIZE> m_ParkingLiperFaultEventList;
    };
}

#endif // PARKING_LIPER_FAULTEVENT_TYPE_HPP
