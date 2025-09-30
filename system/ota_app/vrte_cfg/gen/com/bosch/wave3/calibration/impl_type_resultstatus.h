#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_RESULTSTATUS_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_RESULTSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_resultstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                using ResultStatus = enum class ResultStatus:uint8_t {
                                        XXTRINSIC_VALID = 0U, 
                                        /**********************************************
                                         * both valid
                                         */
                                        INTRINSIC_INVALID, 
                                        /**********************************************
                                         */
                                        EXTRINSIC_INVALID, 
                                        /**********************************************
                                         */
                                        XXTRINSIC_INVALID, 
                                        /**********************************************
                                         * both invalid
                                         */
                                        RESULT_STATUS_MAX
                                      };
            }
        }
    }
}

#endif

