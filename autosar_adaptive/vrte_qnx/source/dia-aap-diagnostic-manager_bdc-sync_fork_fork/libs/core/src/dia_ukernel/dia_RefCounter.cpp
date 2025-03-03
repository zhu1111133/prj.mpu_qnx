/*!
 * \file
 *
 * \brief      Refcounter to prevent calling deleted objects without keeping shared pointer
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_RefCounter.h>

// 3rd library headers

// C++ standard library headers

#include <sstream>

namespace dia {

namespace ukernel {

RefCounter::RefCounterVal::RefCounterVal()
   : mCnt( 1 ),
     mHasOwner( true ),
     mLock( getLockName( &mCnt ) )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "lock=%p mCnt=%u", &mLock, mCnt );
}

RefCounter::RefCounterVal::~RefCounterVal()
{
   DIA_TR_INF( "lock=%p mCnt=%u", &mLock, mCnt );
}

RefCounter::RefCounterVal* RefCounter::RefCounterVal::create()
{
   RefCounterVal* res = new RefCounterVal();

   DIA_TR_INF( "lock=%p", &( res->mLock ) );

   return res;
}

void RefCounter::RefCounterVal::increment()
{
   DIA_TR_INF( "lock=%p, old mCnt=%u", &mLock, mCnt );
   ukernel::LockScope lockScope( mLock );

   ++mCnt;
}

void RefCounter::RefCounterVal::decrement()
{
   DIA_TR_INF( "lock=%p old mCnt=%u", &mLock, mCnt );
   ukernel::LockScope lockScope( mLock );

   if( 0 < mCnt )
   {
      --mCnt;
   }
}

bool RefCounter::RefCounterVal::hasOwner()
{
   DIA_TR_INF( "RefCounterVal::hasOwner() lock=%p: %s",
               &mLock, ( mHasOwner != 0 ) ? "true" : "false" );

   return mHasOwner;
}

void RefCounter::RefCounterVal::unsetOwner()
{
   DIA_TR_INF( "RefCounterVal::unsetOwner() lock=%p", &mLock );
   mHasOwner = false;
}

bool RefCounter::RefCounterVal::isOrphan()
{
   DIA_TR_INF( "lock=%p: %s", &mLock, ( mCnt == 0 ) ? "true" : "false" );

   return mCnt == 0;
}

uint32_t RefCounter::RefCounterVal::getVal()
{
   DIA_TR_INF( "lock=%p: mCnt=%u", &mLock, mCnt );

   return mCnt;
}

std::string RefCounter::RefCounterVal::getLockName( uint32_t* pCnt )
{
   std::ostringstream oss;
   std::string        lockName;

   oss << "REFCOUNTER" << (uint64_t) pCnt;
   lockName = oss.str();

   return lockName;
}

RefCounter::RefCounter()
{
   val = RefCounterVal::create();
}

RefCounter::~RefCounter()
{
   val->unsetOwner();
   val->decrement();

   if( val->isOrphan() )
   {
      delete val;
      val = nullptr;
   }
}

} // namespace dia

} // namespace ukernel
