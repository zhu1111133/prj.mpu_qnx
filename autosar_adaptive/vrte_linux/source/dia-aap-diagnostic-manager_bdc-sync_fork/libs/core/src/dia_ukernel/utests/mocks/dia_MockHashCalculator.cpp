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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>

#include "dia_MockHashCalculator.h"
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

bool
MockHashCalculator::preventSingletonCreation = false;

bool
MockHashCalculator::useMockSingleton = false;

DIA_IMPL_SINGLETON( MockHashCalculator )

HashCalculator* UTgetInstanceOfHashCalculator()
{
   if( MockHashCalculator::useMockSingleton )
   {
      return (MockHashCalculator::preventSingletonCreation) ? 0 : MockHashCalculator::getInstance();
   }

   return HashCalculator::getInstance();
}

void UTreleaseInstanceOfHashCalculator()
{
   if( MockHashCalculator::useMockSingleton )
   {
      MockHashCalculator::deleteInstance();
   }
   else
   {
      HashCalculator::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
