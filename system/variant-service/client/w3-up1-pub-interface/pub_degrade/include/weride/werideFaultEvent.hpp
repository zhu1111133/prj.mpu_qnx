#ifndef WERIDE_FAULTEVENT_TYPE_HPP
#define WERIDE_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define WERIDE_FAULTEVENT_MAXSIZE 35

namespace Degrade
{
    struct WerideFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, WERIDE_FAULTEVENT_MAXSIZE> m_WerideFaultEventList;
    };
}

#endif // WERIDE_FAULTEVENT_TYPE_HPP
