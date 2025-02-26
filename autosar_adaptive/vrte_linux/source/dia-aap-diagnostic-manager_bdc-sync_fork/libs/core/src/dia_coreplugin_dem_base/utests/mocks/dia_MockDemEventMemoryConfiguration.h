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
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include <dia_DemEventRecordData.h>
#include <dia_DemEventMemoryConfiguration.h>
#include <vector>
#include <memory>

namespace dia {

namespace dem {

class MockDemEventMemoryConfiguration
   : public EventMemoryConfiguration
{
public:
   MockDemEventMemoryConfiguration() = delete;

   MockDemEventMemoryConfiguration( std::shared_ptr<EventMemoryConfigurationData> const cfgData )
      : EventMemoryConfiguration( cfgData )
   {
   }

   ~MockDemEventMemoryConfiguration() override
   {
   }

//
//   std::string getName ( void ) { return mpData ? mpData->mMemoryName : ""; }
//   uint16_t getUdsMemoryID ( void ) { return mpData ? mpData->mUdsMemoryID : 0xFFFFu; }
//   uint8_t getProtocolID ( void ) { return mpData ? mpData->mProtocolID : 0xFF; }
//   uint8_t getStatusAvailabilityMask ( void ) { return mpData ? mpData->mStatusAvailabilityMask : 0xFF; }
//   std::string getFileName ( void ) { return mpData ? mpData->mFileName : ""; }
//
//   std::shared_ptr<std::vector<std::shared_ptr<dem::EventRecordConfiguration>>> getEventRecordConfiguration ( void ) { return mpEventRecordConfig; }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
