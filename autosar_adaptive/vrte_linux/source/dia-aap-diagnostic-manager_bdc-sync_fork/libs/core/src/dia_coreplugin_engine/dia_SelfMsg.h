/*!
 * \file
 *
 * \brief      This file contains generic declaration and definition to async send messages to self
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_DIA_SELF_MSG_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_SELF_MSG_H_INCLUDED

#include <dia_core.h>

#include "dia_EngineUds.h"
#include "dia_EngineManager.h"
#include <dia_Functor.h>
#include <dia_RefCounter.h>


namespace dia {

namespace engine {

// RefCounter has been moved from namespace engine to ukernel.
// To avoid breaking of existing code, we include the RefCounter
// also into the namespace engine.
using RefCounter = ukernel::RefCounter;

template<class CLSTARGET, class ARG>
class SelfMsg
   : public ukernel::EventIntMsgRxGeneric
{
private:
   SelfMsg( ukernel::RefCounter::RefCounterVal* f_RefCounterVal, std::shared_ptr<ukernel::FunctorImpl<CLSTARGET, ARG>> f_Functor )
      : ukernel::Object(),
        EventIntMsgRxGeneric( f_Functor ),
        mRefCounterVal( f_RefCounterVal )
   {
      DIA_TR_SCOPE();
   }

public:
   static tDiaResult createAndPostNullPtr( CLSTARGET* target )
   {
      return createAndPost( target, target->getRefCounter().getVal(), &CLSTARGET::onMsg, (ARG) nullptr );
   }

   static tDiaResult createAndPostDefault( CLSTARGET* target )
   {
      ARG arg;

      return createAndPost( target, target->getRefCounter().getVal(), &CLSTARGET::onMsg, arg );
   }

   static tDiaResult createAndPost( CLSTARGET* target, ARG arg )
   {
      return createAndPost( target, target->getRefCounter().getVal(), &CLSTARGET::onMsg, arg );
   }

   static tDiaResult createAndPost( CLSTARGET* target, ukernel::RefCounter& refCounter, typename ukernel::FunctorImpl<CLSTARGET, ARG>::MemFuncPtr fn )
   {
      return createAndPost( target, refCounter.getVal(), fn );
   }

   static tDiaResult createAndPost( CLSTARGET* target, ukernel::RefCounter::RefCounterVal* refCounterVal, typename ukernel::FunctorImpl<CLSTARGET, ARG>::MemFuncPtr fn, ARG arg )
   {
      DIA_TR_SCOPE();
      auto functor = std::make_shared<ukernel::FunctorImpl<CLSTARGET, ARG>>( target, fn, arg );

      if( nullptr == functor )
      {
         return DIA_E_INVALID_POINTER;
      }
      SelfMsg* poThis = new SelfMsg( refCounterVal, functor );

      if( ( nullptr == poThis ) || ( nullptr == poThis->mRefCounterVal ) || !poThis->mRefCounterVal->hasOwner() )
      {
         DIA_TR_ERR( "Message is a nullptr or has no owner." );
         delete poThis;
         poThis = nullptr;

         return DIA_E_INVALID_POINTER;
      }
      poThis->mRefCounterVal->increment();

      return poThis->post();
   }

protected:
   virtual tDiaResult post()
   {
      DIA_TR_SCOPE();

      auto               engineMgr_p = engine::getInstanceOfEngineManager();
      engine::EngineUds* engineUds_p { nullptr };

      if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
      {
         engineUds_p->vEmit( this );
      }

      return DIA_SUCCESS;
   }

public:
   tDiaResult execute( void ) override
   {
      DIA_TR_SCOPE();

      if( mRefCounterVal )
      {
         mRefCounterVal->decrement();

         if( mRefCounterVal->isOrphan() )
         {
            delete mRefCounterVal;

            return DIA_E_INVALID_POINTER;
         }

         if( !mRefCounterVal->hasOwner() )
         {
            return DIA_E_INVALID_POINTER;
         }
      }

      return Event::execute();
   }

   ~SelfMsg() override
   {
      DIA_TR_SCOPE();

#if 0
      if( !mRefCounterVal )
      {
         return;
      }
      mRefCounterVal->decrement();

      if( mRefCounterVal->isOrphan() )
      {
         delete mRefCounterVal;
      }
#endif
   }

private:
   ukernel::RefCounter::RefCounterVal* mRefCounterVal;
};


template<class CLSTARGET, class ARG>
tDiaResult createAndPostSelfMsg( CLSTARGET* target, ARG msg )
{
   return SelfMsg<CLSTARGET, ARG>::createAndPost( target, msg );
}

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_SELF_MSG_H_INCLUDED
