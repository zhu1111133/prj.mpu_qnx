/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_INTERFACE_MANAGER_H_
#define TESTS_VRTE_UT_MOCKS_INTERFACE_MANAGER_H_

#include "gmock/gmock.h"
#include <dia_InterfaceManager.h>
#include <dia_Lock.h>

using namespace dia::ukernel;
using namespace dia;

class MockInterfaceManager
   : public InterfaceManager
{
public:
   //mock methods
   MOCK_METHOD0( getInstanceOfInterfaceManager, InterfaceManager * ( ) );
   MOCK_METHOD0( releaseInstanceOfInterfaceManager, void() );
   MOCK_METHOD2( setInterfaceManagerFunctionPointers, void ( t_GetInstanceOfInterfaceManagerFP, t_ReleaseInstanceOfInterfaceManagerFP ) );
   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( tearDown, tDiaResult() );
   MOCK_METHOD2( queryInterface, tDiaResult( IDem * *f_iInterface_p, UID f_swclUID ) );
};

MockInterfaceManager* mockInterfaceManagerptr { nullptr };

namespace dia {

namespace ukernel {

InterfaceManager::InterfaceManager()
   : m_syncObjInterfaces( "dummy" ),
     m_syncObjListeners( "dummy" )
{
}

InterfaceManager::~InterfaceManager() noexcept
{
}

InterfaceManager* getInstanceOfInterfaceManager()
{
   if( !mockInterfaceManagerptr )
   {
      std::cerr << "Initialize mockInterfaceManagerptr!" << std::endl;

      return nullptr;
   }

   return mockInterfaceManagerptr->getInstanceOfInterfaceManager();
}

void releaseInstanceOfInterfaceManager()
{
   if( !mockInterfaceManagerptr )
   {
      std::cerr << "Initialize mockInterfaceManagerptr!" << std::endl;

      return;
   }
   mockInterfaceManagerptr->releaseInstanceOfInterfaceManager();
}

void setInterfaceManagerFunctionPointers( t_GetInstanceOfInterfaceManagerFP getInstanceOfInterfaceManager, t_ReleaseInstanceOfInterfaceManagerFP releaseInstanceOfInterfaceManager )
{
   if( !mockInterfaceManagerptr )
   {
      std::cerr << "Initialize mockInterfaceManagerptr!" << std::endl;

      return;
   }
   mockInterfaceManagerptr->setInterfaceManagerFunctionPointers( getInstanceOfInterfaceManager, releaseInstanceOfInterfaceManager );
}

tDiaResult InterfaceManager::setup()
{
   if( !mockInterfaceManagerptr )
   {
      std::cerr << "Initialize mockInterfaceManagerptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockInterfaceManagerptr->setup();
}

tDiaResult InterfaceManager::tearDown()
{
   if( !mockInterfaceManagerptr )
   {
      std::cerr << "Initialize mockInterfaceManagerptr!" << std::endl;

      return DIA_E_ERROR;
   }

   return mockInterfaceManagerptr->tearDown();
}

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_INTERFACE_MANAGER_H_
