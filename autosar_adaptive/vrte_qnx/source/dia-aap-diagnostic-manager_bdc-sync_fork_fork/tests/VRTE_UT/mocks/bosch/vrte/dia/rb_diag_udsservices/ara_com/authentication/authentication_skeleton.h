//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_SKELETON_H_INCLUDED

#include <ara/com/SkeletonEvent.hpp>
#include <ara/core/promise.h>
#include <ara/core/instance_specifier.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationresult.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationstate.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_diagnosticauthroletype.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslist.h>
#include <gmock/gmock.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace authentication {

// Definition of output structures for methods.


// Output structure for authenticate.
using Outputauthenticate = struct Outputauthenticate
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};

// Output structure for getState.
using OutputgetState = struct OutputgetState
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState state;
};

// Output structure for overrideDefaultRoles.
using OutputoverrideDefaultRoles = struct OutputoverrideDefaultRoles
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};

// Output structure for setDynamicAccessList.
using OutputsetDynamicAccessList = struct OutputsetDynamicAccessList
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};

namespace skeleton {

/// @brief To separate all the events they are encapsulated in a namespace called Events.
namespace events {

using M_authenticationStateNotifier = ara::com::SkeletonEvent<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState>;

} // namespace events

class AuthenticationSkeletonMock
   : public MockDelegatee<AuthenticationSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "AuthenticationSkeletonMock";
   }

   static AuthenticationSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<AuthenticationSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};

class AuthenticationSkeleton
{
public:

   AuthenticationSkeleton( const ara::com::InstanceIdentifier& )
   {
   }

   AuthenticationSkeleton( const ara::core::InstanceSpecifier& )
   {
   }

   using authenticateOutput = Outputauthenticate;
   using getStateOutput     = OutputgetState;


   ara::core::Result<void> OfferService()
   {
      return AuthenticationSkeletonMock::GetDelegatee().OfferService();
   }

   void StopOfferService()
   {
      return AuthenticationSkeletonMock::GetDelegatee().StopOfferService();
   }

   // Events
   events::M_authenticationStateNotifier m_authenticationStateNotifier {};

   virtual ara::core::Future<Outputauthenticate> authenticate( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1 ) = 0;

   virtual ara::core::Future<OutputgetState> getState( const uint16_t input0 ) = 0;

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputoverrideDefaultRoles> overrideDefaultRoles( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1, const int64_t input2 ) = 0;
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputsetDynamicAccessList> setDynamicAccessList( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList f_accessList )             = 0;
   virtual void revoke( const uint16_t input0 )                                                                                                                                                                                                                                                   = 0;
   virtual void refresh( const uint16_t input0 )                                                                                                                                                                                                                                                  = 0;
};

} // namespace skeleton

} // namespace authentication

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_SKELETON_H_INCLUDED
