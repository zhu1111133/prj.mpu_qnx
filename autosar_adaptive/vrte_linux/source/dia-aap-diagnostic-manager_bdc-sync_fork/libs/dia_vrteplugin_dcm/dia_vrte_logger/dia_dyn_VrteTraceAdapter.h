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

#ifndef DIA_VRTEPLUGIN_DCM_DYN_VRTE_TRACE_ADAPTER_H_INCLUDED
#define DIA_VRTEPLUGIN_DCM_DYN_VRTE_TRACE_ADAPTER_H_INCLUDED

#include <dia_AdapterLoggerDefault.h>
#include <dia_Logger.h>
#include <dia_core.h>

#include <dia_VrteTraceAdapter.h>

namespace dia {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! Wrapper used for automation registration of the Adapter
class Dyn_Trace_Adapter
{
public:
   //! Constructor
   //! Will setup, install and activate this adapter <b>during library
   //! loading</b> into dia::ukernel tracing system.
   Dyn_Trace_Adapter( );
   virtual ~Dyn_Trace_Adapter( ) noexcept;

private:
   //! This will hold this tracer object
   std::shared_ptr<ukernel::Adapter> m_AdapterTrace;
};

} // namespace dia

#endif // DIA_VRTEPLUGIN_DCM_DYN_VRTE_TRACE_ADAPTER_H_INCLUDED
