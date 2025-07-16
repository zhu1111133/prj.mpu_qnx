//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGENABLECONDITIONSPROXY_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGENABLECONDITIONSPROXY_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_proxy.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

/**
 * This namespace contains the ara::com implementation for the CRbDiagConditionProxy.
 */
namespace ara_com {

using CRbDiagConditionProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::proxy::CRbDiagConditionProxy;
using EEnableConditionState = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;

class CAraComRbDiagEnableConditionsProxy
{
public:
   using EnableConditionStateChangedCallback = std::function<void ( std::string const&, EEnableConditionState )>;

   /**
    * @brief Constructor of class CAraComRbDiagEnableConditionsProxy
    * @param[in] f_handle - proxy handle used to construct the ara::com proxy
    * @param[in] f_callback - callback function to be executed when a conditionState changes
    */
   CAraComRbDiagEnableConditionsProxy( CRbDiagConditionProxy::HandleType const& f_handle, EnableConditionStateChangedCallback f_callback );

   /**
    * @brief Destructor of class CAraComRbDiagEnableConditionsProxy
    */
   virtual ~CAraComRbDiagEnableConditionsProxy();

   /**
    * @brief Get the condition state from the service provider(i.e. ara::com skeleton)
    * @returns the condition state
    */
   EEnableConditionState getEnableConditionState();

private:
   CAraComRbDiagEnableConditionsProxy() = delete;                                                       // non default construction

   CAraComRbDiagEnableConditionsProxy( CAraComRbDiagEnableConditionsProxy const& ) = delete;            // non construction-copyable

   CAraComRbDiagEnableConditionsProxy( CAraComRbDiagEnableConditionsProxy&& ) = delete;                 // delete move constructor

   CAraComRbDiagEnableConditionsProxy& operator=( CAraComRbDiagEnableConditionsProxy const& ) = delete; // non copyable

   CAraComRbDiagEnableConditionsProxy& operator=( CAraComRbDiagEnableConditionsProxy&& ) = delete;      // delete move assignment operator

   /**
    * @brief Get the updated value of the condition state and trigger a notification
    */
   void onEnableConditionStateUpdate();

   CRbDiagConditionProxy               m_conditionProxy;       //!< instance of an ara::com proxy
   EnableConditionStateChangedCallback m_stateChangedCallback; //!< callback to be executed when the state of the condition changes
   std::string                         m_instanceID;           //!< instance ID of the proxy
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
