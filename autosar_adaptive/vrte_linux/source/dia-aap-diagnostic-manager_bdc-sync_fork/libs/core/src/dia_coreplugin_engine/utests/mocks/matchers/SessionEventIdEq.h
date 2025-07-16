/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef SESSIONEVENTIDEQ_H_
#define SESSIONEVENTIDEQ_H_

#include <limits.h>
#include <iostream>

#include "../../dia_DiagSession.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

namespace dia {

namespace engine {

class SessionEventIdEqMatcher
   : public testing::MatcherInterface<DiagSession::tclEvent*>
{
public:
   explicit SessionEventIdEqMatcher( event::tenEventId id )
      : mEventID( id )
   {
   }

   virtual bool MatchAndExplain( DiagSession::tclEvent* pSessionEvent, testing::MatchResultListener* /*listener*/ ) const
   {
      bool isMatched = false;

      if( pSessionEvent && ( pSessionEvent->getEventID() == mEventID ) )
      {
         isMatched = true;
      }

      return isMatched;
   }

   virtual void DescribeTo( std::ostream* os ) const
   {
      *os << "DiagSession::tclEvent identifier matches.";
   }

   virtual void DescribeNegationTo( std::ostream* os ) const
   {
      *os << "DiagSession::tclEvent identifier does not match.";
   }

private:
   const event::tenEventId mEventID;
};

inline testing::Matcher<DiagSession::tclEvent*> SessionEventIdEq( event::tenEventId id )
{
   return MakeMatcher( new SessionEventIdEqMatcher( id ) );
}

} // namespace dia

} // namespace engine
#endif /* SESSIONEVENTIDEQ_H_ */
