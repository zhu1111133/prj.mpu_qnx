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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef BYTESTREAMDATAEQ_H_
#define BYTESTREAMDATAEQ_H_

#include <limits.h>
#include <iostream>

#include "../../dia_DiagSession.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

namespace dia {

namespace engine {

class ByteStreamDataEqMatcher
   : public testing::MatcherInterface<uint8_t*>
{
public:
   explicit ByteStreamDataEqMatcher( uint8_t* pData, uint16_t length )
      : mpData( pData ),
        mLength( length )
   {
   }

   virtual bool MatchAndExplain( uint8_t* pData, testing::MatchResultListener* ) const
   {
      bool mDataMatched = false;

      if( mpData )
      {
         mDataMatched = true;

         for( int i = 0; i < mLength; i++ )
         {
            if( pData[i] != mpData[i] )
            {
               mDataMatched = false;
               break;
            }
         }
      }

      return( mDataMatched );
   }

   virtual void DescribeTo( std::ostream* os ) const
   {
      *os << "data stream matches";
   }

   virtual void DescribeNegationTo( std::ostream* os ) const
   {
      *os << "data stream does not match.";
   }

private:
   const uint8_t* mpData;
   const uint16_t mLength;
};

inline testing::Matcher<uint8_t*> ByteStreamDataEq( uint8_t* pData, uint16_t length )
{
   return MakeMatcher( new ByteStreamDataEqMatcher( pData, length ) );
}

class ByteStreamConstDataEqMatcher
   : public testing::MatcherInterface<const uint8_t*>
{
public:
   explicit ByteStreamConstDataEqMatcher( const uint8_t* pData, uint16_t length )
      : mpData( pData ),
        mLength( length )
   {
   }

   virtual bool MatchAndExplain( const uint8_t* pData, testing::MatchResultListener* ) const
   {
      bool mDataMatched = false;

      if( mpData )
      {
         mDataMatched = true;

         for( int i = 0; i < mLength; i++ )
         {
            if( pData[i] != mpData[i] )
            {
               mDataMatched = false;
               break;
            }
         }
      }

      return( mDataMatched );
   }

   virtual void DescribeTo( std::ostream* os ) const
   {
      *os << "data stream matches";
   }

   virtual void DescribeNegationTo( std::ostream* os ) const
   {
      *os << "data stream does not match.";
   }

private:
   const uint8_t* mpData;
   const uint16_t mLength;
};

inline testing::Matcher<const uint8_t*> ByteStreamConstDataEq( const uint8_t* pData, uint16_t length )
{
   return MakeMatcher( new ByteStreamConstDataEqMatcher( pData, length ) );
}

} // namespace dia

} // namespace engine
#endif /* BYTESTREAMDATAEQ_H_ */
