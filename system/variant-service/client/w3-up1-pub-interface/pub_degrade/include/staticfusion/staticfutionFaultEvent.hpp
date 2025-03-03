#ifndef STATICFUTION_FAULTEVENT_TYPE_HPP
#define STATICFUTION_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define STATICFUTION_FAULTEVENT_MAXSIZE 24

namespace Degrade
{
    struct StaticfusionFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, STATICFUTION_FAULTEVENT_MAXSIZE> m_StaticfusionFaultEventList;
    };
}

#endif // STATICFUTION_FAULTEVENT_TYPE_HPP
