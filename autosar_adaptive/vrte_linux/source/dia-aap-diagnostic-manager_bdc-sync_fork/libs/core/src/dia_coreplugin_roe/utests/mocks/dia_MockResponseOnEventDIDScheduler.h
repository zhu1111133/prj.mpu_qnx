/*!
 * \file       dia_MockResponseOnEventDIDScheduler.h
 *
 * \brief      Mocks for ResponseOnEventScheduler and ResponseOnEventDIDScheduler
 *
 * \details    Mocks for ResponseOnEventScheduler and ResponseOnEventDIDScheduler
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ResponseOnEventDIDScheduler.h"
#include "dia_ResponseOnEventScheduler.h"
#include "dia_ResponseOnEventTimer.h"
#include <dia_Timer.h>

#include "gmock/gmock.h"

#ifndef DIA_PLUGIN_MOCK_ROE_SCHEDULER_H_INCLUDED
#define DIA_PLUGIN_MOCK_ROE_SCHEDULER_H_INCLUDED

namespace dia {

namespace roe {

class MockResponseOnEventScheduler
   : public ResponseOnEventScheduler
{
public:
   MOCK_METHOD( void, vOnTimerElapsed, ( ukernel::TimerID f_id ), ( override ) );
   MOCK_METHOD( void, vFsmOnChangeOfDataIdentifier, ( void* pArg ), ( override ) );
   MOCK_METHOD( void, vFsmOnClear, ( void* pArg ), ( override ) );
   MOCK_METHOD( uint32_t, getNumberOfConfiguredEvents, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, tearDown, ( ), ( override ) );

   MockResponseOnEventScheduler()
      : ResponseOnEventScheduler( m_defaultTimer, m_config, ESchedulerType::DIDScheduler )
   {
   }

   MockResponseOnEventScheduler( ResponseOnEventTimer& f_timer )
      : ResponseOnEventScheduler( f_timer, m_config, ESchedulerType::DIDScheduler )
   {
   }

   MockResponseOnEventScheduler( ResponseOnEventConfiguration f_config )
      : ResponseOnEventScheduler( m_defaultTimer, f_config, ESchedulerType::DIDScheduler )
   {
   }

private:
   ResponseOnEventConfiguration m_config;
   ResponseOnEventTimer         m_defaultTimer;
};

class MockResponseOnEventDIDScheduler
   : public ResponseOnEventDIDScheduler
{
public:

   MOCK_METHOD( tDiaResult, setup, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, tearDown, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, postStartEvent, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, postStopEvent, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, postClearEvent, ( ), ( const, override ) );

   MockResponseOnEventDIDScheduler()
      : ResponseOnEventDIDScheduler( m_timer, m_config, nullptr )
   {
   }

   MockResponseOnEventDIDScheduler( ResponseOnEventConfiguration f_config )
      : ResponseOnEventDIDScheduler( m_timer, f_config, nullptr )
   {
   }

private:
   ResponseOnEventConfiguration m_config {};
   ROECollectionStrategyDID*    m_strategy_p { nullptr };
   ResponseOnEventTimer         m_timer;
};

} // namespace roe

} // namespace dia

#endif // DIA_PLUGIN_MOCK_ROE_SCHEDULER_H_INCLUDED
