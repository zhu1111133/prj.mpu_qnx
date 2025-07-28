//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include <ara/core/abort.h>
#include "AraComUdsServiceSkeletonFactory.h"
#include <ara/core/string_view.h>
#include <ara/core/string.h>
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

using bosch::vrte::dia::rb_diag_common::StringHasher;

namespace ara_com {

AraComUdsServiceSkeletonFactory::AraComUdsServiceSkeletonFactory()
   : AbstractUdsServiceSkeletonFactory()
{
}

// RULECHECKER_comment(2, 2, check_parameter_name_match, "see PWI #27098", false);
std::shared_ptr<IUdsServiceSkeleton> AraComUdsServiceSkeletonFactory::getSkeleton(
   const ara::core::InstanceSpecifier&,
   UdsServiceRequestType )
{
   auto skeleton = processSkeleton.lock();

   if( !skeleton )
   {
      // processSkeleton not assigned or expired
      std::lock_guard<std::mutex> lockGuard( creationMutex );
      // Recheck for processSkeleton.expired() necessary in case another thread created the skeleton in between.
      NONCOVERED_BRANCH( UT can not cover the condition processSkeleton not expired as a simulation of multithreading environment or race condition is not possible )

      if( processSkeleton.expired() )
      {
         bosch::vrte::exm::ExecutionClientExt exm;
         const auto                           process_identifier = ara::core::String( exm.GetProcessIdentifier() );

         // Check if the returned string is empty.
         if( process_identifier.empty() )
         {
            WRITE_COVERAGE_DATA()
            ara::core::Abort( "Abort! Could not get process identifier for AraComUdsServiceSkeleton" );
         }
         skeleton = std::make_shared<AraComUdsServiceSkeleton>(
            ara::com::InstanceIdentifier( StringHasher::hash( process_identifier ) ),
            ara::diag::internal::s_privateApi
            );
         processSkeleton = skeleton;
      }
   }

   return skeleton;
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
