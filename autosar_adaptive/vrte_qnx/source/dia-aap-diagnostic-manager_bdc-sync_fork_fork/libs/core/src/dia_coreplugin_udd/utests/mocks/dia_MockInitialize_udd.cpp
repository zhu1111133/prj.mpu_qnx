/**
 * \file
 *
 * \brief      initializes the udd mocks
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockInitialize_udd.h"
#include <dia_MockUddDriverFacade.h>
#include <udd_DriverFacade.h>

namespace dia {

namespace udd {

/*
 * Initialize all function pointers for mocked classes of udd here
 */
void initializeMocks_udd()
{
   setDriverFacadeFunctionPointers
   (
      MockDriverFacade::getInstanceGeneric,
      MockDriverFacade::releaseInstanceGeneric
   );
}

} // namespace udd

} // namespace dia
