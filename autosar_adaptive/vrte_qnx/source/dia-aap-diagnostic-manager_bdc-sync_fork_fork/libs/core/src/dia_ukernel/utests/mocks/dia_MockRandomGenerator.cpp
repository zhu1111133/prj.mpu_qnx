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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>

#include "dia_MockRandomGenerator.h"
#include <dia_RandomGenerator.h>

//-----------------------------------------------------------------------------

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockRandomGenerator )

bool MockRandomGenerator::preventSingletonCreation = false;

bool MockRandomGenerator::useMockSingleton = false;

//-----------------------------------------------------------------------------

RandomGenerator* UTgetInstanceOfRandomGenerator()
{
   DIA_TR_SCOPE();

   if( MockRandomGenerator::useMockSingleton )
   {
      return ( MockRandomGenerator::preventSingletonCreation ) ? nullptr : MockRandomGenerator::getInstance();
   }

   return RandomGenerator::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfRandomGenerator()
{
   if( MockRandomGenerator::useMockSingleton )
   {
      MockRandomGenerator::deleteInstance();
   }
   else
   {
      RandomGenerator::deleteInstance();
   }
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
