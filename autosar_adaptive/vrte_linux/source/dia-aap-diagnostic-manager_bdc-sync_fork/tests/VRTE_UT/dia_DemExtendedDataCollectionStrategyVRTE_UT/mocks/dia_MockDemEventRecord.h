/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_
#define TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_

#include "gmock/gmock.h"
#include <dia_DemEventRecord.h>

using namespace dia::dem;
using namespace dia;

class MockDemEventRecord
{
public:
   //mock methods
   MOCK_METHOD2( load, std::vector<uint8_t>::iterator( std::vector<uint8_t>&, std::vector<uint8_t>::iterator ) );
   MOCK_METHOD1( save, void (std::vector<uint8_t>&) );
   MOCK_CONST_METHOD0( getDTC, DTC() );
   MOCK_CONST_METHOD0( getITC, ITC() );
   MOCK_CONST_METHOD0( getStatus, UDSStatus() );
   MOCK_CONST_METHOD0( getTripCounterAlgorithm, TripCounterAlgorithm() );
   MOCK_CONST_METHOD0( getTripCounter, uint8_t() );
   MOCK_CONST_METHOD0( getTripCounterThreshold, uint8_t() );
   MOCK_CONST_METHOD1( isSupportedSnapshotDataRecordNumber, bool ( uint8_t const ) );
   MOCK_METHOD1( getSnapshotDataRecord, std::shared_ptr<SnapshotDataRecord>( uint8_t const ) );
   MOCK_CONST_METHOD0( getSnapshotDataRecords, std::vector<std::shared_ptr<SnapshotDataRecord>>() );
   MOCK_CONST_METHOD1( isSupportedExtendedDataRecordNumber, bool ( uint8_t const ) );
   MOCK_METHOD1( getExtendedDataRecord, std::shared_ptr<ExtendedDataRecord>( uint8_t const ) );
   MOCK_CONST_METHOD0( getExtendedDataRecords, std::vector<std::shared_ptr<ExtendedDataRecord>>() );
   MOCK_METHOD1( setSnapshotDataCollectionStrategy, tDiaResult( std::shared_ptr<SnapshotDataCollectionStrategy> ) );
   MOCK_CONST_METHOD0( getSnapshotDataCollectionStrategy, std::shared_ptr<SnapshotDataCollectionStrategy>() );
   MOCK_METHOD1( setExtendedDataCollectionStrategy, tDiaResult( std::shared_ptr<ExtendedDataCollectionStrategy> ) );
   MOCK_CONST_METHOD0( getExtendedDataCollectionStrategy, std::shared_ptr<ExtendedDataCollectionStrategy>() );
   MOCK_CONST_METHOD0( isEnabledDTC, bool() );
   MOCK_CONST_METHOD0( getMaskedStatus, uint8_t() );
   MOCK_METHOD1( setControlDTC, void ( const uint8_t ) );
   MOCK_CONST_METHOD0( isActive, bool() );
   MOCK_CONST_METHOD0( isConfirmed, bool() );
   MOCK_CONST_METHOD0( isFailedInCurrentOpCycle, bool() );
   MOCK_CONST_METHOD0( getFaultDetectionCounter, int8_t() );

   MOCK_CONST_METHOD0( getDebounceStrategy, std::shared_ptr<DebounceStrategy>() );
   MOCK_CONST_METHOD0( getSnapshotDataMaxNumberOfRecords, uint16_t() );
   MOCK_METHOD1( setSnapshotDataMaxNumberOfRecords, void ( uint8_t const ) );
   MOCK_METHOD1( collectSnapshotData, void ( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( collectSnapshotData, void ( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeSnapshotDataRecordsConfigured, std::list<std::shared_ptr<SnapshotDataRecord>>( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( makeSnapshotDataRecordsConfigured, std::list<std::shared_ptr<SnapshotDataRecord>>( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeSnapshotDataRecordsCalculated, std::list<std::shared_ptr<SnapshotDataRecord>>( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( makeSnapshotDataRecordsCalculated, std::list<std::shared_ptr<SnapshotDataRecord>>( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( collectExtendedData, void ( eTriggerDataCapture f_Trigger ) );
   MOCK_METHOD1( collectExtendedData, void ( std::list<eTriggerDataCapture> const& f_TriggerList ) );
   MOCK_METHOD1( makeExtendedDataRecords, std::list<std::shared_ptr<ExtendedDataRecord>>( eTriggerDataCapture ) );
   MOCK_METHOD1( makeExtendedDataRecords, std::list<std::shared_ptr<ExtendedDataRecord>>( std::list<eTriggerDataCapture> const& ) );

   MOCK_METHOD0( isAgingAllowed, bool() );
   MOCK_METHOD0( clear, void() );
   MOCK_METHOD1( clearAging, void (bool) );
   MOCK_METHOD0( pass, void() );
   MOCK_METHOD0( prepass, bool() );
   MOCK_METHOD0( qualifiedPass, void() );
   MOCK_METHOD0( fail, void() );
   MOCK_METHOD0( prefail, bool() );
   MOCK_METHOD0( qualifiedFail, void() );
   MOCK_METHOD0( confirm, void() );
   MOCK_METHOD0( resettestfail, void() );
   MOCK_METHOD0( operationCycleStart, tDiaResult() );
   MOCK_METHOD1( operationCycleEnd, tDiaResult( UID ) );
   MOCK_METHOD0( setToDirty, void() );
   MOCK_METHOD1( processDTCStatusChange, void ( uint8_t const ) );
   MOCK_METHOD1( processRecordActions, void ( std::function<void()> ) );
};

MockDemEventRecord* mockDemEventRecordptr { nullptr };

namespace dia {

namespace dem {

EventRecord::EventRecord( std::shared_ptr<EventMemory> const&              f_spEventMem,
                          std::shared_ptr<EventRecordConfiguration> const& f_spEventRecordConfig )
{
   (void) f_spEventMem;
   (void) f_spEventRecordConfig;
}

EventRecord::EventRecord( std::shared_ptr<EventMemory> const& f_spEventMem, ITC const f_ITC, DTC const f_DTC )
{
   (void) f_spEventMem;
   (void) f_ITC;
   (void) f_DTC;
}

EventRecord::~EventRecord()
{
}

std::vector<uint8_t>::iterator EventRecord::load( std::vector<uint8_t>& f_Source, std::vector<uint8_t>::iterator f_it )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return f_it;
   }

   return mockDemEventRecordptr->load( f_Source, f_it );
}

void EventRecord::save( std::vector<uint8_t>& f_Db )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }
   mockDemEventRecordptr->save( f_Db );
}

DTC EventRecord::getDTC() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getDTC();
}

ITC EventRecord::getITC() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getITC();
}

TripCounterAlgorithm EventRecord::getTripCounterAlgorithm() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE;
   }

   return mockDemEventRecordptr->getTripCounterAlgorithm();
}

uint8_t EventRecord::getTripCounterThreshold() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getTripCounterThreshold();
}

bool EventRecord::isSupportedSnapshotDataRecordNumber( uint8_t const f_RecNo ) const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->isSupportedSnapshotDataRecordNumber( f_RecNo );
}

std::shared_ptr<SnapshotDataRecord> EventRecord::getSnapshotDataRecord( uint8_t const f_RecNo )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return nullptr;
   }

   return mockDemEventRecordptr->getSnapshotDataRecord( f_RecNo );
}

bool EventRecord::isSupportedExtendedDataRecordNumber( uint8_t const f_RecNo ) const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->isSupportedExtendedDataRecordNumber( f_RecNo );
}

std::shared_ptr<ExtendedDataRecord> EventRecord::getExtendedDataRecord( uint8_t const f_RecNo )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return nullptr;
   }

   return mockDemEventRecordptr->getExtendedDataRecord( f_RecNo );
}

tDiaResult EventRecord::setSnapshotDataCollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_Strategy )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockDemEventRecordptr->setSnapshotDataCollectionStrategy( f_Strategy );
}

std::shared_ptr<SnapshotDataCollectionStrategy> const EventRecord::getSnapshotDataCollectionStrategy() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return nullptr;
   }

   return mockDemEventRecordptr->getSnapshotDataCollectionStrategy();
}

tDiaResult EventRecord::setExtendedDataCollectionStrategy( std::shared_ptr<ExtendedDataCollectionStrategy> f_Strategy )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockDemEventRecordptr->setExtendedDataCollectionStrategy( f_Strategy );
}

std::shared_ptr<ExtendedDataCollectionStrategy> const EventRecord::getExtendedDataCollectionStrategy() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return nullptr;
   }

   return mockDemEventRecordptr->getExtendedDataCollectionStrategy();
}

bool EventRecord::isEnabledDTC( void ) const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->isEnabledDTC();
}

uint8_t EventRecord::getMaskedStatus() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getMaskedStatus();
}

int8_t EventRecord::getFaultDetectionCounter() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getFaultDetectionCounter();
}

std::shared_ptr<DebounceStrategy> const EventRecord::getDebounceStrategy() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return nullptr;
   }

   return mockDemEventRecordptr->getDebounceStrategy();
}

uint16_t EventRecord::getSnapshotDataMaxNumberOfRecords() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return 0U;
   }

   return mockDemEventRecordptr->getSnapshotDataMaxNumberOfRecords();
}

void EventRecord::setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->setSnapshotDataMaxNumberOfRecords( f_MaxNumber );
}

void EventRecord::collectSnapshotData( eTriggerDataCapture f_Trigger )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->collectSnapshotData( f_Trigger );
}

void EventRecord::collectSnapshotData( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->collectSnapshotData( f_TriggerList );
}

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsConfigured( eTriggerDataCapture f_Trigger )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<SnapshotDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeSnapshotDataRecordsConfigured( f_Trigger );
}

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsConfigured( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<SnapshotDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeSnapshotDataRecordsConfigured( f_TriggerList );
}

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsCalculated( eTriggerDataCapture f_Trigger )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<SnapshotDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeSnapshotDataRecordsCalculated( f_Trigger );
}

std::list<std::shared_ptr<SnapshotDataRecord>> EventRecord::makeSnapshotDataRecordsCalculated( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<SnapshotDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeSnapshotDataRecordsCalculated( f_TriggerList );
}

void EventRecord::collectExtendedData( eTriggerDataCapture f_Trigger )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->collectExtendedData( f_Trigger );
}

void EventRecord::collectExtendedData( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->collectExtendedData( f_TriggerList );
}

std::list<std::shared_ptr<ExtendedDataRecord>> EventRecord::makeExtendedDataRecords( eTriggerDataCapture f_Trigger )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<ExtendedDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeExtendedDataRecords( f_Trigger );
}

std::list<std::shared_ptr<ExtendedDataRecord>> EventRecord::makeExtendedDataRecords( std::list<eTriggerDataCapture> const& f_TriggerList )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;
      std::list<std::shared_ptr<ExtendedDataRecord>> temp {};

      return temp;
   }

   return mockDemEventRecordptr->makeExtendedDataRecords( f_TriggerList );
}

bool EventRecord::isAgingAllowed() const
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->isAgingAllowed();
}

void EventRecord::clear()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->clear();
}

void EventRecord::clearAging( bool f_val )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->clearAging( f_val );
}

void EventRecord::pass()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->pass();
}

bool EventRecord::prepass()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->prepass();
}

void EventRecord::qualifiedPass()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->qualifiedPass();
}

void EventRecord::fail()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->fail();
}

bool EventRecord::prefail()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return false;
   }

   return mockDemEventRecordptr->prefail();
}

void EventRecord::qualifiedFail()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->qualifiedFail();
}

void EventRecord::confirm()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->confirm();
}

void EventRecord::resettestfail()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->resettestfail();
}

tDiaResult EventRecord::operationCycleStart()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockDemEventRecordptr->operationCycleStart();
}

tDiaResult EventRecord::operationCycleEnd( UID f_uid )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockDemEventRecordptr->operationCycleEnd( f_uid );
}

void EventRecord::setToDirty()
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->setToDirty();
}

void EventRecord::processDTCStatusChange( uint8_t const f_oldStatus )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->processDTCStatusChange( f_oldStatus );
}

void EventRecord::processRecordActions( std::function<void()> f_recordFunc )
{
   if( !mockDemEventRecordptr )
   {
      std::cerr << "Initialize mockDemEventRecordptr!" << std::endl;

      return;
   }

   return mockDemEventRecordptr->processRecordActions( f_recordFunc );
}

//stubs

template<typename T>
void DemStatusBase<T>::setControlDTCSetting( uint8_t const f_ControlType )
{
   (void) f_ControlType;
}

template<typename T>
std::vector<uint8_t>::iterator DemStatusBase<T>::load( std::vector<uint8_t>& f_Source, std::vector<uint8_t>::iterator f_it )
{
   (void) f_Source;

   return f_it;
}

template<typename T>
void DemStatusBase<T>::save( std::vector<uint8_t>& db )
{
   (void) db;
}

void UDSStatus::clear()
{
}

void UDSStatus::clearAging( bool f_val )
{
   (void) f_val;
}

void UDSStatus::pass()
{
}

void UDSStatus::fail()
{
}

void UDSStatus::confirm()
{
}

void UDSStatus::resettestfail()
{
}

tDiaResult UDSStatus::operationCycleStart()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult UDSStatus::operationCycleEnd( UID f_uid )
{
   (void) f_uid;
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

bool UDSStatus::isFailed() const
{
   return true;
}

bool UDSStatus::hasFailedThisOperatingCycle() const
{
   return true;
}

bool UDSStatus::hasNotCompletedSinceLastClear() const
{
   return true;
}

bool UDSStatus::hasFailedSinceLastClear() const
{
   return true;
}

bool UDSStatus::hasNotCompletedThisOperatingCycle() const
{
   return true;
}

bool UDSStatus::hasPendingDTC() const
{
   return true;
}

bool UDSStatus::hasConfirmedDTC() const
{
   return true;
}

bool UDSStatus::hasWarningIndicatorRequested() const
{
   return true;
}

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_
