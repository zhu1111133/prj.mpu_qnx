/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <udd_CommChannel.h>
#include <udd_DriverFacade.h>

#include <dia_Lock.h>

namespace dia {

namespace udd {

class MockDriverFacade
   : public DriverFacade
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDriverFacade );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;
   MOCK_METHOD1( assign, tDiaResult( CommChannel& ) );
//   MOCK_METHOD2( queryCommChannel, tDiaResult( UID uid, CommChannel * *pChannel ) );
   MOCK_METHOD1( connect, tDiaResult( UID uid ) );

   MOCK_METHOD2( addCommChannel, tDiaResult( UID f_UID, CommChannel & f_Channel ) );
   MOCK_METHOD2( queryCommChannel, tDiaResult( UID f_UID, CommChannel** f_pChannel ) );

protected:
   MockDriverFacade()
   {
   }

   virtual ~MockDriverFacade()
   {
   }
};

DriverFacade* UTgetInstanceOfUddDriverFacade();
void UTreleaseInstanceOfUddDriverFacade();

} // namespace udd

} // namespace dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_H_INCLUDED
