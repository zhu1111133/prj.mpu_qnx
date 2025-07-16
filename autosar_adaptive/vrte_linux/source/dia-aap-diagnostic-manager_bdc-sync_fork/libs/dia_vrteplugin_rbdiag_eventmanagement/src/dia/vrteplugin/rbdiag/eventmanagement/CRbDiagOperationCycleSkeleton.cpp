/*!
 * \file
 *
 * \brief CRbDiagOperationCycleSkeleton class implementation
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleSkeleton.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using bosch::vrte::dia::rb_diag_common::StringHasher;

CRbDiagOperationCycleSkeleton::CRbDiagOperationCycleSkeleton( const UID f_uid, std::string f_operationCycleName )
   : CRbDiagOperationCycleSkeletonBase( ara::com::InstanceIdentifier( StringHasher::hash( ara::core::String( f_operationCycleName ) ) ) ),
     m_uid{ f_uid },
     m_operationCycleName( f_operationCycleName ),
     m_pDemOpCycMgr{ dem::getInstanceOfDemOperationCycleManager() },
     m_statePromise{ nullptr }
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Instance: %s", m_operationCycleName.c_str() );

   CRbDiagOperationCycleSkeletonBase::m_state.RegisterSetHandler( std::bind( &CRbDiagOperationCycleSkeleton::setHandler, this, std::placeholders::_1 ) );

   // field_data initialized in constructor, now update field with initial value of the Operation Cycle state
   OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };

   CRbDiagOperationCycleSkeletonBase::m_state.Update( state );
}

CRbDiagOperationCycleSkeleton::~CRbDiagOperationCycleSkeleton()
{
   DIA_TR_SCOPE();
}

void CRbDiagOperationCycleSkeleton::onOperationStateChange( const OperationCycleStateKeyType f_state )
{
   DIA_TR_SCOPE();

   if( nullptr != m_statePromise )
   {
      m_statePromise->set_value( f_state );
      DIA_TR_INF( "Notification send for Operation cycle with Promise/Future: %s", m_operationCycleName.c_str() );
   }
   else
   {
      CRbDiagOperationCycleSkeletonBase::m_state.Update( f_state );
      DIA_TR_INF( "Notification send for Operation cycle with m_state.Update(): %s", m_operationCycleName.c_str() );
   }
}

ara::core::Future<OperationCycleStateKeyType> CRbDiagOperationCycleSkeleton::setHandler( const OperationCycleStateKeyType& f_state )
{
   DIA_TR_SCOPE();

   /*create promise*/
   std::unique_ptr<ara::core::Promise<OperationCycleStateKeyType>> promise_ptr { std::make_unique<ara::core::Promise<OperationCycleStateKeyType>>() };
   auto                                                            future { promise_ptr->get_future() };

   if( nullptr != m_pDemOpCycMgr )
   {
      if( OperationCycleStateKeyType::kStart == f_state )
      {
         DIA_TR_INF( "Start OperationCycle: %s", m_operationCycleName.c_str() );
         m_statePromise = std::move( promise_ptr );
         (void) m_pDemOpCycMgr->operationCycleStart( m_uid, dem::Notify::Start );
      }
      else
      {
         DIA_TR_WRN( "Unknown state (not kStart): %s", m_operationCycleName.c_str() );

         /*set value of promise*/
         promise_ptr->set_value( f_state );
      }
   }
   else
   {
      DIA_TR_WRN( "m_pDemOpCycMgr is nullptr: %s", m_operationCycleName.c_str() );

      /*set value of promise*/
      promise_ptr->set_value( f_state );
   }

   return future;
}

std::string CRbDiagOperationCycleSkeleton::getOperationCycleName()
{
   DIA_TR_SCOPE();

   return m_operationCycleName;
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
