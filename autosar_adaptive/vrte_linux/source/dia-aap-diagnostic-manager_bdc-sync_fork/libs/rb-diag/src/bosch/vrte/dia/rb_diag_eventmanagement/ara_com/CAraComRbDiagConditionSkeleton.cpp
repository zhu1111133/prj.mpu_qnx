//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h"

#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

using bosch::vrte::dia::rb_diag_common::StringHasher;

CAraComRbDiagConditionSkeleton::CAraComRbDiagConditionSkeleton( const ara::core::InstanceSpecifier& f_specifier,
                                                                ara::core::String                   f_process_identifier )
   : condition::skeleton::CRbDiagConditionSkeleton( ara::com::InstanceIdentifier( StringHasher::hash( f_process_identifier + u8"$" + ara::core::String( f_specifier.ToString() ) ) ) )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "process_instance_specifier is " << f_process_identifier + u8"$" + ara::core::String( f_specifier.ToString() );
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
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to update the condition state";
   }
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
