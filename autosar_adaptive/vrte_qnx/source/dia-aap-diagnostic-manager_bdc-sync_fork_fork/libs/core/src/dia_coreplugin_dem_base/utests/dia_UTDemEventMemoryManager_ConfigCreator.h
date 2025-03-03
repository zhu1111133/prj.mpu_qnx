/*!
 * \file
 *
 * \brief
 *
 * \details    Contains Example Configurations for class dia::dem::EventMemoryManager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_COREPLUGIN_UT_DEM_EVENT_MEMORY_MANAGER_CONFIG_CREATOR_H_INCLUDED
#define DIA_COREPLUGIN_DEM_COREPLUGIN_UT_DEM_EVENT_MEMORY_MANAGER_CONFIG_CREATOR_H_INCLUDED

#include <dia_Configuration.h>
#include <dia_MockDemEventMemory.h>
#include <dia_DemEventRecordData.h>
#include <dia_DemEventRecordDebounceStrategy_Default.h>

#include <memory>

namespace dia {

namespace dem {

class UTEventMemoryManagerConfigCreator
{
public:
   UTEventMemoryManagerConfigCreator()
   {
   }

   ~UTEventMemoryManagerConfigCreator()
   {
   }

   std::unique_ptr<ukernel::Configuration> getConfiguration_1();
   std::unique_ptr<ukernel::Configuration> getConfiguration_2();
   std::unique_ptr<ukernel::Configuration> getConfiguration_3();
   std::unique_ptr<ukernel::Configuration> getConfiguration_4();
   std::unique_ptr<ukernel::Configuration> getConfiguration_5();
   std::unique_ptr<ukernel::Configuration> getConfiguration_6();

private:
   // holds Test Data for Memory Configuration
   MockMemoryData m_MemoryData;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_COREPLUGIN_UT_DEM_EVENT_MEMORY_MANAGER_CONFIG_CREATOR_H_INCLUDED
