/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2015-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockStringComposer.h"
#include <dia_StringComposer.h>

namespace dia {

namespace ukernel {

bool
dia_MockStringComposer::preventSingletonCreation = false;

bool
dia_MockStringComposer::useMockSingleton = false;

DIA_IMPL_SINGLETON( dia_MockStringComposer )

StringComposer* dia_UTgetInstanceOfStringComposer()
{
   if( dia_MockStringComposer::useMockSingleton )
   {
      return (dia_MockStringComposer::preventSingletonCreation) ? 0 : dia_MockStringComposer::getInstance();
   }

   return StringComposer::getInstance();
}

void dia_UTreleaseInstanceOfStringComposer()
{
   if( dia_MockStringComposer::useMockSingleton )
   {
      dia_MockStringComposer::deleteInstance();
   }
   else
   {
      StringComposer::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
