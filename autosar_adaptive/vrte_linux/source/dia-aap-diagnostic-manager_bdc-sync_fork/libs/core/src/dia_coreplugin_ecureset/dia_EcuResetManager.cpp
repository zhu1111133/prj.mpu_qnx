/*!
 * \file
 *
 * \brief      ECUReset Manager
 *
 * \details    Manager will handle Reset Strategies
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_EcuResetManager.h"
#include "dia_EcuResetStrategy.h"
#include "dia_IEcuResetListener.h"
#include <dia_InterfaceManager.h>

namespace dia {

namespace ecureset {

// implementation of the singleton methods
DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( EcuResetManager )

t_EcuResetManagerFP g_getInstanceOfEcuResetManagerFP = EcuResetManager::getInstance;
t_voidFP g_releaseInstanceOfEcuResetManagerFP = EcuResetManager::deleteInstance;

// ----------------------------------------------------------------------------

void setEcuResetManagerFunctionPointers
(
   t_EcuResetManagerFP getInstanceOfEcuResetManager,
   t_voidFP            releaseInstanceOfEcuResetManager
)
{
   g_getInstanceOfEcuResetManagerFP     = getInstanceOfEcuResetManager;
   g_releaseInstanceOfEcuResetManagerFP = releaseInstanceOfEcuResetManager;
}

// ----------------------------------------------------------------------------

EcuResetManager* getInstanceOfEcuResetManager()
{
   DIA_TR_INF( "call of getInstanceOfEcuResetManager()" );

   return g_getInstanceOfEcuResetManagerFP();
}

// ----------------------------------------------------------------------------

void releaseInstanceOfEcuResetManager()
{
   DIA_TR_INF( "call of releaseInstanceOfEcuResetManager()" );
   g_releaseInstanceOfEcuResetManagerFP();
}

// ----------------------------------------------------------------------------

EcuResetManager::EcuResetManager()
   : ukernel::Object(),
     Manager<EcuResetStrategy, UID>( "dia::EcuResetManager" ),
     IEcuResetManager(),
     mTypeResetStrategyRep(),
     mListenerRep()
{
   DIA_TR_SCOPE();
   EcuResetManager::setup();
}

// ----------------------------------------------------------------------------

EcuResetManager::~EcuResetManager()
{
//TODO: Keep the commented out exception until new solution found
//   _BP_TRY_BEGIN
//   {
   mPluginRep.clear();
   mTypeResetStrategyRep.clear();
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: dia_EcuResetManager::~dia_EcuResetManager !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
   EcuResetManager::tearDown();
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::addEcuResetStrategy( std::shared_ptr<EcuResetStrategy> f_pEcuResetStrategy )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pEcuResetStrategy )
   {
      DIA_TR_WRN( "Input pointer is invalid" );

      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Adding new EcuResetStratergy ID: %u (%s) with ResetType %u", f_pEcuResetStrategy->getUID(), f_pEcuResetStrategy->getName().c_str(),
               f_pEcuResetStrategy->getResetType() );

   // Map the reset type and the pointer and add to Rep
   mTypeResetStrategyRep [f_pEcuResetStrategy->getResetType()] = f_pEcuResetStrategy;
   // Add Strategy to Manager Repo
   tDiaResult retCode = this->addPlugin( f_pEcuResetStrategy );

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::removeEcuResetStrategy( UID const f_UID )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   auto itUID = mPluginRep.find( f_UID );

   if( itUID != mPluginRep.end() )
   {
      if( nullptr != itUID->second )
      {
         const ResetType resType = itUID->second->getResetType();

         DIA_TR_INF( "uid=0x%08X resType=0x%08X", f_UID, resType );

         std::map<ResetType, std::shared_ptr<EcuResetStrategy>>::iterator itType = mTypeResetStrategyRep.find( resType );

         if( itType != mTypeResetStrategyRep.end() )
         {
            mPluginRep.erase( itUID );
            mTypeResetStrategyRep.erase( itType );
            retCode = DIA_SUCCESS;
         }
         else
         {
            DIA_TR_ERR( "resType=0x%08X not found", resType );
            retCode = DIA_E_NOT_FOUND;
         }
      }
      else
      {
         DIA_TR_ERR( "UID=0x%08X NULL ptr in map", f_UID );
         retCode = DIA_E_INVALID_POINTER;
      }
   }
   else
   {
      DIA_TR_ERR( "UID=0x%08X not found", f_UID );
      retCode = DIA_E_NOT_FOUND;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::queryEcuResetStrategy( UID const f_UID, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy )
{
   DIA_TR_SCOPE();
   f_pEcuResetStrategy = nullptr;
   tDiaResult retCode = DIA_FAILED;
   auto       iter    = mPluginRep.find( f_UID );

   if( iter != mPluginRep.end() )
   {
      f_pEcuResetStrategy = iter->second;

      if( nullptr != f_pEcuResetStrategy )
      {
         DIA_TR_INF( "found (UID=0x%08X, resetType=%u)", f_UID, f_pEcuResetStrategy->getResetType() );
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "f_pEcuResetStrategy is a nullptr." );
         retCode = DIA_E_INVALID_POINTER;
      }
   }
   else
   {
      DIA_TR_ERR( "not found UID=0x%08X ", f_UID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult EcuResetManager::queryEcuResetStrategyByResetType( const ResetType f_TypeOfReset, std::shared_ptr<EcuResetStrategy>& f_pEcuResetStrategy )
{
   DIA_TR_SCOPE();

   f_pEcuResetStrategy = nullptr;
   tDiaResult retCode = DIA_FAILED;
   auto       iter    = mTypeResetStrategyRep.find( f_TypeOfReset );

   if( iter != mTypeResetStrategyRep.end() )
   {
      f_pEcuResetStrategy = iter->second;

      if( nullptr != f_pEcuResetStrategy )
      {
         DIA_TR_INF( "found (UID=0x%08X, resetType=%d)", f_pEcuResetStrategy->getUID(), f_pEcuResetStrategy->getResetType() );
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "f_pEcuResetStrategy is a nullptr." );
         retCode = DIA_E_INVALID_POINTER;
      }
   }
   else
   {
      DIA_TR_ERR( "does not exist for reset type:%u", f_TypeOfReset );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

size_t EcuResetManager::getSizeOfRepository() const
{
   return mPluginRep.size();
}

// ----------------------------------------------------------------------------

const std::map<UID, std::shared_ptr<EcuResetStrategy>>& EcuResetManager::getEcuResetStrategies() const
{
   return mPluginRep;
}

// ----------------------------------------------------------------------------

//const EcuResetStrategy* EcuResetManager::getResetStratergyHandler ( UID uid )
//{
//   DIA_TR_SCOPE();
//
//   std::map<UID,std::shared_ptr<EcuResetStrategy>>::const_iterator iter = mUIDResetStrategyRep.find(uid);
//   if ( iter != mUIDResetStrategyRep.end() )
//   {
//      return iter->second;
//   }
//   else
//   {
//      DIA_TR_ERR("uid=0x%08X not found, return NULL", uid);
//      return NULL;
//   }
//}

//const EcuResetStrategy* EcuResetManager::getResetStratergyHandler ( ResetType resetType )
//{
//   DIA_TR_SCOPE();
//
//   std::map<ResetType,std::shared_ptr<EcuResetStrategy>>::const_iterator iter = mTypeResetRep.find(resetType);
//   if ( iter != mTypeResetRep.end() )
//   {
//      return iter->second;
//   }
//   else
//   {
//      DIA_TR_ERR("resetType=0x%02X not found, return NULL.", resetType);
//      return NULL;
//   }
//}

//-----------------------------------------------------------------------------

// void EcuResetManager::vOnEcuResetUpdate (EcuResetStrategy* pEcuResetStrategy, tDiaResult result) const
// {
//    DIA_TR_SCOPE();
//
//    if (nullptr == pEcuResetStrategy)
//    {
//       DIA_TR_ERR("####### !!! pEcuResetStrategy is NULL !!! #######");
//       return;
//    }
//
//    DIA_TR_INF("###########################################");
//    DIA_TR_INF("#");
//    DIA_TR_INF("# vOnEcuResetUpdate !!");
//    DIA_TR_INF("#");
//    DIA_TR_INF("# NAME      = %s",       pEcuResetStrategy->getName());
//    DIA_TR_INF("# UID       = 0x%08X",   pEcuResetStrategy->getUID());
//    DIA_TR_INF("# RESETTYPE = 0x%02X",   pEcuResetStrategy->getResetType());
//    DIA_TR_INF("#");
//    DIA_TR_INF("###########################################");
//
//    IEcuResetListener* pListener = nullptr;
//    queryListener<IEcuResetListener>(&pListener);
//
//    if (pListener)
//    {
//       DIA_TR_INF("pListener is not NULL.");
//       pListener->vOnEcuResetUpdate (pEcuResetStrategy, result);
//    }
//    else
//    {
//       DIA_TR_ERR("########### pListener is NULL ########### ");
//    }
// }

} // namespace ecureset

} // namespace dia
