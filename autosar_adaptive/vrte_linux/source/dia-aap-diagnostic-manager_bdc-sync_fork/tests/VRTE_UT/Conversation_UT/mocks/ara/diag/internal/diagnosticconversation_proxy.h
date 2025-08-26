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

#include <functional>
#include <vector>
#include <future>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>

#include <ara/com/ProxyField.hpp>
#include <ara/diag/internal/impl_type_conversationidentifiertype.h>
#include <ara/diag/internal/impl_type_activitystatustype.h>
#include <ara/diag/internal/impl_type_diagnosticsecurityleveltype.h>
#include <ara/diag/internal/impl_type_diagnosticsessiontype.h>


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
#ifdef METHOD_SERIALIZATION_DIAGNOSTICCONVERSATION
#endif

public:


   /**
    * brief : Implementation is platform vendor specific
    *
    * A HandleType must contain the information that is needed to create a proxy.
    * This information shall be hidden.
    * Since the platform vendor is responsible for creation of handles, the
    * ctor signature is not given as it is not of interest to the user.
    */
   class HandleType
   {
public:

      HandleType( const ara::com::InstanceIdentifier& f_instance )
         : m_instance( f_instance )
      {
      }

      /**
       * brief : Two ServiceHandles are considered equal if they represent the same service instance.
       *
       * param : other
       *
       * return
       */
      inline bool operator==( const HandleType& other ) const;

      const ara::com::InstanceIdentifier& GetInstanceId() const
      {
         return m_instance;
      }

private:
      const ara::com::InstanceIdentifier m_instance;
   };

   /**
    * brief  The proxy can only be created using a specific handle which identifies a service.
    *
    * This handle can be a known value which is defined at deployment or it can be obtained using the Runtime::FindService method.
    *
    * param handle The identification of the service the proxy should represent.
    */

   DiagnosticConversationProxy( const HandleType& f_handle )
      : instance( f_handle.GetInstanceId() )
   {
   }

   /**
    * Opposed to StartFindService(handler, instance) this version is a "one-shot" find request, which is
    * - synchronous, i.e. it returns after the find has been done and a result list of matching service instances is
    * available. (list may be empty, if no matching service instances currently exist)
    * - does reflect the availability at the time of the method call. No further (background) checks of availability
    * are done.
    *
    * param : instance which instance of the service type defined by T shall be searched/found. Wildcards may be given.
    *  Default value is wildcard.
    */
   static ara::com::ServiceHandleContainer<HandleType> FindService(
      ara::com::InstanceIdentifier /*=ara::com::InstanceIdentifier::Any*/ )
   {
      ara::com::ServiceHandleContainer<DiagnosticConversationProxy::HandleType> l_handleContainer;

      return l_handleContainer;
   }

   /**
    * StartFindService does not need an explicit version parameter as this is internally available in ProxyClass
    * That means only compatible services are returned.
    *
    * param : handler this handler gets called any time the service availability of the services matching the given
    * instance criteria changes. If you use this variant of FindService, the middleware has to continuously monitor
    * the availability of the services and call the handler on any change.
    *
    * param : instance which instance of the service type defined by T shall be searched/found. Wildcards may be given.
    *  Default value is wildcard.
    *
    * return : a handle for this search/find request, which shall be used to stop the availability monitoring and related
    * firing of the given handler. (see StopFindService())
    */
   static ara::com::FindServiceHandle StartFindService(
      ara::com::FindServiceHandler<DiagnosticConversationProxy::HandleType> handler,
      ara::com::InstanceIdentifier                                          instance );

   /**
    * Method to stop finding service request (see above)
    */
   static void StopFindService( ara::com::FindServiceHandle handle );


   /*fields*/
   fields::ConversationIdentifier  ConversationIdentifier;
   fields::ActivityStatus          ActivityStatus;
   fields::DiagnosticSession       DiagnosticSession;
   fields::DiagnosticSecurityLevel DiagnosticSecurityLevel;

   ara::com::InstanceIdentifier instance;
};

} // namespace proxy

} // namespace internal

} // namespace diag

} // namespace ara


#endif /* TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_PROXY_H_ */
