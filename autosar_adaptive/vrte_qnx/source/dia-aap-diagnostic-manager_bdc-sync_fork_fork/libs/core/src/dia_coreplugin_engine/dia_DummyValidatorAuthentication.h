/*!
 * \file
 *
 * \brief Dummy Validator Authentication class which returns always
 *        DIA_SUCCESS. Can be switched on with Feature Toggle
 *        DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION until a real
 *        implementation is available. Must be removed when the
 *        real implementation is available.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_DUMMY_VALIDATOR_AUTHENTICATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DUMMY_VALIDATOR_AUTHENTICATION_H_INCLUDED

#include <dia_IValidatorAuthentication.h>

namespace dia {

namespace engine {

class IDummyValidatorAuthentication
   : public IValidatorAuthentication
{
public:
   //! c'tor
   IDummyValidatorAuthentication()
   {
      DIA_TR_SCOPE();
   }

   //! d'tor
   ~IDummyValidatorAuthentication() override
   {
      DIA_TR_SCOPE();
   }

   //! validate authentication for given ServiceId
   tDiaResult validateAuthenticationService( uint16_t /*testerSourceAddress*/, uint8_t /*serviceId*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for given ServiceId and SubFunction (ISO14229-1 figure 6)
   tDiaResult validateAuthenticationServiceAndSubfunction( uint16_t /*testerSourceAddress*/, uint8_t /*serviceId*/, uint8_t /*subFunc*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for given ServiceId and dataIDs (0x22) (0x2E) figure 20
   tDiaResult validateAuthenticationDataIdentifiers( uint16_t /*testerSourceAddress*/, uint8_t /*serviceId*/, std::vector<uint16_t> /*dataIDs*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for given ServiceId and dynamically defined dataIDs
   tDiaResult validateAuthenticationDataIdentifiersDynamicallyDefined( uint16_t /*testerSourceAddress*/, uint8_t /*serviceId*/, std::vector<uint16_t> /*dataIDs*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for given ServiceId and routineIDs
   tDiaResult validateAuthenticationRoutineControl( uint16_t /*f_testerSourceAddress*/, uint8_t /*f_serviceId*/, uint8_t /*f_subFunc*/, uint16_t /*f_routineId*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for ReadDTC given MemorySelection
   tDiaResult validateAuthenticationReadDTC( uint16_t /*testerSourceAddress*/, uint8_t /*memSelection*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   //! validate authentication for ClearDTC for given MemorySelection
   tDiaResult validateAuthenticationClearDTC( uint16_t /*testerSourceAddress*/, uint8_t /*memSelection*/ ) override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DUMMY_VALIDATOR_AUTHENTICATION_H_INCLUDED
