/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_DemEventMemoryManager.h>
#include <dia_DemOperationCycleManager.h>
#include <dia_MockDemEventMemoryManager.h>
#include <dia_MockDemOperationCycleManager.h>
#include "dia_MockInitialize_dem.h"

namespace dia {

namespace dem {

/*
 * Initialize all function pointers for mocked classes of dem here
 */
void initializeMocks_dem()
{
   setEventMemoryManagerFunctionPointers
   (
      UTgetInstanceOfEventMemoryManager,
      UTreleaseInstanceOfEventMemoryManager
   );

   setDemOperationCycleManagerFunctionPointers
   (
      UTgetInstanceOfDemOperationCycleManager,
      UTreleaseInstanceOfDemOperationCycleManager
   );
}

} // namespace dem

} // namespace dia
