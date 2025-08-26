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
std::string const ValidatorFactory::sCompositeValidatorRoutineControl { "CompositeValidatorRoutineControl" };

std::string const ValidatorFactory::sCompositeValidatorAuthenticationReadDTC { "CompositeValidatorAuthenticationReadDTC" };
std::string const ValidatorFactory::sCompositeValidatorAuthenticationClearDTC { "CompositeValidatorAuthenticationClearDTC" };
std::string const ValidatorFactory::sCompositeValidatorAuthenticationSubfunction { "CompositeValidatorAuthenticationSubfunction" };


// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorProtocolUDS()
{
   // Generate Generic-Validator 'ValidatorProtocolUDS'
   auto validatorProtocolUDS = std::make_shared<ValidatorGeneric>( sValidatorProtocolUDS );

   if( validatorProtocolUDS )
   {
      validatorProtocolUDS->setValidationFunction(
         [validatorProtocolUDS] ( MessageBuffer const& msg)
            {
               return Validator::validateProtocol( *validatorProtocolUDS, msg );
            }
         );
   }

   return validatorProtocolUDS;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorInternalMessageUDS()
{
   // Generate Generic-Validator 'ValidatorInternalMessageUDS'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorInternalMessageUDS );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               tDiaResult retCode { DIA_SUCCESS };

               if( ( defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND == msg.getDataU8( 0 ) ) && ( !msg.isRequestInternal() ) )
               {
                  retCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED;
               }
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorInternalMessage()
{
   // Generate Generic-Validator 'ValidatorInternalMessage'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorInternalMessage );

   if( validator )
   {
      validator->setValidationFunction(
         [validator](MessageBuffer const& msg)
            {
               tDiaResult retCode{ DIA_SUCCESS };

               // \TODO: isInternal or isInternalRequest???
               if( msg.isInternal() && msg.isValidationSuppressed() )
               {
                  retCode = DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS;
                  DIA_TR_LAMBDA_INF( "Validator \"%s\": validation can be stopped because of internal message", validator->getName().c_str() );
               }
               else
               {
                  DIA_TR_LAMBDA_INF( "Validator \"%s\": validation ok, but maybe further validation is needed. Internal: %d supp: %d", validator->getName().c_str(), msg.isInternal(), msg.isValidationSuppressed() );
               }

               return retCode;
            }
         );
   }

   return validator;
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
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorSecurityAccessAllowedSubfunc );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateSecurityAccessAllowedSubFunc( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSecurityAccessAllowedSID()
{
   // Generate Generic-Validator 'ValidatorSecurityAccessAllowed'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorSecurityAccessAllowedSID );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateSecurityAccessAllowedSID( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSubfunctionSupportedInActiveSession()
{
   // Generate Generic-Validator 'ValidatorSubfunctionSupported'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorSubfunctionSupportedInActiveSession );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateSubFunctionSupportedInActiveSession( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorServiceSupported()
{
   // Generate Generic-Validator 'ValidatorServiceSupported'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorServiceSupported );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateServiceSupported( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorSubfunctionSupported()
{
   // Generate Generic-Validator 'ValidatorSubfunctionSupported'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorSubfunctionSupported );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateSubFunctionSupported( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorServiceSupportedInActiveSession()
{
   // Generate Generic-Validator 'ValidatorServiceSupportedInActiveSession'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorServiceSupportedInActiveSession );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateServiceSupportedInActiveSession( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorTotalLength()
{
   // Generate Generic-Validator 'ValidatorLength'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorTotalLength );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               return Validator::validateTotalLength( *validator, msg );
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorMinLength()
{
   // Generate Generic-Validator 'ValidatorMinLength'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorMinLength );

   if( validator )
   {
      validator->setValidationFunction( [validator]( MessageBuffer const& msg )
            {
               return Validator::validateMinimumLength( *validator, msg );
            } );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorMaxLength_0x22()
{
   // Generate Generic-Validator 'ValidatorMaxLength'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorMaxLength_0x22 );

   if( validator )
   {
      validator->setValidationFunction( [validator]( MessageBuffer const& msg )
            {
               return Validator::validateMaximumLength_0x22( *validator, msg );
            } );
   }

   return validator;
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
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationService );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationSubfunction()
{
   // Generate Generic-Validator 'ValidatorAuthenticationSubfunction'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationSubfunction );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               tDiaResult retCode { DIA_SUCCESS };
               IValidatorAuthentication* pIValidatorAuthentication { nullptr };

               if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
               {
                  retCode = pIValidatorAuthentication->validateAuthenticationServiceAndSubfunction( msg.getTesterAddress(), msg.u8GetServiceId(), msg.u8GetSubServiceId() );
               }
               else
               {
                  DIA_TR_WRN( "pIValidatorAuthentication is nullptr" );
                  retCode = DIA_FAILED;
               }
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationDataIdentifiers()
{
   // Generate Generic-Validator 'ValidatorAuthenticationDataIdentifiers'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationDataIdentifiers );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationDataIdentifiersDynamicallyDefined()
{
   // Generate Generic-Validator 'ValidatorAuthenticationDataIdentifiersDynamicallyDefined'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationDataIdentifiersDynamicallyDefined );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationRoutineControl()
{
   // Generate Generic-Validator 'ValidatorAuthenticationRoutineControl'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationRoutineControl );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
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
                     std::vector<uint16_t> routineIDs { static_cast<uint16_t>( ( msb << 8U ) + lsb ) };
                     retCode = pIValidatorAuthentication->validateAuthenticationRoutineControl( msg.getTesterAddress(), msg.u8GetServiceId(), routineIDs );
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationReadDTC()
{
   // Generate Generic-Validator 'ValidatorAuthenticationReadDTC'
   auto validator = std::make_shared<ValidatorComposite>( sValidatorAuthenticationReadDTC );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               tDiaResult retCode { DIA_SUCCESS };
               IValidatorAuthentication* pIValidatorAuthentication { nullptr };

               uint8_t memSelection { 0x01U }; // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationReadDTC()
{
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationReadDTC );

   if( validator )
   {
      // Validation function checks if the service id is 'ReadDTC' (0x19)
      // If yes, then the completion flag will be set to false to enable the subfunction checks.
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
               validator->setIsComplete( defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO != sid );
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // add subfunction validators
      auto validatorAuthenticationReadDTC = ValidatorFactory::getValidatorAuthenticationReadDTC();

      if( validatorAuthenticationReadDTC )
      {
         (void) validator->addValidator( validatorAuthenticationReadDTC );
      }
   }

   return validator;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationReadDTC( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto validatorAuthenticationReadDTC = ValidatorFactory::getCompositeValidatorAuthenticationReadDTC();

         if( validatorAuthenticationReadDTC )
         {
            retVal = validator->addValidator( validatorAuthenticationReadDTC );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPreChecks( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorPreChecks = ValidatorFactory::getCompositeValidatorPreChecks();

      if( validatorPreChecks )
      {
         retVal = validator->addValidator( validatorPreChecks );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorInternalMessage( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorInternalMsg = ValidatorFactory::getValidatorInternalMessage();

      if( validatorInternalMsg )
      {
         retVal = validator->addValidator( validatorInternalMsg );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPermissionCheckManufacturer( std::shared_ptr<ValidatorComposite> validator, bool const isPermissionCheckManufacturerOn )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( isPermissionCheckManufacturerOn )
      {
         auto validatorPermissionCheckManufacturer = ValidatorFactory::getValidatorPermissionCheckManufacturer();

         if( validatorPermissionCheckManufacturer )
         {
            retVal = validator->addValidator( validatorPermissionCheckManufacturer );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorServiceSupported( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorServiceSupported = ValidatorFactory::getValidatorServiceSupported();

      if( validatorServiceSupported )
      {
         retVal = validator->addValidator( validatorServiceSupported );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSubfunctionSupported( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto ValidatorSubfunctionSupported = ValidatorFactory::getValidatorSubfunctionSupported();

      if( ValidatorSubfunctionSupported )
      {
         retVal = validator->addValidator( ValidatorSubfunctionSupported );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationService( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto validatorAuthenticationService = ValidatorFactory::getValidatorAuthenticationService();

         if( validatorAuthenticationService )
         {
            retVal = validator->addValidator( validatorAuthenticationService );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto validatorAuthenticationSubfunction = ValidatorFactory::getValidatorAuthenticationSubfunction();

         if( validatorAuthenticationSubfunction )
         {
            retVal = validator->addValidator( validatorAuthenticationSubfunction );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorAuthenticationRoutineControl( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto validatorAuthenticationRoutineControl = ValidatorFactory::getValidatorAuthenticationRoutineControl();

         if( validatorAuthenticationRoutineControl )
         {
            retVal = validator->addValidator( validatorAuthenticationRoutineControl );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorServiceSupportedInActiveSession( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorServiceSupportedInActiveSession = ValidatorFactory::getValidatorServiceSupportedInActiveSession();

      if( validatorServiceSupportedInActiveSession )
      {
         retVal = validator->addValidator( validatorServiceSupportedInActiveSession );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorMinLength( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorMinLength = ValidatorFactory::getValidatorMinLength();

      if( validatorMinLength )
      {
         retVal = validator->addValidator( validatorMinLength );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorMaxLength_0x22( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorMaxLength_0x22 = ValidatorFactory::getValidatorMaxLength_0x22();

      if( validatorMaxLength_0x22 )
      {
         retVal = validator->addValidator( validatorMaxLength_0x22 );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------
tDiaResult ValidatorFactory::addValidatorTotalLength( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorTotalLength = ValidatorFactory::getValidatorTotalLength();

      if( validatorTotalLength )
      {
         retVal = validator->addValidator( validatorTotalLength );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSubfunctionSupportedInActiveSession( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto ValidatorSubfunctionSupportedInActiveSession = ValidatorFactory::getValidatorSubfunctionSupportedInActiveSession();

      if( ValidatorSubfunctionSupportedInActiveSession )
      {
         retVal = validator->addValidator( ValidatorSubfunctionSupportedInActiveSession );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

/**
 * Calls addValidatorSubfunctionSupportedInActiveSession because the 'Subfunction' check means internally
 * more than check only on the UDS-Subfunction. It checks also e.g. the RoutineIdentifier (RID).
 */
tDiaResult ValidatorFactory::addValidatorRidSupportedInActiveSession( std::shared_ptr<ValidatorComposite> validator )
{
   return addValidatorSubfunctionSupportedInActiveSession( validator );
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSecurityAccessAllowedSubFunc( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorSecurityAccessAllowedSubFunc = getValidatorSecurityAccessAllowedSubfunc();

      if( validatorSecurityAccessAllowedSubFunc )
      {
         retVal = validator->addValidator( validatorSecurityAccessAllowedSubFunc );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorSecurityAccessAllowedSID( std::shared_ptr<ValidatorComposite> validator )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      auto validatorSecurityAccessAllowedSID = getValidatorSecurityAccessAllowedSID();

      if( validatorSecurityAccessAllowedSID )
      {
         retVal = validator->addValidator( validatorSecurityAccessAllowedSID );
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult ValidatorFactory::addValidatorPermissionCheckSupplier( std::shared_ptr<ValidatorComposite> validator, bool const isPermissionCheckSupplierOn )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( isPermissionCheckSupplierOn )
      {
         auto validatorPermissionCheckSupplier = ValidatorFactory::getValidatorPermissionCheckSupplier();

         if( validatorPermissionCheckSupplier )
         {
            retVal = validator->addValidator( validatorPermissionCheckSupplier );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorPreChecks()
{
   // Generate Composite-Validator 'ValidatorPreChecks'
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorPreChecks );

   if( validator )
   {
      auto validatorProtocolUDS = getValidatorProtocolUDS();

      if( validatorProtocolUDS )
      {
         (void) validator->addValidator( validatorProtocolUDS );
      }
      auto validatorInternalMsgUDS = getValidatorInternalMessageUDS();

      if( validatorInternalMsgUDS )
      {
         (void) validator->addValidator( validatorInternalMsgUDS );
      }
   }

   return validator;
}

// ----------------------------------------------------------------------------

std::shared_ptr<Validator> ValidatorFactory::getValidatorAuthenticationClearDTC()
{
   // Generate Generic-Validator 'ValidatorAuthenticationClearDTC'
   auto validator = std::make_shared<ValidatorGeneric>( sValidatorAuthenticationClearDTC );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               tDiaResult retCode { DIA_SUCCESS };
               IValidatorAuthentication* pIValidatorAuthentication { nullptr };

               if( DIA_SUCCESS == ukernel::queryInterface<IValidatorAuthentication>( &pIValidatorAuthentication ) && ( nullptr != pIValidatorAuthentication ) )
               {
                  uint8_t memSelection { 0x01U }; // \todo equal DEM_PRIMARY_MEMORY_ID, should be property or anything else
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
               DIA_TR_LAMBDA_INF( "Validator \"%s\": result: %s", validator->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

               return retCode;
            }
         );
   }

   return validator;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for generating a composite validator for AuthenticationClearDTC.
 * It is assumed that the Authentication Service is available in case
 * of calling this method, therefore the parameter 'serviceIsSupported_Authentication'
 * for the calls of the 'add'-Methods is set hard coded to 'true' here.
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationClearDTC()
{
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationClearDTC );

   if( validator )
   {
      // Validation function checks if the service id is 'ClearDTC' (0x14)
      // If yes, then the completion flag will be set to false to enable the subfunction checks.
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
               validator->setIsComplete( defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO != sid );
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // add subfunction validators
      auto validatorAuthenticationClearDTC = ValidatorFactory::getValidatorAuthenticationClearDTC();

      if( validatorAuthenticationClearDTC )
      {
         (void) validator->addValidator( validatorAuthenticationClearDTC );
      }
   }

   return validator;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for adding a composite validator for AuthenticationReadDTC in
 * a comfortable way to an existing composite validator.
 */
tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationClearDTC( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto validatorAuthenticationClearDTC = ValidatorFactory::getCompositeValidatorAuthenticationClearDTC();

         if( validatorAuthenticationClearDTC )
         {
            retVal = validator->addValidator( validatorAuthenticationClearDTC );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

/*
 * Helper method for generating a composite validator for AuthenticationSubfunction.
 * It is assumed that the Authentication Service is available in case
 * of calling this method, therefore the parameter 'serviceIsSupported_Authentication'
 * for the calls of the 'add'-Methods is set hard coded to 'true' here.
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorAuthenticationSubfunction()
{
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorAuthenticationSubfunction );

   if( validator )
   {
      (void) addValidatorAuthenticationSubfunction( validator, true );
      (void) addCompositeValidatorAuthenticationReadDTC( validator, true );
      (void) addCompositeValidatorAuthenticationClearDTC( validator, true );
   }

   return validator;
}

/*
 * Helper method for adding a composite validator for AuthenticationSubfunction in
 * a comfortable way to an existing composite validator.
 */
tDiaResult ValidatorFactory::addCompositeValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> validator, bool const serviceIsSupported_Authentication )
{
   tDiaResult retVal { DIA_SUCCESS };

   if( validator )
   {
      if( serviceIsSupported_Authentication )
      {
         auto compositeValidatorAuthenticationSubfunction = ValidatorFactory::getCompositeValidatorAuthenticationSubfunction();

         if( compositeValidatorAuthenticationSubfunction )
         {
            retVal = validator->addValidator( compositeValidatorAuthenticationSubfunction );
         }
      }
   }
   else
   {
      DIA_TR_ERR( "validator is nullptr" );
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
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseBehaviour );

   if( validator )
   {
      // ValidationFunction will be left empty

      // subfunction validators

      // Pre-Checks: ProtocolUDS / InternalMessageUDS
      (void) addValidatorPreChecks( validator );
      (void) addValidatorInternalMessage( validator );

      // Opt: Server is busy
      // diagnostic request cannot be accepted because another diagnostic task is already requested and in progress by a different client
      // N/A

      // manufacturer specific failure detected ?
      (void) addValidatorPermissionCheckManufacturer( validator, isPermissionCheckManufacturerOn );
   }

   return validator;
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
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseBehaviourSubFunction );

   if( validator )
   {
      // SID supported ?
      (void) addValidatorServiceSupported( validator );

      // Authentication check OK ?
      (void) addValidatorAuthenticationService( validator, serviceIsSupported_Authentication );

      // SID supported in active session ?
      (void) addValidatorServiceSupportedInActiveSession( validator );

      // Opt: SID security check OK ?
      (void) addValidatorSecurityAccessAllowedSID( validator );

      // Opt: Secure data transmission required ?
      // A_Mtype != secure
      // N/A

      // Opt: Secure data transmission required ?
      // A_MType == secure
      // N/A

      // Supplier specific failure detected ?
      (void) addValidatorPermissionCheckSupplier( validator, isPermissionCheckSupplierOn );

      // Service with SubFunction, but not SID 0x31 ?
      // YES => 1 ( figure 6 )
      // NO => Specific SID CHECK ( figure 20, figure 26, figure 30 )
   }

   return validator;
}

// ----------------------------------------------------------------------------

/*
 * figure 6 of ISO 14229-1:2020(E) - General server response behaviour for request messages with SubFunction parameter
 * (only relevant for non RoutineControl (0x31) -Services)
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorGeneralServerResponseWithSubfunctionBehaviour
(
   bool const /*isPermissionCheckManufacturerOn*/,
   bool const /*isPermissionCheckSupplierOn*/,
   bool const serviceIsSupported_Authentication
)
{
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorGeneralServerResponseWithSub );

   if( validator )
   {
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

               if( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL == sid )
               {
                  validator->setIsComplete( true );
               }
               else
               {
                  validator->setIsComplete( false );
               }
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // Minimum length check
      (void) addValidatorMinLength( validator );

      // SubFunction supported ever for the SID ?
      (void) addValidatorSubfunctionSupported( validator );

      // Authentication check OK ?
      (void) addCompositeValidatorAuthenticationSubfunction( validator, serviceIsSupported_Authentication );

      // SubFunction supported in active session for the SID ?
      (void) addValidatorSubfunctionSupportedInActiveSession( validator );

      // Opt: SubFunction security check OK ?
      (void) addValidatorSecurityAccessAllowedSubFunc( validator );

      // Opt: request sequence respected for the SubFunction
      // N/A

      // Manufacturer -/ supplier - specific check
      // N/A

      // => Specific SID CHECK ( figure 20, figure 26, figure 30 )
   }

   return validator;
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
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorReadDataByIdentifier );

   if( validator )
   {
      // Validation function checks if the service id is 'ReadDataByIdentifier' (0x22)
      // If yes, then the completion flag will be set to false to enable the subfunction checks.
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
               validator->setIsComplete( defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER != sid );
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // add subfunction validators

      // Pre-Checks: ProtocolUDS / InternalMessageUds
      (void) addValidatorPreChecks( validator );

      // Minimum length check (\todo + modulo 2 division)
      // minimum length is 3 byte (SI + DID)
      (void) addValidatorMinLength( validator );

      // Maximum length check
      // maximum length is 1 byte (SI) + 2*n bytes (DID(s))
      (void) addValidatorMaxLength_0x22( validator );

      // DID # support service 22 in active session
      (void) addValidatorServiceSupportedInActiveSession( validator );

      // Authentication OK?
      (void) addValidatorAuthenticationSubfunction( validator, serviceIsSupported_Authentication );

      // DID # Security check OK?
      (void) addValidatorSecurityAccessAllowedSubFunc( validator );

      // Opt: DID#n condition check ok?

      // Further DID available
      // N/A

      // At least one DID is supported in the active session
      // N/A

      // Total response length exceeded (available in the server)
      // N/A
   }

   return validator;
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
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorWriteDataByIdentifier );

   if( validator )
   {
      // Validation function checks if the service id is 'WriteDataByIdentifier' (0x2E)
      // If yes, then the completion flag will be set to false to enable the subfunction checks.
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
               validator->setIsComplete( defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER != sid );
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // add subfunction validators

      // Pre-Checks: ProtocolUDS / InternalMessageUds
      (void) addValidatorPreChecks( validator );

      // Minimum length check
      // minimum length is 4 byt (SI + DID + DREC)
      (void) addValidatorMinLength( validator );

      // DID supports service 0x2E in active session
      (void) addValidatorServiceSupportedInActiveSession( validator );

      // Total length check
      // total length is 3 byte (SI + DID) + nth byte DREC
      (void) addValidatorTotalLength( validator );

      // Authentication check OK?
      (void) addValidatorAuthenticationSubfunction( validator, serviceIsSupported_Authentication );

      // DID security check OK ?
      (void) addValidatorSecurityAccessAllowedSubFunc( validator );

      // Opt: DID condition check ok ?

      // DataRecord is valid ?
      // N/A

      // Was correctly altered into servers's memory ?
      // N/A
   }

   return validator;
}

// ----------------------------------------------------------------------------

/*
 * figure 30 of ISO 14229-1:2020(E) - NRC handling for RoutineControl service
 */
std::shared_ptr<Validator> ValidatorFactory::getCompositeValidatorRoutineControl
(
   bool const isPermissionCheckManufacturerOn,
   bool const isPermissionCheckSupplierOn,
   bool const serviceIsSupported_Authentication
)
{
   auto validator = std::make_shared<ValidatorComposite>( sCompositeValidatorRoutineControl );

   if( validator )
   {
      // Validation function checks if the service id is 'RoutineControl' (0x31).
      // If yes, then the completion flag will be set to false to enable the subfunction checks.
      validator->setValidationFunction(
         [validator] ( MessageBuffer const& msg)
            {
               uint8_t const sid { msg.getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };
               validator->setIsComplete( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL != sid );
               DIA_TR_LAMBDA_INF( "Validator \"%s\": isComplete = %u", validator->getName().c_str(), validator->getIsComplete() );

               return DIA_SUCCESS;
            }
         );

      // Pre-Checks: ProtocolUDS / InternalMessageUds
      (void) addValidatorPreChecks( validator );

      // Minimum length check
      // at least 4 (SI + SubFunction + RID Parameter)
      (void) addValidatorMinLength( validator );

      // RID supported in active session
      (void) addValidatorRidSupportedInActiveSession( validator );

      // Authentication check ok ?
      (void) addValidatorAuthenticationRoutineControl( validator, serviceIsSupported_Authentication );

      // RID security check OK ?
      (void) addValidatorSecurityAccessAllowedSubFunc( validator );

      // SubFunction supported for routineIdentifier ?
      (void) addValidatorSubfunctionSupported( validator );

      // Total length check
      // 1 byte SI + 1 byte SF + 2 byte RID + nth byte routineControlOptionRecord required for the specific RID
      (void) addValidatorTotalLength( validator );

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
      // (void) addValidatorPermissionCheckManufacturer( validator, isPermissionCheckManufacturerOn );
      // (void) addValidatorPermissionCheckSupplier( validator, isPermissionCheckSupplierOn );
   }

   return validator;
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
