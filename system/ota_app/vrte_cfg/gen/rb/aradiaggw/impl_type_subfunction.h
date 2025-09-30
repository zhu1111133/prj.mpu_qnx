#ifndef IMPL_TYPE_RB_ARADIAGGW_SUBFUNCTION_H
#define IMPL_TYPE_RB_ARADIAGGW_SUBFUNCTION_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_subfunction.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace rb {
    namespace aradiaggw {
        using SubFunction = enum class SubFunction:uint8_t {
                               /**********************************************
                                * subfunction
                                */
                               SF_UNCONFIG = 0U, 
                               /**********************************************
                                * defalut
                                */
                               START_ROUTINE, 
                               /**********************************************
                                * 0x01 start calibration
                                */
                               REQUEST_ROUTINE_RESULTS, 
                               /**********************************************
                                * 0x03 request result
                                */
                               STOP_ROUTINE, 
                               SUB_FUNCTION_MAX
                             };
    }
}

#endif

