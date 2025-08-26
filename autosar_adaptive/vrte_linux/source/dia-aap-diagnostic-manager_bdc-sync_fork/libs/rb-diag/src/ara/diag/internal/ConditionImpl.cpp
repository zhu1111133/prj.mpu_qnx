/*!
 * \file
 *
 * \brief     ConditionImpl class definition
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */


#include "ConditionImpl.h"
#include "bosch/vrte/dia/rb_diag_common/Logger.h"
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <bosch/vrte/dia/code_annotation.h>  // for CTC annotation

namespace ara {

namespace diag {

Condition::Impl::Impl( ara::core::InstanceSpecifier const& f_instanceSpecifier )
   : m_conditionState{ getInitialConditionState( f_instanceSpecifier ) }
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   bosch::vrte::exm::ExecutionClientExt exm;
   ara::core::String                    process_identifier( exm.GetProcessIdentifier() );

   m_skeleton = std::make_unique<CAraComRbDiagConditionSkeleton>( f_instanceSpecifier, std::move( process_identifier ) );

   NONCOVERED_BRANCH( UT cannot cover false case we cant control the object from above )

   if( m_skeleton )
   {
      m_skeleton->updateConditionState( static_cast<EConditionState>( m_conditionState ) );

      m_skeleton->offer();
   }
}

//----------------------------------------------------------------------------------------

Condition::Impl::~Impl()
{
   if( m_skeleton )
   {
      m_skeleton->stopOffer();
   }
}

//----------------------------------------------------------------------------------------

ara::core::Result<ara::diag::ConditionType> Condition::Impl::implGetCondition() const
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   return ara::core::Result<ara::diag::ConditionType>::FromValue( m_conditionState );
}

//----------------------------------------------------------------------------------------

ara::core::Result<void> Condition::Impl::implSetCondition( ara::diag::ConditionType f_condition )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_conditionState != f_condition )
   {
      m_conditionState = f_condition;

      if( m_skeleton )
      {
         m_skeleton->updateConditionState( static_cast<EConditionState>( f_condition ) );
      }
      else
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "condition skeleton is nullptr";
      }
   }

   return ara::core::Result<void>::FromValue();
}

//----------------------------------------------------------------------------------------

ara::diag::ConditionType Condition::Impl::getInitialConditionState( ara::core::InstanceSpecifier const& f_instanceSpecifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg const> flatBuffer_sp { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

   if( ( nullptr == flatBuffer_sp ) || ( nullptr == flatBuffer_sp->conditions() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": configuration error!";

      return ara::diag::ConditionType::kConditionTrue;
   }

   for( auto const& condition: *flatBuffer_sp->conditions() )
   {
      if( ( nullptr != condition->conditionInstanceSpecifier() ) && ( ara::core::StringView( condition->conditionInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         return static_cast<ara::diag::ConditionType>( condition->conditionState() );
      }
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << "condition: " << f_instanceSpecifier.ToString() << "not found in configuration!";

   return ara::diag::ConditionType::kConditionTrue;
}

} // namespace diag

} // namespace ara
