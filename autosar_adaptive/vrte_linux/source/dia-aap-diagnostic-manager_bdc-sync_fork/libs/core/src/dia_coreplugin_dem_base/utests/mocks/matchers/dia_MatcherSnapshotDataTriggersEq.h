/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_SNAPSHOT_DATA_TRIGGERS_EQ_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_SNAPSHOT_DATA_TRIGGERS_EQ_H_INCLUDED

//#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <list>

//#include "dia_MockDemEventMemory.h"
//#include "dia_MockDemEventMemoryConfiguration.h"
//#include "dia_MockDemEventRecordConfiguration.h"
//#include "dia_MockDemEventRecord.h"
//#include "dia_MockDemSnapshotDataCollectionStrategy.h"

#include <dia_dem_types.h>
//#include <dia_DemSnapshotDataRecord.h>

//#include "../dia_osal_mock.h"
//#include "../../../framework/dia_tclDiagSession.h"

using namespace ::testing;

namespace dia {

namespace dem {

class SnapshotDataTriggersMatcher
   : public MatcherInterface<std::list<eTriggerDataCapture> const&>
{
public:
   explicit SnapshotDataTriggersMatcher( eTriggerDataCapture trigger )
   {
      m_triggerList.push_back( trigger );
   }

   explicit SnapshotDataTriggersMatcher( std::list<eTriggerDataCapture> triggerList )
   {
      m_triggerList = triggerList;
   }

   virtual bool MatchAndExplain( std::list<eTriggerDataCapture> const& triggerList, MatchResultListener* /*listener*/ ) const
   {
      bool areTriggersMatched { false };

      if( triggerList.size() == m_triggerList.size() )
      {
         size_t matchedTriggers { 0 };

         for( auto requiredTrigger : m_triggerList )
         {
            bool isTriggerMatched { false };

            for( auto providedTrigger : triggerList )
            {
               if( requiredTrigger == providedTrigger )
               {
                  isTriggerMatched = true;
                  matchedTriggers++;
                  break;
               }
            }

            if( !isTriggerMatched )
            {
               break;
            }
         }

         if( matchedTriggers == triggerList.size() )
         {
            areTriggersMatched = true;
         }
      }

      return( areTriggersMatched );
   }

   virtual void DescribeTo( ::std::ostream* os ) const
   {
      *os << "snapshot data triggers matched";
   }

   virtual void DescribeNegationTo( ::std::ostream* os ) const
   {
      *os << "snapshot data triggers do not match";
   }

private:
   std::list<eTriggerDataCapture> m_triggerList;
};

inline Matcher<std::list<eTriggerDataCapture> const&> SnapshotDataTriggersEq( std::list<eTriggerDataCapture> const& triggerList )
{
   return MakeMatcher( new SnapshotDataTriggersMatcher( triggerList ) );
}

inline Matcher<std::list<eTriggerDataCapture> const&> SnapshotDataTriggersEq( eTriggerDataCapture trigger )
{
   return MakeMatcher( new SnapshotDataTriggersMatcher( trigger ) );
}

}

}

//inline Matcher<std::list<dia::dem::eTriggerDataCapture> const&>
//SnapshotDataTriggersEq ( std::list<dia::dem::eTriggerDataCapture> const & triggerList ) {
//   return MakeMatcher(new dia::dem::SnapshotDataTriggersMatcher(triggerList));
//}
//
//inline Matcher<std::list<dia::dem::eTriggerDataCapture> const&>
//SnapshotDataTriggersEq ( dia::dem::eTriggerDataCapture trigger ) {
//   return MakeMatcher(new dia::dem::SnapshotDataTriggersMatcher(trigger));
//}

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_SNAPSHOT_DATA_TRIGGERS_EQ_H_INCLUDED
