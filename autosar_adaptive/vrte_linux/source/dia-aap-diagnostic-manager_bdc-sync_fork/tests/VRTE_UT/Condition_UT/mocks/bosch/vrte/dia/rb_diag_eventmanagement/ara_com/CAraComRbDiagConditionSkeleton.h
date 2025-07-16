/**
 * \file       CAraComRbDiagConditionSkeleton.h
 *
 * \brief      Mock class
 *
 * \details    Mock for CAraComRbDiagConditionSkeleton
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGCONDITIONSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGCONDITIONSKELETON_H_

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/string.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

/**
 * This namespace contains the ara::com implementation for the CRbDiagConditionSkeleton.
 */
namespace ara_com {

namespace condition {

enum class EConditionState : std::uint8_t
{
   kConditionFalse = 0x00, ///< condition is set to false
   kConditionTrue  = 0x01  ///< condition is set to true
};

}

using EConditionState = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;

class CAraComRbDiagConditionSkeleton
{
public:

   CAraComRbDiagConditionSkeleton()
   {
   }

   CAraComRbDiagConditionSkeleton( const ara::core::InstanceSpecifier& f_specifier,
                                   ara::core::String                   f_process_identifier )
   {
      m_instanceSpecifier                  = f_specifier;
      m_conditionSkeletonConstructorCalled = true;
      (void) f_process_identifier;
   }

   ~CAraComRbDiagConditionSkeleton() = default;

   MOCK_METHOD( void, offer, ( ) );
   MOCK_METHOD( void, stopOffer, ( ) );
   MOCK_METHOD( void, updateConditionState, ( EConditionState ) );

   static ara::core::InstanceSpecifier m_instanceSpecifier;
   static bool                         m_conditionSkeletonConstructorCalled;
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
