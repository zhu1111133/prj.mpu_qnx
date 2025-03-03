/*!
 * \file
 *
 * \brief      Report Record base class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2005-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED
#define DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED

// C++ standard library headers
#include <algorithm>
#include <functional>
#include <memory>
#include <vector>

// 3rd library headers

// project headers
#include <dia_core.h>
#include "dia_DemEventRecordDebounceStrategy_Default.h"
#include "dia_DemEventRecordConfiguration.h"
#include "dia_IPersistentObject.h"
#include "dia_IDemOperationCycle.h"
#include "dia_DemStatus.h"
#include <dia_DemSnapshotDataCollectionStrategy.h>

#include <dia_DemExtendedDataRecord.h>
#include <dia_DemExtendedData.h>


namespace dia {

namespace dem {

class EventMemory;
class SnapshotDataRecord;


//! \startuml
//!   !include dia_coreplugin_dem_base/docs/model/static_structure_event_record.plantuml!0
//! \enduml
//!
class EventRecord
   : public persistence::IPersistentObject,
     public IActions,
     public std::enable_shared_from_this<EventRecord>
{
public:
   EventRecord() = delete;

   //! Constructor will create a new EventRecord connected to a given EventMemory using a provided configuration.
   //!
   //! \param[in] f_spEventMem          -- EventMemory this EventRecord is connected to.
   //! \param[in] f_spEventRecordConfig -- Configuration used to create a new EventRecord.
   EventRecord( std::shared_ptr<EventMemory> const&              f_spEventMem,
                std::shared_ptr<EventRecordConfiguration> const& f_spEventRecordConfig );

   //! Constructor will create a new EventRecord connected to a given EventMemory.
   //!
   //! \param[in] f_spEventMem   -- EventMemory this EventRecord is connected to.
   //! \param[in] f_ITC          -- ITC used to create a new EventRecord.
   //! \param[in] f_DTC          -- DTC used to create a new EventRecord.
   EventRecord( std::shared_ptr<EventMemory> const& f_spEventMem, ITC const f_ITC, DTC const f_DTC );

   //! Destructor
   virtual ~EventRecord();

   //! overriding IPersistentObject methods to load from persistent memory
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )  override;

   //! overriding IPersistentObject methods to store to persistent memory
   void save( std::vector<uint8_t>& f_db ) override;

   // construction/destruction
   // private:
   //   // the following could be overwritten by Local, so use it as private only
   //   int32_t  u32GetPassDeltaByConf() const              {return m_pReportRecordConstData->GetPassDelta(m_Index);}     // could be overwritten by
   //   Local, use s32GetPassValue int32_t  u32GetFailDeltaByConf() const              {return m_pReportRecordConstData->GetFailDelta(m_Index);} //
   //   could be overwritten by Local, use s32GetFailValue uint8_t   u8GetMaxAgeByConf() const                  {return
   //   m_pReportRecordConstData->GetMaxAge(m_Index);}        // could be overwritten by Local, use u8GetMaxAge

   //! return associated DTC.
   DTC getDTC() const;

   //! return associated ITC.
   ITC getITC() const;

   //
   // --- status ---
   //

   UDSStatus getStatus() const
   {
      return mStatus;
   }

   //
   // --- trip counter ---
   //

   //! Get the TripCounter Algorithm for this EventRecord
   //!
   //! \return TripCounter Algorithm
   TripCounterAlgorithm getTripCounterAlgorithm() const;

   //! Get the TripCounter for this EventRecord
   //!
   //! \return TripCounter
   uint8_t getTripCounter() const
   {
      return m_TripCounter;
   }

   //! Get the TripCounter threshold for this EventRecord
   //!
   //! \return TripCounter Threshold
   uint8_t getTripCounterThreshold() const;

   //! Get the OccurrenceCounter for this EventRecord
   //!
   //! \return OccurrenceCounter
   uint8_t getOccurrenceCounter() const
   {
      return m_occurrenceCounter;
   }

   //! Get the Occurrence Counter increment strategy for this EventRecord
   //! If no OccurrenceCounterProcessing is set, we will use DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE
   //!
   //! \return OccurrenceCounterProcessing
   OccurrenceCounterProcessing getOccurrenceCounterProcessing() const;

   //! Get the AgingCounter for this EventRecord
   //!
   //! \return AgingCounter
   uint8_t getAgingCounter() const;

   //! Get the AgingCounter threshold for this EventRecord
   //!
   //! \return AgingCounter Threshold
   uint8_t getAgingCounterThreshold() const;

   //! Get information if aging handling is allowed for this EventRecord
   //!
   //! \return AgingAllowed
   bool getAgingAllowed() const;

   //! Get information if aging requires a tested cycle for this EventRecord
   //!
   //! \return AgingRequiresTestedCycle
   bool getAgingRequiresTestedCycle() const;

   //! Get the AgingCycle information for this EventRecord
   //!
   //! \return AgingCycle
   std::string getAgingCycle() const;

   //! Get the AgingStrategy for this EventRecord
   //!
   //! \return AgingStrategy
   std::shared_ptr<AgingStrategy> const getAgingStrategy() const;

   //! Get the diagnostic status bit handling for TestFailedSinceLastClear for this EventRecord
   //!
   //! \return diagnostic status bit handling for TestFailedSinceLastClear
   eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const;

   //
   // --- snapshot data/freeze frames
   //

   //! evaluate the snapshot record number is configured or not
   //!
   //! \param[in] f_RecNo -- Record number you will get true if configured.
   bool isSupportedSnapshotDataRecordNumber( uint8_t const f_RecNo ) const;

   //! retrieve a pointer to the snapshot data record with the given record number
   //!
   //! \param[in] f_RecNo -- Record number you will get back if available.
   std::shared_ptr<SnapshotDataRecord> getSnapshotDataRecord( uint8_t const f_RecNo );

   //! retrieve pointers to all snapshot data records captured for this event
   std::vector<std::shared_ptr<SnapshotDataRecord>> const getSnapshotDataRecords() const;

   //
   // --- extended data/freeze frames
   //

   //! evaluate whether the extended data record number is configured or not
   //!
   //! \param[in] f_RecNo -- Record number you will get true if configured.
   bool isSupportedExtendedDataRecordNumber( uint8_t const f_RecNo ) const;

   //! fill internal data elements if available to the extended data record
   //!
   //! \param[in] f_extendedDataRecord -- Extended data record to be filled with internal data elements.
   void fillInternalDataElements( std::shared_ptr<ExtendedDataRecord> f_extendedDataRecord_sp ) const;

   //! retrieve a pointer to the extended data record with the given record number
   //!
   //! \param[in] f_RecNo -- Record number you will get back if available.
   std::shared_ptr<ExtendedDataRecord> getExtendedDataRecord( uint8_t const f_RecNo );

   //! retrieve pointers to all extended data records captured for this event
   std::vector<std::shared_ptr<ExtendedDataRecord>> const getExtendedDataRecords() const;

   //! Set the collection strategy which is used for getting SnapshotData
   //!
   //! \param[in] f_Strategy -- Strategy for collecting SnapshotData
   tDiaResult setSnapshotDataCollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_Strategy );

   //! Get the collection strategy which is used for getting SnapshotData
   std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const;

   //! Set the collection strategy which is used for getting ExtendedData
   //!
   //! \param[in] f_Strategy -- Strategy for collecting ExtendedData
   tDiaResult setExtendedDataCollectionStrategy( std::shared_ptr<ExtendedDataCollectionStrategy> f_Strategy );

   //! Get the collection strategy which is used for getting ExtendedData
   std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const;

   //   uint32_t  u32GetDTCBlockingMode() const              {return m_pReportRecordConstData->GetBlockingMode(m_Index);}
   //   const uint32_t* ptrGetBlockList() const              {return m_pReportRecordConstData->ptrGetBlockList(m_Index);}
   //   uint8_t   u8GetTestFreq() const                      {return m_pReportRecordConstData->GetTestFrequency(m_Index);}
   //   uint32_t  u32GetAppID() const                        {return m_pReportRecordConstData->GetAppId(m_Index);}
   //   uint8_t   u8GetVariant() const                       {return m_pReportRecordConstData->GetVariant(m_Index);}
   //   uint8_t   u8GetSeverity() const                      {return m_pReportRecordConstData->GetSeverity(m_Index);}
   //   bool  bGetWarningIndicatorConfiguration()const   {return m_pReportRecordConstData->GetWarningIndicator(m_Index);}
   //   bool  bIsAgeingAllowedByConf() const             {return m_pReportRecordConstData->GetIsAgeingAllowed(m_Index);}
   //   bool  bIsClearAllowed() const                    {return m_pReportRecordConstData->GetCanClear(m_Index);}
   //   bool  bIsClearOnFirstPass() const                {return m_pReportRecordConstData->GetIsClearOnFirstPass(m_Index);}
   //   bool  bIsClearOnStartup() const                  {return m_pReportRecordConstData->GetClearOnStartup(m_Index);}
   //   bool  bIsChangeAllowedWihtoutDebounce() const    {return m_pReportRecordConstData->GetIsStateChangeAllowedWithoutDebounce(m_Index);}
   //   const uint8_t* pGetExtData() const                   {return m_pReportRecordConstData->ptrGetExtData(m_Index);}
   //   int32_t  s32GetPassValue() const                    {return m_s32PassValue;}
   //   tVoid vSetPassValue(int32_t Value)                  {m_s32PassValue = Value;}
   //   int32_t  s32GetFailValue() const                    {return m_s32FailValue;}
   //   tVoid vSetFailValue(int32_t Value)                  {m_s32FailValue = Value;}
   //   uint8_t   u8GetMaxAge() const                        {return m_u8MaxAgeing;}
   //   tVoid u8SetMaxAge(uint8_t Value)                     {m_u8MaxAgeing = Value;}
   //   uint16_t  u16GetIndex() const                        {return m_Index;}
   //   vdl_teDiaglogAgeingCycle getAgeingTrigger() const {return  m_pReportRecordConstData->GetAgeTriggerEvent(m_Index);}

   /**** Data from dyn block ****/

   //!
   //!
   //! \return a true if the ControlDTC setting is of Type ON and false if OFF
   bool isEnabledDTC( void ) const;

   uint8_t getMaskedStatus() const;

   void setControlDTC( const uint8_t controlType )
   {
      mStatus.setControlDTCSetting( controlType );
   }

//   bIsDTCEnabled() const                      {return ((    (m_bDisabledByVariant == false)
//                                                               && (mStatus.sStatus.m_bIsCalibrationDTCEnabled)
//                                                               && (mStatus.sStatus.m_bIsDTCControlEnabled)
//                                                              )?true:false);}


   // DTCControl
//   bool  bIsDTCControlEnabled() const               {return (mStatus.sStatus.m_bIsDTCControlEnabled?true:false);}
//   tVoid vSetDTCControlEnabled()                    {  if (mStatus.sStatus.m_bIsDTCControlEnabled != true)
//                                                       {
//                                                          mStatus.sStatus.m_bIsDTCControlEnabled = true;
//                                                          dirty();
//                                                       }
//                                                    }
//   tVoid vSetDTCControlDisabled()                   {  if (mStatus.sStatus.m_bIsDTCControlEnabled != true)
//                                                       {
//                                                          mStatus.sStatus.m_bIsDTCControlEnabled = true;
//                                                          dirty();
//                                                       }
//                                                    }

//   // DTCCalibration
//   bool  bIsDTCCalibrationEnabled() const           {return (mStatus.sStatus.m_bIsCalibrationDTCEnabled?true:false);}
//   tVoid vSetDTCCalibrationEnabled()                {  if (mStatus.sStatus.m_bIsCalibrationDTCEnabled != true)
//                                                       {
//                                                          mStatus.sStatus.m_bIsCalibrationDTCEnabled = true;
//                                                          dirty();
//                                                       }
//                                                    }
//   tVoid vSetDTCCalibrationDisabled()               {  if (mStatus.sStatus.m_bIsCalibrationDTCEnabled != false)
//                                                       {
//                                                          mStatus.sStatus.m_bIsCalibrationDTCEnabled = false;
//                                                          dirty();
//                                                       }
//                                                    }

   //DTCReadByCalibration
//   bool  bIsDTCReadByCalibrationEnabled() const;    // see cpp-File
//   tVoid vSetDTCReadByCalibrationEnabled()          {  if (mStatus.sStatus.m_bIsDTCReadByCalibrationEnabled != true)
//                                                       {
//                                                          mStatus.sStatus.m_bIsDTCReadByCalibrationEnabled = true;
//                                                          dirty();
//                                                       }
//                                                    }
//   tVoid vSetDTCReadByCalibrationDisabled()         {  if (mStatus.sStatus.m_bIsDTCReadByCalibrationEnabled != false)
//                                                       {
//                                                          mStatus.sStatus.m_bIsDTCReadByCalibrationEnabled = false;
//                                                          dirty();
//                                                       }
//                                                    }

//   bool isAlreadyPassed ( void ) const;
//   bool isAlreadyFailed ( void ) const;

   /***** status Flags ******/
   // Active
   bool isActive( void ) const
   {
      return mStatus.isFailed();
   }

   //void setActive ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsActive,status); }

//   // FailedInPreviousIgnCycle
//   bool isFailedInPreviousIgnCycle ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsFailedInPreviousIgnCycle); }
//   void setFailedInPreviousIgnCycle ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsFailedInPreviousIgnCycle,status); }
//
//   // PassedInCurrentIgnCycle
//   bool isPassedInCurrentIgnCycle ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsPassedInCurrentIgnCycle); }
//   void setPassedInCurrentIgnCycle ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsPassedInCurrentIgnCycle,status); }
//
//   // FailedInCurrentIgnCycle
//   bool isFailedInCurrentIgnCycle ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsFailedInCurrentIgnCycle); }
//   void setFailedInCurrentIgnCycle ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsFailedInCurrentIgnCycle,status); }
//

   //! Is this EventRecord marked as confirmed
   bool isConfirmed() const
   {
      return mStatus.hasConfirmedDTC();
   }

   //void setHistory ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsHistory,status); }
//
//   // FailedSinceDTCCleared
//   bool isFailedSinceDTCCleared ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsFailedSinceDTCCleared); }
//   void setHistoryBit ( bool status ) { setStatusFlag(mStatus.sStatus.m_bIsFailedSinceDTCCleared,status); }
//
//   // PassedSinceCurrentPowerUp
//   bool  isPassedSinceCurrentPowerUp ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsPassedSinceCurrentPowerUp); }
//   void  setPassedSinceCurrentPowerUp ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsPassedSinceCurrentPowerUp,status); }
//
//   // FailedInCurrentPowerCycle
   bool isFailedInCurrentOpCycle( void ) const
   {
      return mStatus.hasFailedThisOperatingCycle();
   }

//   void  setFailedInCurrentPowerCycle ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsFailedInCurrentPowerCycle,status); }
//
//   // NotCompleteThisPowerCycle
//   bool  isNotCompleteThisPowerCycle ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsNotCompleteThisOperationCycle); }
//   void  setNotCompleteThisPowerCycle ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsNotCompleteThisOperationCycle,status); }
//
//   // NotCompleteSinceCleared
//   bool  isNotCompleteSinceCleared ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsNotCompleteSinceLastClear); }
//   void  setNotCompleteSinceCleared ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsNotCompleteSinceLastClear,status); }
//
//   // NotPassedSinceDTCCleared
//   bool  isNotPassedSinceDTCCleared ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsNotPassedSinceDTCCleared); }
//   void  setNotPassedSinceDTCCleared ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsNotPassedSinceDTCCleared,status); }
//
//   // IsPassedSinceDTCCleared
//   bool  isPassedSinceDTCCleared ( void ) const { return getStatusFlag(mStatus.sStatus.m_bIsPassedSinceDTCCleared); }
//   void  setPassedSinceDTCCleared ( bool status) {  setStatusFlag(mStatus.sStatus.m_bIsPassedSinceDTCCleared,status); }
//
//   uint8_t   u8GetAgingCounter() const                      {return (m_AgingCounter);}


   //! Get the Fault Detection Counter (FDC) within the Range of -127 ... 128
   //!
   //! \return the map FDC, if no Strategy is available we will return 0
   int8_t getFaultDetectionCounter() const;

   //! //! Get the Fault Detection Counter (FDC) for this EventRecord
   //!
   //! \return the FDC from the application within the Range of -128..127, if not possible we will return 0
   int8_t getCurrentFaultDetectionCounter() const;

   std::shared_ptr<EventMemory> getEventMemory()
   {
      return m_spEventMem;
   }

private:
   //! Decrease aging counter if there had been no fails in this operation cycle
   void handleAgingCounter( UID f_uid );

   //! Increment occurrence counter when there is a qualified fail result
   void handleOccurrenceCounter();

protected:
   //! Get the Debounce Strategy for this EventRecord
   //! If no Debounce Strategy is set, we will use DebounceStrategy_Default.
   //!
   //! \return std::shared_ptr<DebounceStrategy> const
   //!
   std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const;

   //! Get the ImmediateNvDataStorageOnFirstOccurrence value for this EventRecord
   //! If no ImmediateNvDataStorageOnFirstOccurrence is set , we will use DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE
   //!
   //! \return bool
   //!
   bool getImmediateNvDataStorageOnFirstOccurrence() const;

   //! How many SnapshotData records should be kept.
   //!
   //! \return number of SnapShotData records
   uint16_t getSnapshotDataMaxNumberOfRecords() const;

   //! Set the number of SnapshotData which shall be kept.
   //!
   //! \param[in] f_MaxNumber -- New value for number of stored SnapshotData records
   void setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber );

   //! Collect snapshot data for this event if the given trigger matched configured one.
   //!
   //! \param[in] f_Trigger -- Trigger will be used to decide if a SnapshotData is recorded
   virtual void collectSnapshotData( eTriggerDataCapture f_Trigger );
   virtual void collectSnapshotData( std::list<eTriggerDataCapture> const& f_TriggerList );

   virtual std::list<std::shared_ptr<SnapshotDataRecord>> makeSnapshotDataRecordsConfigured( eTriggerDataCapture f_Trigger );
   virtual std::list<std::shared_ptr<SnapshotDataRecord>> makeSnapshotDataRecordsConfigured( std::list<eTriggerDataCapture> const& f_TriggerList );
   virtual std::list<std::shared_ptr<SnapshotDataRecord>> makeSnapshotDataRecordsCalculated( eTriggerDataCapture f_Trigger );
   virtual std::list<std::shared_ptr<SnapshotDataRecord>> makeSnapshotDataRecordsCalculated( std::list<eTriggerDataCapture> const& f_TriggerList );

   //! Collect Extended data for this event if the given trigger matched configured one.
   //!
   //! \param[in] f_Trigger -- Trigger will be used to decide if ExtendedData is recorded
   virtual void collectExtendedData( eTriggerDataCapture f_Trigger );
   virtual void collectExtendedData( std::list<eTriggerDataCapture> const& f_TriggerList );

   //! Create Extended data records for the given trigger
   //!
   //! \param[in] f_Trigger -- Trigger will be used to decide if Extended data records need to be created
   virtual std::list<std::shared_ptr<ExtendedDataRecord>> makeExtendedDataRecords( eTriggerDataCapture f_Trigger );

   //! Create Extended data records for the given trigger(s)
   //!
   //! \param[in] f_TriggerList -- List of trigger(s) will be used to decide if Extended data records need to be created
   virtual std::list<std::shared_ptr<ExtendedDataRecord>> makeExtendedDataRecords( std::list<eTriggerDataCapture> const& f_TriggerList );

   //! persistEventMemory
   void persistEventMemory();

protected:
   std::shared_ptr<EventMemory> const m_spEventMem;               //!< Memory this EventRecord is connected to
   UDSStatus                          mStatus;                    //!< Status bit mask of this EventRecord
   uint8_t                            m_TripCounter { 0U };       //!< Counts number of Fail detections in different operation cycles
   uint8_t                            m_AgingCounter { 0U };      //!< counts number of passed ignition cycles (persistent)
   uint8_t                            m_occurrenceCounter { 0U }; //!< counts number of Fail reports

//   int32_t  m_s32FailValue;                     // fail debouncing (can be overwritten via EOL)
//   int32_t  m_s32PassValue;                     // pass debouncing (can be overwritten via EOL)
//   uint8_t   m_u8MaxAgeing;                      // max ageing value(can be overwritten via EOL)
//
//   std::map<uint8_t, VDD::ExtendedData*> extendedData;

private:
   //! Configuration for this Event
   std::shared_ptr<EventRecordConfiguration> const mpEventRecordConfiguration { nullptr };

   //! ImmediateNvDataStorageOnFirstOccurrence
   bool m_onFirstOccurrenceStorage { DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE };

//   bool  m_bDisabledByVariant;

public:
//
//// operations
//   // Data from dyn block
//   virtual tVoid vClear(bool forced=false);
//   virtual tVoid processSystemEvent(vdl_teDiaglogSystemEvent systemEvent);

//     //! \override
//     //!
//     //! \param[in] f_state -- new system state
//     //!
//     //! \return result of execution
//     //! \TODO: rename to processSystemStateChange
//     virtual tDiaResult processSystemEvent (DiaglogSystemState f_state) override;
//     //! \override
//     virtual void onOperationCycleStart (void) override;
//     //! \override
//     virtual void onOperationCycleEnd (void) override;


//    virtual void setPassed ( void ); //   virtual tVoid vPass();
//   virtual tVoid vPassQualified();
//    virtual void setFailed ( void ); //   virtual tVoid vFail();

   //! \override IActions
   void clear() override;

   //! \override IActions
   //! Called when a test pass has been reported. It will set the DTC bits to Pass, if the DebounceStrategy is reporting a qualified pass.
   void pass() override;

   //! Call DebounceStrategy::prepass( ) of the corresponding DebounceStrategy
   //!
   //! \return true if DebounceStrategy::prepass( ) confirmes a pass, false otherwise
   bool prepass();

   //! This function will be set pass bit.
   //!
   void qualifiedPass();

   //! \override IActions
   //! Called when a test fail has been reported. It will set the DTC bits to Fail, if the DebounceStrategy is reporting a qualified fail.
   //! Based on the TripCounter Algorithm, the confirm bit of the DTC is set and the TripCounter (m_TripCounter) is reset
   void fail() override;

   //! Call DebounceStrategy::prefail( ) of the corresponding DebounceStrategy
   //!
   //! \return true if DebounceStrategy::prefail( ) confirmes a fail, false otherwise
   bool prefail();

   //! This function will be set fail bit and handle TripCounter behaviour. Should only be called if the DebounceStrategy report a fail.
   //!
   void qualifiedFail();

   //! \override IActions
   void confirm() override;

   void resettestfail() override;

   //! \override IActions
   tDiaResult operationCycleStart() override;

   //! \override IActions
   tDiaResult operationCycleEnd( UID f_uid ) override;

   //! \override IActions
   void clearAging( bool f_val ) override;

   //! return information if aging counter can be increased/decreased
   //! This is dependent on some flags like e.g. isConfirmed, isFailedInCurrentOpCycle, hasNotCompletedThisOperatingCycle.
   //! In future, the allowance will be depending on memoryEntryStorageTrigger. Then the AgingCounter is changed only if confirmed and/or pending bit are set.
   //! This function might be overridden to choose different flags for other projects
   virtual bool isAgingAllowed() const;

//     void setIgnitionCycleStart (void);
//     void setIgnitionCycleEnd (void);


//   virtual tVoid vFailQualified();
//   virtual bool bLoad(tStreamCIterator&);
//   virtual tVoid vSave(tStream&) const;
//   virtual tVoid vTrace();
//
   //! Sets the status of the event memory to dirty
   virtual void setToDirty();

   //! checks if the DTC is changed and saves the records with changed DTCs
   //!\param[in] UDSStatus oldStatus before the record action
   void processDTCStatusChange( uint8_t const f_oldStatus );

   //! processes the different kinds of record actions (IActions),
   //! \param[in] std::function parameter that holds a reference to a method that returns void (reference to record IActions)
   void processRecordActions( std::function<void()> f_recordFunc );

//   void  initialise()   {addExtendedData();}
//   VDD::ExtendedData const* getExtendedData(uint8_t) const;
//   static VDD::ExtendedData const* extendedDataRecordListBasedOnMultiITC(tReportArray ITCList, uint8_t recordNumber);
//private:
//   void collectExtendedData();
//   void addExtendedData();
//   bool bEventStep(vdl_teDiaglogEventStep enEventStep, vdl_tclReportRecord* pReportRecord = NULL) const;

//   tVoid vOperatingCycleStart();
//   tVoid vOperatingCycleEnd();

   //! This function resets some values if the aging counter has reached the threshold
   void clearAgingValues();

protected:
   //! snapshot records captured for this event
   //! \TODO: shall we use a huger type then uint8_t? We need to limit this number to 255 because of Autosar but other projects may have other requirements.
   std::map<uint8_t, std::shared_ptr<SnapshotDataRecord>> m_SnapshotDataRecordsMap;

   //! Map with ExtData Recod numbers and Extended Data records captured for this event
   std::map<uint8_t, std::shared_ptr<ExtendedDataRecord>> m_ExtendedDataRecordsMap;

   //! Snapshot data index used to for the next snapshot data record
   uint8_t m_SnapshotDataRecordNumberIndex { 0U };

   //! Extended data index used to for the next Extended data record
   uint8_t m_ExtendedDataRecordNumberIndex { 0U };
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED
