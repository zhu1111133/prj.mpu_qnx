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
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#include "gmock/gmock.h"  // Brings in Google Mock.
#include "dia_MockDemEventMemory.h"

namespace dia {

namespace dem {

tDiaResult MockDemEventMemory::mockAddEventRecords()
{
   DIA_TR_SCOPE();

   // ukernel::ConfigurationManager::addConfigurationParser( spConfigParser );

   std::unique_ptr<MockDemEventMemoryConfiguration> pConfig = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );

   for( auto iter = pConfig->getEventRecordConfiguration()->begin(); iter != pConfig->getEventRecordConfiguration()->end(); ++iter )
   {
      std::shared_ptr<EventRecord> pRecord = std::make_shared<EventRecord>( EventMemory::shared_from_this() /*std::shared_ptr<EventMemory>(this)*/, *iter );
      mpvecEventRecords.push_back( pRecord );
   }

   //call the base class to add the records
   return EventMemory::addEventRecords();
}

tDiaResult MockDemEventMemory::mockEmptyRecordsVector()
{
   DIA_TR_SCOPE();

   return EventMemory::emptyRecordsVector();
}

} // namespace dia

} // namespace dem
