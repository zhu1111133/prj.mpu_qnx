/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREADAPTER_TRACE_CORE_ADAPTER_TRACE_H_INCLUDED
#define DIA_COREADAPTER_TRACE_CORE_ADAPTER_TRACE_H_INCLUDED

#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {

namespace coreadapter_trace {

class CoreAdapter_Trace
   : public ukernel::Adapter
{
public:
   CoreAdapter_Trace();

   ~CoreAdapter_Trace() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override;
   tDiaResult deinstall() override;

   tDiaResult activate() override;
   tDiaResult deactivate() override;
};

} // namespace coreadapter_trace

} // namespace dia

#endif // DIA_COREADAPTER_TRACE_CORE_ADAPTER_TRACE_H_INCLUDED
