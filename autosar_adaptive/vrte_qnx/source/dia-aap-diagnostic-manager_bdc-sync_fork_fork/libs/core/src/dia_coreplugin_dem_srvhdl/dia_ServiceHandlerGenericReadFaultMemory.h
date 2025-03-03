/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_IDemListener.h>
#include <list>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericReadFaultMemory
   : public engine::ServiceHandlerUDSWithSPR,
     public IDemListenerImpl
{
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerGenericReadFaultMemory );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericReadFaultMemory );

public:
   //! class constructor
   explicit ServiceHandlerGenericReadFaultMemory( const uint8_t u8DID );

   //! class destructor
   ~ServiceHandlerGenericReadFaultMemory() override;

   /**
    * \brief   handle the received request
    *
    *          Function recieves the message via the oDiagMsgBuffer and send it to the SA.
    *          A generic fault memory message function sends the message to the correct
    *          subfunction.
    *
    * \param[in]  void*     -
    * \param[in]  void*     -
    */
   void vProcessRequest( const std::vector<tArgsType>& f_vecArgs ) override;

   void vOnReadDTCbyStatusMaskResult( uint16_t f_MemID, uint8_t f_DTCStatusAvailabilityMask, std::list<dem::ReadResult>& f_ResultList ) override;

   void vOnReadSupportedDTCResult( uint8_t const f_DTCStatusAvailabilityMask, std::list<dem::ReadResult>& f_ResultList ) override;

   //! returns the list of all prefailed DTCs
   void vOnReadDTCFaultDetectionCounterResult( std::list<dem::ReadResult>& f_resultList ) override;

   //! returns the number of DTC's matched with StatusMask
   void vOnGetNumberOfDTCByStatusMaskResult( uint8_t const f_DTCStatusAvailabilityMask, uint32_t const f_NumberOfDTC ) override;

   //! returns snapshot data of a given DTC
   void vOnGetSnapShotDataByDTCNumberResult( uint16_t const f_MemID, uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& f_SnapShotDataVector ) override;

   //! returns extended data of a given DTC
   void vOnGetExtDataByDTCNumberResult( uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& f_ExtDataVector ) override;

   //! detailed information on error
   //!
   //! \param[in] f_Error  -- The Error code
   void vOnError( tDiaResult const& f_Error ) override;

   void vOnTimeout() override;

   //   virtual void vOnReadNumberOfDTCByStatusMaskResult(const uint8_t u8DTCStatusAvailabilityMask, const uint32_t u32NumberOfDTC);
   //   virtual void vOnReadLastConfirmedDTCResult(const uint8_t u8DTCStatusAvailabilityMask, std::list<tdia_IErrorLogResult>& ErrorLogList);
   //   virtual void vOnDiaglogGetExtendedDataByDTC(IErrorLogExtendedDataResult const& aExtendedData);
   //   virtual void vOnDiaglogGetSnapShotDataByDTC ( const uint32_t dtc, const uint8_t status, std::list<IErrorLogSnapshotDataResult>& snapshotList);
   void vOnGetSnapShotIdentificationResult( std::list<IErrorLogSnapshotIdResult> const& snapshotList ) override;

   //! This function sends a positive response with its data in f_resultBuffer via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer );

   //! This function sends the negative response f_negativeResponseCode via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendNegativeResponseViaUDSWorker( uint8_t f_negativeResponseCode );

protected:
   uint8_t mStatusMask { 0U };
};

} // namespace dem_srvhdl

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED
