/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKSECURITYMANAGER_H_
#define DIA_MOCKSECURITYMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_SecurityManager.h>

namespace dia {

namespace security {

class MockSecurityManager
   : public SecurityManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockSecurityManager );

public:
   void mockDestroy( void )
   {
      SecurityManager::deleteInstance();
   }

//   void mockPushFront ( dia_Command* pCmd ) { dia_CommandController::pushFront(pCmd); }
//   void mockPushBack ( dia_Command* pCmd ) { dia_CommandController::pushBack(pCmd); }

   MOCK_METHOD1( addSecurityLevel, bool ( SecurityLevel * pSecLevel ) );
   MOCK_METHOD1( removeSecurityLevel, tDiaResult( UID uid ) );
//   MOCK_METHOD1(setLevel, tDiaResult ( dia_eSecurityLevelType type ));
   MOCK_CONST_METHOD1( getActiveLevels, void ( std::list<std::shared_ptr<SecurityLevel>>& activeLevels ) );
//   MOCK_METHOD0(pGetLevel, dia_SecurityLevel* ());
   MOCK_METHOD1( pGetLevel, std::shared_ptr<SecurityLevel>( UID uid ) );
   MOCK_METHOD1( pGetLevelUDS, std::shared_ptr<SecurityLevel>( uint8_t udsID ) );
   MOCK_METHOD1( getStatus, SecurityLevelStatus( UID uid ) );
   MOCK_METHOD0( lock, tDiaResult() );
   MOCK_METHOD0( unlock, tDiaResult() );
   MOCK_METHOD2( vOnSessionChanged, void (const uint8_t newSessionId, const uint8_t oldSessionId) );
//   MOCK_METHOD0(loadSecurityLevel, UID ());
//   MOCK_CONST_METHOD1(saveSecurityLevel, tDiaResult ( UID uid ));
   MOCK_METHOD0( initialize, tDiaResult() );
   MOCK_METHOD1( getAccessTypes, tDiaResult( std::vector<uint16_t>& accessTypes ) );
   MOCK_METHOD1( onSecurityLevelUpdate, void ( SecurityLevel & secLevel ) );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MockSecurityManager( void )
   {
   }

   virtual ~MockSecurityManager()
   {
   }
};

extern SecurityManager* UTgetInstanceOfSecurityManager();
extern void UTreleaseInstanceOfSecurityManager();

} // namespace security

} // namespace dia
#endif /* DIA_MOCKSECURITYMANAGER_H_ */
