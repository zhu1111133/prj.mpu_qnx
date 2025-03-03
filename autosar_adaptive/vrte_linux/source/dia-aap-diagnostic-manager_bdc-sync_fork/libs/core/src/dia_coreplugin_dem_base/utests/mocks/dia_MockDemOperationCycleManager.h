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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED

#include <dia_core.h>
#include <dia_DemOperationCycleManager.h>

namespace dia {

namespace dem {

class MockDemOperationCycleManager
   : public DemOperationCycleManager
{
public:
   //! Constructor
   MockDemOperationCycleManager()
      : DemOperationCycleManager()
   {
   }

   //
   ~MockDemOperationCycleManager() override
   {
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
