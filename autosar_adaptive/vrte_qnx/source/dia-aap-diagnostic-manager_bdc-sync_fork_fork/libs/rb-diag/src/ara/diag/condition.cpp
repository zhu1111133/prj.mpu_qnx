/*!
 * \file
 *
 * \brief     Condition class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/diag/condition.h>
#include <ara/diag/internal/ConditionImpl.h>

namespace ara {

namespace diag {

Condition::Condition( const ara::core::InstanceSpecifier& specifier )
   : m_impl{ std::make_unique<Impl>( specifier ) }
{
}

Condition::~Condition() noexcept = default;

ara::core::Result<ConditionType> Condition::GetCondition() const
{
   return m_impl->implGetCondition();
}

ara::core::Result<void> Condition::SetCondition( ConditionType condition ) const
{
   return m_impl->implSetCondition( condition );
}

} // namespace diag

} // namespace ara
