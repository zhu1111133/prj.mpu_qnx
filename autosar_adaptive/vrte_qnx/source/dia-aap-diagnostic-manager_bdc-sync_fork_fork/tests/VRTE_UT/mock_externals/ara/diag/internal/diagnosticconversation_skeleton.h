//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_SKELETON_H_INCLUDED

#include <functional>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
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
   }

   void Update( const SampleType_T& )
   {
   }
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
   explicit DiagnosticConversationSkeleton( const ara::core::InstanceSpecifier&,
                                            ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   ~DiagnosticConversationSkeleton()
   {
   }

   //! empty methods functionalities are not tested
   void OfferService()
   {
   }

   void StopOfferService()
   {
   }

   fields::ConversationIdentifier  ConversationIdentifier;
   fields::ActivityStatus          ActivityStatus;
   fields::DiagnosticSecurityLevel DiagnosticSecurityLevel;
   fields::DiagnosticSession       DiagnosticSession;
};

}

}

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_DIAG_INTERNAL_DIAGNOSTICCONVERSATION_SKELETON_H_INCLUDED
