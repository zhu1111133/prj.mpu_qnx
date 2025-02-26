/*!
 * \file
 *
 * \brief      This file contains the definition of the RoutineCtrlGenericCalculateConfigFingerprint class,
 *             that provides a generic routine service that can be used to process
 *             calculation of fingerprint for configuration data.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

// include own class
#include <dia_RoutineCtrlGenericCalculateConfigFingerprint.h>

namespace dia {

namespace routines {

//------------------------------------------------------------------------------

RoutineCtrlGenericCalculateConfigFingerprint::RoutineCtrlGenericCalculateConfigFingerprint( std::string const& name, uint16_t const udsID )
   : ukernel::Object(),
     Routine( name, udsID, routines::RoutineType::SHORT_TERM ),
     m_DID( udsID )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

RoutineCtrlGenericCalculateConfigFingerprint::RoutineCtrlGenericCalculateConfigFingerprint( std::string const& name, uint16_t const udsID, props::dia_FingerprintInfo const fingerprintData[], uint16_t const numOfInfo )
   : ukernel::Object(),
     Routine( name, udsID, routines::RoutineType::SHORT_TERM ),
     m_DID( udsID )
{
   DIA_TR_SCOPE();

   if( ( nullptr != fingerprintData ) && ( numOfInfo > 0 ) )
   {
      for( uint16_t i = 0; i < numOfInfo; i++ )
      {
         m_FingerprintInfoRep.push_back( fingerprintData[i] );
      }
   }
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlGenericCalculateConfigFingerprint::start( std::vector<uint8_t>& /*params*/, uint8_t /*timerValue*/, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   // store shared ptr to message for stop and timeout of routine (this is mandatory for all derivations of method "start")
   m_message_sp = f_message_sp;

   std::vector<uint8_t> data;

   // prepare processing of the routine
   vInitialize();

   setStatus( routines::RoutineStatus::IN_PROGRESS );

   uint16_t u16InfoSize = static_cast<uint16_t>( m_FingerprintInfoRep.size() );

   if( u16InfoSize == 0 )
   {
      return retCode;
   }

   for( uint16_t i = 0; i < u16InfoSize; ++i )
   {
      std::vector<uint8_t> configData;

      // read the data without the CRC value at the end
      if( DIA_SUCCESS != props::getProperty( m_FingerprintInfoRep[i].mProperty, configData ) )
      {
         DIA_TR_ERR( "start Reading configuration item 0x%0x has failed !!", m_FingerprintInfoRep[i].mProperty );
      }
      else
      {
         DIA_TR_INF( "Size of the data readout from getProperty is %d", configData.size() );
         // reading was successful so append the data to the configuration data vector
         data.insert( data.end(), configData.begin(), configData.end() - m_FingerprintInfoRep[i].mCrcLen );
      }
   }

   if( !data.empty() )
   {
      SHA1 oSHA1;   //! SHA1 object used to generate Hash

      if( DIA_SUCCESS == oSHA1.generateHash( data, mResults ) )
      {
         DIA_TR_INF( "generateHash Successful" );
         setStatus( routines::RoutineStatus::COMPLETED_AND_OK );
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "generateHash Failed" );
         retCode = DIA_FAILED;
      }
      mIsResultReady = true;
   }
   else
   {
      DIA_TR_ERR( "Hash can not be calculated --- All reading configuration FAILED !!" );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlGenericCalculateConfigFingerprint::requestResult( std::vector<uint8_t>& results )
{
   DIA_TR_SCOPE();

   results.push_back( mapStatus2UDSResult() );
   results.insert( results.end(), mResults.begin(), mResults.end() );

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void RoutineCtrlGenericCalculateConfigFingerprint::vOnServiceTimeout( void )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

tDiaResult RoutineCtrlGenericCalculateConfigFingerprint::loadFingerprintInfo( props::dia_FingerprintInfo const fingerprintData[], uint16_t const numOfInfo )
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_FAILED;

   // empty vector; otherwise it would be extended
   m_FingerprintInfoRep.clear();

   if( ( nullptr != fingerprintData ) && ( numOfInfo > 0 ) )
   {
      for( uint16_t i = 0; i < numOfInfo; ++i )
      {
         m_FingerprintInfoRep.push_back( fingerprintData[i] );
      }
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

} // namespace routines

} // namespace dia
