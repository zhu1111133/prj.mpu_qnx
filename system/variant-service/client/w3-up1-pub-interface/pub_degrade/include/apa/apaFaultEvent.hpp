#ifndef APA_FAULTEVENT_TYPE_HPP
#define APA_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define APA_FAULTEVENT_MAXSIZE 2

namespace Degrade
{
    struct ApaFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, APA_FAULTEVENT_MAXSIZE> m_ApaFaultEventList;
    };
}

#endif // APA_FAULTEVENT_TYPE_HPP
