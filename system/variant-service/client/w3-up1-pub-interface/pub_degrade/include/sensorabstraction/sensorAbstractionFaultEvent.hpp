#ifndef SENSORABSTRACTION_FAULTEVENT_TYPE_HPP
#define SENSORABSTRACTION_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define SENSOR_ABSTRACTION_FAULTEVENT_MAXSIZE 28

namespace Degrade
{
    struct SensorAbstracionFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, SENSOR_ABSTRACTION_FAULTEVENT_MAXSIZE> m_SensorAbstracionFaultEventList;
    };
}

#endif // SENSORABSTRACTION_FAULTEVENT_TYPE_HPP
