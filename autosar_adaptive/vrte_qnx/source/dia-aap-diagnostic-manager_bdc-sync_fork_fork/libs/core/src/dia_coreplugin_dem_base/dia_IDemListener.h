/*!
 * \file
 *
 * \brief      Definition of the listener interface to the ErrorLog
 *
 * \details    The listener-class covers methods with requested diagnosis responses from SAFeature to service handler.
 *             The reception and processing on service handler side is not verified with a return value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2017-2023 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_IDEM_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_IDEM_LISTENER_H_INCLUDED
// C++ standard library headers
#include <memory>

// 3rd library headers

// project headers
#include <dia_IDem.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemExtendedDataRecord.h>


namespace dia {

struct IErrorLogSnapshotIdResult;

//------------------------------------------------------------------------------

//struct DemResult
//{
//public:
//   DemResult ( void ) : mDTC{0}, mStatus{0x00} {}
//   DemResult ( const DemResult& obj ) : mDTC{obj.mDTC}, mStatus{obj.mStatus} {}
//   DemResult& operator = ( const DemResult& obj ) {
//      if ( this != &obj ) {
//         mDTC = obj.mDTC;
//         mStatus = obj.mStatus;
//      }
//      return *this;
//   }
//
//public:
//   dem::DTC mDTC;
//   uint8_t mStatus;
//};

//------------------------------------------------------------------------------

/// @brief IDemListener class
/// @version IDemListener_MAJOR_1
/// @version IDemListener_MINOR_0
class IDemListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_DEM_LISTENER )
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)

public:
   //! detailed information on error
   //! \param[in] f_Error  -- The Error code
   virtual void vOnError( tDiaResult const& f_Error ) = 0;

   //! detailed information about the list of given ITCs
//   virtual void vOnITCInfo ( const std::vector<dia_tITCInfo>& itcInfos ) = 0;
//   //! acknowledgement that the list of reported ITCs was accepted by VD_DiagLog
   virtual void vOnEventReportProcessed( tDiaResult retCode ) = 0;  //vOnTestResultAccepted ( void ) = 0;

//   virtual void vOnTestResultAccepted ( void ) = 0;
//   //! positive response on writing one or more reports
//   virtual void vOnDiaglogWriteTestResult ( void ) = 0;
//   //! negative response on writing one or more reports
//   virtual void vOnDiaglogWriteTestError ( const uint32_t errCode ) = 0;
   //! response on successfully closing down the event memory
   virtual void vOnClose( void ) = 0;

   //! response on successfully clearing DTCs
   virtual void vOnClearResult( void ) = 0;

   //! response on clearing DTCs with errors
   virtual void vOnClearError( tDiaResult errCode ) = 0;

   //! response about setting various aspects of DiagLog
   virtual void vOnControlDTCSettingResult( uint8_t controlType ) = 0;

   //! response on reading a given DTC (according status mask)
   virtual void vOnReadDTCbyStatusMaskResult( uint16_t memID, uint8_t statusMask /*uint8_t u8DTCStatusAvailabilityMask*/, std::list<dem::ReadResult>& resultList ) = 0;

   //! response on reading a given DTC
   virtual void vOnReadSupportedDTCResult( uint8_t const f_DTCStatusAvailabilityMask, std::list<dem::ReadResult>& f_resultList ) = 0;

   //! response on reading the list of all prefailed DTCs
   virtual void vOnReadDTCFaultDetectionCounterResult( std::list<dem::ReadResult>& f_resultList ) = 0;

   //! response on reading a given FDC counter using  DTC
   virtual void vOnGetFDCByDTCResult( uint32_t const f_DTC, int8_t& f_FaultDetectionCounter ) = 0;

   //! response on reading a given FDC counter using  ITC
   virtual void vOnGetFDCByITCResult( uint32_t const f_ITC, int8_t& f_FaultDetectionCounter ) = 0;

   //! returns status of a given DTC
   virtual void vOnGetStatusByDTCResult( uint16_t const f_memID, uint32_t const f_DTC, uint8_t const& f_Status ) = 0;

   //! returns status of a given ITC
   virtual void vOnGetStatusByITCResult( uint32_t const f_ITC, uint8_t const& f_Status ) = 0;

   //! returns the number of DTC's matched with StatusMask
   virtual void vOnGetNumberOfDTCByStatusMaskResult( uint8_t const f_StatusMask /*uint8_t u8DTCStatusAvailabilityMask*/, uint32_t const f_NumberOfDTC ) = 0;

   //! returns snapshot data of a given DTC
   //! \param[in] f_DTC                            -- The Requested DTC
   //! \param[in] f_Status                         -- Status of the DTC
   //! \param[in] f_SnapShotDataVector             -- The vector containing the SnapShotRecords
   //! \return void
   virtual void vOnGetSnapShotDataByDTCNumberResult( uint16_t const f_MemID, uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& f_SnapShotDataVector ) = 0;

   //! returns Ext data of a given DTC
   //! \param[in] f_DTC                            -- The Requested DTC
   //! \param[in] f_Status                         -- Status of the DTC
   //! \param[in] f_ExtDataVector                  -- The vector containing the Ext data records
   //! \return void
   virtual void vOnGetExtDataByDTCNumberResult( uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& f_ExtDataVector ) = 0;

   //   //! returns status of a given DTC's
   //   virtual void vOnReadStatusByDTCResult ( const uint8_t u8DTCStatusAvailabilityMask, std::list<tdia_IErrorLogResult>& ErrorLogList ) = 0;
   //   //! returns status of a given ITC's
   //   virtual void vOnReadStatusByITCResult ( std::list<tdia_IErrorLogResult>& ErrorLogList ) = 0;
   //   //! returns the number of DTC's matched with StatusMask
   //   virtual void vOnReadNumberOfDTCByStatusMaskResult ( const uint8_t u8DTCStatusAvailabilityMask, const uint32_t u32NumberOfDTC ) = 0;
   //   //! returns the last confirmed DTC
   //   virtual void vOnReadLastConfirmedDTCResult ( const uint8_t u8DTCStatusAvailabilityMask, std::list<tdia_IErrorLogResult>& ErrorLogList ) = 0;
   //   //! returns extended data of a given DTC's
   //   virtual void vOnDiaglogGetExtendedDataByDTC ( const IErrorLogExtendedDataResult&  ) = 0;
   //   //! returns snapshot data of a given DTC's
   //   virtual void vOnDiaglogGetSnapShotDataByDTC ( const uint32_t dtc, const uint8_t status, std::list<IErrorLogSnapshotDataResult>& SnapShotData )
   //   = 0;
   //! returns snapshot Identification
   virtual void vOnGetSnapShotIdentificationResult( std::list<IErrorLogSnapshotIdResult> const& SnapShotId ) = 0;

   //   //! returns failed DTCs
   //   virtual void vOnFailedDTCList ( std::list<uint32_t>& failedDTCs ) = 0;

protected:
   //! virtual base class destructor
   ~IDemListener() override
   {
   }
};

/**
 *
 *  \class IDemListenerImpl
 *
 */

class IDemListenerImpl
   : public IDemListener
{
public:
   //! detailed information on error
   void vOnError( tDiaResult const& /*f_Error*/ ) override
   {
   }

   //! detailed information about the list of given ITCs
//   virtual void vOnITCInfo ( const std::vector<dia_tITCInfo>& /*itcInfos*/ ) {}
//   //! acknowledgement that the list of reported ITCs was accepted by VD_DiagLog
   void vOnEventReportProcessed( tDiaResult /*retCode*/ ) override
   {
   }                                                                   //vOnTestResultAccepted ( void ) {}

//   //! positive response on writing one or more reports
//   virtual void vOnDiaglogWriteTestResult ( void ) {}
//   //! negative response on writing one or more reports
//   virtual void vOnDiaglogWriteTestError ( const uint32_t /*errCode*/ ) {}
   //! response on successfully closing down the event memory
   void vOnClose( void ) override
   {
   }

   //! response on successfully clearing DTCs
   void vOnClearResult( void ) override
   {
   }

   //! response on clearing DTCs with errors
   void vOnClearError( tDiaResult /*u32Error*/ ) override
   {
   }

   //! response about setting various aspects of DiagLog
   void vOnControlDTCSettingResult( uint8_t /*controlType*/ ) override
   {
   }

   //! response on reading a given DTC (according status mask)
   void vOnReadDTCbyStatusMaskResult( uint16_t /*memID*/, uint8_t /*statusMask*/, std::list<dem::ReadResult>& /*resultList*/ ) override
   {
   }

   //! response on reading a given DTC
   void vOnReadSupportedDTCResult( uint8_t const /*f_DTCStatusAvailabilityMask*/, std::list<dem::ReadResult>& /*f_resultList*/ ) override
   {
   }

   //! response on reading the list of all prefailed DTCs
   virtual void vOnReadDTCFaultDetectionCounterResult( std::list<dem::ReadResult>& /*f_resultList*/ ) override
   {
   }

   //! response on reading a given FDC counter using  DTC
   void vOnGetFDCByDTCResult( uint32_t const /*f_DTC*/, int8_t& /*f_FaultDetectionCounter*/ ) override
   {
   }

   //! response on reading a given FDC counter using  ITC
   void vOnGetFDCByITCResult( uint32_t const /*f_ITC*/, int8_t& /*f_FaultDetectionCounter*/ ) override
   {
   }

   //! returns status of a given DTC
   void vOnGetStatusByDTCResult( uint16_t const /*f_memID*/, uint32_t const /*f_DTC*/, uint8_t const& /*f_Status*/ ) override
   {
   }

   //! returns status of a given ITC
   void vOnGetStatusByITCResult( uint32_t const /*f_ITC*/, uint8_t const& /*f_Status*/ ) override
   {
   }

   //! returns the number of DTC's matched with StatusMask
   void vOnGetNumberOfDTCByStatusMaskResult( uint8_t const /*f_StatusMask */, uint32_t const /*f_NumberOfDTC*/ ) override
   {
   }

   //! returns snapshot data of a given DTC
   void vOnGetSnapShotDataByDTCNumberResult( uint16_t const /*f_MemID*/, uint32_t const /*f_DTC*/, uint8_t const /*f_Status*/, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& /*f_SnapShotDataVector*/ ) override
   {
   }

   //! returns Extended data of a given DTC
   void vOnGetExtDataByDTCNumberResult( uint32_t const /*f_DTC*/, uint8_t const /*f_Status*/, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& /*f_ExtDataVector*/ ) override
   {
   }

//   //! returns status of a given DTC's
//   virtual void vOnReadStatusByDTCResult ( const uint8_t /*u8DTCStatusAvailabilityMask*/, std::list<tdia_IErrorLogResult>& /*ErrorLogList*/ ) {}
//   //! returns status of a given ITC's
//   virtual void vOnReadStatusByITCResult ( std::list<tdia_IErrorLogResult>& /*ErrorLogList*/ ) {}
//   //! returns the number of DTC's matched with StatusMask
//   virtual void vOnReadNumberOfDTCByStatusMaskResult ( const uint8_t /*u8DTCStatusAvailabilityMask*/, const uint32_t /*u32NumberOfDTC*/ ) {}
//   //! returns the last confirmed DTC
//   virtual void vOnReadLastConfirmedDTCResult ( const uint8_t /*u8DTCStatusAvailabilityMask*/, std::list<tdia_IErrorLogResult>& /*ErrorLogList*/ ) {}
//   //! returns extended data of a given DTC's
//   virtual void vOnDiaglogGetExtendedDataByDTC ( const IErrorLogExtendedDataResult& /**/ ) {}
//   //! returns snapshot data of a given DTC's
//   virtual void vOnDiaglogGetSnapShotDataByDTC ( const uint32_t /*dtc*/, const uint8_t /*status*/, std::list<IErrorLogSnapshotDataResult>& /*SnapShotData*/ ) {}
   //! returns snapshot ID
   virtual void vOnGetSnapShotIdentificationResult( std::list<IErrorLogSnapshotIdResult> const& /*SnapShotId*/ ) override
   {
   }

//   //! returns failed DTCs
//   virtual void vOnFailedDTCList ( std::list<uint32_t>& /*failedDTCs*/ ) {}

protected:
   //! virtual base class destructor
   ~IDemListenerImpl() override
   {
   }
};

/**
 *
 *  \class IDemNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class IDemNotifier
   : public IDemListener,
     public ukernel::Notifier<IDemListener>
{
public:
   //! detailed information on error
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnError, tDiaResult const& )
   //! detailed information about the list of given ITCs
//   DIA_M_ADD_NOTIFIER_ONE_ARG(vOnITCInfo,const std::vector<dia_tITCInfo>&)
//   //! acknowledgement that the list of reported ITCs was accepted by VD_DiagLog
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnEventReportProcessed, tDiaResult )
//   DIA_M_ADD_NOTIFIER_NO_ARG(vOnTestResultAccepted)
//   //! positive response on writing one or more reports
//   DIA_M_ADD_NOTIFIER_NO_ARG(vOnDiaglogWriteTestResult)
//   //! negative response on writing one or more reports
//   DIA_M_ADD_NOTIFIER_ONE_ARG(vOnDiaglogWriteTestError,const uint32_t)
   //! response on successfully close down event memory
   DIA_M_ADD_NOTIFIER_NO_ARG( vOnClose )
   //! response on successfully clearing DTCs
   DIA_M_ADD_NOTIFIER_NO_ARG( vOnClearResult )
   //! response on clearing DTCs with errors
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnClearError, tDiaResult )
   //! response about setting various aspects of DiagLog
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnControlDTCSettingResult, uint8_t )
   //! response on reading a given DTC (according status mask)
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnReadDTCbyStatusMaskResult, uint16_t, uint8_t, std::list<dem::ReadResult>& )
   //! response on reading a given FDC counter using  DTC
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnGetFDCByDTCResult, uint32_t const, int8_t& )
   //! response on reading a given FDC counter using  ITC
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnGetFDCByITCResult, uint32_t const, int8_t& )
   //! returns status of a given DTC
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnGetStatusByDTCResult, uint16_t const, uint32_t const, uint8_t const& )
   //! returns status of a given ITC
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnGetStatusByITCResult, uint32_t const, uint8_t const& )
   //! returns the number of DTC's matched with StatusMask
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnGetNumberOfDTCByStatusMaskResult, uint8_t const, uint32_t const )
   //! returns snapshot data of a given DTC
   DIA_M_ADD_NOTIFIER_FOUR_ARG( vOnGetSnapShotDataByDTCNumberResult, uint16_t const, uint32_t const, uint8_t const, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& )
   //! returns extended data of a given DTC
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnGetExtDataByDTCNumberResult, uint32_t const, uint8_t const, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& )

   //   virtual void  (  statusMask /*uint8_t u8DTCStatusAvailabilityMask*/, std::list<DemResult>& resultList ) = 0;
   //   //! returns status of a given DTC's
   //   DIA_M_ADD_NOTIFIER_TWO_ARG(vOnReadStatusByDTCResult,const uint8_t,std::list<tdia_IErrorLogResult>&)
   //   //! returns status of a given ITC's
   //   DIA_M_ADD_NOTIFIER_ONE_ARG(vOnReadStatusByITCResult,std::list<tdia_IErrorLogResult>&)
   //   //! returns the number of DTC's matched with StatusMask
   //   DIA_M_ADD_NOTIFIER_TWO_ARG(vOnReadNumberOfDTCByStatusMaskResult,const uint8_t,const uint32_t)
   //! returns supported DTC List
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnReadSupportedDTCResult, uint8_t const, std::list<dem::ReadResult>& )

   //! returns the list of all prefailed DTCs
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnReadDTCFaultDetectionCounterResult, std::list<dem::ReadResult>& )

   //   //! returns the last confirmed DTC
   //   DIA_M_ADD_NOTIFIER_TWO_ARG(vOnReadLastConfirmedDTCResult,const uint8_t,std::list<tdia_IErrorLogResult>&)
   //   //! returns extended data of a given DTC's
   //   DIA_M_ADD_NOTIFIER_ONE_ARG(vOnDiaglogGetExtendedDataByDTC,const IErrorLogExtendedDataResult&)
   //   //! returns snapshot data of a given DTC's
   //   DIA_M_ADD_NOTIFIER_THREE_ARG(vOnDiaglogGetSnapShotDataByDTC,const uint32_t,const uint8_t,std::list<IErrorLogSnapshotDataResult>&)
   //! returns snapshot ID
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnGetSnapShotIdentificationResult, std::list<IErrorLogSnapshotIdResult> const& )
   //   //! returns failed DTCs
   //   DIA_M_ADD_NOTIFIER_ONE_ARG(vOnFailedDTCList,std::list<uint32_t>&)
};

}

//lint +e665

#endif // DIA_COREPLUGIN_DEM_IDEM_LISTENER_H_INCLUDED
