/*!
 * \file
 *
 * \brief      Base class for diagnostic service handlers using the UDS standard
 *
 * \details    Base class for diagnostic service handlers using the UDS standard
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_ServiceHandlerUDS.h"
#include "dia_LookupKey.h"
#include "dia_EngineServer.h"
#include "dia_defsUds.h"
#include "dia_Factory.h"
#include "dia_EngineFeatureToggle.h"
#include <dia_Event.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

using namespace engine::defsUds;

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p )
   : ukernel::Object(),
     ServiceHandler( f_name_p )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid )
   : ukernel::Object(),
     ServiceHandler( f_name_p ),
     mSID( f_sid )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint8_t f_did )
   : ukernel::Object(),
     ServiceHandler( f_name_p ),
     mSID( f_sid ),
     mDID( f_did ),
     mDIDLen( 1U )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint16_t f_did )
   : ukernel::Object(),
     ServiceHandler( f_name_p ),
     mSID( f_sid ),
     mDID( f_did ),
     mDIDLen( 2U )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint32_t f_timeoutVal )
   : ukernel::Object(),
     ServiceHandler( f_name_p, f_timeoutVal )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint32_t f_timeoutVal )
   : ukernel::Object(),
     ServiceHandler( f_name_p, f_timeoutVal ),
     mSID( f_sid )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint8_t f_did, uint32_t f_timeoutVal )
   : ukernel::Object(),
     ServiceHandler( f_name_p, f_timeoutVal ),
     mSID( f_sid ),
     mDID( f_did ),
     mDIDLen( 1U )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::ServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint16_t f_did, uint32_t f_timeoutVal )
   : ukernel::Object(),
     ServiceHandler( f_name_p, f_timeoutVal ),
     mSID( f_sid ),
     mDID( f_did ),
     mDIDLen( 2U )
{
}

//-----------------------------------------------------------------------------

ServiceHandlerUDS::~ServiceHandlerUDS()
{
}

//-----------------------------------------------------------------------------

uint8_t ServiceHandlerUDS::getSID() const
{
   return mSID;
}

//-----------------------------------------------------------------------------

uint16_t ServiceHandlerUDS::getDID() const
{
   return mDID;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandlerUDS::makeLookupKeys( std::vector<LookupKey*>& f_keys )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( mLookupKeys.empty() )
   {
      LookupKey* key_p { nullptr }; //lint !e438 Warning: last value assigned to variable not used

      switch( mDIDLen )
      {
         case 0:
            key_p = new LookupKey( mSID, UDS_U8_PARAMETER_NOT_USED, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED );
            break;

         case 1:
            key_p = new LookupKey( mSID, (uint8_t) mDID, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED );
            break;

         case 2:
            key_p = new LookupKey( mSID, (uint16_t) mDID, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED );
            break;

         default:
            break;
      }

      if( nullptr != key_p )
      {
         mLookupKeys.push_back( key_p );
         f_keys.push_back( key_p );
         retCode = DIA_SUCCESS;
      }

      // make lint happy
      key_p = nullptr; //lint !e423 Warning: Creation of memory leak in assignment to 'pKey'. --> lifetime is controlled by dispatcher class within a diagnostic session
   } //lint !e438 Warning: last value assigned to variable 'pKey' not used

   return retCode; //lint !e438 Warning: last value assigned to variable 'pKey' not used
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vOnTimeout()
{
   DIA_TR_SCOPE();

   vSendErrorCodeAsNRC( DIA_E_TIMEOUT );
}

void ServiceHandlerUDS::vOnCancel()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vSendPositiveResponseBeforeProcessing( uint32_t f_length, const std::vector<uint8_t>& f_dataToAppend ) const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "length=%u  dataToAppend.size()=%u", f_length, f_dataToAppend.size() );

   MessageBuffer& msgBuffer { oDiagMsgBuffer() };

   // At this location the message length will always be small. I.e. there is no need to check,
   // if length < maximum allowed message length. The message buffer will allow at least 4 KB (ISO-TP).
   msgBuffer.vSetPosResp();
   msgBuffer.vSetDataLength( f_length );

   if( !f_dataToAppend.empty() )
   {
      if( f_length >= f_dataToAppend.size() )
      {
         size_t offset { f_length - f_dataToAppend.size() };

         for( std::size_t i = 0U; i < f_dataToAppend.size(); ++i )
         {
            DIA_DBG_TR_INF( "dataToAppend[%u] = 0x%02X", ( offset + i ), f_dataToAppend[i] );
            msgBuffer.setDataU8( uint32_t( offset + i ), f_dataToAppend[i] );
         }
      }
      else
      {
         DIA_TR_WRN( "length=%u dataToAppend.size()=%u", f_length, f_dataToAppend.size() );
      }
   }
   else
   {
      DIA_TR_INF( "dataToAppend is empty" );
   }
   vResReady();
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vSendPositiveResponse( uint32_t f_length, const std::vector<uint8_t>* f_dataToAppend_p ) const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "length=%u", f_length );
   DIA_TR_INF( "dataToAppend->size()=%d", ( f_dataToAppend_p != nullptr ? (int32_t) f_dataToAppend_p->size() : -1 ) );

   MessageBuffer& msgBuffer { oDiagMsgBuffer() };

   uint64_t maxMsgLen { UINT32_MAX };

   if( nullptr != msgBuffer.getMessage() )
   {
      msgBuffer.getMessage()->getPropertyUInt64( "MaximumMessageLength", maxMsgLen );
   }

   // If the length which shall be filled into the buffer is smaller than the maximum allowed value, we
   // can send a positive response, otherwise a negative response with NRC 0x14 is send.
   if( static_cast<uint64_t>( f_length ) <= maxMsgLen )
   {
      msgBuffer.vSetPosResp();
      msgBuffer.vSetDataLength( f_length );

      if( f_dataToAppend_p && ( f_length >= f_dataToAppend_p->size() ) )
      {
         size_t offset { f_length - f_dataToAppend_p->size() };

         for(std::size_t i { 0U }; i < f_dataToAppend_p->size(); ++i)
         {
            // DIA_TR_INF("[%d] = 0x%02X", (offset+i), (*dataToAppend)[i]);
            msgBuffer.setDataU8( uint32_t( offset + i ), ( *f_dataToAppend_p )[i] );
         }
      }
      else
      {
         if( nullptr != f_dataToAppend_p )
         {
            DIA_TR_ERR( "length=%d dataToAppend->size()=%d", f_length, f_dataToAppend_p->size() );
         }
         else
         {
            DIA_TR_INF( "dataToAppend is NULL" );
         }
      }
   }
   else
   {
      DIA_TR_MIN( "Sending NRC 0x14" );
      msgBuffer.vSetNegResp( DIA_E_U8_UDS_RESPONSE_TOO_LONG );
   }

   vResReadyAndQuit();
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vSendNegativeResponse( uint8_t f_errCode ) const
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "Sending NRC(0x%02X)", f_errCode );
   oDiagMsgBuffer().vSetNegResp( f_errCode );
   vResReadyAndQuit();
}

/*!
 * Convert dia error code to UDS NRC and send NRC
 *    if getFactory() returns nullptr, the NRC DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT
 *    will be sent.
 */
void ServiceHandlerUDS::vSendErrorCodeAsNRC( const uint32_t f_diaErroCode )
{
   uint8_t                       nrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
   const ukernel::Factory* const factory_p { getFactory() };

   if( nullptr != factory_p )
   {
      nrc = factory_p->makeNRC( f_diaErroCode );
   }
   else
   {
      DIA_TR_ERR( "factory_p points to nullptr." );
   }
   vSendNegativeResponse( nrc );
}

//-----------------------------------------------------------------------------

MessageBuffer& ServiceHandlerUDS::oDiagMsgBuffer() const
{
   if( nullptr != mpMsgBuffer )
   {
      return *mpMsgBuffer;
   }

   DIA_ASSERT( nullptr != mpEngine );

   return *( mpEngine->getMessageBuffer() );
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vResReadyAndQuit() const
{
   DIA_TR_SCOPE();
   postEvent( new ukernel::EventResReadyAndQuit() );
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vResReady() const
{
   DIA_TR_SCOPE();
   postEvent( new ukernel::EventResReady() );
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::vCancellationConfirmed() const
{
   DIA_TR_SCOPE();
   postEvent( new ukernel::EventCancellationConfirmed() );
}

//-----------------------------------------------------------------------------

void ServiceHandlerUDS::postEvent( ukernel::Event* f_event_p ) const
{
   DIA_TR_SCOPE();

   if( nullptr != mpEngine )
   {
      mpEngine->postEvent( f_event_p );
   }
   else
   {
      DIA_TR_FAT( "mpEngine is nullptr" );
   }
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
