/*!
 * \file       DemTestAppCondition.h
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

#ifndef DEMTESTAPPENABITIONS_H_
#define DEMTESTAPPENABITIONS_H_

#include <ara/diag/condition.h>
#include <map>

namespace ara {

namespace diag {

namespace test {

typedef uint16_t condAppIdType;

class DemTestAppCondition
{
private:
   static std::shared_ptr<DemTestAppCondition> m_Instance;

public:
   static std::shared_ptr<DemTestAppCondition> getInstance()
   {
      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<DemTestAppCondition>();
      }

      return m_Instance;
   }

   static std::shared_ptr<DemTestAppCondition> getInstanceOfDemTestAppCondition()
   {
      return DemTestAppCondition::getInstance();
   }

   static void deleteInstanceOfDemTestAppCondition()
   {
      m_Instance = nullptr;
   }

   bool checkIdValidity( condAppIdType f_id );
   bool setCondition( condAppIdType f_id, bool f_state );
   bool getCondition( condAppIdType f_id ) const;

   std::map<condAppIdType, std::unique_ptr<ara::diag::Condition>> m_ConditionsMap;
};

} // namespace test

} // namespace diag

} // namespace ara
#endif /* DEMTESTAPPENABITIONS_H_ */
