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
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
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
#include <dia_dem_types.h>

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

   //! Method used to shutdown DEM. This method will send Mesage EV_DEM_SHUTDOWN to the Queue.
   //!
   //! \return tDiaResult
   tDiaResult stopControl();

   // implementation of IDem interface methods
   tDiaResult finalize() override;

   //! report the test result for the given ITC
   tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> f_report_sp ) override;

   //! clear DTCs
   //!
   //! \param[in] f_memIDs       -- vector of IDs of the Memory
   //! \param[in] f_groupOfDTC   -- DTC used for clearing
   tDiaResult clearDTC( std::vector<uint16_t> const& f_memIDs, uint32_t const f_groupOfDTC ) override;

   //! get current status by a specific DTC
   tDiaResult getStatusByDTC( uint16_t const f_memID, uint32_t const f_dtc ) override;

   //! get current status by a specific ITC
   tDiaResult getStatusByITC( uint16_t const f_memID, uint32_t const f_itc ) override;

   //! get current status by a specific status mask
   tDiaResult getDTCbyStatusMask( uint16_t const f_memID, uint8_t const f_statusMask ) override;

   //! get number of DTC by a specific status mask
   tDiaResult getNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask ) override;

   //! get a list of supported DTCs
   tDiaResult getSupportedDTC( uint16_t const f_memId ) override;

   //! change DTC settings
   tDiaResult controlDTCSetting( uint8_t f_controlType, std::vector<uint32_t> f_vecOptionRecords ) override;

   //! get current Debouncing status of an event by a specific DTC
   tDiaResult getFDCByDTC( uint32_t f_dtc ) override;

   //! get current Debouncing status of an event by a specific ITC
   tDiaResult getFDCByITC( uint32_t f_itc ) override;

   //! get SnapShotData by DTC Record number
   //! \param[in] f_memID                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_dtcSnapshotRecordNumber          -- Record number of the SnapShotData
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult getSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber ) override;

   //! get SnapShotIdentification by f_memID
   //! \param[in] f_memID                            -- Memory ID
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult getSnapShotIdentification( uint16_t const f_memID ) override;

   //! get all Extended Data records by DTC Record number
   //! \param[in] f_memID                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber              -- Record number of the Extended Data
   //! \return DIA_SUCCESS when Function is posted successfully
   tDiaResult getExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber ) override;

   //! Add an Event (generic Event from uCore) to DEM queue. Will be executed by the DEM worker thread.
   //!
   //! \param[in] f_msg_sp -- Event that shall be added to Queue
   //!
   //! \todo rename to postEvent because we dont push a message to the queue
   tDiaResult postMessage( std::shared_ptr<ukernel::Event> f_msg_sp ) override;

   //const
   //virtual const EngineConfiguration& getConfiguration() const;

protected:
   //! deprecated class constructor
   DemEngine() = delete;

   tDiaResult executeSystemCommand( std::string const& f_cmdString );

   void handleFinalize();
   void handleClearDTC( std::vector<uint16_t> const f_memIDs, uint32_t const f_groupOfDTC );
   void handleReadDTCbyStatusMask( uint16_t const f_memID, uint8_t const f_statusMask );
   void handleReadSupportedDTC( uint16_t const f_memId );
   void handleControlDTCSetting( uint8_t f_controlType );
   void handleReportTestResult( std::shared_ptr<dem::TestReport> f_report_sp );

   //! method to handle get status by DTC
   void handleGetStatusByDTC( uint16_t const f_memID, uint32_t const f_dtc );

   //! method to handle get status by ITC
   void handleGetStatusByITC( uint16_t const f_memID, uint32_t const f_itc );

   //! method to handle the getFDC using DTC
   void handleGetFDCByDTC( uint32_t const f_dtc );

   //! method to handle the getFDC using ITC
   void handleGetFDCByITC( uint32_t const f_itc );

   //! method to handle the getNumberOfDTCbyStatusMask
   void handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask );

   //! method to handle the getSnapShotDataByDTCNumber
   //! \param[in] f_memID                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_dtcSnapshotRecordNumber          -- Record number of the SnapShotData
   //! \return void
   void handleGetSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber );

   //! method to handle the getSnapShotIdentification
   //! \param[in] f_memID                            -- Memory ID
   //! \return void
   void handleGetSnapShotIdentification( uint16_t const f_memID );

   //! method to handle the getExtendedDataByDTCNumber
   //! \param[in] f_memID                            -- Memory ID
   //! \param[in] f_dtcMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber              -- Record number of the Extended Data
   //! \return DIA_SUCCESS when Function is posted successfully
   void handleGetExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber );

protected:

   bool m_isRunning { false };      //!< flag used to indicate that the run-in is running

   //! DemEngine Manager to enable access to its message queue
   DemEngineManager* m_engineManager_p;

   tDiaResult m_errorCode { DIA_E_NO_ERROR };
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_ENGINE_H_INCLUDED
