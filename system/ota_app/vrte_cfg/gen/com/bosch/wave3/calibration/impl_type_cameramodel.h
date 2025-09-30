#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CAMERAMODEL_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CAMERAMODEL_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_cameramodel.h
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
                using CameraModel = enum class CameraModel:uint8_t {
                                       CM_NOT_SUPPORT = 0U, 
                                       PINHOLE, 
                                       /**********************************************
                                        * [k1 k2 k3 p1 p2] total 5
                                        */
                                       FISHEYE, 
                                       /**********************************************
                                        * [d1 d2 d3 d4] total 4
                                        */
                                       SCARAMUZZA, 
                                       /**********************************************
                                        * [ac ad ae] [pol0 ... pol4] [inv_pol0 ... inv_pol12] total 21
                                        */
                                       CAMEAR_MODEL_MAX
                                     };
            }
        }
    }
}

#endif

