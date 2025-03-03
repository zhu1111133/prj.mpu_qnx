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
 * \copyright  (c) 2005-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_H_INCLUDED

#define private     public
#define protected   public
#include <dia_DemEventRecord.h>
#undef protected
#undef private


namespace dia {

namespace dem {

class MockDemEventRecord
   : public EventRecord
{
public:
   MockDemEventRecord() = delete;

   MockDemEventRecord( std::shared_ptr<EventMemory> const& f_pEventMem, std::shared_ptr<EventRecordConfiguration> const& f_pEventRecordConfig )
      : EventRecord( f_pEventMem, f_pEventRecordConfig )
   {
   }

   MockDemEventRecord( std::shared_ptr<EventMemory> const& f_pEventMem, ITC f_ITC, DTC f_DTC )
      : EventRecord( f_pEventMem, f_ITC, f_DTC )
   {
   }

   ~MockDemEventRecord() override
   {
   }

   //mock methods
   MOCK_METHOD0( getMaskedStatus, uint8_t() );
   MOCK_METHOD0( setToDirty, void() );
   MOCK_METHOD1( collectSnapshotData, void ( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( collectSnapshotData, void ( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeSnapshotDataRecordsConfigured, std::list<std::shared_ptr<SnapshotDataRecord>>( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( makeSnapshotDataRecordsConfigured, std::list<std::shared_ptr<SnapshotDataRecord>>( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeExtendedDataRecords, std::list<std::shared_ptr<ExtendedDataRecord>>( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( makeExtendedDataRecords, std::list<std::shared_ptr<ExtendedDataRecord>>( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeSnapshotDataRecordsCalculated, std::list<std::shared_ptr<SnapshotDataRecord>>( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( makeSnapshotDataRecordsCalculated, std::list<std::shared_ptr<SnapshotDataRecord>>( std::list<eTriggerDataCapture> const& f_TriggerList ) );

   void mock_persistEventMemory()
   {
      EventRecord::persistEventMemory();
   }

   uint8_t mock_getMaskedStatus()
   {
      return EventRecord::getMaskedStatus();
   }

   void mock_setToDirty()
   {
      EventRecord::setToDirty();
   }

   void mock_setStatusByte( UDSStatus f_Status )
   {
      mStatus = f_Status;
   }

   void mock_collectSnapshotData( std::list<eTriggerDataCapture> const& f_TriggerList )
   {
      EventRecord::collectSnapshotData( f_TriggerList );
   }

   void mock_collectExtendedData( std::list<eTriggerDataCapture> const& f_TriggerList )
   {
      EventRecord::collectExtendedData( f_TriggerList );
   }

   void mock_collectSnapshotData( eTriggerDataCapture f_Trigger )
   {
      EventRecord::collectSnapshotData( f_Trigger );
   }

   void mock_collectExtendedData( eTriggerDataCapture f_Trigger )
   {
      EventRecord::collectExtendedData( f_Trigger );
   }

   std::list<std::shared_ptr<SnapshotDataRecord>> mock_makeSnapshotDataRecordsCalculated( eTriggerDataCapture f_Trigger )
   {
      return EventRecord::makeSnapshotDataRecordsCalculated( f_Trigger );
   }

   std::list<std::shared_ptr<SnapshotDataRecord>> mock_makeSnapshotDataRecordsCalculated( std::list<eTriggerDataCapture> const& f_TriggerList )
   {
      return EventRecord::makeSnapshotDataRecordsCalculated( f_TriggerList );
   }

   std::list<std::shared_ptr<SnapshotDataRecord>> mock_makeSnapshotDataRecordsConfigured( eTriggerDataCapture f_Trigger )
   {
      return EventRecord::makeSnapshotDataRecordsConfigured( f_Trigger );
   }

   std::list<std::shared_ptr<SnapshotDataRecord>> mock_makeSnapshotDataRecordsConfigured( std::list<eTriggerDataCapture> const& f_TriggerList )
   {
      return EventRecord::makeSnapshotDataRecordsConfigured( f_TriggerList );
   }

   std::list<std::shared_ptr<ExtendedDataRecord>> mock_makeExtendedDataRecordsConfigured( eTriggerDataCapture f_Trigger )
   {
      return EventRecord::makeExtendedDataRecords( f_Trigger );
   }

   std::list<std::shared_ptr<ExtendedDataRecord>> mock_makeExtendedDataRecordsConfigured( std::list<eTriggerDataCapture> const& f_TriggerList )
   {
      return EventRecord::makeExtendedDataRecords( f_TriggerList );
   }

   std::vector<std::shared_ptr<SnapshotDataRecord>> mock_get_m_SnapshotDataRecords()
   {
      std::vector<std::shared_ptr<SnapshotDataRecord>> outSnapshotDataRecords;

      DIA_TR_INF( "Getting map of size = %u", m_SnapshotDataRecordsMap.size() );

      outSnapshotDataRecords.reserve( m_SnapshotDataRecordsMap.size() );

      for( auto i : m_SnapshotDataRecordsMap )   //inserting map values into vector
      {
         outSnapshotDataRecords.push_back( i.second );
      }

      return outSnapshotDataRecords;
   }

   uint8_t mock_get_m_SnapshotDataRecordNumberIndex()
   {
      return m_SnapshotDataRecordNumberIndex;
   }

   void mock_set_m_SnapshotDataRecordNumberIndex( uint8_t const f_Value )
   {
      m_SnapshotDataRecordNumberIndex = f_Value;
   }

   std::shared_ptr<DebounceStrategy> const mock_getDebounceStrategy() const
   {
      return EventRecord::getDebounceStrategy();
   }

   uint16_t mock_getSnapshotDataMaxNumberOfRecords() const
   {
      return EventRecord::getSnapshotDataMaxNumberOfRecords();
   }

   void mock_setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber )
   {
      EventRecord::setSnapshotDataMaxNumberOfRecords( f_MaxNumber );
   }

   std::vector<std::shared_ptr<ExtendedDataRecord>> mock_get_m_ExtDataRecords()
   {
      std::vector<std::shared_ptr<ExtendedDataRecord>> outExtendedDataRecords;

      DIA_TR_INF( "Getting map of size = %u", m_ExtendedDataRecordsMap.size() );

      outExtendedDataRecords.reserve( m_ExtendedDataRecordsMap.size() );

      for( auto i : m_ExtendedDataRecordsMap )   //inserting map values into vector
      {
         outExtendedDataRecords.push_back( i.second );
      }

      return outExtendedDataRecords;
   }

   void mock_set_m_ExtendedDataRecordNumberIndex( uint8_t const f_Value )
   {
      m_ExtendedDataRecordNumberIndex = f_Value;
   }

   uint8_t mock_get_m_ExtendedDataRecordNumberIndex()
   {
      return m_ExtendedDataRecordNumberIndex;
   }

   std::string mock_getAgingCycle()
   {
      return EventRecord::getAgingCycle();
   }

   uint8_t mock_getAgingCounterThreshold() const
   {
      return EventRecord::getAgingCounterThreshold();
   }

   std::shared_ptr<AgingStrategy> const mock_getAgingStrategy() const
   {
      return EventRecord::getAgingStrategy();
   }

   bool mock_getAgingAllowed() const
   {
      return EventRecord::getAgingAllowed();
   }

   bool mock_getAgingRequiresTestedCycle() const
   {
      return EventRecord::getAgingRequiresTestedCycle();
   }

   eDiagnosticStatusBitHandlingTestFailedSinceLastClear mock_getStatusBitHandlingTestFailedSinceLastClear() const
   {
      return EventRecord::getStatusBitHandlingTestFailedSinceLastClear();
   }

   bool mock_getImmediateNvDataStorageOnFirstOccurrence() const
   {
      return EventRecord::getImmediateNvDataStorageOnFirstOccurrence();
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_H_INCLUDED
