/*!
 * \file    diagnosticconversation_skeleton.h
 *
 * \class   DiagnosticConversationSkeleton
 *
 * \brief   This is a fake DiagnosticConversationSkeleton for testing purposes to be ara-com independent
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_SKELETON_H_
#define TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_SKELETON_H_

#include <functional>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/diag/internal/impl_type_conversationidentifiertype.h>
#include <ara/diag/internal/impl_type_activitystatustype.h>
#include <ara/diag/internal/impl_type_diagnosticsecurityleveltype.h>
#include <ara/diag/internal/impl_type_diagnosticsessiontype.h>

namespace ara {

namespace com {

template<typename SampleType_T>
struct FieldSenderDecorator
{
   void RegisterGetHandler( std::function<ara::core::Future<SampleType_T>( )> )
   {
   };
   void Update( const SampleType_T& )
   {
   };
};

}

}

namespace ara {

namespace diag {

namespace internal {

namespace skeleton {

namespace fields {

using ConversationIdentifier  = ara::com::FieldSenderDecorator<ara::diag::internal::ConversationIdentifierType>;
using ActivityStatus          = ara::com::FieldSenderDecorator<ara::diag::internal::ActivityStatusType>;
using DiagnosticSecurityLevel = ara::com::FieldSenderDecorator<ara::diag::internal::DiagnosticSecurityLevelType>;
using DiagnosticSession       = ara::com::FieldSenderDecorator<ara::diag::internal::DiagnosticSessionType>;

}

class DiagnosticConversationSkeleton
{
public:
   explicit DiagnosticConversationSkeleton( const ara::com::InstanceIdentifier&,
                                            ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   };

   ~DiagnosticConversationSkeleton()
   {
   };

   //! empty methods functionalities are not tested
   void OfferService()
   {
   };
   void StopOfferService()
   {
   };

   fields::ConversationIdentifier  ConversationIdentifier;
   fields::ActivityStatus          ActivityStatus;
   fields::DiagnosticSecurityLevel DiagnosticSecurityLevel;
   fields::DiagnosticSession       DiagnosticSession;
};

}

}

}

}


#endif /* TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_SKELETON_H_ */
