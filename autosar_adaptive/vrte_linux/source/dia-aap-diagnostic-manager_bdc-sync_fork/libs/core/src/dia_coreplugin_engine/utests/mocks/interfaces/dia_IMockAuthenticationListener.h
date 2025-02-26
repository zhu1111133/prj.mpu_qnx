/*!
 * \file
 *
 * \brief      mock listener of dia::IAuthenticationListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_AUTHENTICATION_LISTENER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_AUTHENTICATION_LISTENER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IAuthenticationListener.h>

namespace dia {

namespace engine {

/*!
 * \class   dia::IMockAuthenticationListener
 *
 * \brief   mock of IAuthenticationListener
 *
 * \see     IAuthenticationListener
 *
 * \ingroup dia_Authentication
 *
 */
class IMockAuthenticationListener
   : public IAuthenticationListener
{
public:
   //! c'tor
   IMockAuthenticationListener()
   {
   }

   //! d'tor
   ~IMockAuthenticationListener() override
   {
   }

   MOCK_METHOD( void, onVerificationCertificateUnidirectionalOk, ( std::vector<uint8_t>, std::vector<uint8_t> ) );
   MOCK_METHOD( void, onVerificationCertificateUnidirectionalFailed, ( tDiaResult ) );
   MOCK_METHOD( void, onVerificationCertificateBidirectionalOk, ( std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t> ) );
   MOCK_METHOD( void, onVerificationCertificateBidirectionalFailed, ( tDiaResult ) );
   MOCK_METHOD( void, onVerificationProofOfOwnershipOk, ( std::vector<uint8_t> ) );
   MOCK_METHOD( void, onVerificationProofOfOwnershipFailed, ( tDiaResult ) );
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_AUTHENTICATION_LISTENER_H_INCLUDED
