/*!
 * \file
 *
 * \brief      Event Memory Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2005-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_DEM_EVENT_MEMORY_H_INCLUDED
#define DIA_PLUGIN_DEM_DEM_EVENT_MEMORY_H_INCLUDED

// C++ standard library headers
#include <memory>
#include <vector>
#include <list>

// 3rd library headers

// project headers
#include <dia_core.h>
#include <dia_IDemPersistentObject.h>
#include "dia_DemEventRecordData.h"
#include "dia_DemEventRecord.h"
#include "dia_DemTestReport.h"
#include "dia_DemStatus.h"
#include <dia_DemExtendedDataRecord.h>


namespace dia {

struct IErrorLogSnapshotIdResult;

namespace dem {

class EventMemoryConfiguration;
class SnapshotDataCollectionStrategy;

constexpr uint16_t DEM_MEMORY_KIND_MASK { 0xFF00U };                                                 //!< MemoryKindMask
constexpr uint16_t DEM_USER_DEFINED_MEMORY_ID { 0x0100U };                                           //!< MemoryID
constexpr uint32_t DEM_CLEAR_ALL_DTC { 0xFFFFFFU };                                                  //!< DTCMask to clear all DTCs
constexpr uint16_t DEM_MEMORY_SELECT_ALL { 0xFFFFU };                                                //!< Memory ID mask to select all
constexpr uint8_t  DEM_PRIMARY_MEMORY_ID { 0x01U };                                                  //!< Memory ID for primary
const std::string  DEM_MEMORY_DESTINATION_PRIMARY { "DiagnosticMemoryDestinationPrimary" };          //!< Memory Kind for primary
const std::string  DEM_MEMORY_DESTINATION_USER_DEFINED { "DiagnosticMemoryDestinationUserDefined" }; //!< Memory Kind for user-defined


// class to encapsulate the report memory database
class EventMemory
   : public ukernel::ObjectWithUID,
     public IPersistentObject,
     public std::enable_shared_from_this<EventMemory>
{
public:
   EventMemory() = delete;

   //! Constructor
   EventMemory( std::unique_ptr<EventMemoryConfiguration> f_pConfig );

   //! Destructor
   ~EventMemory() override;

   //! Get configuration of this EventMemory object.
   const std::unique_ptr<EventMemoryConfiguration>& getConfiguration() const
   {
      return m_pConfig;
   }

   //! Get the ID of this EventMemory object.
   //!
   //! \return the report memory's ID (decimal)
   uint16_t getMemoryID() const
   {
      return m_ID;
   }

   //! Setup this EventMemory object.
   //!
   //! \param[in] f_RestoreData -- If true: we will load old event memory information from file
   //!                             if false: we will start with a cleared memory
   //!
   //! \return DIA_SUCCESS if adding and loading (if f_RestoreData == true) is successful,
   //!         otherwise we return an error code
   virtual tDiaResult setup( bool f_RestoreData = true );

   //! Shutdown this EventMemory object.
   virtual tDiaResult shutdown();

   //!
   //! \param[in] f_spReport -- Test Report
   //!
   //! \return DIA_E_ITC_IGNORED     -- if ITC from TestReport is not recognized
   //!         DIA_E_INVALID_POINTER -- if TestReport is a nullptr
   //!         else                  -- result of manageEventReport(...)
   virtual tDiaResult processTestReport( std::shared_ptr<const TestReport> const& f_spReport );

   //! Get number of EventRecords stored within this EventMemory object.
   //!
   //! \return number of EventRecords
   size_t getNumOfEventRecords() const
   {
      return m_EventRecords.size();
   }

   //! Get number of changed EventRecords stored within this EventMemory object.
   //!
   //! \return number of changed EventRecords
   size_t getNumOfChangedRecords() const
   {
      return m_ChangedRecords.size();
   }

   //! reset the buffer for changed records
   void resetChangedRecords()
   {
      m_ChangedRecords.clear();
   }

   //--- overriding IPersistentObject methods
   //! load event memory content
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! save event memory content to the given byte vector
   void save( std::vector<uint8_t>& f_db ) override;

   //! mark the event memory as dirty if updates were made but not yet stored to NVM
   void setEventMemoryToDirty()
   {
      m_IsDirty = true;
   }

   //! mark the event memory as clean when all clients were updated
   void resetEventMemoryToNonDirty()
   {
      m_IsDirty = false;
   }

   //! the dirty flag indicates that the event memory need to be stored to NVM
   bool isDirty() const
   {
      return m_IsDirty;
   }

protected:
   //! Add EventRecords to this EventMemory object.
   tDiaResult addEventRecords();

   //! Stores the DTC control type,
   //! When mControlType is set to Off, then the DTC updates are ignored
   //! The control type is set to ON by default
   uint8_t m_ControlType { DTC_CONTROL_ON };

   std::unique_ptr<EventMemoryConfiguration> m_pConfig;           //!< Config for EventMemory
   uint16_t                                  m_ID;                //!< EventMemory ID -- mpConfig->getUdsMemoryID()
   std::vector<std::shared_ptr<EventRecord>> m_EventRecords;      //!< holds the list of Event Records
   std::vector<std::shared_ptr<EventRecord>> m_ChangedRecords;    //!< holds the list of records with changed Status bits
   std::mutex                                m_Mutex;             //!< synchronization object used to synchronize concurrent access to m_ChangedRecords

public:

   //! Execute for all stored records --> EventRecord::operationCycleStart ( ).
   //! \note This function should only be called from EventMemoryManager (EventMemoryManager will set this EventMemory to dirty after calling this function).
   //!
   //! \return -- makes no sense, since methods called by this function do not have a return value
   //! \TODO: check return code -- add to called functions or remove?
   tDiaResult processOperationCycleStart();

   //! Execute for all stored records --> EventRecord::operationCycleEnd ( ).
   //! \note This function should only be called from EventMemoryManager (EventMemoryManager will set this EventMemory to dirty after calling this function).
   //!
   //! \return -- makes no sense, since methods called by this function do not have a return value
   //! \TODO: check return code -- add to called functions or remove?
   tDiaResult processOperationCycleEnd( UID f_uid );


   //! Sets the value of the ControlSetting of the DTC based on the UDS service subfunction.
   //! Will set the ControlDTC flag for all EventReports of this EventMemory and inform all Listener.
   //! When ControlDTCSetting is set to Off, then the DTC updates are ignored
   //!
   //! \param[in] controlType -- This is the subfunction obtained from UDS service eg. DTC_CONTROL_ON (for ON), DTC_CONTROL_OFF (for OFF)
   //!
   //! \return tDiaResult
   //!
   virtual tDiaResult setControlDTC( const uint8_t f_ControlType );

   //! Process a get FDC by using DTC
   //!
   //! \param[in] DTC -- The DTC for which the Fault detection Counter is requested
   //!
   //! \return -- tDiaResult DIA_SUCCESS if atleast one function provides FDC
   tDiaResult processGetFDCByDTC( DTC const f_DTC, int8_t& f_FDC );

   //! Process a get FDC by using ITC
   //!
   //! \param[in] ITC -- The ITC for which the Fault detection Counter is requested
   //!
   //! \return -- tDiaResult DIA_SUCCESS if atleast one function provides FDC
   tDiaResult processGetFDCByITC( ITC const f_ITC, int8_t& f_FDC );

   //! \Process get number of DTC by status mask
   //!
   //! A DTCs status matches the DTCStatusMask if any one of the DTCs actual status bits is
   //! set to "1" and the corresponding status bit in the DTCStatusMask is also set to "1" (i.e., if the DTCStatusMask is bit-wise
   //! logically ANDed with the DTCs actual status and the result is non-zero, then a match has occurred).
   //! in the ISO 14229-1 chapter 11.3.2.3
   //!
   //! \param[in] f_StatusMask
   //! \param[out] f_NumberOfDTC
   //! \return tDiaResult
   tDiaResult processGetNumberOfDTCByStatusMask( uint8_t const f_StatusMask, uint32_t& f_NumberOfDTC );


   //! Read status of EventRecords defined by a given Status Mask
   //!
   //! \param[in] f_StatusMask -- Status Mask which is used to select EventRecords
   //!
   //! \return DIA_SUCCESS if works correct otherwise, DIA_FAILED.
   tDiaResult readByStatusMask( const uint8_t f_StatusMask, std::list<ReadResult>& f_ResultList );

   //! Read status of all EventRecords
   //!
   //! \param[out] f_resultList -- List of supported DTC and status
   //!
   //! \return DIA_SUCCESS if works correct otherwise, DIA_FAILED.
   tDiaResult readSupportedDTC( std::list<ReadResult>& f_resultList );

   //! Read snapshot identification and fill it into f_SnapShotIdList
   //!
   //! \param[out] f_SnapShotIdList -- List of data consisting of DID and snapshot number
   //!
   //! \return DIA_SUCCESS if data could be read correctly (or if there is not data). Otherwise return DIA_FAILED.
   tDiaResult processGetSnapShotIdList( std::list<IErrorLogSnapshotIdResult>& f_SnapShotIdList );

   //! Get SnapshotData record for a given DTC and RecordNumber
   //!
   //! \param[in] f_DTC                            -- DTC of requested Snapshot
   //! \param[in] f_RecordNumber                   -- Record number of requested Snapshot = 0xFF means all records
   //! \param[out] f_OutSnapshotDataRecordVector   -- output SnapshotData vector
   //!
   //! \return DIA_SUCCESS       -- if we found for a requested DTC the requested SnapshotData record number.
   //!         DIA_E_ITC_IGNORED -- if we have not this DTC inside this EventMemory
   //!         DIA_E_NOT_FOUND   -- if SnapshotData record number cannot be found for requested DTC
   tDiaResult getSnapshotData( DTC const f_DTC, uint8_t const f_RecordNumber, std::vector<std::shared_ptr<SnapshotDataRecord>>& f_OutSnapshotDataRecordVector ) const;

   //! Get ExtendedData record for a given DTC and RecordNumber
   //!
   //! \param[in] f_DTC                            -- DTC of requested ExtData
   //! \param[in] f_RecordNumber                   -- Record number of requested ExtData = 0xFF means all records
   //! \param[out] f_OutExtDataRecordVector        -- output SnapshotData vector
   //!
   //! \return DIA_SUCCESS       -- if we found for a requested DTC the requested ExtData record number.
   //!         DIA_E_ITC_IGNORED -- if we have not this DTC inside this EventMemory
   //!         DIA_E_NOT_FOUND   -- if ExtData record number cannot be found for requested DTC
   tDiaResult getExtendedData( DTC const f_DTC, uint8_t const f_RecordNumber, std::vector<std::shared_ptr<ExtendedDataRecord>>& f_OutExtDataRecordVector ) const;

   //! Get status for a given DTC
   //!
   //! \param[in] f_RequestedDTC     -- DTC you want to get the status of
   //! \param[out] f_OutMaskedStatus -- Status of requested DTC (depending on availability mask)
   //!
   //! \return DIA_SUCCESS if we found requested DTC, otherwise DIA_E_ITC_IGNORED.
   tDiaResult getStatusByDTC( DTC const f_RequestedDTC, uint8_t& f_OutMaskedStatus );

   //! Get status for a given ITC
   //!
   //! \param[in] f_RequestedITC     -- ITC you want to get the status of
   //! \param[out] f_OutMaskedStatus -- Status of requested ITC (depending on availability mask)
   //!
   //! \return DIA_SUCCESS if we found requested ITC, otherwise DIA_E_ITC_IGNORED.
   tDiaResult getStatusByITC( ITC const f_RequestedITC, uint8_t& f_OutMaskedStatus );


   // overridables
   //! Mark given EventRecord as prefailed (not yet qualified)
   //!
   //! \param[in] f_spRecord -- EventRecord which shall be marked as prefailed
   virtual void setPrefailed( std::shared_ptr<EventRecord> const& f_spRecord );

   //! Mark given EventRecord as failed
   //!
   //! \param[in] f_spRecord -- EventRecord which shall be marked as failed
   virtual void setFailed( std::shared_ptr<EventRecord> const& f_spRecord );

   //! Mark given EventRecord as prepassed (not yet qualified)
   //!
   //! \param[in] f_spRecord -- EventRecord which shall be marked as prepassed
   virtual void setPrepassed( std::shared_ptr<EventRecord> const& f_spRecord );

   //! Mark given EventRecord as passed
   //!
   //! \param[in] f_spRecord -- EventRecord which shall be marked as passed
   virtual void setPassed( std::shared_ptr<EventRecord> const& f_spRecord );


   //! Will clear EventReports of this EventMemory depending on f_dtcMask
   //!  - DIAGLOG_CLEAR_ALL_DTC  --> clearAll ( )
   //!  - OTHERWISE              --> clearByMask (f_dtcMask)
   //!
   //! \startuml
   //!   !include dia_coreplugin_dem_base/docs/model/sequence_event_memory_clear.plantuml!0
   //! \enduml
   //!
   //! \param[in] f_dtcMask -- DTC Mask, used to identify Records to clear
   //!
   //! \return
   virtual tDiaResult clear( const uint32_t f_dtcMask );

   //   tReportArrayIt deleteRecordByIter(tReportArrayIt iter);

   virtual void resetTestFailed( std::shared_ptr<EventRecord> const& f_spRecord );

   //! saves the event records with changed status bits
   //!\param[in] ptr to EventRecords that have changed status bits
   void saveChangedEventRecords( std::shared_ptr<EventRecord> const& f_spEventRecord );

   //! Checks if event memory is dirty and notifies the observers with list of changed EventRecords
   void checkAndNotifyStatusChange();

protected:
   //! Clear all EventRecords of this EventMemory and inform Listener
   //!
   //! \return
   tDiaResult clearAll();

   //! Clear requested for all EventReports of this EventMemory matching status mask and inform Listener
   //!
   //! \param[in] f_dtcMask -- DTC Mask, used to identify Records to clear
   //! \param[out] f_clearedRecordsVev -- Output vector with all cleared Records
   //!
   //! \return
   tDiaResult clearByMask( uint32_t const f_dtcMask, std::vector<std::shared_ptr<const EventRecord>>& f_spClearedRecordsVev );

   //!
   //! \param[in,out] f_spRecord --
   //! \param[in] f_spReport     --
   //!
   //! \return tDiaResult
   //!
   tDiaResult manageEventReport( std::shared_ptr<EventRecord> f_spRecord, std::shared_ptr<const TestReport> const& f_spReport );

   //! Empty the vector containing records- Used for Unit testing only
   //!
   //! \return tDiaResult
   //!
   tDiaResult emptyRecordsVector();

private:
   //! this flag indicated that the event memory contains updated not yet stored to NVM
   bool m_IsDirty { false };

   //! the way how snapshot data/freeze frames are collected can be exchanged. the concrete strategy will know how to collect the data
   std::shared_ptr<SnapshotDataCollectionStrategy> m_SnapshotDataCollector;
};

}

}

#endif // DIA_PLUGIN_DEM_DEM_EVENT_MEMORY_H_INCLUDED
