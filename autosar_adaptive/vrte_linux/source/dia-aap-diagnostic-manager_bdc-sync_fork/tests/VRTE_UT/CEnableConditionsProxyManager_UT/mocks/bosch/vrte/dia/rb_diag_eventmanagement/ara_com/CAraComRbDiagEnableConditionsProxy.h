/*!
 * \file       CAraComRbDiagEnableConditionsProxy.h
 *
 * \brief      Mock implementation CAraComRbDiagEnableConditionsProxy Class
 *
 * \details    Provides mocked implementation of CAraComRbDiagEnableConditionsProxy
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef  MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGENABLECONDITIONSPROXY_H_
#define  MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGENABLECONDITIONSPROXY_H_

#include <gmock/gmock.h>

#include <utility>
#include <vector>
#include <future>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/com/ProxyField.hpp>
#include "bosch/vrte/dia/rb_diag_common/StringHasher.h"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_proxy.h>
#include <SimpleProxyMock.h>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

using CRbDiagConditionProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::proxy::CRbDiagConditionProxy;
using EEnableConditionState = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;

class CAraComRbDiagEnableConditionsProxy
   : public ara::com::SimpleProxy
{
public:
   using EnableConditionStateChangedCallback = std::function<void ( std::string const&, EEnableConditionState )>;


   CAraComRbDiagEnableConditionsProxy( const CRbDiagConditionProxy::HandleType& handleType, EnableConditionStateChangedCallback )
   {
      if( !handleType.GetInstanceId().m_instance.compare( "proxyInstance_trueConditionState" ) )
      {
         m_enableConditionState = EEnableConditionState::kConditionTrue;
      }
   };


   virtual ~CAraComRbDiagEnableConditionsProxy()
   {
   };

   /**
    * @brief Get the condition state from the service provider(i.e. ara::com skeleton)
    * @returns the condition state
    */
   //MOCK_METHOD( EEnableConditionState, getEnableConditionState, ( ) );
   EEnableConditionState getEnableConditionState()
   {
      return m_enableConditionState;
   }

private:

   /**
    * @brief Get the updated value of the condition state and trigger a notification
    */
   MOCK_METHOD( void, onEnableConditionStateUpdate, ( ) );
   EEnableConditionState m_enableConditionState = EEnableConditionState::kConditionFalse;
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
