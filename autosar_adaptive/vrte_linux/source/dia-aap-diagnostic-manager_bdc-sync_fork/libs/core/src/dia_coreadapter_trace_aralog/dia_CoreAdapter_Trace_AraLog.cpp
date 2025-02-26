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
#include "dia_CoreAdapter_Trace_AraLog.h"
#include "dia_AdapterLoggerAraLog.h"

namespace dia {

CoreAdapter_Trace_AraLog::CoreAdapter_Trace_AraLog()
   : Adapter( "CoreAdapter_Trace_AraLog" )
{
   DIA_TR_SCOPE();
}

CoreAdapter_Trace_AraLog::~CoreAdapter_Trace_AraLog()
{
}

tDiaResult CoreAdapter_Trace_AraLog::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace_AraLog::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace_AraLog::install()
{
   DIA_TR_SCOPE();

   ukernel::Logger::setLoggerInstance( std::make_shared<AdapterLoggerAraLog>( "AdapterLoggerAraLog" ) );

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace_AraLog::deinstall()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace_AraLog::activate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace_AraLog::deactivate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

} // namespace dia
