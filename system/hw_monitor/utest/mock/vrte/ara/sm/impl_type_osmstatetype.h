//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_osmstatetype.h
/// @brief     Mock implementation of OsmStateType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_OSMSTATETYPE_H_INCLUDED
#define IMPL_TYPE_OSMSTATETYPE_H_INCLUDED

#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara
{
namespace sm
{
using OsmStateType = enum class OsmStateType : uint8_t {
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
}  // namespace ara

#endif  // IMPL_TYPE_OSMSTATETYPE_H_INCLUDED
