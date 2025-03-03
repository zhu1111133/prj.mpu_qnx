#ifndef HPAPLANNING_FAULTEVENT_TYPE_HPP
#define HPAPLANNING_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define HPAPLANNING_FAULTEVENT_MAXSIZE 24

namespace Degrade
{
    struct HpaplanningFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, HPAPLANNING_FAULTEVENT_MAXSIZE> m_HpaplanningFaultEventList;
    };
}

#endif // HPAPLANNING_FAULTEVENT_TYPE_HPP
