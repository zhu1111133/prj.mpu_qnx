/*!
 * \file
 *
 * \brief      mock listener of dia::IValidatorAuthentication
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_IVALIDATOR_AUTHENTICATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_IVALIDATOR_AUTHENTICATION_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IValidatorAuthentication.h>

namespace dia {

namespace engine {

class IMockIValidatorAuthentication
   : public IValidatorAuthentication
{
public:
   //! c'tor
   IMockIValidatorAuthentication()
   {
   }

   //! d'tor
   ~IMockIValidatorAuthentication() override
   {
   }

   MOCK_METHOD( tDiaResult, validateAuthenticationService, ( uint16_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationServiceAndSubfunction, ( uint16_t, uint8_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationDataIdentifiers, ( uint16_t, uint8_t, std::vector<uint16_t> ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationDataIdentifiersDynamicallyDefined, ( uint16_t, uint8_t, std::vector<uint16_t> ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationRoutineControl, ( uint16_t, uint8_t, std::vector<uint16_t> ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationReadDTC, ( uint16_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationClearDTC, ( uint16_t, uint8_t ) );
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_IVALIDATOR_AUTHENTICATION_H_INCLUDED
