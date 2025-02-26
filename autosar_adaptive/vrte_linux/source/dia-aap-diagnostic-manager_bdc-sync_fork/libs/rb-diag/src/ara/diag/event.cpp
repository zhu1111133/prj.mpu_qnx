//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/diag/event.h"
#include "ara/diag/internal/EventImpl.h"

namespace ara {

namespace diag {

// default definition for destructor
Event::~Event() = default;

Event::Event( const ara::core::InstanceSpecifier& specifier )
   : impl( std::make_unique<internal::EventImpl>( specifier, bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() ) )
{
}

ara::core::Result<Event::EventStatusByte> Event::GetEventStatus() const
{
   return impl->GetEventStatus();
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172 of VRTE Infrastructure Project", false);
ara::core::Result<void> Event::SetEventStatusChangedNotifier( std::function<void (Event::EventStatusByte)> notifier ) const
{
   return impl->SetEventStatusChangedNotifier( notifier );
}

ara::core::Result<std::uint32_t> Event::GetDTCNumber( DTCFormatType dtcFormat ) const
{
   return impl->GetDTCNumber( dtcFormat );
}

ara::core::Result<Event::DebouncingState> Event::GetDebouncingStatus() const
{
   return impl->GetDebouncingStatus();
}

ara::core::Result<bool> Event::GetTestComplete() const
{
   return impl->GetTestComplete();
}

ara::core::Result<sint8_t> Event::GetFaultDetectionCounter() const
{
   return impl->GetFaultDetectionCounter();
}

} // namespace diag

} // namespace ara
