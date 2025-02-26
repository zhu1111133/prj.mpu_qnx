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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_IDEM_H_INCLUDED
#define DIA_PLUGIN_DEM_IDEM_H_INCLUDED

// C++ standard library headers
#include <map>
#include <vector>

// 3rd library headers

// project headers
#include <dia_core.h>
#include "dia_dem_types.h"
#include "dia_DemTestReport.h"
#include <dia_Event.h>


namespace dia {

constexpr IID IID_DEM          = 0x3a7f358eU;  // {BB6C8EF7-9265-4DC7-A236-1141335C09C1}
constexpr IID IID_DEM_LISTENER = 0x7b9b2793U;  // {8C60FB2A-47C6-4349-8F61-2F22E2B2507F}

//------------------------------------------------------------------------------

enum eTestResult
{
   DIA_EN_ERRLOG_TESTRESULT_UNKNOWN = 0,
   DIA_EN_ERRLOG_TESTRESULT_PASSED,
   DIA_EN_ERRLOG_TESTRESULT_FAILED,
   DIA_EN_ERRLOG_TESTRESULT_COUNT
};

//------------------------------------------------------------------------------

//enum dia_enTroubleCodeStatus
//{
//   DIA_EN_ERRLOG_TCSTATUS_UNKNOWN = 0,
//   DIA_EN_ERRLOG_TCSTATUS_INACTIVE,
//   DIA_EN_ERRLOG_TCSTATUS_ACTIVE,
//   DIA_EN_ERRLOG_TCSTATUS_NOT_COMPLETE,
//   DIA_EN_ERRLOG_TCSTATUS_ACTIVE_NOT_COMPLETE,
//   DIA_EN_ERRLOG_TCSTATUS_WAS_ACTIVE,
//   DIA_EN_ERRLOG_TCSTATUS_COUNT
//};

//------------------------------------------------------------------------------

//enum dia_tenControlType
//{
//   DIA_EN_ERRLOG_CONTROL_DTC_UNKNOWN = 0,
//   DIA_EN_ERRLOG_CONTROL_DTC_SETTING_ON,
//   DIA_EN_ERRLOG_CONTROL_DTC_SETTING_OFF,
//   DIA_EN_ERRLOG_CONTROL_DTC_SETTING_ON_PERSISTENT,
//   DIA_EN_ERRLOG_CONTROL_DTC_SETTING_OFF_PERSISTENT,
//   DIA_EN_ERRLOG_CONTROL_DTC_ENABLE_CALIBRATION_BLOCKING,
//   DIA_EN_ERRLOG_CONTROL_DTC_DISABLE_CALIBRATION_BLOCKING,
//   DIA_EN_ERRLOG_CONTROL_DTC_COUNT
//};

//------------------------------------------------------------------------------

//struct dia_tITCInfo
//{
//public:
//   //! default constructor
//   dia_tITCInfo ( void )
//      : m_u16ITC(0),
//        m_u8Status(0),
//        m_eStatus(DIA_EN_ERRLOG_TCSTATUS_UNKNOWN),
//        m_u32AgeingCounter(0),
//        m_u32FaultCounter(0),
//        m_u32DTC(0)
//   {}
//
//   //! copy constructor
//   dia_tITCInfo ( const dia_tITCInfo& obj )
//      : m_u16ITC(obj.m_u16ITC),
//        m_u8Status(obj.m_u8Status),
//        m_eStatus(obj.m_eStatus),
//        m_u32AgeingCounter(obj.m_u32AgeingCounter),
//        m_u32FaultCounter(obj.m_u32FaultCounter),
//        m_u32DTC(obj.m_u32DTC)
//   {}
//
//   //! assignment operator
//   dia_tITCInfo& operator = ( const dia_tITCInfo& obj )
//   {
//      if ( this != &obj ) {
//         m_u16ITC = obj.m_u16ITC;
//         m_u8Status = obj.m_u8Status;
//         m_eStatus = obj.m_eStatus;
//         m_u32AgeingCounter = obj.m_u32AgeingCounter;
//         m_u32FaultCounter = obj.m_u32FaultCounter;
//         m_u32DTC = obj.m_u32DTC;
//      }
//      return *this;
//   }
//
//public:
//   uint16_t m_u16ITC;
//   uint8_t m_u8Status;
//   dia_enTroubleCodeStatus m_eStatus;
//   uint32_t m_u32AgeingCounter;
//   uint32_t m_u32FaultCounter;
//   uint32_t m_u32DTC;
//};

//------------------------------------------------------------------------------

//struct IErrorLogExtendedDataResult
//{
//public:
//   //! default constructor
//   IErrorLogExtendedDataResult ( void )
//      : dtc(0),
//        data(),
//        status(0)
//   {}
//
//   //! copy constructor
//   IErrorLogExtendedDataResult ( const IErrorLogExtendedDataResult& obj )
//      : dtc(obj.dtc),
//        data(obj.data),
//        status(obj.status)
//   {}
//
//   //! assignment operator
//   IErrorLogExtendedDataResult& operator = ( const IErrorLogExtendedDataResult& obj )
//   {
//      if ( this != &obj ) {
//         dtc = obj.dtc;
//         data = obj.data;
//         status = obj.status;
//      }
//      return *this;
//   }
//
//public:
//   uint32_t dtc;
//   std::vector<uint8_t> data;
//   uint8_t status;
//};

//------------------------------------------------------------------------------

struct IErrorLogSnapshotIdResult
{
public:
   //! default constructor
   IErrorLogSnapshotIdResult( uint32_t const f_dtc = 0U, uint8_t const f_recNo = 0U )
      : dtc( f_dtc ),
        recNo( f_recNo )
   {
   }

   //! copy constructor
   IErrorLogSnapshotIdResult( const IErrorLogSnapshotIdResult& obj )
      : dtc( obj.dtc ),
        recNo( obj.recNo )
   {
   }

   //! assignment operator
   IErrorLogSnapshotIdResult& operator =( const IErrorLogSnapshotIdResult& obj )
   {
      if( this != &obj )
      {
         dtc   = obj.dtc;
         recNo = obj.recNo;
      }

      return *this;
   }

public:
   uint32_t dtc;
   uint8_t  recNo;
};

//------------------------------------------------------------------------------

//struct IErrorLogSnapshotDataResult
//{
//public:
//   //! default constructor
//   IErrorLogSnapshotDataResult ( void )
//      : recNo(0),
//        noOfData(0),
//        data()
//   {}
//
//   //! copy constructor
//   IErrorLogSnapshotDataResult ( const IErrorLogSnapshotDataResult& obj )
//      : recNo(obj.recNo),
//        noOfData(obj.noOfData),
//        data(obj.data)
//   {}
//
//   //! assignment operator
//   IErrorLogSnapshotDataResult& operator = ( const IErrorLogSnapshotDataResult& obj )
//   {
//      if ( this != &obj ) {
//         recNo = obj.recNo;
//         noOfData = obj.noOfData;
//         data = obj.data;
//      }
//      return *this;
//   }
//
//public:
//   uint8_t recNo;
//   uint8_t noOfData;
//   std::vector<uint8_t> data;
//};

// ----------------------------------------------------------------------------

/// @brief IDem class
/// @version IDem_MAJOR_1
/// @version IDem_MINOR_0
class IDem
{
   DIA_DECL_INTERFACE_IID( IID_DEM )

public:
   //! finalize the DEM
   virtual tDiaResult finalize() = 0;

   //! report the test result for the given ITC
   virtual tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> f_Report ) = 0;  //uint16_t itc, eTestResult status ) = 0;

   //! clear DTCs
   //!
   //! \param[in] f_MemIDs       -- identifies the Memory
   //! \param[in] f_GroupOfDTC   -- Mask to select DTC which shall be cleared
   virtual tDiaResult clearDTC( std::vector<uint16_t> const& f_MemIDs, uint32_t const f_GroupOfDTC ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult clearDTC( std::vector<uint8_t> const& f_MemIDs, uint32_t const f_GroupOfDTC )
   {
      std::vector<uint16_t> memIDsConv( f_MemIDs.begin(), f_MemIDs.end() );

      return clearDTC( memIDsConv, f_GroupOfDTC );
   }

   //! get current status by a specific DTC
   virtual tDiaResult getStatusByDTC( uint16_t const f_MemID, uint32_t const f_DTC ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getStatusByDTC( uint8_t const f_MemID, uint32_t const f_DTC )
   {
      return getStatusByDTC( static_cast<uint16_t>( f_MemID ), f_DTC );
   }

   //! get current status by a specific ITC
   virtual tDiaResult getStatusByITC( uint16_t const f_MemID, uint32_t const f_ITC ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getStatusByITC( uint8_t const f_MemID, uint32_t const f_ITC )
   {
      return getStatusByDTC( static_cast<uint16_t>( f_MemID ), f_ITC );
   }

   //! get current status by a specific status mask
   virtual tDiaResult getDTCbyStatusMask( uint16_t const f_MemID, uint8_t const f_StatusMask ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getDTCbyStatusMask( uint8_t const f_MemID, uint8_t const f_StatusMask )
   {
      return getDTCbyStatusMask( static_cast<uint16_t>( f_MemID ), f_StatusMask );
   }

   //! get number of DTC by a specific status mask
   virtual tDiaResult getNumberOfDTCByStatusMask( uint16_t const f_MemID, uint8_t const f_StatusMask ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getNumberOfDTCByStatusMask( uint8_t const f_MemID, uint8_t const f_StatusMask )
   {
      return getNumberOfDTCByStatusMask( static_cast<uint16_t>( f_MemID ), f_StatusMask );
   }

   //! get a list of supported DTCs
   virtual tDiaResult getSupportedDTC( uint16_t const f_memId ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getSupportedDTC( uint8_t const f_memId )
   {
      return getSupportedDTC( static_cast<uint16_t>( f_memId ) );
   }

   //! get last confirmed DTC
//   virtual tDiaResult getLastConfirmedDTC ( uint8_t u8Group ) = 0;

   //! change DTC settings
   virtual tDiaResult controlDTCSetting( uint8_t f_ControlType, std::vector<uint32_t> f_VecOptionRecords ) = 0;

   //! get current Debouncing status of an event by a specific DTC
   virtual tDiaResult getFDCByDTC( uint32_t f_DTC ) = 0;

   //! get current Debouncing status of an event by a specific ITC
   virtual tDiaResult getFDCByITC( uint32_t f_ITC ) = 0;

   //! get all SnapShotData by DTC Record number
   //! \param[in] f_MemID                            -- Memory ID
   //! \param[in] f_DTCMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_DTCSnapshotRecordNumber          -- Record number of the SnapShotData
   //! \return DIA_SUCCESS when Function is posted successfully
   virtual tDiaResult getSnapShotDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCSnapshotRecordNumber ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getSnapShotDataByDTCNumber( uint8_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCSnapshotRecordNumber )
   {
      return getSnapShotDataByDTCNumber( static_cast<uint16_t>( f_MemID ), f_DTCMaskRecord, f_DTCSnapshotRecordNumber );
   }

   //! According given DTC the diaglog will forward the Extended Data to the specific DiagLog component.
//   virtual tDiaResult getExtendedData ( uint8_t group, uint32_t dtc, uint8_t recordNumber ) = 0;
   //! get all SnapShot Identifier.
   virtual tDiaResult getSnapShotIdentification( uint16_t const f_MemID ) = 0;

   [[deprecated("Use uint16_t version instead.")]]
   virtual tDiaResult getSnapShotIdentification( uint8_t const f_MemID )
   {
      return getSnapShotIdentification( static_cast<uint16_t>( f_MemID ) );
   }

   //! get all Extended Data records by DTC Record number
   //! \param[in] f_MemID                            -- Memory ID
   //! \param[in] f_DTCMaskRecord                    -- DTC having DTCHighByte, DTCMiddleByte and DTCLowByte
   //! \param[in] f_ExtDataRecordNumber              -- Record number of the Extended Data
   //! \return DIA_SUCCESS when Function is posted successfully
   virtual tDiaResult getExtendedDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCExtDataRecordNumber ) = 0;

   //! get all SnapShotDAta by DTC
//   virtual tDiaResult getSnapShotData ( uint8_t u8Group, uint32_t dtc, uint8_t recordNumber ) = 0;
   //! get ITC Information
//   virtual tDiaResult getItcInformation ( uint8_t u8Group, const std::vector<uint16_t>& ItcList ) = 0;
   //! register for active DTC
//   virtual tDiaResult registerForActiveDtc ( void ) = 0;
   //! unregister for active DTC
//   virtual tDiaResult unregisterForActiveDtc ( void ) = 0;

   //! Add an Event (generic Event from uCore) to DEM queue. Will be executed by the DEM worker thread.
   //!
   //! \param[in] f_spMsg -- Event that shall be added to Queue
   //!
   //! \todo rename to postEvent because we dont push a message to the queue
   virtual tDiaResult postMessage( std::shared_ptr<ukernel::Event> f_spMsg ) = 0;

protected:
   //! virtual base class destructor
   virtual ~IDem()
   {
   }
};

}

#endif // DIA_PLUGIN_DEM_IDEM_H_INCLUDED
