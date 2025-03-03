/*!
 * \file
 *
 * \brief      ConditionImp class declaration
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */


#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONDITIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CONDITIONIMPL_H_

#include <ara/diag/condition.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

namespace ara {

namespace diag {

using EConditionState                = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;
using CAraComRbDiagConditionSkeleton = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton;

class Condition::Impl
{
public:

   /**
    * @brief Constructor of class ConditionImpl
    * @param[in] f_instanceSpecifier - instanceSpecifier to an PortPrototype of an ConditionInterface
    */
   Impl( ara::core::InstanceSpecifier const& f_instanceSpecifier );

   /**
    * @brief Destructor of class ConditionImpl
    * @details default destructor
    */
   virtual ~Impl();

   /**
    * @brief Get current condition
    * @returns the current condition
    */
   ara::core::Result<ara::diag::ConditionType> implGetCondition() const;

   /**
    * @brief Set condition
    * @param f_condition - current condition
    */
   ara::core::Result<void> implSetCondition( ara::diag::ConditionType f_condition );

private:

   Impl() = delete;                         // non default construction

   Impl( Impl const& ) = delete;            // non construction-copyable

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( Impl const& ) = delete; // non copyable

   Impl& operator=( Impl&& ) = delete;      // delete move assignment operator

   /**
    * @brief Get the initial condition state from configuration
    * @returns initial state of the condition as defined in the configuration
    */
   static ara::diag::ConditionType getInitialConditionState( ara::core::InstanceSpecifier const& f_instanceSpecifier );

   ara::diag::ConditionType                        m_conditionState;
   std::unique_ptr<CAraComRbDiagConditionSkeleton> m_skeleton { nullptr };
};

} // namespace diag

} // namespace ara

#endif
