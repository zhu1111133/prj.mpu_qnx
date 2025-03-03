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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_CoreAdapter_Trace.h"
#include "dia_AdapterLoggerCustom.h"

// needed for resetting the tracing system (after removal process)
#include <dia_AdapterLoggerDefault.h>

namespace dia {

namespace coreadapter_trace {

CoreAdapter_Trace::CoreAdapter_Trace()
   : Adapter( "CoreAdapter_Trace" )
{
   DIA_TR_SCOPE();
}

CoreAdapter_Trace::~CoreAdapter_Trace()
{
}

tDiaResult CoreAdapter_Trace::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace::install()
{
   DIA_TR_SCOPE();

   ukernel::Logger::setLoggerInstance( std::make_shared<AdapterLoggerCustom>( "AdapterLoggerCustom" ) );

   // initialize only in case configuration was not done so far by other mechanisms
   ukernel::Logger::setLogLevel( ukernel::LogLevel::Warning, false );

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace::deinstall()
{
   DIA_TR_SCOPE();

   // reset TraceLogger
   ukernel::Logger::createLogger( "rb-dm" );
   ukernel::Logger::setLoggerInstance( std::make_shared<ukernel::AdapterLoggerDefault>( "TraceAdapterDefault" ) );

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace::activate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CoreAdapter_Trace::deactivate()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

} // namespace coreadapter_trace

} // namespace dia
