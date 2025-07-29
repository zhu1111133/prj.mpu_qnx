#ifndef IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_DTCSTATUSCHANGEDTYPE_H
#define IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_DTCSTATUSCHANGEDTYPE_H

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_dtcstatuschangedtype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

using DTCType = uint32_t;

using UdsDTCStatusByteType = uint8_t;

using Common = enum class Common:uint8_t
{
   kNoError      = 0U,
   kGenericError = 107U,
   kNoSuchDTC    = 108U,
   kBusy         = 109U,
   kFailed       = 110U,
   kMemoryError  = 111U,
   kWrongDtc     = 112U
};

using DTCStatusChangedType = struct DTCStatusChangedType
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCType              m_dtc;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::UdsDTCStatusByteType m_udsDTCStatusByteOld;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::UdsDTCStatusByteType m_udsDTCStatusByteNew;
};

using OutputGetCurrentStatus = struct OutputGetCurrentStatus
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::UdsDTCStatusByteType f_udsDTCStatusByte;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common               f_applicationErrorSet;
};

using OutputClear = struct OutputClear
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common f_applicationErrorSet;
};

}

}

}

}

}

}

#endif
