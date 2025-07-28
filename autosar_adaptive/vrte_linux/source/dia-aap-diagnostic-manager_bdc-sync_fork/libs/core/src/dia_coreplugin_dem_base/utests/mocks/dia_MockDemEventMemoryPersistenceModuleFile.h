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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_DemEventMemoryPersistenceModuleFile.h>

namespace dia {

namespace dem {

// ----------------------------------------------------------------------------------------------------------------- //

class MockDemEventMemoryPersistenceModuleFile
   : public DemEventMemoryPersistenceModuleFile
{
public:
   MockDemEventMemoryPersistenceModuleFile()
   {
   }

   ~MockDemEventMemoryPersistenceModuleFile() override
   {
   }

   //mock methods
   MOCK_METHOD2( persistEventMemory, tDiaResult( std::vector<uint8_t> const&, const std::string& ) );
   MOCK_METHOD2( restoreEventMemory, tDiaResult( std::vector<uint8_t>&, const std::string& ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED
