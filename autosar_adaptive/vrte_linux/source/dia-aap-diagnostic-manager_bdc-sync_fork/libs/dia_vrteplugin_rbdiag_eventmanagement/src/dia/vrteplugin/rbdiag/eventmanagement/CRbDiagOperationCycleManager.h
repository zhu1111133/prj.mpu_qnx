/*!
 * \file
 *
 * \brief CRbDiagOperationCycleManager class header
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGOPERATIONCYCLEMANAGER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGOPERATIONCYCLEMANAGER_H_

#include <map>
#include <dia_core.h>
#include <dia_ConfigurationManager.h>
#include <dia_DemOperationCycleManager.h>
#include <dia_IDemOperationCycleManager.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleSkeleton.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace operationcycle {

namespace skeleton {

class CRbDiagOperationCycleSkeleton;     // forward declaration to avoid header include

}

}

}

}

}

}

}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! CRbDiagOperationCycleManager manages all OperationCycle in a private map.
class CRbDiagOperationCycleManager
   : dem::IDemOperationCycleListener
{
public:
   //! \brief Constructor of CRbDiagOperationCycleManager
   //!
   //! \details Construct a CRbDiagOperationCycleManager class using ConfigurationManager.
   //! Register IDemOperationCycleListener, and create all OperationCycle.
   //!
   //! \param[in] f_configurationManager - reference of ConfigurationManager
   CRbDiagOperationCycleManager( dia::ukernel::ConfigurationManager& f_configurationManager );

   //! \brief Destructor of CRbDiagOperationCycleManager
   //!
   //! \details Destruct a CRbDiagOperationCycleManager class.
   //! Unregister IDemOperationCycleListener, and release all OperationCycle.
   ~CRbDiagOperationCycleManager() override;

   //! \brief Activate
   //!
   //! \details Called in activation phase of plugin CVrtePluginRbDiagEventManagement,
   //! call OfferService() for all OperationCycle.
   dia::tDiaResult activate();

   //! \brief Deactivate
   //!
   //! \details Called in deactivation phase of plugin CVrtePluginRbDiagEventManagement,
   //! call StopOfferService() for all OperationCycle.
   dia::tDiaResult deactivate();

   //! \brief Operation Cycle changed
   //!
   //! \details Called by the IDemOperationCycleListener when an OperationCycle state changes.
   //!
   //! \param[in] f_uid   -- UID of Operation Cycle
   //! \param[in] f_state -- New state of operation cycle (kStart == 0U, kEnd == 1U)
   void onOperationStateChange( const UID f_uid, const uint8_t f_state ) override;

   //! \brief Start Operation Cycle
   //!
   //! \details Called by the IDemOperationCycleListener when an OperationCycle is started.
   //! Call the CRbDiagOperationCycleSkeleton::onOperationStateChange() method corresponding to the f_uid.
   //!
   //! \param[in] f_uid -- UID of Operation Cycle
   void onOperationCycleStart( const UID f_uid ) override;

   //! \brief Operation Cycle changed
   //!
   //! \details Called by the IDemOperationCycleListener when an OperationCycle is stopped.
   //!
   //! \param[in] f_uid -- UID of Operation Cycle
   void onOperationCycleEnd( const UID f_uid ) override;

private:
   //! \brief Initialize of CRbDiagOperationCycleManager class
   //!
   //! \details Initialize a CRbDiagOperationCycleManager class using ConfigurationManager.
   //! Register IDemOperationCycleListener, and create all OperationCycle.
   //!
   //! \param[in] f_configurationManager - reference of ConfigurationManager
   void initOperationCycleManager( dia::ukernel::ConfigurationManager& f_configurationManager );

   std::map<UID, std::unique_ptr<CRbDiagOperationCycleSkeleton>> m_operationCycles;
   dem::DemOperationCycleManager*                                m_pDemOpCycMgr;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
