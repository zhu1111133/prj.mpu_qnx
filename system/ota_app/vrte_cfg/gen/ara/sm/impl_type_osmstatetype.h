#ifndef IMPL_TYPE_ARA_SM_OSMSTATETYPE_H
#define IMPL_TYPE_ARA_SM_OSMSTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_osmstatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        using OsmStateType = enum class OsmStateType:uint8_t {
                                kOsmInit = 0U, 
                                /**********************************************
                                 * OSM in INIT state
                                 */
                                kOsmRunEntered = 1U, 
                                /**********************************************
                                 * OSM state RUN entered
                                 */
                                kOsmRunReached = 2U, 
                                /**********************************************
                                 * OSM state RUN reached
                                 */
                                kOsmPrepareShutdownEntered = 3U, 
                                /**********************************************
                                 * OSM state PREPARE_SHUTDOWN entered
                                 */
                                kOsmPrepareShutdownReached = 4U, 
                                /**********************************************
                                 * OSM state PREPARE_SHUTDOWN reached
                                 */
                                kOsmUpdateEntered = 5U, 
                                /**********************************************
                                 * OSM state UPDATE entered
                                 */
                                kOsmUpdateReached = 6U, 
                                /**********************************************
                                 * OSM state UPDATE reached
                                 */
                                kOsmShutdownEntered = 7U, 
                                /**********************************************
                                 * OSM state SHUTDOWN entered
                                 */
                                kOsmShutdownReached = 8U, 
                                /**********************************************
                                 * OSM state SHUTDOWN reached
                                 */
                                kOsmPointOfNoReturnReached = 9U, 
                                /**********************************************
                                 * OSM state PONR reached
                                 */
                                kOsmShutdownReachedTrue = 10U, 
                                /**********************************************
                                 * OSM state SHUTDOWN reached true
                                 */
                                kOsmDiagnosticEntered = 11U, 
                                /**********************************************
                                 * OSM state Diagnostic entered
                                 */
                                kOsmDiagnosticReached = 12U, 
                                /**********************************************
                                 * OSM state Diagnostic reached
                                 */
                                kOsmCalibrateEntered = 13U, 
                                /**********************************************
                                 * OSM state Calibrate entered
                                 */
                                kOsmCalibrateReached = 14U
                              };
    }
}

#endif

