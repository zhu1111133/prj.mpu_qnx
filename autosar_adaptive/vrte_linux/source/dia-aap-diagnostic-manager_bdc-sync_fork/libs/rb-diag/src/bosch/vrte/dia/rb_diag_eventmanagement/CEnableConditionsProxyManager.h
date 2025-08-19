/*!
 * \file
 *
 * \brief CEnableConditionsProxyManager class header
 *
 * \copyright (c) 2023 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CENABLECONDITIONSPROXYMANAGER_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CENABLECONDITIONSPROXYMANAGER_H_

#include <mutex>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagEnableConditionsProxy.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

//! CEnableConditionsProxyManager manages all ara::com proxies created for EnableConditions.
class CEnableConditionsProxyManager
{
public:
   using EnableConditionsProxiesMap    = std::map<std::string, std::pair<std::unique_ptr<ara_com::CAraComRbDiagEnableConditionsProxy>, ara_com::EEnableConditionState>>;
   using EnableConditionsStateCallback = std::function<void ( bool )>;

   /**
    * @brief Constructor of class CEnableConditionsProxyManager
    * @param[in] f_monitorPtr - flatBuffer pointer to the monitor that constructed the object
    * @param[in] f_callback   - callback function to be executed when enable conditions state changes
    */
   CEnableConditionsProxyManager( std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor const> f_monitorPtr, EnableConditionsStateCallback f_callback );

   /**
    * @brief Destructor of class CEnableConditionsProxyManager
    */
   virtual ~CEnableConditionsProxyManager();

private:
   CEnableConditionsProxyManager() = delete;                                                  // non default construction

   CEnableConditionsProxyManager( CEnableConditionsProxyManager const& ) = delete;            // non construction-copyable

   CEnableConditionsProxyManager( CEnableConditionsProxyManager&& ) = delete;                 // delete move constructor

   CEnableConditionsProxyManager& operator=( CEnableConditionsProxyManager const& ) = delete; // non copyable

   CEnableConditionsProxyManager& operator=( CEnableConditionsProxyManager&& ) = delete;      // delete move assignment operator

   /**
    * @brief Initialize all EnableConditions proxies for a specific monitor
    * @param[in] f_monitorPtr - flatBuffer pointer to the monitor that wants to initialize its proxies
    */
   void initializeProxies( std::shared_ptr<LIBARADIAGFlatBuffer::DiagnosticMonitor const> f_monitorPtr );

   /**
    * @brief Build an EnableCondition proxy
    * @param[in] f_handle - proxy handle
    */
   void createEnableConditionProxy( ara_com::CRbDiagConditionProxy::HandleType const& f_handle );

   /**
    * @brief Callback method executed by a proxy instance when the state of its condition changes
    * @param[in] f_instanceID - the instanceID of the proxy reporting the change
    * @param[in] f_newState - the new state of the condition
    */
   void handleEnableConditionStateChanged( std::string const& f_instanceID, ara_com::EEnableConditionState f_newState );

   /**
    * @brief Collects all enable conditions of a monitor
    * @returns boolean representing the state of the EnableConditions group
    */
   bool getEnableConditionsState();

   EnableConditionsStateCallback m_enableConditionsCallback;   //!< callback to be executed when the state of the enable condition changes
   std::atomic<bool>             m_enableConditionsState;      //!< boolean representing the state of conditions group
   EnableConditionsProxiesMap    m_proxies;                    //!< container of all the proxies created for a monitor: map<instanceID, pair<proxy, conditionState>>
   std::mutex                    m_proxiesMutex;               //!< mutex to protect the access to the proxies container
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
