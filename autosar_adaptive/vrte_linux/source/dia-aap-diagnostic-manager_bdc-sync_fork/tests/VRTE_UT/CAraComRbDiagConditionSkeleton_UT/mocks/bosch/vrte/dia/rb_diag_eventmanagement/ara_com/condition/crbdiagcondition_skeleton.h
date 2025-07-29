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
 * \\file  crbdiagcondition_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagCondition
 *
 */
#ifndef BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_SKELETON_H_INCLUDED
#define BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_SKELETON_H_INCLUDED


#include <stdint.h>
#include <stdio.h>
#include <string>
#include <ara/core/result.h>
#include <ara/com/SkeletonField.hpp>
#include <gmock/gmock.h>
#include "ara/runtime.h"
#include "ara/diag/diag_error_domain.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace condition {

enum class EConditionState : std::uint8_t
{
   kConditionFalse = 0x00,  ///< condition is set to false
   kConditionTrue  = 0x01,  ///< condition is set to true
};

namespace skeleton {

/**
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {

using M_conditionState = ara::com::SkeletonField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState>;

} // namespace fields


class CRbDiagConditionSkeletonMock
{
public:
   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};

class CRbDiagConditionSkeleton
{
public:

   /**
    * @brief Ctor taking instance identifier as parameter.
    */
   CRbDiagConditionSkeleton( const ara::com::InstanceIdentifier&, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   /**
    * @brief Destructor.
    */
   ~CRbDiagConditionSkeleton()
   {
   }

   /**
    * @brief Offer the service instance.
    *
    * Method is idempotent - could be called repeatedly.
    */
   ara::core::Result<void> OfferService()
   {
      if( nullptr != m_conditionSkeletonMock )
      {
         return m_conditionSkeletonMock->OfferService();
      }
      else
      {
         return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
      }
   }

   /**
    * @brief Stop Offering the service instance.
    *
    * Method is idempotent - could be called repeatedly.
    */
   void StopOfferService()
   {
      if( nullptr != m_conditionSkeletonMock )
      {
         m_conditionSkeletonMock->StopOfferService();
      }
   }

   /* Fields */
   fields::M_conditionState m_conditionState;

   static std::shared_ptr<CRbDiagConditionSkeletonMock> m_conditionSkeletonMock;
};

} // namespace skeleton

} // namespace condition

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif
