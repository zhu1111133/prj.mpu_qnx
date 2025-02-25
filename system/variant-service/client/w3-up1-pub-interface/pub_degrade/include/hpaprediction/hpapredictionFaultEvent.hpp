#ifndef HPAPREDICTION_FAULTEVENT_TYPE_HPP
#define HPAPREDICTION_FAULTEVENT_TYPE_HPP

#include "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define HPAPREDICTION_FAULTEVENT_MAXSIZE 2

namespace Degrade
{
    struct HpapredictionFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, HPAPREDICTION_FAULTEVENT_MAXSIZE> m_HpapredictionFaultEventList;
    };
}

#endif // HPAPREDICTION_FAULTEVENT_TYPE_HPP
