//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CENABLECONDITIONSPROXYMANAGER_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CENABLECONDITIONSPROXYMANAGER_H_

#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_proxy.h>
#include <gmock/gmock.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

using CRbDiagConditionProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::proxy::CRbDiagConditionProxy;
//! CEnableConditionsProxyManager manages all ara::com proxies created for EnableConditions.
class CEnableConditionsProxyManager
{
public:
   using EnableConditionsStateCallback = std::function<void ( bool )>;

   /**
    * @brief Constructor of class CEnableConditionsProxyManager
    * @param[in] f_monitorPtr - flatBuffer pointer to the monitor that constructed the object
    * @param[in] f_callback   - callback function to be executed when enable conditions state changes
    */
   CEnableConditionsProxyManager( LIBARADIAGFlatBuffer::DiagnosticMonitor const* f_monitorPtr, EnableConditionsStateCallback f_callback )
      : m_enableConditionsCallback{ f_callback }
   {
      (void) ( f_monitorPtr );
   }

   /**
    * @brief Destructor of class CEnableConditionsProxyManager
    */
   virtual ~CEnableConditionsProxyManager()
   {
   }

   MOCK_METHOD( void, initializeProxies, ( LIBARADIAGFlatBuffer::DiagnosticMonitor* const ), ( ) );
   MOCK_METHOD( void, createEnableConditionProxy, ( ara::com::SimpleProxy::HandleType const& ) );

private:
   EnableConditionsStateCallback m_enableConditionsCallback; //!< callback to be executed when the state of the enable condition changes
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
