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
#ifndef DIA_UCORE_REF_COUNTER_H_INCLUDED
#define DIA_UCORE_REF_COUNTER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_LockScope.h>

// 3rd library headers

// C++ standard library headers



namespace dia {

namespace ukernel {

class RefCounter
{
public:
   class RefCounterVal
   {
private:
      RefCounterVal();

public:
      virtual ~RefCounterVal();

      static RefCounterVal* create();
      void increment();

      void decrement();

      bool hasOwner();

      void unsetOwner();

      bool isOrphan();

      uint32_t getVal();

      static std::string getLockName( uint32_t* pCnt );

      uint32_t      mCnt;
      bool          mHasOwner;
      ukernel::Lock mLock;
   };


   RefCounter();

   ~RefCounter();

   void increment()
   {
      val->increment();
   }

   void decrement()
   {
      val->decrement();
   }

   bool isOrphan()
   {
      return val->isOrphan();
   }

   RefCounterVal* getVal()
   {
      return val;
   }

private:
   RefCounterVal* val;
};


class RefCountable
{
public:
   virtual RefCounter& getRefCounter() = 0;
};

class RefCountableImpl
   : public RefCountable
{
public:
   RefCounter& getRefCounter() override
   {
      return mRefCounter;
   }

private:
   RefCounter mRefCounter;
};

} // namespace dia

} // namespace ukernel

#endif // DIA_UCORE_REF_COUNTER_H_INCLUDED
