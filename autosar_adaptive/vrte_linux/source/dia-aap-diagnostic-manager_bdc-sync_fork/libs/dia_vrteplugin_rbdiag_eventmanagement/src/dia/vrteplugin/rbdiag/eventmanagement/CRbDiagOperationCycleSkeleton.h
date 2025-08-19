/*!
 * \file
 *
 * \brief CRbDiagOperationCycleSkeleton class header
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGOPERATIONCYCLESKELETON_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGOPERATIONCYCLESKELETON_H_

#include <dia_core.h>
#include <ara/core/promise.h>
#include <dia_DemOperationCycleManager.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_skeleton.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagOperationCycleSkeletonBase = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::skeleton::CRbDiagOperationCycleSkeleton;
using OperationCycleStateKeyType        = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

//! CRbDiagOperationCycleSkeleton encapsulates one OperationCycle skeleton handle from the ara::com CRbDiagOperationCycle service.
class CRbDiagOperationCycleSkeleton
   : public CRbDiagOperationCycleSkeletonBase
{
public:
   //! \brief Constructor of CRbDiagOperationCycleSkeleton
   //!
   //! \details Construct a CRbDiagOperationCycleSkeleton class using UID and OperationCycle name.
   //!
   //! \param[in] f_uid - UID of DemOperationCycle
   //! \param[in] f_operationCycleName - Name of OperationCycle
   CRbDiagOperationCycleSkeleton( const UID f_uid, std::string f_operationCycleName );

   //! \brief Destructor of CRbDiagOperationCycleSkeleton
   //!
   //! \details Destruct a CRbDiagOperationCycleSkeleton class.
   virtual ~CRbDiagOperationCycleSkeleton();

   //! \brief Notify OperationCycle state changed
   //!
   //! \details Called when onOperationCycleStart of IDemOperationCycleListener is called.
   //! Notifies rb-diag that the OperationCycle state has been updated.
   //!
   //! \param[in] f_state - OperationCycleStateKeyType
   void onOperationStateChange( const OperationCycleStateKeyType f_state );

   //! \brief Set handler for CRbDiagOperationCycleProxy::m_state field
   //!
   //! \details Called when the CRbDiagOperationCycleProxy::m_state.Set() method is called in rb-diag.
   //! Requests DemOperationCycleManager to start an OperationCycle.
   //!
   //! \param[in] f_state - OperationCycleStateKeyType
   //!
   //! \return Returns a Future for OperationCycleStateKeyType.
   ara::core::Future<OperationCycleStateKeyType> setHandler( const OperationCycleStateKeyType& f_state );

   //! \brief Get OperationCycle name
   //!
   //! \details Returns the OperationCycle name set in the constructor.
   //!
   //! \return OerationCycle name
   std::string getOperationCycleName();

private:
   UID                                                             m_uid;
   std::string                                                     m_operationCycleName;
   dem::DemOperationCycleManager*                                  m_pDemOpCycMgr;
   std::unique_ptr<ara::core::Promise<OperationCycleStateKeyType>> m_statePromise;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
