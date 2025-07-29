//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/core/abort.h>
#include "AraComUdsServiceSkeletonFactory.h"
#include <ara/core/string_view.h>
#include <ara/core/string.h>
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

using bosch::vrte::dia::rb_diag_common::Logger;

AraComUdsServiceSkeletonFactory::AraComUdsServiceSkeletonFactory()
   : AbstractUdsServiceSkeletonFactory()
{
}

// RULECHECKER_comment(2, 2, check_parameter_name_match, "see PWI #27098", false);
std::shared_ptr<IUdsServiceSkeleton> AraComUdsServiceSkeletonFactory::getSkeleton(
   const ara::core::InstanceSpecifier&,
   UdsServiceRequestType )
{
   auto skeleton { processSkeleton.lock() };

   if( !skeleton )
   {
      // processSkeleton not assigned or expired
      std::lock_guard<std::mutex> lockGuard { creationMutex };
      // Recheck for processSkeleton.expired() necessary in case another thread created the skeleton in between.
      NONCOVERED_BRANCH( UT can not cover the condition processSkeleton not expired as a simulation of multithreading environment or race condition is not possible )

      if( processSkeleton.expired() )
      {
         COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
         auto flatBufferPtr { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

         if( ( nullptr == flatBufferPtr ) || ( nullptr == flatBufferPtr->serviceHandler() ) )
         {
            Logger::getLogger().LogFatal() << __func__ << ": ServicHandler/Instance Specifier not available!";
            WRITE_COVERAGE_DATA()
            ara::core::Abort( "Abort! Could not get Service Handler/Instance Specifier configuration for AraComUdsServiceSkeleton" );
         }

         auto serviceHandler { flatBufferPtr->serviceHandler()->Get( 0U ) };

         if( ( nullptr == serviceHandler ) || ( nullptr == serviceHandler->instanceSpecifier() ) )
         {
            Logger::getLogger().LogFatal() << __func__ << ": ServicHandler/Instance Specifier not available!";
            WRITE_COVERAGE_DATA()
            ara::core::Abort( "Abort! Could not get Service Handler/Instance Specifier configuration for AraComUdsServiceSkeleton" );
         }
         skeleton = std::make_shared<AraComUdsServiceSkeleton>(
            ara::core::InstanceSpecifier( serviceHandler->instanceSpecifier()->str() ),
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
