/*!
 * \file
 *
 * \brief      OperationCycle Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "ara/diag/operation_cycle.h"

#include <ara/core/result.h>
#include <ara/diag/internal/OperationCycleImpl.h>


namespace ara {

namespace diag {

OperationCycle::OperationCycle( const ara::core::InstanceSpecifier& specifier )
   : impl( std::make_unique<internal::OperationCycleImpl>( specifier, bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() ) )
{
}

// for declarating unique_ptr by class declaration
OperationCycle::~OperationCycle() = default;

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> OperationCycle::SetNotifier( std::function<void()> notifier ) const
{
   return impl->SetNotifier( std::move( notifier ) );
}

ara::core::Result<void> OperationCycle::RestartOperationCycle() const
{
   return impl->SetOperationCycle( internal::OperationCycleType::kOperationCycleStart );
}

} // namespace diag

} // namespace ara
