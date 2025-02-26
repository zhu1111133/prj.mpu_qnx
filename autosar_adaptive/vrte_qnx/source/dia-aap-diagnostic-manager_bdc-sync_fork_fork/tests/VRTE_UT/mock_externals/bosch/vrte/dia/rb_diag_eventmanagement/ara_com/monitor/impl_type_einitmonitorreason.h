#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_IMPL_TYPE_EINITMONITORREASON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_IMPL_TYPE_EINITMONITORREASON_H_INCLUDED

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_einitmonitorreason.h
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

namespace monitor {

using EInitMonitorReason = enum class EInitMonitorReason:uint8_t
{
   kClear     = 0x00U,
   kReenabled = 0x02U,
   kDisabled  = 0x03U
};

}

}

}

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_IMPL_TYPE_EINITMONITORREASON_H_INCLUDED
