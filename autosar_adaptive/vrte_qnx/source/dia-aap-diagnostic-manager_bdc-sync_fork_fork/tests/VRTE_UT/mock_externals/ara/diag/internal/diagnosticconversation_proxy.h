/*!
 * \file    diagnosticconversation_proxy.h
 *
 * \class   DiagnosticConversationProxy
 *
 * \brief   This is a fake DiagnosticConversationProxy for testing purposes to be ara-com independent
 *
 * \ingroup  TODO: add
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_PROXY_H_INCLUDED

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>

#include <com/Types.hpp>
#include <ara/com/ProxyField.hpp>
#include <ara/diag/internal/impl_type_activitystatustype.h>
#include <ara/diag/internal/impl_type_conversationidentifiertype.h>
#include <ara/diag/internal/impl_type_diagnosticsecurityleveltype.h>
#include <ara/diag/internal/impl_type_diagnosticsessiontype.h>

class ComErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr ComErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "ComErrorDomain";
   }

   const char* Message( ara::core::ErrorDomain::CodeType ) const noexcept override
   {
      return "error";
   }

   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<ara::core::Exception>( errorCode );
   }
};

namespace ara {

namespace diag {

namespace internal {

namespace proxy {

/**
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called fields.
 */
namespace fields {

using ConversationIdentifier  = ara::com::ProxyField<ara::diag::internal::ConversationIdentifierType>;
using ActivityStatus          = ara::com::ProxyField<ara::diag::internal::ActivityStatusType>;
using DiagnosticSession       = ara::com::ProxyField<ara::diag::internal::DiagnosticSessionType>;
using DiagnosticSecurityLevel = ara::com::ProxyField<ara::diag::internal::DiagnosticSecurityLevelType>;

} // namespace fields

class DiagnosticConversationProxy
{
public:
   using HandleType = ::com::ServiceHandle;

   DiagnosticConversationProxy( const HandleType& )
   {
   }

   /*fields*/
   fields::ConversationIdentifier  ConversationIdentifier;
   fields::ActivityStatus          ActivityStatus;
   fields::DiagnosticSession       DiagnosticSession;
   fields::DiagnosticSecurityLevel DiagnosticSecurityLevel;
};

} // namespace proxy

} // namespace internal

} // namespace diag

} // namespace ara


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_PROXY_H_INCLUDED
