/*!
 * \file
 *
 * \brief      MeasurementSysTime
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_INCLUDED
#define DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_INCLUDED
// project headers
#include <dia_MeasurementTimes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// The class ServiceHandlerInternalSetTraceContext was renamed to ServiceHandlerInternalLogAndTrace as the responsibility
// is not only to handle trace contexts but to adjust all kinds of trace adjustments. To retain backward compatibility we
// support the old type name until all client code was migrated.

using MeasurementSysTime = MeasurementTimes;

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_INCLUDED
