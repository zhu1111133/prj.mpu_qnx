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


#include "OperationCycleImpl.h"

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/operation_cycle.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h>

#include <atomic>
#include <memory>

namespace ara {

namespace diag {

namespace internal {

constexpr auto   OPERATION_CYCLE_FUTURE_TIMEOUT = std::chrono::milliseconds( 500 );
constexpr size_t OPERATION_CYCLE_MAX_SAMPLE_COUNT { 3UL };

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
OperationCycleImpl::OperationCycleImpl( const ara::core::InstanceSpecifier&                           f_specifier,
                                        std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   : m_operationCyclePtr( getOperationCyclePtrFromFlatbuffer( f_flatBufferPtr, f_specifier ) )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": specifier = " << f_specifier.ToString();

   initOperationCycleProxy();
}

OperationCycleImpl::~OperationCycleImpl() = default;

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticOperationCycle> OperationCycleImpl::getOperationCyclePtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == f_flatBufferPtr ) || ( nullptr == f_flatBufferPtr->operationCycles() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": configuration error!";

      return nullptr;
   }

   for( const auto& operationCycle : *f_flatBufferPtr->operationCycles() )
   {
      if( ( nullptr != operationCycle->operationCycleInstanceSpecifier() ) &&
          ( ara::core::StringView( operationCycle->operationCycleInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         return std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticOperationCycle>( f_flatBufferPtr, operationCycle );
      }
   }

   return nullptr;
}

void OperationCycleImpl::initOperationCycleProxy()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( ( nullptr == m_operationCyclePtr ) || ( nullptr == m_operationCyclePtr->operationCycleName() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": operation cycle configuration mismatch";

      return;
   }

   ara::core::String instanceIdentifierString = m_operationCyclePtr->operationCycleName()->str();

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug()
      << __func__ << ": instanceIdentifierString = " << instanceIdentifierString;

   ara::com::InstanceIdentifier instance_identifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instanceIdentifierString ) );

   auto opCycleHandleFuture = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactory::getProxyHandleAsync( instance_identifier );

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   (void) opCycleHandleFuture.then( [this](auto f_opCycleHandleFuture) -> void
            {
               this->onOperationCycleHandleFutureReady( std::forward<decltype( f_opCycleHandleFuture )>( f_opCycleHandleFuture ) );
            } );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void OperationCycleImpl::onOperationCycleHandleFutureReady( ara::core::Future<OperationCycleProxy::HandleType> f_opCycleHandleFuture )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "OperationCycleImpl::onOperationCycleHandleFutureReady()";

   auto handle = f_opCycleHandleFuture.get();

   m_proxy = std::make_unique<OperationCycleProxy>( handle );

   subscribeAtProxyForOperationCycleChanges();
}

/// @brief Function may be called twice, resulting in duplicate Subscribe(). Second call ignored per ARA COM SWS_CM_00141.
void OperationCycleImpl::subscribeAtProxyForOperationCycleChanges() const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_notifier )
   {
      auto result = m_proxy->m_state.SetReceiveHandler( [this]()
               {
                  return this->OperationCycleStatusNotifierCallback();
               } );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "OperationCycleImpl::subscribeAtProxyForOperationCycleChanges: SetReceiveHandler failed!";

         return;
      }

      result = m_proxy->m_state.Subscribe( OPERATION_CYCLE_MAX_SAMPLE_COUNT );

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

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << __func__ << ": proxy not available";

      return ara::core::Result<void>::FromValue();
   }

   if( !m_notifier )
   {
      m_proxy->m_state.Unsubscribe();

      return ara::core::Result<void>::FromValue();
   }

   subscribeAtProxyForOperationCycleChanges();

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> OperationCycleImpl::SetOperationCycle( OperationCycleType operation_cycle ) const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;
   OperationCycleStateKeyType                                          state = {};

   if( operation_cycle == OperationCycleType::kOperationCycleStart )
   {
      state = OperationCycleStateKeyType::kStart;
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid argument";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kInvalidArgument );
   }

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": proxy invalid";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   auto future = m_proxy->m_state.Set( state );
   auto status = future.wait_for( OPERATION_CYCLE_FUTURE_TIMEOUT );

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << __func__ << ": future.wait_for" << OPERATION_CYCLE_FUTURE_TIMEOUT.count() << "[ms] timeout";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kBusy );
   }
   auto result = future.GetResult();

   if( result.HasValue() )
   {
      return ara::core::Result<void>::FromValue();  // not set value because return value is Result<void>
   }
   else
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }
}

void OperationCycleImpl::OperationCycleStatusNotifierCallback() const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( !m_proxy )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": proxy invalid";

      return;
   }
   auto tempNotifier = m_notifier;

   if( !tempNotifier )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Notifier not registered";

      return;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result = m_proxy->m_state.GetNewSamples( [this, tempNotifier]( ara::com::SamplePtr<OperationCycleStateKeyType> samplePtr )
            {
               if( *samplePtr == OperationCycleStateKeyType::kStart )
               {
                  tempNotifier();
               }
               else
               {
                  bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid value received";
               }
            } );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "OperationCycleImpl::OperationCycleStatusNotifierCallback: GetNewSamples failed!";

      return;
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
