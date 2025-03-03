/*
 * dia_VrteTraceAdapter.cpp
 *
 *  Created on: 31.05.2019
 *      Author: AJM6ABT
 */



#include "dia_VrteTraceAdapter.h"
#include <dia_vrte_logger.h>

// Use only for debug purposes:
// Activate the following #define for logging to stdout instead of using the DLT logger
// This could be necessary for debugging because DLT Daemon has a too small buffer and
// so you could lost trace output due to buffer overflow in DLT Daemon.
// On stdout no trace line will get lost but it could slow down your system.
//
// Update: It is easier to use the command line parameter -log2stdout or -log2file <path to file> of rb-dm now
// With the command line parameter there is no need anymore to patch the software to get traces on stdout or file.
#undef DEBUG_USE_ADAPTERLOGGER_DEFAULT

#ifdef DEBUG_USE_ADAPTERLOGGER_DEFAULT
#include <dia_AdapterLoggerDefault.h>
#endif

namespace dia {

dia_VrteTraceAdapter::dia_VrteTraceAdapter()
   : ukernel::Object(),
     Adapter ("dia_VrteTraceAdapter")
{
   DIA_TR_SCOPE();
}

tDiaResult
dia_VrteTraceAdapter::setup ( )
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

tDiaResult dia_VrteTraceAdapter::shutdown ( )
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

tDiaResult dia_VrteTraceAdapter::install ( )
{
   DIA_TR_SCOPE();

   ukernel::Logger::createLogger("rb-dm");
#ifdef DEBUG_USE_ADAPTERLOGGER_DEFAULT
   ukernel::Logger::setLoggerInstance ( std::make_shared<ukernel::AdapterLoggerDefault>("dia_vrte_logger") );
#else
   ukernel::Logger::setLoggerInstance ( std::make_shared<dia_vrte_logger>("dia_vrte_logger") );
#endif
   return DIA_SUCCESS;
}

tDiaResult dia_VrteTraceAdapter::deinstall ( )
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

tDiaResult dia_VrteTraceAdapter::activate ( )
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

tDiaResult dia_VrteTraceAdapter::deactivate ( )
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}


} // namespace dia
