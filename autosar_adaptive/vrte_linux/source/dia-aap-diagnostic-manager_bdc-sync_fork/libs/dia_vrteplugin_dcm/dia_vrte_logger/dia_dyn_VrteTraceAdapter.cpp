/*!
 * \file
 *
 * \brief      Dynamic Adapter Entry Wrapper -- VRTE Trace Logger
 *
 * \details    Dynamic Adapter Entry Wrapper -- VRTE Trace Logger
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_dyn_VrteTraceAdapter.h"

namespace dia {

//! This object is only used for automated registration of this adapter. Inside
//! the constructor of this object we will setup, install and activate this
//! adapter to replace default functionality inside the uCore.
Dyn_Trace_Adapter o_LoggerProxy;

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Trace_Adapter::Dyn_Trace_Adapter( )
{
   DIA_TR_SCOPE( );

   m_AdapterTrace = std::make_shared<dia_VrteTraceAdapter>( );
   // we only do this for the Trace Adapter because we want Traces as fast as possbile.
   // This steps normally will be performed by uCore
   // \TODO: could be changed in near future
   m_AdapterTrace->setup( );
   m_AdapterTrace->install( );
   m_AdapterTrace->activate( );

   DIA_TR_INF( "Adapter: dia_VrteTraceAdapter loaded." );
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Trace_Adapter::~Dyn_Trace_Adapter( ) noexcept
{
   m_AdapterTrace->shutdown( );
   m_AdapterTrace->deactivate( );
   m_AdapterTrace->deinstall( );
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

} // namespace dia
