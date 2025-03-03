#ifndef PARKING_VIPER_FAULTEVENT_TYPE_HPP
#define PARKING_VIPER_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define PARKING_VIPER_FAULTEVENT_MAXSIZE 20

namespace Degrade
{
    struct ParkingViperFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, PARKING_VIPER_FAULTEVENT_MAXSIZE> m_ParkingViperFaultEventList;
    };
}

#endif // PARKING_VIPER_FAULTEVENT_TYPE_HPP
