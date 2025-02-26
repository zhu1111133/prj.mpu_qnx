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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

   void vAddNullptrStrategyIntoMapForHardResetType()
   {
      mTypeResetStrategyRep[engine::defsUds::DIA_C_U8_UDS_RESET_HARD] = nullptr;
   }

   void vAddNullptrStrategyIntoPluginMapForId( UID uid )
   {
      m_pluginRep[uid] = nullptr;
   }

//   MOCK_METHOD1(addEcuResetStrategy,    tDiaResult(std::shared_ptr<dia::EcuResetStrategy>)));
//   MOCK_METHOD1(removeEcuResetStrategy, tDiaResult(UID uid));
//   MOCK_METHOD2(queryEcuResetStrategy,  UID uID EcuResetID id, std::shared_ptr<dia::EcuResetStrategy>& Routine** EcuResetStrategy);
   MOCK_METHOD2( queryEcuResetStrategyByResetType, tDiaResult( const ecureset::ResetType, std::shared_ptr<ecureset::EcuResetStrategy>& ) );
   MOCK_METHOD( ( const std::map<UID, std::shared_ptr<EcuResetStrategy>>& ), getEcuResetStrategies, ( ), ( const, override ) );
};

EcuResetManager* UTgetInstanceOfEcuResetManager();
void UTreleaseInstanceOfEcuResetManager();

} // namespace ecureset

} // namespace dia
#endif /* DIA_MOCKECURESETMANAGER_H_ */
