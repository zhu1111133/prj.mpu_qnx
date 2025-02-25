#ifndef CALIBRATION_FAULTEVENT_TYPE_HPP
#define CALIBRATION_FAULTEVENT_TYPE_HPP

#include  "faultEvent_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define CALIBRATION_FAULTEVENT_MAXSIZE 66

namespace Degrade
{
    struct CalibrationFaultEventList
    {
        vfc::TFixedVector<FaultEventListItem, CALIBRATION_FAULTEVENT_MAXSIZE> m_CalibrationFaultEventList;
    };
}

#endif
