/*!
 * \file
 *
 * \brief      Mock for InterfaceManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_UKERNEL_MOCK_INTERFACE_MANAGER_H_INCLUDED
#define DIA_UKERNEL_MOCK_INTERFACE_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_InterfaceManager.h>

namespace dia {

namespace ukernel {

class MockInterfaceManager
   : public InterfaceManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockInterfaceManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

   // for generating error cases for UnitTests
   tDiaResult setNotifierRepEntryToNullptr( std::pair<IID, UID> const uid )
   {
      std::map<std::pair<IID, UID>, NotifierBase*>::iterator iter { m_notifierRep.find( uid ) };

      if( iter != m_notifierRep.end() )
      {
         iter->second = nullptr;

         return DIA_SUCCESS;
      }

      return DIA_FAILED;
   }

protected:
   //! this is the only class constructor subclasses can use
   MockInterfaceManager()
   {
   }

//   MOCK_METHOD3( registerPlugin, tDiaResult( std::string const& f_PluginName, tPluginManifestMethod f_PluginManifestMethod,
//                                             tPluginEntryMethod f_PluginEntryMethod ) );
//   MOCK_METHOD0( addNewRegisteredPlugins, tDiaResult( ) );

   //! class destructor
   virtual ~MockInterfaceManager()
   {
   }
};

InterfaceManager* UTgetInstanceOfInterfaceManager();
void UTreleaseInstanceOfInterfaceManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_MOCK_INTERFACE_MANAGER_H_INCLUDED
