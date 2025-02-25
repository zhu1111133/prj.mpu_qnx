#ifndef DYNAMICFUTION_FAULTEVENT_TYPE_HPP
#define DYNAMICFUTION_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define DYNAMICFUTION_FAULTEVENT_MAXSIZE 58

namespace Degrade
{
    struct DynamicfusionFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, DYNAMICFUTION_FAULTEVENT_MAXSIZE> m_DynamicfusionFaultEventList;
    };
}

#endif // DYNAMICFUTION_FAULTEVENT_TYPE_HPP
