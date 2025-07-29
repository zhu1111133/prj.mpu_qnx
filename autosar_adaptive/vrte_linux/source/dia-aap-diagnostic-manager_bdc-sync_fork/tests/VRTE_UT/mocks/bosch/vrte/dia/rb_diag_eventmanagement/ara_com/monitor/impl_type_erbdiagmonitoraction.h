#ifndef IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_ERBDIAGMONITORACTION_H
#define IMPL_TYPE_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_MONITOR_ERBDIAGMONITORACTION_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h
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
                        using ERbDiagMonitorAction = enum class ERbDiagMonitorAction:uint8_t {
                                                        kClearPrestore = 0x00U, 
                                                        kFailed = 0x01U, 
                                                        kFdcThreshodReached = 0x02U, 
                                                        kPassed = 0x03U, 
                                                        kPrestore = 0x04U, 
                                                        kResetTestFailed = 0x05U
                                                      };
                    }
                }
            }
        }
    }
}

#endif

