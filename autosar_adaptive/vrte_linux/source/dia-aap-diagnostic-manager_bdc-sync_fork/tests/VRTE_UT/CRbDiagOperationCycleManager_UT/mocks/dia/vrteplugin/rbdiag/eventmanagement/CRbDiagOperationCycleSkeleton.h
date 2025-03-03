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
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_skeleton.h>

#include <gmock/gmock.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagOperationCycleSkeletonBase = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::skeleton::CRbDiagOperationCycleSkeleton;
using OperationCycleStateKeyType        = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

//! CRbDiagOperationCycleSkeleton encapsulates one OperationCycle skeleton handle from the ara::com CRbDiagOperationCycle service.
class CRbDiagOperationCycleSkeleton
{
public:
   //! ctor
   CRbDiagOperationCycleSkeleton( const UID f_uid, std::string f_operationCycleName )
      : m_uid{ f_uid },
        m_operationCycleName( f_operationCycleName )
   {
   }

   //! dtor
   virtual ~CRbDiagOperationCycleSkeleton()
   {
   }

   MOCK_METHOD0( OfferService, void() );
   MOCK_METHOD0( StopOfferService, void() );
   MOCK_METHOD1( onOperationStateChange, void ( const OperationCycleStateKeyType f_state ) );
   MOCK_METHOD1( setHandler, ara::core::Future<OperationCycleStateKeyType>( const OperationCycleStateKeyType& f_state ) );
   MOCK_METHOD0( getOperationCycleName, std::string() );

private:
   UID         m_uid;
   std::string m_operationCycleName;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
