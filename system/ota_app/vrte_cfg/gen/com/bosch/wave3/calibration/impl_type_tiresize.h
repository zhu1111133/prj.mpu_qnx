#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_TIRESIZE_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_TIRESIZE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_tiresize.h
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
                using TireSize = enum class TireSize:uint8_t {
                                    TS_UNKNOWN = 0U, 
                                    R19_255_55, 
                                    R20_255_50, 
                                    R21_265_45, 
                                    R18_245_55, 
                                    R19_245_50, 
                                    R20_245_45, 
                                    R21_255_40, 
                                    TIRE_SIZE_MAX
                                  };
            }
        }
    }
}

#endif

