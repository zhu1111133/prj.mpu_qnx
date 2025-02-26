//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED

#include <dia_IValidatorAuthentication.h>
#include "AuthenticationManager.h"
#include <vector>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

class AuthenticationValidator
   : public dia::engine::IValidatorAuthentication
{
public:

   /// constructor
   AuthenticationValidator();

   /// destructor
   ~AuthenticationValidator() override;

   /// validate authentication for given ServiceId
   tDiaResult validateAuthenticationService( uint16_t f_testerSourceAddress, uint8_t f_serviceId ) override;

   /// validate authentication for given ServiceId and SubFunction (ISO14229-1 figure 6)
   tDiaResult validateAuthenticationServiceAndSubfunction( uint16_t f_testerSourceAddress, uint8_t f_serviceId, uint8_t f_subFunc ) override;

   /// validate authentication for given ServiceId and dataIDs (0x22) (0x2E) figure 20
   tDiaResult validateAuthenticationDataIdentifiers( uint16_t f_testerSourceAddress, uint8_t f_serviceId, std::vector<uint16_t> f_dataIDs ) override;

   /// validate authentication for given ServiceId and dynamically defined dataIDs
   tDiaResult validateAuthenticationDataIdentifiersDynamicallyDefined( uint16_t f_testerSourceAddress, uint8_t f_serviceId, std::vector<uint16_t> f_dataIDs ) override;

   /// validate authentication for given ServiceId and routineIDs
   tDiaResult validateAuthenticationRoutineControl( uint16_t f_testerSourceAddress, uint8_t f_serviceId, uint8_t f_subFunc, uint16_t f_routineId ) override;

   /// validate authentication for ReadDTC given MemorySelection
   tDiaResult validateAuthenticationReadDTC( uint16_t f_testerSourceAddress, uint8_t f_memSelection ) override;

   /// validate authentication for ClearDTC for given MemorySelection
   tDiaResult validateAuthenticationClearDTC( uint16_t f_testerSourceAddress, uint8_t f_memSelection ) override;

private:
   dia::vrteplugin::rbdiag::udsservices::authentication::IAuthenticationManager* m_authenticationManager_p { nullptr };

   AuthenticationValidator( const AuthenticationValidator& ) = delete;

   AuthenticationValidator( AuthenticationValidator&& ) = delete;

   AuthenticationValidator& operator=( const AuthenticationValidator& ) = delete;
   AuthenticationValidator& operator=( AuthenticationValidator&& )      = delete;
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED
