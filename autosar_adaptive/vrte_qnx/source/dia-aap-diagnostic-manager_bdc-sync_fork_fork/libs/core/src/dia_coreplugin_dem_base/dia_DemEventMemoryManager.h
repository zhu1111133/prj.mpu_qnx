/*!
 * \file
 *
 * \brief      Handler of the EventMemories
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED

// C++ standard library headers
#include <map>
#include <memory> // for shared pointer

// project headers
#include <dia_core.h>
#include "dia_DemTypes.h"
#include <dia_Manager.h>
#include <dia_DemEventMemory.h>
#include <dia_DemTestReport.h>
#include <dia_DemExtendedDataRecord.h>
#include <dia_ConfigurationItem.h>


#include <dia_GeneralDemInformationHandler.h>

namespace dia {

struct IErrorLogSnapshotIdResult;

namespace dem {

//! Handler of the EventMemories
//! - add EventMemory (\TODO remove EventMemory)
//! - process system Events
//! - handle Operation Cycle Start / End
//!
//! \startuml
//!   !include dia_coreplugin_dem_base/docs/model/sequence_event_memory_manager.plantuml!0
//! \enduml
//!
class EventMemoryManager
   : public ukernel::Manager<EventMemory, UID>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( EventMemoryManager );

public:
   //! Add EventMemory to MemoryManager mapping pool EventMemoryManager::mEventMemoryIdMapping. Will call setup for added EventMemory.
   //!
   //! \param[in] f_pEventMemory -- Pointer to event memory (will be added to mEventMemoryIdMapping)
   //!
   //! \return tDiaResult
   tDiaResult addEventMemory( std::shared_ptr<dem::EventMemory> const f_pEventMemory );

   //! Read Configuration for EventMemory's from our ukernel::ConfigurationManager
   //! See DEM user documentation for Configuration Parameter description.
   //!
   //! \param[in] f_ConfigPath -- Path to the <b>DEM</b> Root configuration node ("my", "path", "to", "DEM")
   //!
   tDiaResult readConfig( std::vector<std::string> const& f_ConfigPath );

   //! Read Configuration for event record debounce strategy and put the result into f_debounceStrategy
   //!
   //! \param[in] f_eventRecordDataDebounceStrategy -- debounce strategy configuration node to read from
   //! \param[out] f_debounceStrategy -- debounce strategy information which will be filled within the function
   //!
   tDiaResult readDebounceStrategy( std::shared_ptr<ukernel::ConfigurationItem const> const f_eventRecordDataDebounceStrategy, std::shared_ptr<DebounceStrategy> f_debounceStrategy );

   //! Load general information file of the DEM.
   //! Method needs to be called before we add Events to the Memory! If readConfig method is not used, this must
   //! be done by the user.
   //!
   //! \return DIA_SUCCESS if we could clear successfully
   tDiaResult readDemInfoFile();

   //! Will persist Data
   tDiaResult close();

   //! Will persist Data
   //!
   //! \return tDiaResult
   tDiaResult persistDataByUID( UID const f_UID );

   //! Will persist Data
   //!
   //! the default value of 0xFF means: persist all
   //! \return tDiaResult
   tDiaResult persistDataByMemoryId( uint16_t const f_MemoryId = DEM_MEMORY_SELECT_ALL );

   //! Query for a certain EventMemory using EventMemory ID
   //!
   //! \param[in]  f_EventMemoryID -- ID for EventMemory
   //! \param[out] f_rpEventMemory -- EventMemory for given ID
   //!
   //! \return tDiaResult -- SUCCESS if we found EventMemory, otherwise DIA_E_NOT_FOUND
   tDiaResult queryEventMemoryByEventMemoryId( uint16_t const f_EventMemoryID, std::shared_ptr<EventMemory>& f_rpEventMemory );

   //! Handle system event change.
   //!
   //! \param[in] f_State -- use for state switch
   //!
   //! \return tDiaResult -- result of switch call
   tDiaResult processSystemEvent( DiaglogSystemState const f_State );

   //! This function will execute EventMemory::onOperationCycleStart ( ) for each managed EventMemory and additionally will mark EventMemory as dirty.
   //!
   //! \return tDiaResult -- DIA_FAILED if at least one call failed
   tDiaResult processOperationCycleStart();

   //! This function will execute EventMemory::onOperationCycleEnd ( ) for each managed EventMemory and additionally will mark EventMemory as dirty.
   //!
   //! \return tDiaResult, DIA_FAILED if at least one call failed
   tDiaResult processOperationCycleEnd( UID f_uid );

   //! Clear Memory identified by f_memID for DTC defined by f_dtcMask
   //!
   //! \param[in] f_MemID -- memory ID used to identify memory (EventMemoryManager::mEventMemoryIdMapping)
   //! \param[in] f_dtcMask
   //!
   //! \return tDiaResult -- DIA_E_NOT_FOUND if memory identified via f_memID is not available, otherwise return code of clear call
   tDiaResult processClearRequest( uint16_t const f_MemID, uint32_t const f_dtcMask );

   //! This function sets the value of the ControlSetting of the DTC for every memory ID.
   //! When ControlDTCSetting is set to Off, then the DTC updates are ignored
   //!
   //! \param[in] f_ControlType, This s the subfunction obtained from UDS service eg ON, OFF
   //!
   //! \return tDiaResult
   tDiaResult processControlDTCSettingRequest( uint8_t const f_ControlType );

   //! This function process the get request of the status by DTC
   //! \param[in] f_MemId -Memory ID of the DTC
   //! \param[in] f_DTC- requested DTC
   //! \param[out] f_ResultStatus
   //! \return tDiaResult
   tDiaResult processGetStatusByDTC( uint16_t const f_MemID, DTC const f_DTC, uint8_t& f_ResultStatus ) const;

   //! This function process the get request of the status by ITC
   //! \param[in] f_MemId -Memory ID of the ITC
   //! \param[in] f_ITC- requested ITC
   //! \param[out] f_ResultStatus
   //! \return tDiaResult
   tDiaResult processGetStatusByITC( uint16_t const f_MemID, ITC const f_ITC, uint8_t& f_ResultStatus ) const;

   //! This function processes the get request for the complete memory specified by f_MemID
   //! \param[in]  f_MemId          - Memory ID to get information from
   //! \param[out] f_SnapshotIdList - List of DTCs and DTCSnapshotRecordNumber
   //! \return tDiaResult
   tDiaResult processSnapShotIdentification( uint16_t const f_MemID, std::list<IErrorLogSnapshotIdResult>& f_SnapShotIdList ) const;

   //! \brief
   //! \param[in] f_MemID
   //! \param[in] f_StatusMask
   //! \param[out] f_ResultList
   //! \return tDiaResult
   //!
   tDiaResult processReadRequest( uint16_t const f_MemID, uint8_t const f_StatusMask,
                                  std::list<ReadResult>& f_ResultList ) const; //, uint8_t&                       u8StatusAvailabilityMask,

   //                             tReadReportListArray&      roReadResult,
   //                             uint8_t const                  u8MemoryId,
   //                             uint8_t const&                 u8StatusMask,
   //                             uint32_t const&                u32ITCMask,
   //                             vdl_teDiaglogOptions const&  eOption);

   //! \brief
   //! \param[in] f_memId
   //! \param[out] f_resultList
   //! \return tDiaResult
   //!
   tDiaResult processReadSupportedDTCRequest( uint16_t const f_memId, std::list<ReadResult>& f_resultList );

   //! This function processes the request to read the list of all prefailed DTCs
   //!
   //! \param[in] f_memId       -- id used to identify the memory
   //! \param[out] f_resultList -- list of all prefailed DTCs and their FDC
   //!
   //! \return -- tDiaResult
   tDiaResult processReadDTCFaultDetectionCounter( uint16_t const f_memId, std::list<ReadResult>& f_resultList );

   //! Process a new Test Report
   //!
   //! \param[in] pReport -- Report which will be processed
   //!
   //! \return -- tDiaResult, DIA_FAILED if at least one call failed
   tDiaResult processTestReport( std::shared_ptr<TestReport const> const& f_report_sp );

   //! Process a get FDC by using DTC
   //!
   //! \param[in] DTC -- The DTC for which the Fault detection Counter is requested
   //!
   //! \return -- tDiaResult DIA_SUCCESS if atleast one function provides FDC
   virtual tDiaResult processGetFDCByDTC( DTC const f_DTC, int8_t& f_FDC ) const;

   //! Process a get FDC by using ITC
   //!
   //! \param[in] ITC -- The ITC for which the Fault detection Counter is requested
   //!
   //! \return -- tDiaResult DIA_SUCCESS if atleast one function provides FDC
   virtual tDiaResult processGetFDCByITC( ITC const f_ITC, int8_t& f_FDC ) const;

   //! Read the clearDTCLimitation value
   //!
   //! \return -- bool, true: if config is ClearAllDtcs and false: if config is allSupportedDTCs
   virtual tDiaResult readClearDTCLimitation();

   //! \Process get number of DTC by status mask
   //! \param[in] f_MemID
   //! \param[in] f_StatusMask
   //! \param[out] f_NumberOfDTC
   //! \return tDiaResult
   virtual tDiaResult processGetNumberOfDTCByStatusMask( uint16_t const f_MemID, uint8_t const f_StatusMask, uint32_t& f_NumberOfDTC ) const;

   //! \Process get snapshot data by DTC that is obtained from UDS service
   //! \param[in] f_MemID
   //! \param[in] f_DTCMaskRecord
   //! \param[in] f_DTCSnapshotRecordNumber - 0XFF means all records
   //! \param[out] f_SnapShotDataVector
   //! \return tDiaResult
   virtual tDiaResult processGetSnapShotDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCSnapshotRecordNumber, std::vector<std::shared_ptr<SnapshotDataRecord>>& f_SnapShotDataVector ) const;

   //! Process get all Extended Data records by DTC Record number
   //! \param[in] f_MemID                            -- Memory ID
   //! \param[in] f_DTCMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber              -- Record number of the Extended Data - 0XFF means all records
   //! \param[out] f_ExtendedDataVector
   //! \return tDiaResult
   virtual tDiaResult processGetExtDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_ExtDataRecordNumber, std::vector<std::shared_ptr<ExtendedDataRecord>>& f_ExtDataVector ) const;

   virtual size_t getNumberOfEventMemories() const
   {
      return getNumberOfPlugins();
   }

   //! Get the DTC Status Availability Mask that is obtained from the config
   //! \param[in] f_MemID                   -- Memory ID
   //!
   //! \return DTCStatusAvailabilityMask
   uint8_t getDTCStatusAvailabilityMask( uint16_t const f_MemID ) const;

   //! This function sets m_ClearDTCLimitation to the given parameter. This function is only needed for unit testing
   void setClearDTCLimitation( bool const param )
   {
      DIA_TR_INF( "Set clear DTC limitation to %s", std::to_string( param ) );
      m_ClearDTCLimitation = param;
   }

private:

   //! This method will clean up all Manager related stuff (call shutdown for each Plugin and remove Plugin from Repo)
   //!
   //! \return
   tDiaResult tearDown();

protected:
   EventMemoryManager();

   ~EventMemoryManager() override;

protected:
   std::map<uint16_t, UID> mEventMemoryIdMapping; //!< Mapping between EventMemory ID and UID

private:
   //! \TODO: Clarify the default value for clearLimitation, if the configuration is not available.
   bool                                          m_ClearDTCLimitation { true };
   std::shared_ptr<GeneralDemInformationHandler> m_GeneralFileHandler { nullptr };
};

EventMemoryManager* getInstanceOfEventMemoryManager();
void releaseInstanceOfEventMemoryManager();

using t_EventMemoryManagerFP = EventMemoryManager * ( * ) ();
using t_voidFP               = void ( * ) ();

extern t_EventMemoryManagerFP getInstanceOfEventMemoryManagerFP;
extern t_voidFP               releaseInstanceOfEventMemoryManagerFP;

void setEventMemoryManagerFunctionPointers( t_EventMemoryManagerFP getInstanceOfEventMemoryManager, t_voidFP releaseInstanceOfEventMemoryManager );

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED
