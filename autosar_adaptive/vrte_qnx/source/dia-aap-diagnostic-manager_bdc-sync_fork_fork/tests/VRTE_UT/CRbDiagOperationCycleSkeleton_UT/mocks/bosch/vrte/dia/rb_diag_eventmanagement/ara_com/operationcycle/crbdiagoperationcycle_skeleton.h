//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CRBDIAGOPERATIONCYCLESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_CRBDIAGOPERATIONCYCLESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_common.h"
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>

#include <gmock/gmock.h>

using ::testing::_;


namespace ara {

namespace com {

using OperationCycleStateKeyType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

struct FieldSenderDecorator
{
   MOCK_METHOD1( RegisterSetHandler, void (std::function<ara::core::Future<OperationCycleStateKeyType>( const OperationCycleStateKeyType& )> handler) );
   MOCK_METHOD1( Update, void (const OperationCycleStateKeyType& data) );
};

}

}


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace operationcycle {

namespace skeleton {

/**
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {

using M_state = ara::com::FieldSenderDecorator;

} // namespace fields


class CRbDiagOperationCycleSkeleton
{
public:
   explicit CRbDiagOperationCycleSkeleton( const ara::core::InstanceSpecifier&,
                                           ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
      EXPECT_CALL( m_state, RegisterSetHandler( _ ) ).Times( 1 );
      EXPECT_CALL( m_state, Update( _ ) ).Times( 1 );
   }

   ~CRbDiagOperationCycleSkeleton()
   {
   }

   MOCK_METHOD0( OfferService, void() );
   MOCK_METHOD0( StopOfferService, void() );

   fields::M_state m_state;
};

} // namespace skeleton

} // namespace operationcycle

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_CRBDIAGOPERATIONCYCLESKELETON_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED
