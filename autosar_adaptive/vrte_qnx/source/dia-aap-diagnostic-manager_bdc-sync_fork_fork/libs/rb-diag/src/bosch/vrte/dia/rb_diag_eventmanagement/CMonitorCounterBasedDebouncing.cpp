//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorCounterBasedDebouncing.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

CMonitorCounterBasedDebouncing::CMonitorCounterBasedDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton,
                                                                CInitMonitorCallback                    f_initMonitor,
                                                                CounterBasedDebouncing                  f_counterBasedDebouncing )
   : CMonitor( std::move( f_initMonitor ) ),
     m_counterBasedParams{ f_counterBasedDebouncing }
{
   m_monitorInternalDebouncing_up = std::make_unique<CMonitorInternalDebouncing>( std::move( f_skeleton ),
                                                                                  std::bind( &CMonitorCounterBasedDebouncing::initMonitor, this, std::placeholders::_1 ),
                                                                                  std::bind( &CMonitorCounterBasedDebouncing::getFaultDetectionCounter, this ) );
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implReportFailed()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_counter              = m_counterBasedParams.failedThreshold;
   m_lastCounterDirection = ECounterDirection::UP;

   return m_monitorInternalDebouncing_up->reportFailed();
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implReportPassed()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_counter              = m_counterBasedParams.passedThreshold;
   m_lastCounterDirection = ECounterDirection::DOWN;

   return m_monitorInternalDebouncing_up->reportPassed();
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implResetTestFailed()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_counter              = 0;
   m_lastCounterDirection = ECounterDirection::RESET;

   return m_monitorInternalDebouncing_up->resetTestFailed();
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implReportPreFailed()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_counterBasedParams.failedThreshold == m_counter )
   {
      // nothing to do, counter already at failedThreshold
      return ERbDiagErrc::kNoError;
   }

   // jump up behavior
   if( ( m_counterBasedParams.useJumpToFailed ) && ( ECounterDirection::DOWN == m_lastCounterDirection ) )
   {
      m_counter = std::max( static_cast<int32_t>( m_counterBasedParams.failedJumpValue ), m_counter );
   }

   // no overflow should occur here because m_counter is always limited to failedThreshold(INT16_MAX) and failedStepsize to UINT16_MAX, thus the result fits within int32 range
   m_counter              = m_counter + static_cast<int32_t>( m_counterBasedParams.failedStepsize );
   m_lastCounterDirection = ECounterDirection::UP;

   // process the result as qualified failed when the debounce counter is greater or equal to failedThreshold
   if( m_counterBasedParams.failedThreshold <= m_counter )
   {
      // m_counter shall never be bigger than failedThreshold
      m_counter = m_counterBasedParams.failedThreshold;

      return m_monitorInternalDebouncing_up->reportFailed();
   }

   return ERbDiagErrc::kNoError;
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implReportPrePassed()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_counterBasedParams.passedThreshold == m_counter )
   {
      // nothing to do, counter already at passedThreshold
      return ERbDiagErrc::kNoError;
   }

   // jump down behavior
   if( ( m_counterBasedParams.useJumpToPassed ) && ( ECounterDirection::UP == m_lastCounterDirection ) )
   {
      m_counter = std::min( static_cast<int32_t>( m_counterBasedParams.passedJumpValue ), m_counter );
   }

   // no underflow should occur here because m_counter is always limited to passedThreshold(INT16_MIN) and passedStepsize to UINT16_MAX, thus the result fits within int32 range
   m_counter              = m_counter - static_cast<int32_t>( m_counterBasedParams.passedStepsize );
   m_lastCounterDirection = ECounterDirection::DOWN;

   // process the result as qualified passed when the debounce counter is smaller or equal to passedThreshold
   if( m_counterBasedParams.passedThreshold >= m_counter )
   {
      // m_counter shall never be smaller than passedThreshold
      m_counter = m_counterBasedParams.passedThreshold;

      return m_monitorInternalDebouncing_up->reportPassed();
   }

   return ERbDiagErrc::kNoError;
}

//----------------------------------------------------------------------------------------------

ERbDiagErrc CMonitorCounterBasedDebouncing::implResetDebouncing()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_counter              = 0;
   m_lastCounterDirection = ECounterDirection::RESET;

   return ERbDiagErrc::kNoError;
}

//----------------------------------------------------------------------------------------------

DebouncingAlgorithm CMonitorCounterBasedDebouncing::getDebouncingAlgorithm()
{
   return DebouncingAlgorithm::COUNTER_BASED_DEBOUNCING;
}

//----------------------------------------------------------------------------------------------

std::int8_t CMonitorCounterBasedDebouncing::getFaultDetectionCounter()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::int8_t           fdcValue {};
   constexpr std::int8_t FDC_MIN { -128 };
   constexpr std::int8_t FDC_MAX { 127 };

   if( 0 == m_counter )
   {
      constexpr std::int8_t FDC_NEUTRAL { 0 };

      fdcValue = FDC_NEUTRAL;
   }
   else if( m_counterBasedParams.failedThreshold == m_counter )
   {
      fdcValue = FDC_MAX;
   }
   else if( m_counterBasedParams.passedThreshold == m_counter )
   {
      fdcValue = FDC_MIN;
   }
   else if( 0 < m_counter )
   {
      COVERITY_DEVIATE( "AUTOSAR C++14 A4-7-1", "It is ensured that m_counter is limited to failedThreshold, therefore the result can be at most FDC_MAX which is within int8_t range" )
      fdcValue = static_cast<std::int8_t>( ( m_counter * FDC_MAX ) / m_counterBasedParams.failedThreshold );
   }
   else // 0 > m_counter
   {
      COVERITY_DEVIATE( "AUTOSAR C++14 A4-7-1", "It is ensured that m_counter is limited to passedThreshold, therefore the result can be at most FDC_MIN which is within int8_t range" )
      fdcValue = static_cast<std::int8_t>( ( m_counter * ( FDC_MIN ) ) / m_counterBasedParams.passedThreshold );
   }

   return fdcValue;
}

//----------------------------------------------------------------------------------------------

void CMonitorCounterBasedDebouncing::initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   m_counter              = 0;
   m_lastCounterDirection = ECounterDirection::RESET;

   // this will call the initMonitor function registered by the application
   initMonitorInternal( f_reason );
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
