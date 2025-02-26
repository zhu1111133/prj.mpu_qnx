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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_DemOperationCycleManager.h>

// 3rd library headers


// C++ standard library headers


namespace dia {

namespace dem {

class MockDemOperationCycleManager
   : public DemOperationCycleManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDemOperationCycleManager );

public:
   //! Constructor
   MockDemOperationCycleManager()
   {
   }

   //
   ~MockDemOperationCycleManager() override
   {
   }

   static bool preventSingletonCreation;
   static bool useMockSingleton;
};

DemOperationCycleManager* UTgetInstanceOfDemOperationCycleManager();
void UTreleaseInstanceOfDemOperationCycleManager();

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
