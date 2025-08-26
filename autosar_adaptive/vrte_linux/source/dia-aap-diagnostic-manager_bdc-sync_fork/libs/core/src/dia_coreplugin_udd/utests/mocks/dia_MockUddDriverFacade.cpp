/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockUddDriverFacade.h"

namespace dia {

namespace udd {

DIA_IMPL_SINGLETON( MockDriverFacade )

bool MockDriverFacade::preventSingletonCreation = false;
bool MockDriverFacade::useMockSingleton = true;

// ----------------------------------------------------------------------------------------------------------------- //

DriverFacade* UTgetInstanceOfUddDriverFacade()
{
   if( MockDriverFacade::useMockSingleton )
   {
      return ( MockDriverFacade::preventSingletonCreation ) ? nullptr : MockDriverFacade::getInstance();
   }

   return DriverFacade::getInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTreleaseInstanceOfUddDriverFacade()
{
   if( MockDriverFacade::useMockSingleton )
   {
      MockDriverFacade::deleteInstance();
   }
   else
   {
      DriverFacade::deleteInstance();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace udd

} // namespace dia
