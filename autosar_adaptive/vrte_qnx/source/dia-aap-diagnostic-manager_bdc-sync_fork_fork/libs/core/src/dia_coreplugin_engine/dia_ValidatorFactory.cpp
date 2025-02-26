/*!
 * \file
 *
 * \brief      Factory for Validators
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_ValidatorFactory.h>

#include <dia_ValidatorGeneric.h>
#include <dia_ValidatorComposite.h>
#include <dia_ValidatorPermissionCheckManufacturer.h>
#include <dia_ValidatorPermissionCheckSupplier.h>
#include <dia_defsUds.h>
#include <dia_IValidatorAuthentication.h>
#include <dia_InterfaceManager.h>
#include <dia_UdsMessageWrapper.h>

namespace dia {

namespace engine {

std::string const ValidatorFactory::sValidatorInternalMessageUDS { "ValidatorInternalMessageUDS" };
std::string const ValidatorFactory::sValidatorInternalMessage { "ValidatorInternalMessage" };
std::string const ValidatorFactory::sValidatorMinLength { "ValidatorMinLength" };
std::string const ValidatorFactory::sValidatorMaxLength_0x22 { "ValidatorMaxLength_0x22" };
std::string const ValidatorFactory::sValidatorTotalLength_0x14 { "ValidatorTotalLength_0x14" };
std::string const ValidatorFactory::sValidatorTotalLength { "ValidatorTotalLength" };
std::string const ValidatorFactory::sValidatorPermissionCheckManufacturer { "ValidatorPermissionCheckManufacturer" };
std::string const ValidatorFactory::sValidatorPermissionCheckSupplier { "ValidatorPermissionCheckSupplier" };
std::string const ValidatorFactory::sCompositeValidatorPreChecks { "CompositeValidatorPreChecks" };
std::string const ValidatorFactory::sValidatorProtocolUDS { "ValidatorProtocolUDS" };
std::string const ValidatorFactory::sValidatorSecurityAccessAllowedSubfunc { "ValidatorSecurityAccessAllowedSubFunc" };
std::string const ValidatorFactory::sValidatorSecurityAccessAllowedSID { "ValidatorSecurityAccessAllowedSID" };
std::string const ValidatorFactory::sValidatorSubfunctionSupportedInActiveSession { "ValidatorSubfunctionSupportedInActiveSession" };
std::string const ValidatorFactory::sValidatorServiceSupported { "ValidatorServiceSupported" };
std::string const ValidatorFactory::sValidatorServiceSupportedInActiveSession { "ValidatorServiceSupportedInActiveSession" };
std::string const ValidatorFactory::sValidatorSubfunctionSupported { "ValidatorSubfunctionSupported" };
std::string const ValidatorFactory::sValidatorSecurityAccessLengthRoutineControl { "ValidatorSecurityAccessLengthRoutineControl" };
std::string const ValidatorFactory::sValidatorAuthenticationService { "ValidatorAuthenticationService" };
std::string const ValidatorFactory::sValidatorAuthenticationSubfunction { "ValidatorAuthenticationSubfunction" };
std::string const ValidatorFactory::sValidatorAuthenticationDataIdentifiers { "ValidatorAuthenticationDataIdentifiers" };
std::string const ValidatorFactory::sValidatorAuthenticationDataIdentifiersDynamicallyDefined { "ValidatorAuthenticationDataIdentifiersDynamicallyDefined" };
std::string const ValidatorFactory::sValidatorAuthenticationRoutineControl { "ValidatorAuthenticationRoutineControl" };
std::string const ValidatorFactory::sValidatorAuthenticationReadDTC { "ValidatorAuthenticationReadDTC" };
std::string const ValidatorFactory::sValidatorAuthenticationClearDTC { "ValidatorAuthenticationClearDTC" };
std::string const ValidatorFactory::sCompositeValidatorDefault { "CompositeValidatorDefault" };
std::string const ValidatorFactory::sCompositeValidatorGeneralServerResponseBehaviour { "CompositeValidatorGeneralServerResponseBehaviour" };
std::string const ValidatorFactory::sCompositeValidatorGeneralServerResponseBehaviourSubFunction { "CompositeValidatorGeneralServerResponseBehaviourSubFunction" };
std::string const ValidatorFactory::sCompositeValidatorGeneralServerResponseWithSub { "CompositeValidatorGeneralServerResponseWithSubfunctionBehaviour" };
std::string const ValidatorFactory::sCompositeValidatorReadDataByIdentifier { "CompositeValidatorReadDataByIdentifier" };
std::string const ValidatorFactory::sCompositeValidatorWriteDataByIdentifier { "CompositeValidatorWriteDataByIdentifier" };
std::string const ValidatorFactory::sCompositeValidatorClearDTC { "CompositeValidatorClearDTC" };
std::string const ValidatorFactory::sCompositeValidatorRoutineControl { "CompositeValidatorRoutineControl" };
std::string const ValidatorFactory::sCompositeValidatorRequestDownload { "CompositeValidatorRequestDownload" };
std::string const ValidatorFactory::sCompositeValidatorTransferData { "CompositeValidatorTransferData" };
std::string const ValidatorFactory::sCompositeValidatorRequestFileTransfer { "CompositeValidatorRequestFileTransfer" };

std::string const ValidatorFactory::sCompositeValidatorAuthenticationReadDTC { "CompositeValidatorAuthenticationReadDTC" };
std::string const ValidatorFactory::sCompositeValidatorAuthenticationClearDTC { "CompositeValidatorAuthenticationClearDTC" };
std::string const ValidatorFactory::sCompositeValidatorAuthenticationSubfunction { "CompositeValidatorAuthenticationSubfunction" };


// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorProtocolUDS()
{
   // Generate Generic-Validator 'ValidatorProtocolUDS'
   auto validatorProtocolUDS = std::make_shared<ValidatorGeneric>( sValidatorProtocolUDS );

   validatorProtocolUDS->setValidationFunction(
      [validatorProtocolUDS] ( MessageBuffer const& msg)
         {
            return Validator::validateProtocol( *validatorProtocolUDS, msg );
         }
      );

   return validatorProtocolUDS;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorInternalMessageUDS()
{
   // Generate Generic-Validator 'ValidatorInternalMessageUDS'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorInternalMessageUDS );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };

            if( ( defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND == msg.getDataU8( 0 ) ) && ( !msg.isRequestInternal() ) )
            {
               retCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorInternalMessage()
{
   // Generate Generic-Validator 'ValidatorInternalMessage'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorInternalMessage );

   validator_sp->setValidationFunction(
      [validator_sp](MessageBuffer const& msg)
         {
            tDiaResult retCode{ DIA_SUCCESS };

            // \TODO: isInternal or isInternalRequest???
            if( msg.isInternal() && msg.isValidationSuppressed() )
            {
               retCode = DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS;
               DIA_TR_LAMBDA_INF( "Validator \"%s\": validation can be stopped because of internal message", validator_sp->getName().c_str() );
            }
            else
            {
               DIA_TR_LAMBDA_INF( "Validator \"%s\": validation ok, but maybe further validation is needed. Internal: %d supp: %d", validator_sp->getName().c_str(), msg.isInternal(), msg.isValidationSuppressed() );
            }

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorPermissionCheckManufacturer()
{
   // Generate Validator 'ValidatorPermissionCheckManufacturer'
   return std::make_shared<ValidatorPermissionCheckManufacturer>( sValidatorPermissionCheckManufacturer );
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSecurityAccessAllowedSubfunc()
{
   // Generate Generic-Validator 'ValidatorSecurityAccessAllowed'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorSecurityAccessAllowedSubfunc );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateSecurityAccessAllowedSubFunc( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSecurityAccessAllowedSID()
{
   // Generate Generic-Validator 'ValidatorSecurityAccessAllowed'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorSecurityAccessAllowedSID );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateSecurityAccessAllowedSID( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSubfunctionSupportedInActiveSession()
{
   // Generate Generic-Validator 'ValidatorSubfunctionSupported'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorSubfunctionSupportedInActiveSession );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateSubFunctionSupportedInActiveSession( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorServiceSupported()
{
   // Generate Generic-Validator 'ValidatorServiceSupported'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorServiceSupported );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateServiceSupported( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSubfunctionSupported()
{
   // Generate Generic-Validator 'ValidatorSubfunctionSupported'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorSubfunctionSupported );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateSubFunctionSupported( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorServiceSupportedInActiveSession()
{
   // Generate Generic-Validator 'ValidatorServiceSupportedInActiveSession'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorServiceSupportedInActiveSession );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateServiceSupportedInActiveSession( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorTotalLength()
{
   // Generate Generic-Validator 'ValidatorLength'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorTotalLength );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            return Validator::validateTotalLength( *validator_sp, msg );
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorMinLength()
{
   // Generate Generic-Validator 'ValidatorMinLength'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorMinLength );

   validator_sp->setValidationFunction( [validator_sp]( MessageBuffer const& msg )
         {
            return Validator::validateMinimumLength( *validator_sp, msg );
         }
                                        );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorMaxLength_0x22()
{
   // Generate Generic-Validator 'ValidatorMaxLength'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorMaxLength_0x22 );

   validator_sp->setValidationFunction( [validator_sp]( MessageBuffer const& msg )
         {
            return Validator::validateMaximumLength_0x22( *validator_sp, msg );
         }
                                        );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorTotalLength_0x14()
{
   // Generate Generic-Validator 'ValidatorTotalLength_0x14'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorTotalLength_0x14 );

   validator_sp->setValidationFunction( [validator_sp]( MessageBuffer const& msg )
         {
            return Validator::validateTotalLength_0x14( *validator_sp, msg );
         }
                                        );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorPermissionCheckSupplier()
{
   // Generate 'ValidatorPermissionCheckSupplier'
   return std::make_shared<ValidatorPermissionCheckSupplier>( sValidatorPermissionCheckSupplier );
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationService()
{
   // Generate Generic-Validator 'ValidatorAuthenticationService'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationService );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               retCode = pIValidatorAuthentication->validateAuthenticationService( msg.getTesterAddress(), msg.u8GetServiceId() );
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationSubfunction()
{
   // Generate Generic-Validator 'ValidatorAuthenticationSubfunction'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationSubfunction );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               uint8_t const subFunction { static_cast<uint8_t>( msg.u8GetSubServiceId() & dia::engine::defsUds::DIA_C_U8_UDS_SUBID_MASK ) };
               retCode = pIValidatorAuthentication->validateAuthenticationServiceAndSubfunction( msg.getTesterAddress(), msg.u8GetServiceId(), subFunction );
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationDataIdentifiers()
{
   // Generate Generic-Validator 'ValidatorAuthenticationDataIdentifiers'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationDataIdentifiers );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               std::vector<uint16_t> dataIDs;

               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

               if( defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER == sid )
               {
                  UdsWrapperReadDataByIdentifier wrapper( msg );
                  retCode = wrapper.getDataIdentifiers( dataIDs );
               }
               else if( defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER == sid )
               {
                  UdsWrapperWriteDataByIdentifier wrapper( msg );
                  retCode = wrapper.getDataIdentifiers( dataIDs );
               }
               else
               {
                  DIA_TR_LAMBDA_INF( "SID 0x%02x not supported", sid );
                  retCode = DIA_FAILED;
               }

               if( DIA_SUCCESS == retCode )
               {
                  retCode = pIValidatorAuthentication->validateAuthenticationDataIdentifiers( msg.getTesterAddress(), msg.u8GetServiceId(), dataIDs );
               }
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationDataIdentifiersDynamicallyDefined()
{
   // Generate Generic-Validator 'ValidatorAuthenticationDataIdentifiersDynamicallyDefined'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationDataIdentifiersDynamicallyDefined );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               std::vector<uint16_t> dataIDs;

               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

               if( defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER == sid )
               {
                  UdsWrapperReadDataByIdentifier wrapper( msg );
                  retCode = wrapper.getDataIdentifiers( dataIDs );
               }
               else if( defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER == sid )
               {
                  UdsWrapperWriteDataByIdentifier wrapper( msg );
                  retCode = wrapper.getDataIdentifiers( dataIDs );
               }
               else
               {
                  DIA_TR_LAMBDA_INF( "SID 0x%02x not supported", sid );
                  retCode = DIA_FAILED;
               }

               if( DIA_SUCCESS == retCode )
               {
                  retCode = pIValidatorAuthentication->validateAuthenticationDataIdentifiersDynamicallyDefined( msg.getTesterAddress(), msg.u8GetServiceId(), dataIDs );
               }
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationRoutineControl()
{
   // Generate Generic-Validator 'ValidatorAuthenticationRoutineControl'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationRoutineControl );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               UdsWrapperRoutineControl wrapper( msg );
               uint8_t msb { 0x00U };
               uint8_t lsb { 0x00U };

               if( DIA_SUCCESS == wrapper.getRoutineIdentifier( msb, lsb ) )
               {
                  uint16_t routineId { static_cast<uint16_t>( ( msb << 8U ) + lsb ) };
                  uint8_t const subFunction { static_cast<uint8_t>( msg.u8GetSubServiceId() & dia::engine::defsUds::DIA_C_U8_UDS_SUBID_MASK ) };
                  retCode = pIValidatorAuthentication->validateAuthenticationRoutineControl( msg.getTesterAddress(), msg.u8GetServiceId(), subFunction, routineId );
               }
               else
               {
                  DIA_TR_ERR( "Unable to determine routine identifiers" );
                  retCode = DIA_FAILED;
               }
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationReadDTC()
{
   // Generate Generic-Validator 'ValidatorAuthenticationReadDTC'
   auto validator_sp = std::make_shared<ValidatorComposite>( sValidatorAuthenticationReadDTC );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            uint8_t memSelection { 0x01U };    // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else
            bool isNecessary { false };
            retCode = UdsWrapperReadDtcInformation( msg ).getMemSelectionValue( memSelection, isNecessary );

            if( DIA_SUCCESS == retCode )
            {
               if( isNecessary )
               {
                  if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
                  {
                     retCode = pIValidatorAuthentication->validateAuthenticationReadDTC( msg.getTesterAddress(), memSelection );
                  }
                  else
                  {
                     DIA_TR_LAMBDA_ERR( "pIValidatorAuthentication is nullptr" );
                     retCode = DIA_FAILED;
                  }
               }
               else
               {
                  DIA_TR_LAMBDA_INF( "No MEMYS necessary for the subfunction" );
               }
            }
            else
            {
               DIA_TR_LAMBDA_ERR( "Error in reading memSelection value from UDS message" );
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationReadDTC()
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationReadDTC );

   // Validation function checks if the service id is 'ReadDTC' (0x19)
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // add subfunction validators
   (void) validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationReadDTC() );

   return validator_sp;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationReadDTC( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getCompositeValidatorAuthenticationReadDTC() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPreChecks( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getCompositeValidatorPreChecks() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorInternalMessage( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorInternalMessage() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPermissionCheckManufacturer( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const isPermissionCheckManufacturerOn )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( isPermissionCheckManufacturerOn )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorPermissionCheckManufacturer() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorServiceSupported( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorServiceSupported() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSubfunctionSupported( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorSubfunctionSupported() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationService( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationService() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationDataIdentifiers( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationDataIdentifiers() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationDynamicallyDefinedIdentifiers( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationDataIdentifiersDynamicallyDefined() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationSubfunction() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationRoutineControl( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationRoutineControl() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorServiceSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorServiceSupportedInActiveSession() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorMinLength( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorMinLength() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorMaxLength_0x22( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorMaxLength_0x22() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorTotalLength_0x14( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( nullptr != f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorTotalLength_0x14() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------
tDiaResult ValidatorFactory::addValidatorTotalLength( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorTotalLength() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSubfunctionSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorSubfunctionSupportedInActiveSession() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

/**
 * Calls addValidatorSubfunctionSupportedInActiveSession because the 'Subfunction' check means internally
 * more than check only on the UDS-Subfunction. It checks also e.g. the RoutineIdentifier (RID).
 */
tDiaResult ValidatorFactory::addValidatorRidSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   return addValidatorSubfunctionSupportedInActiveSession( f_validator_sp );
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorDidSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal1 { DIA_SUCCESS };
   tDiaResult retVal2 { DIA_SUCCESS };

   retVal1 = addValidatorSubfunctionSupported( f_validator_sp );
   retVal2 = addValidatorSubfunctionSupportedInActiveSession( f_validator_sp );

   if( DIA_SUCCESS != retVal1 )
   {
      DIA_TR_ERR( "Error in adding f_validator_sp ValidatorSubfunctionSupported" );

      return retVal1;
   }

   return retVal2;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSecurityAccessAllowedSubFunc( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( getValidatorSecurityAccessAllowedSubfunc() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSecurityAccessAllowedSID( std::shared_ptr<ValidatorComposite> f_validator_sp )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      retVal = f_validator_sp->addValidator( getValidatorSecurityAccessAllowedSID() );
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPermissionCheckSupplier( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const isPermissionCheckSupplierOn )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( isPermissionCheckSupplierOn )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getValidatorPermissionCheckSupplier() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorPreChecks()
{
   // Generate Composite-Validator 'ValidatorPreChecks'
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorPreChecks );

   (void) validator_sp->addValidator( getValidatorProtocolUDS() );
   (void) validator_sp->addValidator( getValidatorInternalMessageUDS() );

   return validator_sp;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationClearDTC()
{
   // Generate Generic-Validator 'ValidatorAuthenticationClearDTC'
   auto validator_sp = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationClearDTC );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            tDiaResult retCode { DIA_SUCCESS };
            IValidatorAuthentication* pIValidatorAuthentication { nullptr };

            if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
            {
               uint8_t memSelection { 0x01U };    // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else
               bool available { false };
               retCode = UdsWrapperClearDtcInformation( msg ).getMemSelectionValue( memSelection, available );

               if( DIA_SUCCESS == retCode )
               {
                  if( available )
                  {
                     retCode = pIValidatorAuthentication->validateAuthenticationClearDTC( msg.getTesterAddress(), memSelection );
                  }
                  else
                  {
                     DIA_TR_INF( "No MEMYS available in the message" );
                  }
               }
               else
               {
                  DIA_TR_ERR( "Error in reading memSelection value from UDS message" );
               }
            }
            else
            {
               DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
               retCode = DIA_FAILED;
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator_sp->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

            return retCode;
         }
      );

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for generating a composite validator_sp for AuthenticationClearDTC.
 * It is assumed that the Authentication Service is available in case
 * of calling this method, therefore the parameter 'serviceIsSupported_Authentication'
 * for the calls of the 'add'-Methods is set hard coded to 'true' here.
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationClearDTC()
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationClearDTC );

   // Validation function checks if the service id is 'ClearDTC' (0x14)
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // add subfunction validators
   (void) validator_sp->addValidator( ValidatorFactory::getValidatorAuthenticationClearDTC() );

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for adding a composite f_validator_sp for AuthenticationClearDTC in
 * a comfortable way to an existing composite f_validator_sp.
 */
tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationClearDTC( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getCompositeValidatorAuthenticationClearDTC() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for generating a composite validator_sp for AuthenticationSubfunction.
 * It is assumed that the Authentication Service is available in case
 * of calling this method, therefore the parameter 'serviceIsSupported_Authentication'
 * for the calls of the 'add'-Methods is set hard coded to 'true' here.
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationSubfunction()
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationSubfunction );

   (void) addValidatorAuthenticationSubfunction( validator_sp, true );
   (void) addCompositeValidatorAuthenticationReadDTC( validator_sp, true );

   return validator_sp;
}

/*
 * Helper method for adding a composite f_validator_sp for AuthenticationSubfunction in
 * a comfortable way to an existing composite f_validator_sp.
 */
tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( f_validator_sp )
   {
      if( serviceIsSupported_Authentication )
      {
         retVal = f_validator_sp->addValidator( ValidatorFactory::getCompositeValidatorAuthenticationSubfunction() );
      }
   }
   else
   {
      DIA_TR_ERR( "f_validator_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

/*
 * figure 5 of ISO 14229-1:2020(E) - General server response behaviour - part 1
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1
(
   bool const isPermissionCheckManufacturerOn
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseBehaviour );

   // ValidationFunction will be left empty

   // subfunction validators

   // Pre-Checks: ProtocolUDS / InternalMessageUDS
   (void) addValidatorPreChecks( validator_sp );
   (void) addValidatorInternalMessage( validator_sp );

   // Opt: Server is busy
   // diagnostic request cannot be accepted because another diagnostic task is already requested and in progress by a different client
   // N/A

   // manufacturer specific failure detected ?
   (void) addValidatorPermissionCheckManufacturer( validator_sp, isPermissionCheckManufacturerOn );

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 5 of ISO 14229-1:2020(E) - General server response behaviour - part 2
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2
(
   bool const isPermissionCheckSupplierOn,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseBehaviourSubFunction );

   // SID supported ?
   (void) addValidatorServiceSupported( validator_sp );

   // Authentication check OK ?
   (void) addValidatorAuthenticationService( validator_sp, serviceIsSupported_Authentication );

   // SID supported in active session ?
   (void) addValidatorServiceSupportedInActiveSession( validator_sp );

   // Opt: SID security check OK ?
   (void) addValidatorSecurityAccessAllowedSID( validator_sp );

   // Opt: Secure data transmission required ?
   // A_Mtype != secure
   // N/A

   // Opt: Secure data transmission required ?
   // A_MType == secure
   // N/A

   // Supplier specific failure detected ?
   (void) addValidatorPermissionCheckSupplier( validator_sp, isPermissionCheckSupplierOn );

   // Service with SubFunction, but not SID 0x31 ?
   // YES => 1 ( figure 6 )
   // NO => Specific SID CHECK ( figure 20, figure 26, figure 30 )

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 6 of ISO 14229-1:2020(E) - General server response behaviour for request messages with SubFunction parameter
 * (not relevant for RoutineControl (0x31) and Services without SubFunction)
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorGeneralServerResponseWithSubfunctionBehaviour
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseWithSub );

   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

            if( ( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL == sid ) ||
                ( !msg.isWithSubfunction() ) )
            {
               validator_sp->setIsComplete( true );
            }
            else
            {
               validator_sp->setIsComplete( false );
            }
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Minimum length check
   (void) addValidatorMinLength( validator_sp );

   // SubFunction supported ever for the SID ?
   (void) addValidatorSubfunctionSupported( validator_sp );

   // Authentication check OK ?
   (void) addCompositeValidatorAuthenticationSubfunction( validator_sp, serviceIsSupported_Authentication );

   // SubFunction supported in active session for the SID ?
   (void) addValidatorSubfunctionSupportedInActiveSession( validator_sp );

   // Opt: SubFunction security check OK ?
   (void) addValidatorSecurityAccessAllowedSubFunc( validator_sp );

   // Opt: request sequence respected for the SubFunction
   // N/A

   // Manufacturer -/ supplier - specific check
   // N/A

   // => Specific SID CHECK ( figure 20, figure 26, figure 30 )

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 20 of ISO 14229-1:2020(E) - NRC handling for ReadDataByIdentifier service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorReadDataByIdentifier
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorReadDataByIdentifier );

   // Validation function checks if the service id is 'ReadDataByIdentifier' (0x22)
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // add subfunction validators

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check (\todo + modulo 2 division)
   // minimum length is 3 byte (SI + DID)
   (void) addValidatorMinLength( validator_sp );

   // Maximum length check
   // maximum length is 1 byte (SI) + 2*n bytes (DID(s))
   (void) addValidatorMaxLength_0x22( validator_sp );

   // DID # support service 22 in active session
   (void) addValidatorDidSupportedInActiveSession( validator_sp );

   // Authentication OK?
   (void) addValidatorAuthenticationDataIdentifiers( validator_sp, serviceIsSupported_Authentication );

   // DID # Security check OK?
   (void) addValidatorSecurityAccessAllowedSubFunc( validator_sp );

   // Opt: DID#n condition check ok?

   // Further DID available
   // N/A

   // At least one DID is supported in the active session
   // N/A

   // Total response length exceeded (available in the server)
   // N/A

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 26 of ISO 14229-1:2020(E) - NRC handling for WriteDataByIdentifier service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorWriteDataByIdentifier
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorWriteDataByIdentifier );

   // Validation function checks if the service id is 'WriteDataByIdentifier' (0x2E)
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // add subfunction validators

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check
   // minimum length is 4 byt (SI + DID + DREC)
   (void) addValidatorMinLength( validator_sp );

   // DID supports service 0x2E in active session
   (void) addValidatorDidSupportedInActiveSession( validator_sp );

   // Total length check
   // total length is 3 byte (SI + DID) + nth byte DREC
   (void) addValidatorTotalLength( validator_sp );

   // Authentication check OK?
   (void) addValidatorAuthenticationDataIdentifiers( validator_sp, serviceIsSupported_Authentication );

   // DID security check OK ?
   (void) addValidatorSecurityAccessAllowedSubFunc( validator_sp );

   // Opt: DID condition check ok ?

   // DataRecord is valid ?
   // N/A

   // Was correctly altered into servers's memory ?
   // N/A

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 28 of ISO 14229-1:2020(E) - NRC handling for ClearDiagnosticInformation service
 */

std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorClearDTC
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorClearDTC );

   // Validation function checks if the service id is 'ClearDiagnosticInformation' (0x14)
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // minimum length is 4 byte (CDTCI + GODTC_)
   // maximum length is 5 byte (CDTCI + GODTC_ + MemSel)
   (void) addValidatorTotalLength_0x14( validator_sp );

   // Authentication OK?
   (void) addCompositeValidatorAuthenticationClearDTC( validator_sp, serviceIsSupported_Authentication );

   // Further checks are performed at ServiceHandler

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 30 of ISO 14229-1:2020(E) - NRC handling for RoutineControl service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorRoutineControl
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorRoutineControl );

   // Validation function checks if the service id is 'RoutineControl' (0x31).
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& msg)
         {
            uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check
   // at least 4 (SI + SubFunction + RID Parameter)
   (void) addValidatorMinLength( validator_sp );

   // RID supported in active session
   (void) addValidatorRidSupportedInActiveSession( validator_sp );

   // Authentication check ok ?
   (void) addValidatorAuthenticationRoutineControl( validator_sp, serviceIsSupported_Authentication );

   // RID security check OK ?
   (void) addValidatorSecurityAccessAllowedSubFunc( validator_sp );

   // SubFunction supported for routineIdentifier ?
   (void) addValidatorSubfunctionSupported( validator_sp );

   // Total length check
   // 1 byte SI + 1 byte SF + 2 byte RID + nth byte routineControlOptionRecord required for the specific RID
   (void) addValidatorTotalLength( validator_sp );

   // Opt: ConditionCheck
   // optional condition check independent from data content
   // N/A

   // RoutineControl-OptionRecord contains valid data for the requested RID
   // N/A

   // Opt: ConditionCheck
   // N/A

   // Opt: Request sequence respected for the RID ?
   // N/A

   // Manufacturer/Supplier specific check
   // This is not supported according to a known limitation in Specification of Diagnostics AUTOSAR AP 22-11
   // (void) addValidatorPermissionCheckManufacturer( validator_sp, isPermissionCheckManufacturerOn );
   // (void) addValidatorPermissionCheckSupplier( validator_sp, isPermissionCheckSupplierOn );

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 31 of ISO 14229-1:2020(E) - NRC handling for RequestDownload service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorRequestDownload
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const /*serviceIsSupported_Authentication*/
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorRequestDownload );

   // Validation function checks if the service id is 'RequestDownload' (0x34).
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& f_msg)
         {
            uint8_t const sid { f_msg.u8GetServiceId() };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check
   // at least 5 (SI + DFI_ + ALFID + minimum MA_ + minimum MS_)
   (void) addValidatorMinLength( validator_sp );

   // The following checks are supported by application
   // N/A

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 33 of ISO 14229-1:2020(E) - NRC handling for TransferData service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorTransferData
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const /*serviceIsSupported_Authentication*/
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorTransferData );

   // Validation function checks if the service id is 'TransferData' (0x36).
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& f_msg)
         {
            uint8_t const sid { f_msg.u8GetServiceId() };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_TRANSFER_DATA != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check
   // at least 2 (SI + BSC)
   (void) addValidatorMinLength( validator_sp );

   // The following checks are supported by application
   // N/A

   return validator_sp;
}

// ----------------------------------------------------------------------------

/*
 * figure 35 of ISO 14229-1:2020(E) - NRC handling for RequestFileTransfer service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorRequestFileTransfer
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const /*serviceIsSupported_Authentication*/
)
{
   auto validator_sp = std::make_shared<ValidatorComposite>( sCompositeValidatorRequestFileTransfer );

   // Validation function checks if the service id is 'RequestFileTransfer' (0x38).
   // If yes, then the completion flag will be set to false to enable the subfunction checks.
   validator_sp->setValidationFunction(
      [validator_sp] ( MessageBuffer const& f_msg)
         {
            uint8_t const sid { f_msg.u8GetServiceId() };
            validator_sp->setIsComplete( defsUds::DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER != sid );
            DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator_sp->getName().c_str(), validator_sp->getIsComplete() );

            return DIA_SUCCESS;
         }
      );

   // Pre-Checks: ProtocolUDS / InternalMessageUds
   (void) addValidatorPreChecks( validator_sp );

   // Minimum length check
   // at least 5 (SI + MOOP + FPL_B1 + FPL_B2 + FP_B1)
   (void) addValidatorMinLength( validator_sp );

   // The following checks are supported by application
   // N/A

   return validator_sp;
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
