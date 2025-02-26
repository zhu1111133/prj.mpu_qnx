//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGCONDITIONSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGCONDITIONSKELETON_H_

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/condition/crbdiagcondition_skeleton.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

/**
 * This namespace contains the ara::com implementation for the CRbDiagConditionSkeleton.
 */
namespace ara_com {

using EConditionState = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState;

class CAraComRbDiagConditionSkeleton final
   : private bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::skeleton::CRbDiagConditionSkeleton
{
public:

   CAraComRbDiagConditionSkeleton( const ara::core::InstanceSpecifier& f_specifier,
                                   ara::core::String                   f_process_identifier );

   ~CAraComRbDiagConditionSkeleton() override = default;

   // delete copy/assignment constructors/operators

   CAraComRbDiagConditionSkeleton() = delete;

   CAraComRbDiagConditionSkeleton( const CAraComRbDiagConditionSkeleton& ) = delete;

   CAraComRbDiagConditionSkeleton( CAraComRbDiagConditionSkeleton&& ) = delete;

   CAraComRbDiagConditionSkeleton& operator=( const CAraComRbDiagConditionSkeleton& ) = delete;
   CAraComRbDiagConditionSkeleton& operator=( CAraComRbDiagConditionSkeleton&& )      = delete;

   /// Registers handlers on the skeletons and offers the services
   void offer();

   /// Stops offering the services
   void stopOffer();

   /// Publish the updated enable condition state field
   void updateConditionState( EConditionState f_newState );
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
