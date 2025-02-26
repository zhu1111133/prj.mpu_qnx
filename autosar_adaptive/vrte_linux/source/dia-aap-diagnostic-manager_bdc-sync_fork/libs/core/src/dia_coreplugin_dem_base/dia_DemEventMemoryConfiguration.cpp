/*!
 * \file
 *
 * \brief      Configuration Class for EventMemory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_DemEventMemoryConfiguration.h>
#include <dia_DemEventRecordConfiguration.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

//-----------------------------------------------------------------------------

EventMemoryConfiguration::EventMemoryConfiguration( std::shared_ptr<EventMemoryConfigurationData> const f_CfgData )
   : m_MemoryName( ( nullptr != f_CfgData ) ? f_CfgData->getMemoryName() : DEFAULT_EV_MEMORY_NAME_VALUE ),
     m_UdsMemoryID( ( nullptr != f_CfgData ) ? f_CfgData->getUdsMemoryID() : DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE ),
     m_ProtocolID( ( nullptr != f_CfgData ) ? f_CfgData->getProtocolID() : DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE ),
     m_StatusAvailabilityMask( ( nullptr != f_CfgData ) ? f_CfgData->getStatusAvailabilityMask() : DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE ),
     m_EventRecordData( ( nullptr != f_CfgData ) ? f_CfgData->getEventRecordData() : std::vector<EventRecordData>() ),
     m_FileName( ( nullptr != f_CfgData ) ? f_CfgData->getFileName() : DEFAULT_EV_MEMORY_FILENAME_VALUE )
{
   DIA_TR_SCOPE();

   m_spEventRecordConfig = std::make_shared<std::vector<std::shared_ptr<dem::EventRecordConfiguration>>>();

   if( nullptr != m_spEventRecordConfig )
   {
      DIA_TR_INF( "Adding %u records to memory.", m_EventRecordData.size() );
      m_spEventRecordConfig->reserve( m_EventRecordData.size() );

      for( size_t j { 0U }; j < m_EventRecordData.size(); ++j )
      {
#if defined( DIA_ENABLE_DBG_TRACE )
         DIA_DBG_TR_INF( "ITC                                 %u ", m_EventRecordData.at( j ).getITC() );
         DIA_DBG_TR_INF( "DTC                                 %u ", m_EventRecordData.at( j ).getDTC() );
         DIA_DBG_TR_INF( "TripCounterThreshold                %hhu ", m_EventRecordData.at( j ).getTripCounterThreshold() );
         DIA_DBG_TR_INF( "OperationCycle                      %s ", m_EventRecordData.at( j ).getOperationCycle() );
         DIA_DBG_TR_INF( "SnapshotDataName                    %s ", m_EventRecordData.at( j ).getSnapshotDataName() );
         DIA_DBG_TR_INF( "SnapshotDataTypeOfRecordNumeration  %u ", static_cast<uint32_t>( m_EventRecordData.at( j ).getSnapshotDataTypeOfRecordNumeration() ) );
         DIA_DBG_TR_INF( "SnapshotDataMaxNumberOfRecords      %hu ", m_EventRecordData.at( j ).getSnapshotDataMaxNumberOfRecords() );
         DIA_DBG_TR_INF( "#SnapshotDataFreezeFrameIDs         %hu ", m_EventRecordData.at( j ).getSnapshotDataFreezeFrameIDs().size() );

         for( auto const& item : m_EventRecordData.at( j ).getSnapshotDataFreezeFrameIDs() )
         {
            DIA_DBG_TR_INF( "    FreezeFrameId      %hu ", item );
         }
#endif // #if defined( DIA_ENABLE_DBG_TRACE )
         m_spEventRecordConfig->push_back( std::make_shared<EventRecordConfiguration>( m_EventRecordData.at( j ) ) );
      }
   }
   else
   {
      DIA_TR_WRN( "m_spEventRecordConfig is a nullptr." );
   }
}

//-----------------------------------------------------------------------------

std::string EventMemoryConfiguration::getName() const
{
   return m_MemoryName;
}

//-----------------------------------------------------------------------------

uint16_t EventMemoryConfiguration::getUdsMemoryID() const
{
   return m_UdsMemoryID;
}

//-----------------------------------------------------------------------------

uint8_t EventMemoryConfiguration::getProtocolID() const
{
   return m_ProtocolID;
}

//-----------------------------------------------------------------------------

uint8_t EventMemoryConfiguration::getStatusAvailabilityMask() const
{
   return m_StatusAvailabilityMask;
}

//-----------------------------------------------------------------------------

std::string EventMemoryConfiguration::getFileName() const
{
   return m_FileName;
}

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
