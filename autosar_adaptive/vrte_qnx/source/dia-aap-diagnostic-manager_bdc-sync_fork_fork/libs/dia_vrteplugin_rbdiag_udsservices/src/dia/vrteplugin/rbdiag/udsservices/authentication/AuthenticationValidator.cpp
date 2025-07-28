//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "AuthenticationValidator.h"
#include <dia_InterfaceManager.h>

namespace {

constexpr std::uint32_t SID_CLEAR_DTC { 0x14U };
constexpr std::uint32_t SID_READ_DTC { 0x19U };
constexpr std::uint32_t ONE_BYTE_SHIFT { 8U };
constexpr std::uint32_t TWO_BYTE_SHIFT { 16U };
constexpr std::uint32_t THREE_BYTE_SHIFT { 24U };

} // namespace

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

AuthenticationValidator::AuthenticationValidator()
   : IValidatorAuthentication()
{
   auto setInterfaceResult = ukernel::setInterface<dia::engine::IValidatorAuthentication>( this );

   if( DIA_SUCCESS != setInterfaceResult )
   {
      DIA_TR_ERR( "AuthenticationValidator interface could not be registered successfully!" );
   }
   auto queryInterfaceResult = ukernel::queryInterface<IAuthenticationManager>( &m_authenticationManager_p );

   if( DIA_SUCCESS != queryInterfaceResult )
   {
      DIA_TR_ERR( "AuthenticationManager interface is not registered! query unsuccessful" );
   }
}

AuthenticationValidator::~AuthenticationValidator() = default;

tDiaResult AuthenticationValidator::validateAuthenticationService( uint16_t f_testerSourceAddress, uint8_t f_serviceId )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }

   return m_authenticationManager_p->validateRequest( f_testerSourceAddress, static_cast<uint32_t>( f_serviceId ), AuthenticationLevel::enServiceId );
}

tDiaResult AuthenticationValidator::validateAuthenticationServiceAndSubfunction( uint16_t f_testerSourceAddress, uint8_t f_serviceId, uint8_t f_subFunc )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }

   auto requestId = ( static_cast<uint32_t>( f_serviceId ) << ONE_BYTE_SHIFT ) | static_cast<uint32_t>( f_subFunc );

   return m_authenticationManager_p->validateRequest( f_testerSourceAddress, requestId, AuthenticationLevel::enServiceInstance );
}

tDiaResult AuthenticationValidator::validateAuthenticationDataIdentifiers( uint16_t f_testerSourceAddress, uint8_t f_serviceId, std::vector<uint16_t> f_dataIDs )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }
   auto sid = static_cast<uint32_t>( f_serviceId ) << TWO_BYTE_SHIFT;

   for(const auto& did : f_dataIDs )
   {
      auto requestId            = sid | static_cast<uint32_t>( did );
      auto authenticationResult = m_authenticationManager_p->validateRequest( f_testerSourceAddress, requestId, AuthenticationLevel::enServiceInstance );

      if( DIA_SUCCESS != authenticationResult )
      {
         return authenticationResult;
      }
   }

   return DIA_SUCCESS;
}

tDiaResult AuthenticationValidator::validateAuthenticationDataIdentifiersDynamicallyDefined( uint16_t f_testerSourceAddress, uint8_t f_serviceId, std::vector<uint16_t> /*f_dataIDs */ )
{
   DIA_TR_SCOPE();
   (void) f_testerSourceAddress;
   (void) f_serviceId;

   return DIA_FAILED;
}

tDiaResult AuthenticationValidator::validateAuthenticationRoutineControl( uint16_t f_testerSourceAddress, uint8_t f_serviceId, uint8_t f_subFunc, uint16_t f_routineId )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }
   auto requestId = ( static_cast<uint32_t>( f_serviceId ) << THREE_BYTE_SHIFT ) | ( static_cast<uint32_t>( f_subFunc ) << TWO_BYTE_SHIFT ) | static_cast<uint32_t>( f_routineId );

   return m_authenticationManager_p->validateRequest( f_testerSourceAddress, requestId, AuthenticationLevel::enServiceInstance );
}

tDiaResult AuthenticationValidator::validateAuthenticationReadDTC( uint16_t f_testerSourceAddress, uint8_t f_memSelection )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }

   auto requestId = ( static_cast<uint32_t>( SID_READ_DTC ) << ONE_BYTE_SHIFT ) | static_cast<uint32_t>( f_memSelection );

   return m_authenticationManager_p->validateRequest( f_testerSourceAddress, requestId, AuthenticationLevel::enServiceInstance );
}

tDiaResult AuthenticationValidator::validateAuthenticationClearDTC( uint16_t f_testerSourceAddress, uint8_t f_memSelection )
{
   DIA_TR_SCOPE();

   if( nullptr == m_authenticationManager_p )
   {
      DIA_TR_ERR( "Request validation cannot be performed! m_authenticationManager_p is nullptr" );

      return DIA_FAILED;
   }

   auto requestId = ( static_cast<uint32_t>( SID_CLEAR_DTC ) << ONE_BYTE_SHIFT ) | static_cast<uint32_t>( f_memSelection );

   return m_authenticationManager_p->validateRequest( f_testerSourceAddress, requestId, AuthenticationLevel::enServiceInstance );
}

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
