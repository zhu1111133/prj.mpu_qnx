#ifndef XLOC_FAULTEVENT_TYPE_HPP
#define XLOC_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define XLOC_FAULTEVENT_MAXSIZE 30

namespace Degrade
{
    struct xLocFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, XLOC_FAULTEVENT_MAXSIZE> m_SensorAbstracionFaultEventList;
    };
}

#endif // XLOC_FAULTEVENT_TYPE_HPP
