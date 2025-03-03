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

#ifndef __INCLUDED_DIA_VALIDATOR_FACTORY__
#define __INCLUDED_DIA_VALIDATOR_FACTORY__

#include <dia_Validator.h>
#include <dia_ValidatorComposite.h>

namespace dia {

namespace engine {

class ValidatorFactory
{
public:
   // factory methods for validators
   static std::shared_ptr<Validator> getValidatorInternalMessageUDS();
   static std::shared_ptr<Validator> getValidatorInternalMessage();
   static std::shared_ptr<Validator> getValidatorMinLength();
   static std::shared_ptr<Validator> getValidatorMaxLength_0x22();
   static std::shared_ptr<Validator> getValidatorTotalLength_0x14();
   static std::shared_ptr<Validator> getValidatorTotalLength();
   static std::shared_ptr<Validator> getValidatorPermissionCheckManufacturer();
   static std::shared_ptr<Validator> getValidatorPermissionCheckSupplier();
   static std::shared_ptr<Validator> getCompositeValidatorPreChecks();
   static std::shared_ptr<Validator> getValidatorProtocolUDS();
   static std::shared_ptr<Validator> getValidatorSecurityAccessAllowedSubfunc();
   static std::shared_ptr<Validator> getValidatorSecurityAccessAllowedSID();
   static std::shared_ptr<Validator> getValidatorSubfunctionSupportedInActiveSession();
   static std::shared_ptr<Validator> getValidatorServiceSupported();
   static std::shared_ptr<Validator> getValidatorServiceSupportedInActiveSession();
   static std::shared_ptr<Validator> getValidatorSubfunctionSupported();
   static std::shared_ptr<Validator> getCompositeValidatorAuthenticationReadDTC();
   static std::shared_ptr<Validator> getCompositeValidatorAuthenticationClearDTC();
   static std::shared_ptr<Validator> getValidatorAuthenticationService();
   static std::shared_ptr<Validator> getValidatorAuthenticationSubfunction();
   static std::shared_ptr<Validator> getCompositeValidatorAuthenticationSubfunction();
   static std::shared_ptr<Validator> getValidatorAuthenticationDataIdentifiers();
   static std::shared_ptr<Validator> getValidatorAuthenticationDataIdentifiersDynamicallyDefined();
   static std::shared_ptr<Validator> getValidatorAuthenticationRoutineControl();
   static std::shared_ptr<Validator> getValidatorAuthenticationReadDTC();
   static std::shared_ptr<Validator> getValidatorAuthenticationClearDTC();

   // --- Composite validators ---

   // return a composite validator to fulfill figure 5 of ISO 14229-1:2020(E) - part 1
   static std::shared_ptr<Validator> getCompositeValidatorGeneralServerResponseBehaviour_part1
   (
      bool const /*isPermissionCheckManufacturerOn*/
   );

   // return a composite validator to fulfill figure 5 of ISO 14229-1:2020(E) - part 2
   static std::shared_ptr<Validator> getCompositeValidatorGeneralServerResponseBehaviour_part2
   (
      bool const /*isPermissionCheckSupplierOn*/,
      bool const serviceIsSupported_Authentication
   );

   // return a composite validator to fulfill figure 6 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorGeneralServerResponseWithSubfunctionBehaviour
   (
      bool const /*isPermissionCheckManufacturerOn*/,
      bool const /*isPermissionCheckSupplierOn*/,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 20 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorReadDataByIdentifier
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 26 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorWriteDataByIdentifier
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 28 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorClearDTC
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 30 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorRoutineControl
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 31 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorRequestDownload
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 33 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorTransferData
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   //! return a composite validator to fulfill figure 35 of ISO 14229-1:2020(E)
   static std::shared_ptr<Validator> getCompositeValidatorRequestFileTransfer
   (
      bool const isPermissionCheckManufacturerOn,
      bool const isPermissionCheckSupplierOn,
      bool const serviceIsSupported_Authentication
   );

   // strings constants for the validators
   static std::string const sValidatorInternalMessageUDS;
   static std::string const sValidatorInternalMessage;
   static std::string const sValidatorMinLength;
   static std::string const sValidatorMaxLength_0x22;
   static std::string const sValidatorTotalLength_0x14;
   static std::string const sValidatorTotalLength;
   static std::string const sValidatorPermissionCheckManufacturer;
   static std::string const sValidatorPermissionCheckSupplier;
   static std::string const sCompositeValidatorPreChecks;
   static std::string const sValidatorProtocolUDS;
   static std::string const sValidatorSecurityAccessAllowedSubfunc;
   static std::string const sValidatorSecurityAccessAllowedSID;
   static std::string const sValidatorSubfunctionSupportedInActiveSession;
   static std::string const sValidatorServiceSupported;
   static std::string const sValidatorServiceSupportedInActiveSession;
   static std::string const sValidatorSubfunctionSupported;
   static std::string const sValidatorSecurityAccessLengthRoutineControl;
   static std::string const sValidatorAuthenticationService;
   static std::string const sValidatorAuthenticationSubfunction;
   static std::string const sValidatorAuthenticationDataIdentifiers;
   static std::string const sValidatorAuthenticationDataIdentifiersDynamicallyDefined;
   static std::string const sValidatorAuthenticationRoutineControl;
   static std::string const sValidatorAuthenticationReadDTC;
   static std::string const sValidatorAuthenticationClearDTC;
   static std::string const sCompositeValidatorDefault;
   static std::string const sCompositeValidatorGeneralServerResponseBehaviour;
   static std::string const sCompositeValidatorGeneralServerResponseBehaviourSubFunction;
   static std::string const sCompositeValidatorGeneralServerResponseWithSub;
   static std::string const sCompositeValidatorReadDataByIdentifier;
   static std::string const sCompositeValidatorWriteDataByIdentifier;
   static std::string const sCompositeValidatorClearDTC;
   static std::string const sCompositeValidatorRoutineControl;
   static std::string const sCompositeValidatorRequestDownload;
   static std::string const sCompositeValidatorTransferData;
   static std::string const sCompositeValidatorRequestFileTransfer;
   static std::string const sCompositeValidatorAuthenticationReadDTC;
   static std::string const sCompositeValidatorAuthenticationClearDTC;
   static std::string const sCompositeValidatorAuthenticationSubfunction;

   // helper for easier coding of composite validators
   static tDiaResult addValidatorPreChecks( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorInternalMessage( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorPermissionCheckManufacturer( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const isPermissionCheckManufacturerOn );
   static tDiaResult addValidatorServiceSupported( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorServiceSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorSubfunctionSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorSubfunctionSupported( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorRidSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorDidSupportedInActiveSession( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorAuthenticationService( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );

   static tDiaResult addValidatorAuthenticationDataIdentifiers( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addValidatorAuthenticationDynamicallyDefinedIdentifiers( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );

   static tDiaResult addValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addValidatorAuthenticationRoutineControl( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addCompositeValidatorAuthenticationReadDTC( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addCompositeValidatorAuthenticationClearDTC( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addCompositeValidatorAuthenticationSubfunction( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const serviceIsSupported_Authentication );
   static tDiaResult addValidatorMinLength( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorMaxLength_0x22( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorTotalLength_0x14( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorTotalLength( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorSecurityAccessAllowedSubFunc( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorSecurityAccessAllowedSID( std::shared_ptr<ValidatorComposite> f_validator_sp );
   static tDiaResult addValidatorPermissionCheckSupplier( std::shared_ptr<ValidatorComposite> f_validator_sp, bool const isPermissionCheckSupplierOn );
};

} // namespace engine

} // namespace dia

#endif // __INCLUDED_DIA_VALIDATOR_FACTORY__
