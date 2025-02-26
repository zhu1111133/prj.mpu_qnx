/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace_aralog
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREADAPTER_TRACE_ARALOG_DIA_CORE_ADAPTER_TRACE_ARA_LOG_H_INCLUDED
#define DIA_COREADAPTER_TRACE_ARALOG_DIA_CORE_ADAPTER_TRACE_ARA_LOG_H_INCLUDED

#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {

class CoreAdapter_Trace_AraLog
   : public ukernel::Adapter
{
public:
   CoreAdapter_Trace_AraLog();

   virtual ~CoreAdapter_Trace_AraLog();

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override;
   tDiaResult deinstall() override;

   tDiaResult activate() override;
   tDiaResult deactivate() override;
};

} // namespace dia

#endif // DIA_COREADAPTER_TRACE_ARALOG_DIA_CORE_ADAPTER_TRACE_ARA_LOG_H_INCLUDED
