//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "SecurityLevelAccess.h"
#include "VrteInternalNrcMapping.hpp"
#include "dia_EngineUds.h"
#include "dia_EngineManager.h"

#include <dia_defsUds.h>

#include <dia_utilities.h>


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint8_t REQUEST_TYPE_INVALID     = 0;
constexpr uint8_t REQUEST_TYPE_GET_SEED    = 1;
constexpr uint8_t REQUEST_TYPE_COMPARE_KEY = 2;


SecurityLevelAccess::SecurityLevelAccess( const std::string& name, std::unique_ptr<security::SecurityLevelConfiguration> config_shared_ptr,
                                          std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier )
   : SecurityLevel( name, *config_shared_ptr ),
     mmap_sec_level_config_( std::move( config_shared_ptr ) ),
     processProxy( process_proxy ),
     ara_diag_instance_specifier_( ara_diag_instance_specifier )
{
   mRequestType = REQUEST_TYPE_INVALID;
}

SecurityLevelAccess::~SecurityLevelAccess()
{
}

/**
 * \brief called by the core
 * \return
 */
tDiaResult SecurityLevelAccess::getSeed()
{
   /* EMPTY */
   DIA_TR_SCOPE();

   return acceptEvent( security::dia_SecurityLevelFSM::evSeedRequested, nullptr );
}

/**
 * \brief called by the core when we want to get the seed from the test app via canoe invocation
 */
void SecurityLevelAccess::vFsmCalculateSeed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   std::vector<uint8_t> seedData;
   UdsServiceRequest    udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed, ara::core::Span<const std::uint8_t>( seedData ) );

   mRequestType = REQUEST_TYPE_GET_SEED;
   processProxy->process( this, ara_diag_instance_specifier_, udsServiceRequest );
}

/**
 * \brief pass to the core the seed from the test app
 * \param pArg
 */
void SecurityLevelAccess::vFsmSendSeed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   notifySeedResult( DIA_SUCCESS, mSeed );
}

/**
 * \brief called by the core
 */
void SecurityLevelAccess::vFsmEvaluateOperationMode( void* )
{
   DIA_TR_SCOPE();

   if( mpFSM )
   {
      mpFSM->acceptEvent( security::dia_SecurityLevelFSM::evOperationModeUpdate, nullptr );
   }
}

/**
 * \brief  get this pointer of the base class
 * \return get this pointer of the base class
 */
std::shared_ptr<security::SecurityLevel> SecurityLevelAccess::getptr_sec()
{
   return shared_from_this();
}

/**
 * \brief called by the core and passed to the test app via the diag-lib
 * (void)ukernel::setInterfaceListener<ISecurityLevelVrteListener>(this) is not beeing called anymore like in previous implementation
 * \param keyValue the core key value
 * \return
 */
tDiaResult SecurityLevelAccess::acceptKey( std::vector<uint8_t>& keyValue )
{
   DIA_TR_SCOPE();

   tDiaResult        retCode;
   UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey, ara::core::Span<const std::uint8_t>( keyValue ) );

   // always set to false, as also in good case we have to wait for the ALD response
   mIsPassedKeyValid = false;

   retCode = acceptEvent( security::dia_SecurityLevelFSM::evKeyReceived, (void*) &keyValue, DIA_E_RESPONSE_PENDING );
   DIA_TR_INF( "mErrorCode = 0x%08X", mErrorCode );

   if( mErrorCode != DIA_E_RESPONSE_PENDING )
   {
      return mErrorCode;
   }
   mRequestType = REQUEST_TYPE_COMPARE_KEY;
   processProxy->process( this, ara_diag_instance_specifier_, udsServiceRequest );

   return retCode;
}

/**
 * \brief called by the core
 * \param keyValue
 * \return passed or failed depending on core denyKey() return value
 */
tDiaResult SecurityLevelAccess::denyKey( std::vector<uint8_t>& keyValue )
{
   DIA_TR_SCOPE();
   mIsPassedKeyValid = false;

   return SecurityLevel::denyKey( keyValue );
}

/**
 * \brief called from onServiceResponse() when we have a key validation result from the test app
 * \param resultCode
 */
void SecurityLevelAccess::onKeyValidationResult( const tDiaResult resultCode )
{
   DIA_TR_SCOPE();

   mIsPassedKeyValid = false;

   if( resultCode == DIA_SUCCESS )
   {
      mErrorCode        = DIA_E_NO_ERROR;
      mIsPassedKeyValid = true;
      loadLockStatus();
   }
   else
   {
      mErrorCode = resultCode;
      DIA_TR_INF( "Set mErrorCode=0x%08X.", mErrorCode );
   }

   DIA_TR_INF( "mIsPassedKeyValid = %s", ( ( mIsPassedKeyValid ) ? "OK" : "NOK" ) );
   (void) acceptEvent( security::dia_SecurityLevelFSM::evOnKeyValidationDone, nullptr, mErrorCode );
}

/**
 * \brief called 2 times if 2 seca levels are defined . The call shall be at startup . Sometimes this function is called a third time
 * when sendkey from canoe is sent, this is not sure if its a bug or not some the third call is not guarded anymore
 * \return passed or failed based on addSecurityLevel() result
 */
tDiaResult SecurityLevelAccess::IActivatable_activate()
{
   DIA_TR_SCOPE();
   tDiaResult                 return_val;
   security::SecurityManager* sec_mgr = security::getInstanceOfSecurityManager();

   if( sec_mgr == nullptr )
   {
      DIA_TR_ERR( "SecurityLevelAccess::activate SecMgr = null !" );

      return DIA_FAILED;
   }
   this->getptr_sec()->initialize();
   return_val = sec_mgr->addSecurityLevel( this->getptr_sec() );

   return return_val;
}

/**
 * \brief called when response from diag lib or when error
 * \param serviceResponse
 */
void SecurityLevelAccess::onServiceResponse( const bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();
   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }

   if( nullptr != engineUds_p )
   {
      // ensure that onServiceResponseInternal is called in worker thread
      auto pFunctor =
         std::make_shared<ukernel::FunctorOneArgNoReturnValue<SecurityLevelAccess, const bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>>( this,
                                                                                                                                                   &SecurityLevelAccess::onServiceResponseInternal, serviceResponse );

      if( nullptr != pFunctor )
      {
         ukernel::EventIntMsgRxGeneric* pEvent = new ukernel::EventIntMsgRxGeneric( pFunctor );

         if( nullptr != pEvent )
         {
            engineUds_p->vEmit( pEvent );
         }
         else
         {
            DIA_TR_INF( "pEvent is nullptr" );
         }
      }
      else
      {
         DIA_TR_INF( "pFunctor is nullptr" );
      }
   }
   else
   {
      DIA_TR_INF( "engineUds_p is nullptr" );
   }
}

void SecurityLevelAccess::onServiceResponseInternal( const bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      if( REQUEST_TYPE_COMPARE_KEY == mRequestType )
      { // acceptKey
         onKeyValidationResult( DIA_SUCCESS );
      }
      else
      {
         const ara::core::Vector<uint8_t>& responseData = serviceResponse.getResponseData();

         // GetSeed // vFsmCalculateSeed
         if( responseData.size() > 0 )
         {
            initializeSeed();
            mSeed = responseData;
            (void) acceptEvent( security::dia_SecurityLevelFSM::evOnSeedAvailable, nullptr );
         }
         else
         {
            DIA_TR_ERR( "call to service interface yielded empty response" );
            mErrorCode = DIA_E_GENERAL_REJECT;
         }
      }
   }
   else
   { // Negative Response
      if( REQUEST_TYPE_COMPARE_KEY == mRequestType )
      {
         onKeyValidationResult( VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() ) ); // for acceptkey
      }
      else
      {
         mErrorCode = VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() );
         notifySeedResult( mErrorCode, {} );
      }
   }
   mRequestType = REQUEST_TYPE_INVALID;
}

void SecurityLevelAccess::vOnCancel()
{
   DIA_TR_SCOPE();

   (void) acceptEvent( security::dia_SecurityLevelFSM::evCancel, nullptr );
}

tDiaResult SecurityLevelAccess::IActivatable_deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return DIA_SUCCESS;
}

void SecurityLevelAccess::vFsmCancelConfirmed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   notifyCancellationConfirmed();
   mIsCanceled = false;
}

void SecurityLevelAccess::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mIsCanceled = true;

   if( !processProxy )
   {
      DIA_TR_ERR( "processProxy is null" );
   }
   else
   {
      processProxy->cancel( ara_diag_instance_specifier_ );
   }

   (void) acceptEvent( security::dia_SecurityLevelFSM::evCancellationConfirmed, nullptr );
}

bool SecurityLevelAccess::isCanceled( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Return value=%u", mIsCanceled );

   return mIsCanceled;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
