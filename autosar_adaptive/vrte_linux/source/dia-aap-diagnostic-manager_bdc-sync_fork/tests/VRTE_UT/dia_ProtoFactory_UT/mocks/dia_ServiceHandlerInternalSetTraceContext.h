/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>
#include <dia_defsUds.h>

namespace dia {
namespace srvhdl_internal {

class ServiceHandlerInternalSetTraceContext : public engine::ServiceHandlerUDS
{
public:
    ServiceHandlerInternalSetTraceContext() : ServiceHandlerUDS("ServiceHandlerInternalSetTraceContext",
            dia::engine::defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE) {}
    virtual ~ServiceHandlerInternalSetTraceContext() {}
};

} // namespace srvhdl_internal
} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_SET_TRACE_CONTEXT_H_INCLUDED
