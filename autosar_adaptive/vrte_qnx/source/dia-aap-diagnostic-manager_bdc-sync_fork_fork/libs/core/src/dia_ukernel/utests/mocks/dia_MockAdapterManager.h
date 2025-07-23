/*!
 * \file
 *
 * \brief      Mock for AdapterManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_ADAPTER_MANAGER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_ADAPTER_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_AdapterManager.h>

namespace dia {

namespace ukernel {

class MockAdapterManager
   : public AdapterManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockAdapterManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;


public:
   MOCK_METHOD1( addAdapters, tDiaResult( std::list<std::shared_ptr<Adapter>> const& ) );
   MOCK_METHOD0( installAdapters, tDiaResult() );

protected:
   //! this is the only class constructor subclasses can use
   MockAdapterManager()
   {
   }

   //! class destructor
   virtual ~MockAdapterManager()
   {
   }
};

AdapterManager* UTgetInstanceOfAdapterManager();
void UTreleaseInstanceOfAdapterManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_ADAPTER_MANAGER_H_INCLUDED
