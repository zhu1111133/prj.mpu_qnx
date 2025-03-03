//! @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIB_DIA_VRTEPLUGIN_DCM_UTEST_MOCKS_DIA_INTERFACEMANAGER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_UTEST_MOCKS_DIA_INTERFACEMANAGER_H_

#include "dia_RoutineCtrlManager.h"
#include <dia_IDemInterfaceMock.h>
#include <dia_IPermissionCheckManufacturerListener.h>
#include <dia_IPermissionCheckSupplierListener.h>

extern bool glb_SetInterfaceListenerFail;

namespace dia {

extern tDiaResult queryPermissionCheckManufacturerListenerMockReturnValue;
extern tDiaResult queryPermissionCheckSupplierListenerMockReturnValue;

namespace engine {

extern IPermissionCheckManufacturerListener* pPermissionCheckManufacturerListenerMock;
extern IPermissionCheckSupplierListener*     pPermissionCheckSupplierListenerMock;

}

namespace ukernel {

template<class _T>
tDiaResult queryInterface( _T** )
{
   return DIA_SUCCESS;
}

template<class _L, class _N>
tDiaResult assignNotifier( void )
{
   return DIA_SUCCESS;
}

template<typename T> tDiaResult setInterface( T* )
{
   return DIA_SUCCESS;
}

template<class _T> tDiaResult setInterfaceListener( _T* )
{
   if( glb_SetInterfaceListenerFail )
   {
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

template< > inline tDiaResult setInterfaceListener( dem::IDemEventMemoryListener* )
{
   MockDemInterfaceListener tObj;
   tDiaResult               retVal = tObj.getStatusSetInterface();

   return retVal;
}

template< > inline tDiaResult setInterfaceListener( dem::IDemEventStatusListener* )
{
   MockDemInterfaceListener tObj;
   tDiaResult               retVal = tObj.getStatusSetInterface();

   return retVal;
}

template<class _T> tDiaResult queryListener( _T** pListener )
{
   *pListener = nullptr;

   return DIA_SUCCESS;
}

template< > inline tDiaResult queryInterface<IDem>( IDem** pInterface )
{
   if( glb_SetInterfaceResultFail )
   {
      return DIA_FAILED;
   }

   *pInterface = DemInterfaceMock::getInstanceDemInterface();

   return DIA_SUCCESS;
}

template< > inline tDiaResult queryListener<engine::IPermissionCheckManufacturerListener>( engine::IPermissionCheckManufacturerListener** pListener )
{
   *pListener = engine::pPermissionCheckManufacturerListenerMock;

   return queryPermissionCheckManufacturerListenerMockReturnValue;
}

template< > inline tDiaResult queryListener<engine::IPermissionCheckSupplierListener>( engine::IPermissionCheckSupplierListener** pListener )
{
   *pListener = engine::pPermissionCheckSupplierListenerMock;

   return queryPermissionCheckSupplierListenerMockReturnValue;
}

template<class _T> tDiaResult unsetInterfaceListener( _T* )
{
   return DIA_SUCCESS;
}

template< > inline tDiaResult unsetInterfaceListener( dia::dem::IDemEventMemoryListener* )
{
   return DIA_SUCCESS;
}

class InterfaceManager
{
public:
   InterfaceManager()
   {
   };
   ~InterfaceManager()
   {
   };

   template<class _T>
   tDiaResult setInterface( _T* )
   {
      return DIA_SUCCESS;
   }

   template<class _T>
   tDiaResult unsetInterface( _T* )
   {
      return DIA_SUCCESS;
   }

   static InterfaceManager* getInstance()
   {
      if( imng == nullptr )
      {
         imng = new InterfaceManager();
      }

      return imng;
   }

protected:
   static InterfaceManager* imng;
};

extern InterfaceManager* getInstanceOfInterfaceManager();

}

}

#endif // include protection
