#ifndef PLANNINGSAFETY_FAULTEVENT_TYPE_HPP
#define PLANNINGSAFETY_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define PLANNINGSAFETY_FAULTEVENT_MAXSIZE 24

namespace Degrade
{
    struct PlanningSafetyFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, PLANNINGSAFETY_FAULTEVENT_MAXSIZE> m_PlanningSafetyFaultEventList;
    };
}

#endif // PLANNINGSAFETY_FAULTEVENT_TYPE_HPP
