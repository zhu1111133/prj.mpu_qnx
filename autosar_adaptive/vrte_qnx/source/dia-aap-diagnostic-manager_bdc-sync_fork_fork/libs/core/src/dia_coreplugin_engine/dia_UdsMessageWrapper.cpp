/*!
 * \file
 *
 * \brief      Wrapper to access specific UDS messages
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_UdsMessageWrapper.h>

namespace dia {

namespace engine {

/*
 * Determine the MemorySelection value from a ReadDTC UDS message.
 */
tDiaResult UdsWrapperReadDtcInformation::getMemSelectionValue( uint8_t& f_memSelection, bool& f_isNecessary ) const
{
   tDiaResult retCode { DIA_SUCCESS };

   f_isNecessary  = true;
   f_memSelection = 0x01U; // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else

   if( bIsCorrectServiceId() && bIsSubfunctionAvailable() )
   {
      uint8_t const subFunc { static_cast<uint8_t>( m_MsgBuffer.u8GetSubServiceId() & dia::engine::defsUds::DIA_C_U8_UDS_SUBID_MASK ) };
      uint8_t       offsetMemSelection { 0x00U };

      switch( subFunc )
      {
         case defsUds::UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK:
         case defsUds::UDS_REPORT_DTC_BY_STATUS_MASK:
         case defsUds::UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION:
         case defsUds::UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:
         case defsUds::UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER:
         case defsUds::UDS_REPORT_NUMBER_OF_DTC_BY_SEVERITY_MASK_RECORD:
         case defsUds::UDS_REPORT_DTC_BY_SEVERITY_MASK_RECORD:
         case defsUds::UDS_REPORT_SEVERITY_INFORMATION_OF_DTC:
         case defsUds::UDS_REPORT_READ_SUPPORTED_DTCS:
         case defsUds::UDS_REPORT_FIRST_FAILED_DTC:
         case defsUds::UDS_REPORT_FIRST_CONFIRMED_DTC:
         case defsUds::UDS_REPORT_MOST_RECENT_TEST_FAILED_DTC:
         case defsUds::UDS_REPORT_READ_LAST_CONFIRMED_DTC:

         case defsUds::UDS_REPORT_DTC_FAULT_DETECTION_COUNTER:
         case defsUds::UDS_REPORT_DTC_WITH_PERMANENT_STATUS:
         case defsUds::UDS_REPORT_DTC_EXT_DATA_RECORD_BY_RECORD_NUMBER:
         case defsUds::UDS_REPORT_SUPPORTED_DTC_EXT_DATA_RECORD:
         case defsUds::UDS_REPORT_WWHOBD_DTC_BY_MASK_RECORD:
         case defsUds::UDS_REPORT_WWHOBD_DTC_WITH_PERMANENT_STATUS:
         case defsUds::UDS_REPORT_DTC_INFORMATION_BY_DTC_READINESS_GROUP_IDENTIFIER:
            DIA_TR_INF( "No MEMYS in message necessary" );
            f_isNecessary = false;
            break;

         case defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK:
            offsetMemSelection = 3U; // byte #4 (MEMYS)
            break;

         case defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:
         case defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER:
            offsetMemSelection = 6U; // byte #7 (MEMYS)
            break;

         default:
            DIA_TR_ERR( "Unknown SubFunction 0x%02x", subFunc );
            retCode = DIA_FAILED;
            break;
      }

      if( f_isNecessary && ( DIA_SUCCESS == retCode ) )
      {
         if( m_MsgBuffer.u32GetDataLength() > offsetMemSelection )
         {
            f_memSelection = m_MsgBuffer.u8GetData( offsetMemSelection );
         }
         else
         {
            DIA_TR_ERR( "Message too short. Length = %u, needed = %u", m_MsgBuffer.u32GetDataLength(), offsetMemSelection );
            retCode = DIA_E_ACCESS_INVALID_FORMAT;
         }
      }
   }
   else
   {
      DIA_TR_ERR( "wrong ServiceId or SubFunction not available" );
      f_isNecessary = false;
      retCode       = DIA_FAILED;
   }

   return retCode;
}

/*
 * Determine the MemorySelection value from a ClearDTC UDS message.
 */
tDiaResult UdsWrapperClearDtcInformation::getMemSelectionValue( uint8_t& f_memSelection, bool& f_available ) const
{
   tDiaResult retCode { DIA_SUCCESS };

   f_memSelection = 0x01U; // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else
   f_available    = false;

   if( bIsCorrectServiceId() )
   {
      uint8_t const offsetMemSelection { 0x04U };       // byte #5 (MEMYS)

      if( m_MsgBuffer.u32GetDataLength() > offsetMemSelection )
      {
         f_memSelection = m_MsgBuffer.u8GetData( offsetMemSelection );
         f_available    = true;
      }
      else
      {
         // This is no error case because in the ISO spec the MEMYS parameter is not mandatory but User-Optional.
         // The method will return DIA_SUCCESS but f_available will have the value 'false'.
         DIA_TR_WRN( "Message too short. Length = %u, needed = %u ==> no MEMYS available.", m_MsgBuffer.u32GetDataLength(), offsetMemSelection );
      }
   }
   else
   {
      DIA_TR_ERR( "wrong serviceId" );
      retCode = DIA_FAILED;
   }

   return retCode;
}

tDiaResult UdsWrapperRoutineControl::getRoutineIdentifier( uint8_t& msb, uint8_t& lsb ) const
{
   tDiaResult retCode { DIA_SUCCESS };

   msb = 0x00U;
   lsb = 0x00U;

   if( bIsCorrectServiceId() )
   {
      uint8_t const offsetMsb { 0x02U }; // byte #3 (RI_B1)
      uint8_t const offsetLsb { 0x03U }; // byte #4 (RI_B2)

      if( m_MsgBuffer.u32GetDataLength() > offsetLsb )
      {
         msb = m_MsgBuffer.u8GetData( offsetMsb );
         lsb = m_MsgBuffer.u8GetData( offsetLsb );
      }
      else
      {
         DIA_TR_ERR( "Message too short" );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "wrong ServiceId" );
      retCode = DIA_FAILED;
   }

   return retCode;
}

/*
 * Determine the data identifiers from an UDS message.
 * Foreseen for ReadDataByIdentifier which has  no
 * subfunction. The 0th byte (Byte #1) is the ServiceId, then all data identifiers
 * are following, each with MSB and LSB (Byte #2/3, Byte #3/4 ...)
 */
tDiaResult UdsWrapperReadDataByIdentifier::getDataIdentifiers( std::vector<uint16_t>& dataIDs ) const
{
   tDiaResult retCode { DIA_SUCCESS };

   if( bIsCorrectServiceId() )
   {
      uint32_t const length { m_MsgBuffer.u32GetDataLength() };

      if( 2U < length )
      {
         if( 0U == ( ( length - 1U ) % 2U ) )
         {
            for(uint32_t index { 1U }; index < ( length - 1U ); index += 2U)
            {
               dataIDs.push_back( m_MsgBuffer.getDataU16BigEndian( index ) );
            }
         }
         else
         {
            DIA_TR_ERR( "data identifiers mismatch" );
            retCode = DIA_FAILED;
         }
      }
      else
      {
         DIA_TR_ERR( "Message too short" );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "wrong ServiceId" );
      retCode = DIA_FAILED;
   }

   return retCode;
}

/*
 * Determine the data identifiers from an UDS message.
 * Foreseen for WriteDataByIdentifier which has no
 * subfunction. The 0th byte (Byte #1) is the ServiceId, then all data identifiers
 * are following, each with MSB and LSB (Byte #2/3, Byte #3/4 ...)
 */

tDiaResult UdsWrapperWriteDataByIdentifier::getDataIdentifiers( std::vector<uint16_t>& dataIDs ) const
{
   tDiaResult retCode { DIA_SUCCESS };

   if( bIsCorrectServiceId() )
   {
      uint32_t const length { m_MsgBuffer.u32GetDataLength() };

      if( 3U < length )
      {
         uint32_t index { 1U };
         dataIDs.push_back( m_MsgBuffer.getDataU16BigEndian( index ) );
      }
      else
      {
         DIA_TR_ERR( "Message too short" );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "wrong ServiceId" );
      retCode = DIA_FAILED;
   }

   return retCode;
}

} // namespace engine

} // namespace dia
