//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h"

#include <ara/com/com_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/ara_com_utils.h>
#include <bosch/vrte/dia/code_annotation.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

CAraComRbDiagConditionSkeleton::CAraComRbDiagConditionSkeleton( const ara::core::InstanceSpecifier& f_specifier,
                                                                ara::core::String                   f_process_identifier )
   : condition::skeleton::CRbDiagConditionSkeleton( ara::core::InstanceSpecifier( ara::core::String( f_specifier.ToString() ) + "__pCRbDiagCondition" ) )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "process_instance_specifier is " << f_process_identifier + bosch::vrte::dia::rb_diag_common::ara_com::INSTANCE_IDENTIFIER_SEPARATOR + ara::core::String( f_specifier.ToString() );
}

void CAraComRbDiagConditionSkeleton::offer()
{
   ara::core::Result<void> result { condition::skeleton::CRbDiagConditionSkeleton::OfferService() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to offer the service instance";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! failed to offer the condition service instance" );
   }
}

void CAraComRbDiagConditionSkeleton::stopOffer()
{
   condition::skeleton::CRbDiagConditionSkeleton::StopOfferService();
}

void CAraComRbDiagConditionSkeleton::updateConditionState( EConditionState f_newState )
{
   ara::core::Result<void> result { m_conditionState.Update( f_newState ) };

   if( !result.HasValue() )
   {
      if( result.CheckError( ara::com::ComErrc::kServiceNotOffered ) )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "Field m_conditionState not offered.";

         return;
      }
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to update the condition state";
   }
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
