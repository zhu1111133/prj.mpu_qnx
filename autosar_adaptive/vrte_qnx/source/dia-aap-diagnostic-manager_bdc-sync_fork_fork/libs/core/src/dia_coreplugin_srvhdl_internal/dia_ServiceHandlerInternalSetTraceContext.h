/**
 * \file
 *
 * \brief      This file is depricated and was containing the definition of class ServiceHandlerInternalSetTraceContext,
 *             which was replaced by class ServiceHandlerInternalLogAndTrace. The file is retained to ensure backward
 *             compatibility until all projects have been migrated to use the new class directly
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
#define DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerInternalLogAndTrace.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

// The class ServiceHandlerInternalSetTraceContext was renamed to ServiceHandlerInternalLogAndTrace as the responsibility
// is not only to handle trace contexts but to adjust all kinds of trace adjustments. To retain backward compatibility we
// support the old type name until all client code was migrated.
 
using ServiceHandlerInternalSetTraceContext = ServiceHandlerInternalLogAndTrace;

} // namespace srvhdl_internal

} // namespace dia

#endif // DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
