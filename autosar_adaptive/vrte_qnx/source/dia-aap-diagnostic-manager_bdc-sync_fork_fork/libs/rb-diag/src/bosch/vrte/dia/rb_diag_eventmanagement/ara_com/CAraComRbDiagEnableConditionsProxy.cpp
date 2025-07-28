//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagEnableConditionsProxy.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

CAraComRbDiagEnableConditionsProxy::CAraComRbDiagEnableConditionsProxy( CRbDiagConditionProxy::HandleType const& f_handle, EnableConditionStateChangedCallback f_callback )
   : m_conditionProxy{ f_handle },
     m_stateChangedCallback{ f_callback },
     m_instanceID{ "" }
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   ara::com::InstanceIdentifier instanceIdentifier { f_handle.GetInstanceId() };

   m_instanceID = std::string( instanceIdentifier.ToString().data(), instanceIdentifier.ToString().size() );

   ara::core::Result<void> result { m_conditionProxy.m_conditionState.SetReceiveHandler( [this]()
                     {
                        return this->onEnableConditionStateUpdate();
                     } ) };

   if( result.HasValue() )
   {
      constexpr std::size_t CONDITIONSTATE_SUBSCRIBE_BUFFER_SIZE { 3UL };

      // @dynmalloc - Subscribe reserves the buffer in ara::com via dynamic memory allocation.
      result = m_conditionProxy.m_conditionState.Subscribe( CONDITIONSTATE_SUBSCRIBE_BUFFER_SIZE );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to subscribe to conditionState changes";
      }
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to set a receive handler";
   }
}

//----------------------------------------------------------------------------------------

CAraComRbDiagEnableConditionsProxy::~CAraComRbDiagEnableConditionsProxy()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_conditionProxy.m_conditionState.Unsubscribe();

   ara::core::Result<void> result { m_conditionProxy.m_conditionState.UnsetReceiveHandler() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "failed to unset the receive handler";
   }
}

//----------------------------------------------------------------------------------------

void CAraComRbDiagEnableConditionsProxy::onEnableConditionStateUpdate()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   ara::core::Result<size_t> result { m_conditionProxy.m_conditionState.GetNewSamples( [this](ara::com::SamplePtr<EEnableConditionState const> f_newConditionState)
                     {
                        if( m_stateChangedCallback )
                        {
                           // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
                           m_stateChangedCallback( m_instanceID, *f_newConditionState );
                        }
                        else
                        {
                           // do nothing
                           bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "no callback registered for condition state changes";
                        }
                     } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "GetNewSamples failed";
   }
}

//----------------------------------------------------------------------------------------

EEnableConditionState CAraComRbDiagEnableConditionsProxy::getEnableConditionState()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   // TODO ASIL-B: Check with ara::com, if here is still dynamic memory allocation.
   // @dynmalloc
   ara::core::Future<EEnableConditionState> conditionStateFuture { m_conditionProxy.m_conditionState.Get() };
   constexpr std::chrono::milliseconds      ARA_CORE_FUTURE_TIMEOUT { 500 };

   // This is not ASIL-B, due to blocking for ARA_CORE_FUTURE_TIMEOUT ms.
   ara::core::future_status futureStatus { conditionStateFuture.wait_for( ARA_CORE_FUTURE_TIMEOUT ) };

   if( ara::core::future_status::kReady == futureStatus )
   {
      ara::core::Result<EEnableConditionState> conditionStateAraComResult { conditionStateFuture.GetResult() };

      if( conditionStateAraComResult.HasValue() )
      {
         return conditionStateAraComResult.Value();
      }
      else
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "no condition state retrieved";
      }
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "condition future not ready";
   }

   // this should not be the case
   return EEnableConditionState::kConditionTrue;
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
