/*!
 * \file
 *
 * \brief      Unit tests for class dia::Timer
 *
 * \details    Unit tests for class dia::Timer
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>
#include <array>
#include <iostream>

#include <dia_RefCounter.h>

#include "gtest/gtest.h"

using namespace ::testing;

namespace dia {

namespace ukernel {

class MyRefCountable
   : public RefCountableImpl
{
};


class UTRefCounter
   : public ::testing::Test
{
public:
   uint32_t const m_MILLISECONDS_TO_NANOSECONDS_FACTOR { 1000000U };
   uint32_t const m_SECONDS_TO_MILLISECONDS_FACTOR { 1000U };

protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};


/// Description:
///    Create RefCounter.
///
/// Expected result:
///    RefCounter is created.
TEST_F( UTRefCounter, Create )
{
   RefCounter refCounter;

   ASSERT_EQ( 1u, refCounter.getVal()->getVal() );
   ASSERT_FALSE( refCounter.isOrphan() );
}

/// Description:
///    increment and decrement ref-counter.
///
/// Expected result:
///    value is changed correctly.
TEST_F( UTRefCounter, IncrementDecrement )
{
   RefCounter refCounter;

   ASSERT_EQ( 1u, refCounter.getVal()->getVal() );
   refCounter.increment();
   ASSERT_EQ( 2u, refCounter.getVal()->getVal() );
   refCounter.decrement();
   ASSERT_EQ( 1u, refCounter.getVal()->getVal() );
}

/// Description:
///    isOrphan.
///
/// Expected result:
///    isOrphan is dectected when value==0.
TEST_F( UTRefCounter, isOrphan )
{
   RefCounter refCounter;

   ASSERT_EQ( 1u, refCounter.getVal()->getVal() );
   ASSERT_FALSE( refCounter.isOrphan() );
   refCounter.decrement();
   ASSERT_EQ( 0u, refCounter.getVal()->getVal() );
   ASSERT_TRUE( refCounter.isOrphan() );
}

/// Description:
///    getLockName.
///
/// Expected result:
///    lockname is generated according to parameter.
TEST_F( UTRefCounter, getLockName )
{
   uint32_t*   cnt = (uint32_t*) 42;
   std::string gotLockName { RefCounter::RefCounterVal::getLockName( cnt ) };
   std::string wantLockName { "REFCOUNTER42" };

   ASSERT_EQ( wantLockName, gotLockName );
}

/// Description:
///    RefCountableImpl.
///
/// Expected result:
///    refcouter indicates correctly that the referenced object is deleted.
TEST_F( UTRefCounter, RefCountableImpl )
{
   RefCounter::RefCounterVal* refCounterVal { nullptr };
   {
      MyRefCountable myRefCountable;
      refCounterVal = myRefCountable.getRefCounter().getVal();
      refCounterVal->increment();
      ASSERT_TRUE( refCounterVal->hasOwner() );
      ASSERT_EQ( 2u, refCounterVal->getVal() );
   }

   ASSERT_EQ( 1u, refCounterVal->getVal() );
   ASSERT_FALSE( refCounterVal->hasOwner() );
   ASSERT_FALSE( refCounterVal->isOrphan() );
   refCounterVal->decrement();
   ASSERT_TRUE( refCounterVal->isOrphan() );
   delete refCounterVal;
   refCounterVal = nullptr;
}

} // namespace ukernel

} // namespace dia
