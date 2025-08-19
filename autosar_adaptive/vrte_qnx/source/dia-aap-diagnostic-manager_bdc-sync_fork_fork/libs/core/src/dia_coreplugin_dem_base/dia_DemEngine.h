/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2016-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_ENGINE_H_INCLUDED
#define DIA_PLUGIN_DEM_ENGINE_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_Queue.h>
#include <dia_ITimerListener.h>

#include <dia_DemEngineManager.h>
#include <dia_ObjectWithUID.h>
#include <dia_IDem.h>
#include <dia_DemTypes.h>

#include "dia_IDemOperationCycleListener.h"
#include "dia_DemOperationCycleManager.h"
#include "dia_DemOperationCycle.h"

// 3rd library headers

// C++ standard library
#include <memory>
#include <vector>


namespace dia {

namespace dem {

class DemEngineManager;

class DemEngine
   :    public IDem,
        public ukernel::ObjectWithUID
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( DemEngine );

public:
   //! deprecated class constructor kept for backward compatibility
   DemEngine( std::string const& f_name, DemEngineManager* f_demEngineMgr_p );

   //! class constructor
   DemEngine( char const* f_name, DemEngineManager* f_demEngineMgr_p );

   //! class destructor
   ~DemEngine() override;

   //! we use a two level construction process
   virtual tDiaResult setup();

   tDiaResult shutdown() const;

   virtual tDiaResult tearDown();

   //! Method used to shutdown DEM. This method will send message EV_DEM_SHUTDOWN to the Queue.
   //!
   //! \return tDiaResult
   tDiaResult stopControl();

   // implementation of IDem interface methods
   tDiaResult finalize() override;

   //! report the test result for the given ITC
   tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> f_report_sp ) override;

   //! Add request into queue: Clear DTCs and persist
   //!
   //! \param[in] f_memIds       -- vector of IDs of the Memory
   //! \param[in] f_groupOfDtc   -- DTC used for clearing
   tDiaResult clearDTC( std::vector<uint16_t> const& f_memIds, uint32_t const f_groupOfDtc ) override;

   //! Add request into queue: Get current status by a specific DTC
   tDiaResult postGetStatusByDtc( uint16_t const f_memId, uint32_t const f_dtc ) override;

   //! Add request into queue: Get current status by a specific ITC
   tDiaResult postGetStatusByItc( uint16_t const f_memId, uint32_t const f_itc ) override;

   //! Add request into queue: Get current status by a specific status mask
   tDiaResult postReadDtcByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask ) override;

   //! Add request into queue: Get number of DTC by a specific status mask
   tDiaResult postReadNoOfDtcByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask ) override;

   //! Add request into queue: Get a list of supported DTCs
   tDiaResult postReadSupportedDtc( uint16_t const f_memId ) override;

   //! Add request into queue: Get a list of all prefailed DTCs
   tDiaResult postReadDTCFaultDetectionCounter( uint16_t const f_memId ) override;

   //! Add request into queue: Change DTC settings
   tDiaResult postControlDtcSetting( uint8_t f_controlType, std::vector<uint32_t> f_vecOptionRecords ) override;

   //! Add request into queue: Get current Fault detection counter of an event by a specific DTC
   tDiaResult postGetFdcByDtc( uint32_t f_dtc ) override;

   //! Add request into queue: Get current Fault detection counter of an event by a specific ITC
   tDiaResult postGetFdcByItc( uint32_t f_itc ) override;

   //! Add request into queue: Get SnapShotData by DTC Record number
   //! \param[in] f_memId                   -- Memory ID
   //! \param[in] f_dtcMaskRecord           -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_dtcSnapshotRecordNumber -- Record number of the SnapShotData
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult postGetSnapShotDataByDtcNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber ) override;

   //! Add request into queue: Get SnapShotIdentification by f_memId
   //! \param[in] f_memId -- Memory ID
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult postGetSnapShotIdentification( uint16_t const f_memId ) override;

   //! Add request into queue: Get all Extended Data records by DTC Record number
   //!
   //! \param[in] f_memId               -- Memory ID
   //! \param[in] f_dtcMaskRecord       -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber -- Record number of the Extended Data
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult postGetExtendedDataByDtcNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber ) override;

protected:
   //! deprecated class constructor
   DemEngine() = delete;

   tDiaResult executeSystemCommand( std::string const& f_cmdString );

   //! Add an Event (generic Event from uCore) to DEM queue. Will be executed by the DEM worker thread.
   //!
   //! \param[in] f_msg_sp -- Event that shall be added to Queue
   //!
   tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_msg_sp ) override;
   tDiaResult postEvent( std::vector<std::shared_ptr<ukernel::Event>> f_eventRepo ) override;

   void handleFinalize();
   void handleClearDTC( std::vector<uint16_t> const f_memIds, uint32_t const f_groupOfDtc );
   void handleReadDTCbyStatusMask( uint16_t const f_memId, uint8_t const f_statusMask );
   void handleReadSupportedDTC( uint16_t const f_memId );
   void handleControlDTCSetting( uint8_t f_controlType );
   void handleReportTestResult( std::shared_ptr<dem::TestReport> f_report_sp );

   //! method to handle get status by DTC
   void handleGetStatusByDTC( uint16_t const f_memId, uint32_t const f_dtc );

   //! method to handle get status by ITC
   void handleGetStatusByITC( uint16_t const f_memId, uint32_t const f_itc );

   //! method to handle the getFDC using DTC
   //! Will return fault detection counter
   void handleGetFDCByDTC( uint32_t const f_dtc );

   //! method to handle the getFDC using ITC
   //! Will return fault detection counter
   void handleGetFDCByITC( uint32_t const f_itc );

   //! method to handle the getNumberOfDTCbyStatusMask
   void handleGetNumberOfDTCByStatusMask( uint16_t const f_memId, uint8_t const f_statusMask );

   //! method to handle the postGetSnapShotDataByDtcNumber
   //! \param[in] f_memId                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_dtcSnapshotRecordNumber          -- Record number of the SnapShotData
   void handleGetSnapShotDataByDTCNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber );

   //! method to handle the postGetSnapShotIdentification
   //! \param[in] f_memId                            -- Memory ID
   void handleGetSnapShotIdentification( uint16_t const f_memId );

   //! method to handle the postGetExtendedDataByDtcNumber
   //! \param[in] f_memId                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber              -- Record number of the Extended Data
   void handleGetExtendedDataByDTCNumber( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber );

   //! method to handle the postReadDTCFaultDetectionCounter
   //! \param[in] f_memId                            -- Memory ID
   void handleReadDTCFaultDetectionCounter( uint16_t const f_memId );

   //! Add request into queue: Persisting of a given set of EventMemory
   //!
   //! \param[in] f_memIds -- group of EventMemory id's for which will perform a persistency call
   virtual tDiaResult schedulePersistEventMemory( std::vector<uint16_t> const f_memIds );

   //! Perform persistency call for all given EventMemory
   //!
   //! \param[in] f_memIds -- group of EventMemory id's for which will perform a persistency call
   void processPersistEventMemory( std::vector<uint16_t> const f_memIds );

protected:

   bool              m_isRunning { false }; //!< flag used to indicate that the run-in is running
   DemEngineManager* m_engineManager_p;     //!< DemEngine Manager to enable access to its message queue
};

// factory class for DemEngine
class DemEngineFactory
{
public:
   virtual ~DemEngineFactory() = default;

   virtual DemEngine* create( std::string const& f_name, DemEngineManager* f_demEngineMgr_p )
   {
      return new DemEngine( f_name, f_demEngineMgr_p );
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_ENGINE_H_INCLUDED
