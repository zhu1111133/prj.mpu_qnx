//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETMANAGER_H_INCLUDED

#include <dia_core.h>

namespace dia {

namespace ecureset {

typedef uint8_t ResetType;

class EcuResetStrategy;

class EcuResetManager
{
public:
   EcuResetManager() = default;

   ~EcuResetManager() = default;

   tDiaResult addEcuResetStrategy( std::shared_ptr<EcuResetStrategy> )
   {
      return DIA_SUCCESS;
   }

   tDiaResult removeEcuResetStrategy( const dia::UID )
   {
      return DIA_SUCCESS;
   }

   tDiaResult queryEcuResetStrategy( const dia::UID, std::shared_ptr<EcuResetStrategy>& )
   {
      return DIA_SUCCESS;
   }

   tDiaResult queryEcuResetStrategyByResetType( const ResetType, std::shared_ptr<EcuResetStrategy>& )
   {
      return DIA_SUCCESS;
   }

   static EcuResetManager* getInstance( void )
   {
      DIA_TR_INF( "Calling getInstanceOfEcuResetManager from MOCK" );

      if( m_ecuResetManager == nullptr )
      {
         m_ecuResetManager = new EcuResetManager();
      }

      return m_ecuResetManager;
   }

   static EcuResetManager* m_ecuResetManager;
};

extern EcuResetManager* getInstanceOfEcuResetManager( void );

}

}

#endif // TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETMANAGER_H_INCLUDED
