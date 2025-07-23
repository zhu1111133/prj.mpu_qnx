/*!
 * \file
 *
 * \brief      Mock for EcuReset Manager Class
 *
 * \details    Mock for EcuReset Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKECURESETMANAGER_H_
#define DIA_MOCKECURESETMANAGER_H_

#include <dia_EcuResetManager.h>
#include <dia_EcuResetStrategy.h>

#include <gmock/gmock.h> // Brings in Google Mock.

namespace dia {

namespace ecureset {

class MockEcuResetManager
   : public EcuResetManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockEcuResetManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

public:
   MockEcuResetManager()
   {
   }

   ~MockEcuResetManager() override
   {
   }

//   MOCK_METHOD1(addEcuResetStrategy,    tDiaResult(std::shared_ptr<dia::EcuResetStrategy>)));
//   MOCK_METHOD1(removeEcuResetStrategy, tDiaResult(UID uid));
//   MOCK_METHOD2(queryEcuResetStrategy,  UID uID EcuResetID id, std::shared_ptr<dia::EcuResetStrategy>& Routine** EcuResetStrategy);
   MOCK_METHOD2( queryEcuResetStrategyByResetType, tDiaResult( const ecureset::ResetType, std::shared_ptr<ecureset::EcuResetStrategy>& ) );
};

EcuResetManager* UTgetInstanceOfEcuResetManager();
void UTreleaseInstanceOfEcuResetManager();

} // namespace ecureset

} // namespace dia
#endif /* DIA_MOCKECURESETMANAGER_H_ */
