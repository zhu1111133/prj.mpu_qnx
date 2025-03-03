/*!
 * \file
 *
 * \brief      Generic Service Handler for Security Access
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ServiceHandlerGenericSecurityAccess.h>

#include <dia_PropertyManager.h>
#include <dia_defsUds.h>
#include <dia_MessageBuffer.h>
#include <dia_LookupKey.h>
#include <dia_MicroCore.h>
#include <dia_InterfaceManager.h>
#include <dia_Factory.h>
#include <dia_ISecurityManager.h>
#include <dia_SecurityLevel.h>

namespace dia {

using namespace engine::defsUds;
namespace security {

constexpr uint8_t  SA_START_OF_REQUEST { 2U }; // The index where the data segment starts in the DiagMsgBufferUds
constexpr uint16_t SA_LENGTH_OF_SEED_REQUEST { 2U };
constexpr uint16_t SA_MSG_DATA_OFFSET { 0U };
constexpr uint8_t  SA_START_OF_SEED_OR_KEY { 1U };

constexpr uint16_t DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED { 0xFFFFU };

ServiceHandlerGenericSecurityAccess* ServiceHandlerGenericSecurityAccess::mpInstance { nullptr };

//------------------------------------------------------------------------------

ServiceHandlerGenericSecurityAccess::ServiceHandlerGenericSecurityAccess()
   : ukernel::Object(),
     ukernel::Listener(),
     engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSecurityAccess", DIA_C_U8_UDS_SID_SECURITY_ACCESS ),
     security::ISecurityManagerListenerImpl()
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

ServiceHandlerGenericSecurityAccess::~ServiceHandlerGenericSecurityAccess()
{
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::reset()
{
   mLevelID                   = 0x00U;
   mIsSeedRequest             = false;
   mIsWaitingForSeed          = false;
   mIsWaitingForKeyValidation = false;
   mIsWaitingForCancellation  = false;

   //! pointer to the active service handler
   mpInstance = this;
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::vProcessRequest( std::vector<tArgsType> const& /*f_VecArgs*/ )
{
   DIA_TR_SCOPE();

   //  Msg contents:
   //      byte[0] = Number of bytes in message (maybe)
   //      byte[1] = Service ID
   //      byte[2] = security level

   reset();

   tDiaResult retCode { DIA_SUCCESS };

   mIsSeedRequest = false; // Reset for every request

   // extract the data from the received message
   uint8_t const* const pU8 { oDiagMsgBuffer().u8GetBuffer() };

   std::vector<uint8_t> requestData;
   uint32_t const       dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( dataLength > SA_MSG_DATA_OFFSET )
   {
      requestData.reserve( dataLength - SA_MSG_DATA_OFFSET );
   }

   for( uint32_t len { 0U }; len < ( dataLength - SA_MSG_DATA_OFFSET ); len++ )
   {
      requestData.push_back( pU8[len + SA_MSG_DATA_OFFSET] );
   }

   security::ISecurityManager* securityManagerInterface_p { nullptr };

   DIA_TR_INF( "Processing: queryInterface ..." );

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &securityManagerInterface_p, getInstanceId() ) ) && ( nullptr != securityManagerInterface_p ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );
   }
   else
   {
      DIA_TR_ERR( "Processing: queryInterface failed. SECURITY MANAGER NOT AVAILABLE !!" );
      vSendErrorCodeAsNRC( DIA_E_GENERAL_PROGRAMMING_FAILURE );

      return;
   }

   // extract the subfunction from UDS message and remove SPR bit
   mLevelID = requestData.at( SA_START_OF_SEED_OR_KEY ) & DIA_C_U8_UDS_SUBID_MASK; // mask out the SPR bit

   // determine the lookup key to search for the associated security level instance (request seed subfunction is used as lookup key)
   uint8_t const lookupKey { ( mLevelID % 2 ) ? mLevelID : static_cast<uint8_t>( mLevelID - 1U ) };

   // retrieve the pointer to the security level instance
   std::shared_ptr<security::SecurityLevel> level_sp { securityManagerInterface_p->pGetLevelUDS( lookupKey ) };

   if( nullptr == level_sp )
   {
      // the requested level is not supported
      DIA_TR_ERR( "REQUESTED SECURITY ACCESS LEVEL NOT FOUND !!" );
      vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED );

      return;
   }

   level_sp->initialize();

   if( mLevelID % 2 )  // Seed request have odd numbered subfunctions
   {
      // tester is requesting a seed
      DIA_TR_INF( "Received Seed request for Level 0x%02x (%s)", mLevelID, level_sp->getName().c_str() );
      mIsSeedRequest = true;
      retCode        = validateRequest( requestData );

      // Get Seed after validation is successful, else generate NRC
      if( DIA_SUCCESS == retCode )
      {
         mIsWaitingForSeed = true;

         level_sp->setMessage( oDiagMsgBuffer().getMessage() ); // store the message into security level object because of the MetaData which are needed in the SecurityLevelFSM
         retCode = securityManagerInterface_p->requestSeed( level_sp );

         if( DIA_E_RESPONSE_PENDING == retCode )
         {
            // we are done here, because the seed will be generated asynchronously by external module
            retCode = DIA_SUCCESS;
         }
         else if( DIA_SUCCESS != retCode )
         {
            DIA_TR_ERR( "FAILED TO GENERATE SEED !!" );
         }
      }
      else
      {
         DIA_TR_ERR( "FAILED (SEED DATA VALIDATION) !!" );
      }
   }
   else
   {
      // tester is sending the key
      DIA_TR_INF( "Received Key for Level 0x%02x (%s)", mLevelID, level_sp->getName().c_str() );

      // First check the sequence of key request, if key is requested before a seed, generate DIA_E_SEQUENCE_ERROR NRC
      if( level_sp->wasSeedAlreadyRequested() )
      {
         // process further only if sequence is valid
         std::vector<uint8_t> keyValue;
         uint32_t             j { SA_START_OF_SEED_OR_KEY };

         retCode = validateRequest( requestData );

         // Check if request has a non-empty key
         if( DIA_SUCCESS == retCode )
         {
            keyValue.reserve( requestData.size() - SA_START_OF_REQUEST );

            for( std::size_t i = SA_START_OF_REQUEST; i < requestData.size(); ++i )
            {
               keyValue.push_back( requestData.at( i ) );
               // activate only for debug purposes
               DIA_TR_VRB( "Key[%02d]: 0x%02x", j, requestData.at( i ) );
               ++j;
            }
            security::SecurityLevelConfiguration const& levelConfig { level_sp->getConfiguration() };
            uint16_t const                              expectedKeySize { levelConfig.getKeySize() };
            uint16_t const                              actualKeySize { static_cast<uint16_t>( keyValue.size() ) };

            // Check if key length is as expected
            if( expectedKeySize == actualKeySize )
            {
               mIsWaitingForKeyValidation = true;
               // Accept key and send
               retCode = securityManagerInterface_p->acceptKey( level_sp, keyValue, oDiagMsgBuffer().getMessage() );

               if( DIA_E_RESPONSE_PENDING == retCode )
               {
                  // we are done here, because the key will be validated asynchronously by external module
                  retCode = DIA_SUCCESS;
               }
               else if( DIA_SUCCESS != retCode )
               {
                  DIA_TR_ERR( "INVALID SECURITY KEY NOT ACCEPTED !!" );
               }
            }
            else
            {
               DIA_TR_FAT( "KeySize does not fit: Expected(%d)/Actual(%d)", expectedKeySize, actualKeySize );
               retCode = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
               level_sp->denyKey( keyValue );
            }
         }
      } // Sequence check successful, length check
      else
      {
         // Error: for sendKey: return sequence error as seed was not requested
         DIA_TR_INF( "sendKey: DIA_E_SEQUENCE_ERROR " );
         retCode = DIA_E_SEQUENCE_ERROR;
      }
   } // Send Key request

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_ERR( "SECURITY ACCESS CURRENTLY NOT SUPPORTED , RETURNING NRC 0x%08x", retCode );
      vSendErrorCodeAsNRC( retCode );
   }
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericSecurityAccess::validateRequest( std::vector<uint8_t> const& data )
{
   DIA_TR_SCOPE();
   tDiaResult retval { DIA_SUCCESS };

   if( mIsSeedRequest )  // seed request
   {
      if( data.size() != SA_LENGTH_OF_SEED_REQUEST )
      {
         DIA_TR_WRN( "RequestSeed: Length of seed request does not fit: Expected(%d), Got(%d), returning error.", SA_LENGTH_OF_SEED_REQUEST,
                     data.size() );
         retval = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
      }
   }
   else // Request is for send Key
   {
      // sendKey, check key length
      if( data.size() <= SA_START_OF_REQUEST )
      {
         // Error: for sendKey: key size == 0 / for requestSeed: no securityAccessDataRecord
         DIA_TR_WRN( "sendKey: key size == 0 is not accepted, returning error." );
         retval = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
      }
   }

   return retval;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericSecurityAccess::makeLookupKeys( std::vector<engine::LookupKey*>& keys )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( mLookupKeys.empty() )
   {
      security::ISecurityManager* pInterface { nullptr };

      DIA_TR_INF( "Processing: queryInterface ..." );

      if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &pInterface, getInstanceId() ) ) && pInterface )
      {
         DIA_TR_INF( "Processing: queryInterface done." );

         std::vector<uint16_t> accessTypes;
         pInterface->getAccessTypes( accessTypes );

         if( accessTypes.size() > 0U )
         {
            DIA_TR_INF( "Adding %u new Keys to mLookupKeys.", accessTypes.size() );

            for( std::vector<uint16_t>::iterator iter { accessTypes.begin() }; iter != accessTypes.end(); ++iter )
            {
               mLookupKeys.push_back(
                  new engine::LookupKey( DIA_C_U8_UDS_SID_SECURITY_ACCESS, ( uint8_t ) ( *iter ), DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED ) );
            }
         }
         else
         {
            DIA_TR_ERR( "NO SECURITY LEVELS FOUND" );
            retCode = DIA_FAILED;
         }
      }
      else
      {
         DIA_TR_WRN( "Processing: queryInterface failed. SECURITY MANAGER NOT AVAILABLE !!" );
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   keys = mLookupKeys;

   return retCode;
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::onSeedResult( tDiaResult&                    f_resultCode,
                                                        std::vector<uint8_t> const&    f_seedValue,
                                                        security::SecurityLevel const& f_secLevel )
{
   DIA_TR_SCOPE();

   if( nullptr != mpInstance )
   {
      DIA_TR_INF( "mIsWaitingForSeed=%u", mpInstance->mIsWaitingForSeed );
   }

   if( mpInstance && mpInstance->mIsWaitingForSeed )
   {
      if( f_resultCode == DIA_SUCCESS )
      {
         security::SecurityLevelConfiguration const& levelConfig { f_secLevel.getConfiguration() };
         uint16_t const                              expectedSeedSize { levelConfig.getSeedSize() };
         uint16_t const                              actualSeedSize { static_cast<uint16_t>( f_seedValue.size() ) };

         if( actualSeedSize == expectedSeedSize )
         {
            mpInstance->vSendPositiveResponse( static_cast<uint32_t>( actualSeedSize + 2U ), &( const_cast<std::vector<uint8_t>&>( f_seedValue ) ) );
         }
         else
         {
            DIA_TR_FAT( "SeedSize: Expected(%u) / Actual(%u)", expectedSeedSize, actualSeedSize );
            mpInstance->vSendErrorCodeAsNRC( DIA_E_GENERAL_REJECT );
            f_resultCode = DIA_FAILED;
         }
      }
      else
      {
         mpInstance->vSendErrorCodeAsNRC( f_resultCode );
      }
      mpInstance->mIsWaitingForSeed = false;
   }
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::onKeyValidationResult( tDiaResult f_ResultCode, security::SecurityLevel const& /*f_SecLevel*/ )
{
   DIA_TR_SCOPE();

   if( ( nullptr != mpInstance ) && ( mpInstance->mIsWaitingForKeyValidation ) )
   {
      if( DIA_SUCCESS == f_ResultCode )
      {
         mpInstance->vSendPositiveResponse( 2U );
      }
      else
      {
         mpInstance->vSendErrorCodeAsNRC( f_ResultCode );
      }
      mpInstance->mIsWaitingForKeyValidation = false;
   }
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::vOnTimeout()
{
   DIA_TR_SCOPE();
   mLevelID                   = 0x00U;
   mIsSeedRequest             = false;
   mIsWaitingForSeed          = false;
   mIsWaitingForKeyValidation = false;
   mIsWaitingForCancellation  = false;
   mpInstance                 = nullptr;

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::vOnCancel()
{
   DIA_TR_SCOPE();

   uint8_t const levelID { ( mLevelID % 2 ) ? mLevelID : static_cast<uint8_t>( mLevelID - 1 ) };

   mLevelID                   = 0x00;
   mIsSeedRequest             = false;
   mIsWaitingForSeed          = false;
   mIsWaitingForKeyValidation = false;

   security::ISecurityManager* pInterface { nullptr };

   DIA_TR_INF( "Processing: queryInterface ..." );

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &pInterface, getInstanceId() ) ) && ( nullptr != pInterface ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );

      std::shared_ptr<security::SecurityLevel> pLevel = pInterface->pGetLevelUDS( levelID );

      if( nullptr != pLevel )
      {
         mIsWaitingForCancellation = true;

         pLevel->initialize();
         pLevel->vOnCancel();
      }
      else
      {
         // the requested level is not supported
         DIA_TR_ERR( "REQUESTED SECURITY ACCESS LEVEL NOT FOUND !!" );
         mpInstance = nullptr;
      }
   }
   else
   {
      DIA_TR_WRN( "Processing: queryInterface failed. SECURITY MANAGER NOT AVAILABLE !!" );
      mpInstance = nullptr;
   }
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericSecurityAccess::onCancellationConfirmed( security::SecurityLevel const& /*f_SecLevel*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpInstance && mpInstance->mIsWaitingForCancellation )
   {
      mpInstance->vCancellationConfirmed();

      mpInstance->mIsWaitingForCancellation = false;
      mpInstance                            = nullptr;
   }
}

//-----------------------------------------------------------------------------

} // namespace security

} // namespace dia

