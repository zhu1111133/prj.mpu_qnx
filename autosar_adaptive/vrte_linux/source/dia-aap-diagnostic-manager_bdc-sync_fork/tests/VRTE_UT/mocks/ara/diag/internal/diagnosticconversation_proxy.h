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

#ifndef TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_PROXY_H_
#define TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_PROXY_H_

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <functional>
#include <future>
#include <vector>

#include <ara/com/ProxyField.hpp>
#include <ara/diag/internal/impl_type_activitystatustype.h>
#include <ara/diag/internal/impl_type_conversationidentifiertype.h>
#include <ara/diag/internal/impl_type_diagnosticsecurityleveltype.h>
#include <ara/diag/internal/impl_type_diagnosticsessiontype.h>

#include <mock_delegatee.h>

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

namespace com {

using FindServiceHandle = uint32_t;

template<typename HandleType>
using ServiceHandleContainer = std::vector<HandleType>;

template<typename HandleType>
using FindServiceHandler = std::function<void ( ServiceHandleContainer<HandleType>, FindServiceHandle )>;

}

}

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
private:

public:
   class HandleType
   {
public:

      HandleType( const ara::com::InstanceIdentifier& f_instance )
         : m_instance( f_instance )
      {
      }

      inline bool operator==( const HandleType& other ) const;

      const ara::com::InstanceIdentifier& GetInstanceId() const
      {
         return m_instance;
      }

private:
      const ara::com::InstanceIdentifier m_instance;
   };


   DiagnosticConversationProxy( const HandleType& f_handle )
      : instance( f_handle.GetInstanceId() )
   {
   }

   static ara::core::Result<ara::com::ServiceHandleContainer<DiagnosticConversationProxy::HandleType>> FindService( ara::com::InstanceIdentifier instance );
   static ara::core::Result<ara::com::FindServiceHandle> StartFindService( ara::com::FindServiceHandler<DiagnosticConversationProxy::HandleType> f_serviceHandler,
                                                                           ara::com::InstanceIdentifier                                          f_instanceIdentifier );
   static void StopFindService( ara::com::FindServiceHandle f_findServiceHandle );

   /*fields*/
   fields::ConversationIdentifier  ConversationIdentifier;
   fields::ActivityStatus          ActivityStatus;
   fields::DiagnosticSession       DiagnosticSession;
   fields::DiagnosticSecurityLevel DiagnosticSecurityLevel;

   ara::com::InstanceIdentifier instance;
};

// This mock should be defined after the actual DiagnosticConversationProxy class as we have a circular dependency to it.
// Furthermore, this class uses local class "HandleType" from "DiagnosticConversationProxy" class which cannot be forward declared.
class DiagnosticConversationProxyMock
   : public MockDelegatee<DiagnosticConversationProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "DiagnosticConversationProxyMock";
   }

   static DiagnosticConversationProxyMock& GetDelegatee()
   {
      return MockDelegatee<DiagnosticConversationProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<DiagnosticConversationProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier f_instanceIdentifier ) );
   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<DiagnosticConversationProxy::HandleType> f_serviceHandler, ara::com::InstanceIdentifier f_instanceIdentifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle f_findServiceHandle ) );
};

} // namespace proxy

} // namespace internal

} // namespace diag

} // namespace ara


#endif /* TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_PROXY_H_ */
