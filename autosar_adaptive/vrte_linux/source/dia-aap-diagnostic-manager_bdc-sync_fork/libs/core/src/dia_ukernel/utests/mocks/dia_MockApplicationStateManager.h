/*!
 * \file
 *
 * \brief      Mock for ApplicationStateManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_MOCK_APPLICATION_STATE_MANAGER_H_INCLUDED
#define DIA_UKERNEL_MOCK_APPLICATION_STATE_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationStateManagementAdapter.h>

namespace dia {

namespace ukernel {

class MockApplicationStateManager
   : public ApplicationStateManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockApplicationStateManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MOCK_METHOD1( requestApplicationStateChange, tDiaResult( std::string const& ) );

   MOCK_METHOD1( setAdapter, tDiaResult( std::unique_ptr<ApplicationStateManagementAdapter> ) );

   MOCK_METHOD2( queryApplicationState, tDiaResult( UID, std::shared_ptr<ApplicationState>& ) );

   MOCK_METHOD0( start, void() );
   MOCK_METHOD0( stop, void() );

protected:
   //! this is the only class constructor subclasses can use
   MockApplicationStateManager()
   {
   }

   //! class destructor
   virtual ~MockApplicationStateManager()
   {
   }
};

ApplicationStateManager* UTgetInstanceOfApplicationStateManager();
void UTreleaseInstanceOfApplicationStateManager();

ApplicationStateManager* UTgetInstanceOfApplicationStateManagerNullptr();

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_MOCK_APPLICATION_STATE_MANAGER_H_INCLUDED
