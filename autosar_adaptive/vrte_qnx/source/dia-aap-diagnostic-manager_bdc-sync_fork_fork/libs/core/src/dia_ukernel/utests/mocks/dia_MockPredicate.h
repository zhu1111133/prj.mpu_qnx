/*!
 * \file
 *
 * \brief      Mock for Predicate
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_UCORE_DIA_MOCK_PREDICATE_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_PREDICATE_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_Predicate.h>

namespace dia {

namespace ukernel {

class MockPredicate
   : public Predicate
{
public:
   MockPredicate( CLASSID cid, UID uid )
      : Predicate( cid, uid )
   {
   }

   virtual ~MockPredicate()
   {
   }

   MOCK_METHOD0( match, tDiaResult() );
   MOCK_CONST_METHOD0( isMatched, bool() );
   MOCK_METHOD1( update, void (const std::vector<uint32_t>& args) );
   MOCK_METHOD0( clone, Predicate * ( ) );
   MOCK_METHOD0( checkPreConditions,bool() );
};

}

}

#endif // DIA_UCORE_DIA_MOCK_PREDICATE_H_INCLUDED
