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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_EXTENDED_DATA_TRIGGERS_EQ_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_EXTENDED_DATA_TRIGGERS_EQ_H_INCLUDED

#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <list>

#include <dia_dem_types.h>

using namespace ::testing;

namespace dia {

namespace dem {

class ExtendedDataTriggersMatcher
   : public MatcherInterface<std::list<eTriggerDataCapture> const&>
{
public:
   explicit ExtendedDataTriggersMatcher( eTriggerDataCapture trigger )
   {
      m_triggerList.push_back( trigger );
   }

   explicit ExtendedDataTriggersMatcher( std::list<eTriggerDataCapture> triggerList )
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
                  ++matchedTriggers;
                  break;
               }
            }

            if( !isTriggerMatched )
            {
               break;
            }
         }

         if( triggerList.size() == matchedTriggers )
         {
            areTriggersMatched = true;
         }
      }

      return( areTriggersMatched );
   }

   void DescribeTo( ::std::ostream* os ) const override
   {
      *os << "Extended data triggers matched";
   }

   void DescribeNegationTo( ::std::ostream* os ) const override
   {
      *os << "Extended data triggers do not match";
   }

private:
   std::list<eTriggerDataCapture> m_triggerList;
};

inline Matcher<std::list<eTriggerDataCapture> const&> ExtendedDataTriggersEq( std::list<eTriggerDataCapture> const& triggerList )
{
   return MakeMatcher( new ExtendedDataTriggersMatcher( triggerList ) );
}

inline Matcher<std::list<eTriggerDataCapture> const&> ExtendedDataTriggersEq( eTriggerDataCapture trigger )
{
   return MakeMatcher( new ExtendedDataTriggersMatcher( trigger ) );
}

}

}

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MATCHERS_DIA_MATCHER_EXTENDED_DATA_TRIGGERS_EQ_H_INCLUDED
