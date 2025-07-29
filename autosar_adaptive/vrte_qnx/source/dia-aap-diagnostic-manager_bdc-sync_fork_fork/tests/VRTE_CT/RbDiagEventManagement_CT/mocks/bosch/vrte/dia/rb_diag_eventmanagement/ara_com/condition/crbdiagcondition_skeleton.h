//! @copyright 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_CT_RBDIAGEVENTMANAGEMENT_CT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_SKELETON_H_INCLUDED
#define TESTS_VRTE_CT_RBDIAGEVENTMANAGEMENT_CT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_SKELETON_H_INCLUDED


#include <stdint.h>
#include <stdio.h>
#include <string>
#include <ara/core/result.h>
#include <ara/com/SkeletonField.hpp>
#include <gmock/gmock.h>
#include "ara/runtime.h"
#include "mock_delegatee.h"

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
   : public MockDelegatee<CRbDiagConditionSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagConditionSkeletonMock";
   }

   static CRbDiagConditionSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagConditionSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};

class CRbDiagConditionSkeleton
{
public:

   /**
    * @brief Ctor taking instance specifier as parameter.
    */
   CRbDiagConditionSkeleton( const ara::core::InstanceSpecifier&, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   /**
    * @brief Destructor.
    */
   virtual ~CRbDiagConditionSkeleton()
   {
   }

   /**
    * @brief Offer the service instance.
    *
    * Method is idempotent - could be called repeatedly.
    */
   ara::core::Result<void> OfferService()
   {
      return CRbDiagConditionSkeletonMock::GetDelegatee().OfferService();
   }

   /**
    * @brief Stop Offering the service instance.
    *
    * Method is idempotent - could be called repeatedly.
    */
   void StopOfferService()
   {
      return CRbDiagConditionSkeletonMock::GetDelegatee().StopOfferService();
   }

   /* Fields */
   static fields::M_conditionState m_conditionState;
};

} // namespace skeleton

} // namespace condition

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif // TESTS_VRTE_CT_RBDIAGEVENTMANAGEMENT_CT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_SKELETON_H_INCLUDED
