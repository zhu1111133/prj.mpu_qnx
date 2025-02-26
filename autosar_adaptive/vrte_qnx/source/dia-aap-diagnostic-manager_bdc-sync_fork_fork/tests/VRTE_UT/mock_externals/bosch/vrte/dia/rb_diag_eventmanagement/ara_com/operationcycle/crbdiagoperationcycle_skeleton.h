/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagoperationcycle_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagOperationCycle
 *
 */
#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_common.h"
#include <ara/com/types.h>
#include <ara/core/future.h>


namespace ara {

namespace com {

using OperationCycleStateKeyType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

struct FieldSenderDecorator
{
   MOCK_METHOD1( RegisterGetHandler, void (std::function<ara::core::Future<OperationCycleStateKeyType>( )> handler) );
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
   explicit CRbDiagOperationCycleSkeleton( const ara::com::InstanceIdentifier&,
                                           ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   ~CRbDiagOperationCycleSkeleton()
   {
   }

   MOCK_METHOD0( OfferService, void() );

   void StopOfferService()
   {
   }

   fields::M_state m_state;
};

} // namespace skeleton

} // namespace operationcycle

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_SKELETON_H_INCLUDED
