/*!
 * \file
 *
 * \brief      EnableCondition QT app: EnableCondition wrapper
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rbdiag_eventmanagement_test_app
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <DemTestAppCondition.h>

namespace ara {

namespace diag {

namespace test {

bool DemTestAppCondition::checkIdValidity( condAppIdType f_id )
{
   if( m_ConditionsMap.find( f_id ) != m_ConditionsMap.end() )
   {
      return true;
   }

   return false;
}

bool DemTestAppCondition::setCondition( condAppIdType f_id, bool f_state )
{
   std::cout << "setCondition ..... f_id " << f_id << " state " << f_state << std::endl;

   auto result = m_ConditionsMap.at( f_id )->SetCondition( f_state ? ConditionType::kConditionTrue : ConditionType::kConditionFalse );

   if( result.HasValue() )
   {
      return true;
   }

   std::cout << "setCondition Failed" << std::endl;

   return false;
}

bool DemTestAppCondition::getCondition( condAppIdType f_id ) const
{
   std::cout << "getCondition ..... f_id " << f_id << std::endl;

   auto result = m_ConditionsMap.at( f_id )->GetCondition();

   if( result.HasValue() )
   {
      return( static_cast<bool>( result.Value() ) );
   }
   std::cout << "getCondition Failed" << std::endl;

   return false;
}

} // namespace test

} // namespace diag

} // namespace ara
