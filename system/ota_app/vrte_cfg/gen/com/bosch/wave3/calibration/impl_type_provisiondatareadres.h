#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_PROVISIONDATAREADRES_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_PROVISIONDATAREADRES_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_provisiondatareadres.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "com/bosch/wave3/calibration/impl_type_result.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                // RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
                using provisionDataReadRes = struct provisionDataReadRes {
                                                com::bosch::wave3::calibration::result res;
                                                ara::core::Vector<uint8_t> data;
                                              };
            }
        }
    }
}

#endif

