//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "OperationCycleImpl.h"

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/operation_cycle.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

#include <atomic>
#include <memory>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation

namespace ara {

namespace diag {

namespace internal {

OperationCycleImpl::OperationCycleImpl( const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : m_proxy{ getOperationCycleProxyHandle( f_instanceSpecifier ) },
     m_notifier{ nullptr }
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": specifier = " << f_instanceSpecifier.ToString();
}

OperationCycleImpl::~OperationCycleImpl() = default;

OperationCycleProxy::HandleType OperationCycleImpl::getOperationCycleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   return bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( ara::core::InstanceSpecifier( ara::core::String( f_instanceSpecifier.ToString() ) + "__rCRbDiagOperationCycle" ) );
}

/// @brief Function may be called twice, resulting in duplicate Subscribe(). Second call ignored per ARA COM SWS_CM_00141.
void OperationCycleImpl::subscribeAtProxyForOperationCycleChanges()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_notifier )
   {
      auto result { m_proxy.m_state.SetReceiveHandler( [this]()
                  {
                     return this->OperationCycleStatusNotifierCallback();
                  } ) };

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "OperationCycleImpl::subscribeAtProxyForOperationCycleChanges: SetReceiveHandler failed!";

         return;
      }

      constexpr static size_t OPERATION_CYCLE_MAX_SAMPLE_COUNT { 3UL };

      result = m_proxy.m_state.Subscribe( OPERATION_CYCLE_MAX_SAMPLE_COUNT );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "OperationCycleImpl::subscribeAtProxyForOperationCycleChanges: Subscribe failed!";

         return;
      }
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "Subscribed to service";
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> OperationCycleImpl::SetNotifier( std::function<void()> notifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_notifier = notifier;

   if( !m_notifier )
   {
      m_proxy.m_state.Unsubscribe();

      return ara::core::Result<void>::FromValue();
   }

   subscribeAtProxyForOperationCycleChanges();

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> OperationCycleImpl::SetOperationCycle( OperationCycleType operation_cycle )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( operation_cycle != OperationCycleType::kOperationCycleStart )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid argument";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kInvalidArgument );
   }

   constexpr static std::chrono::milliseconds OPERATION_CYCLE_FUTURE_TIMEOUT { std::chrono::milliseconds( 500 ) };

   auto future { m_proxy.m_state.Set( OperationCycleStateKeyType::kStart ) };

   auto status { future.wait_for( OPERATION_CYCLE_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for" << OPERATION_CYCLE_FUTURE_TIMEOUT.count() << "[ms] timeout";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kBusy );
   }
   auto result { future.GetResult() };

   if( result.HasValue() )
   {
      return ara::core::Result<void>::FromValue();  // not set value because return value is Result<void>
   }
   else
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }
}

void OperationCycleImpl::OperationCycleStatusNotifierCallback()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   auto tempNotifier { m_notifier };

   if( !tempNotifier )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Notifier not registered";

      return;
   }

   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result { m_proxy.m_state.GetNewSamples( [this, tempNotifier]( ara::com::SamplePtr<OperationCycleStateKeyType> samplePtr )
               {
                  if( *samplePtr == OperationCycleStateKeyType::kStart )
                  {
                     tempNotifier();
                  }
                  else
                  {
                     bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid value received";
                  }
               } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "OperationCycleImpl::OperationCycleStatusNotifierCallback: GetNewSamples failed!";

      return;
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
