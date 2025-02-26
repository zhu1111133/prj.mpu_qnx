/*!
 * \file
 *
 * \brief     Unit test for ValidatorSecurityAccessAllowedSubfunc
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_MockSecurityLevel.h>
namespace dia {

namespace engine {

class UTvalidatorSecurityAccessAllowedSubfunc
   : public ::testing::Test
{
public:
   UTvalidatorSecurityAccessAllowedSubfunc()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorSecurityAccessAllowedSubfunc();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSubfunc, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSubfunc, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSubfunc, test_validateSecurityAccessAllowed_AccessInformationSubFuncLevelNullptr )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   EXPECT_EQ( DIA_SUCCESS, Validator::validateSecurityAccessAllowedSubFunc( *m_testObject, msg ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSubfunc, test_validateSecurityAccessAllowed_AccessInformationSubFuncLevelValidNoActiveSecLevels )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   std::shared_ptr<ServiceAccessInfo> pAccessInfo = std::make_shared<ServiceAccessInfo>();

   ASSERT_NE( nullptr, pAccessInfo );
   Validator::setAccessInformationSubFuncLevel( pAccessInfo );
   ASSERT_NE( nullptr, Validator::getAccessInformationSubFuncLevel() );

   EXPECT_EQ( DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL, Validator::validateSecurityAccessAllowedSubFunc( *m_testObject, msg ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSubfunc, test_validateSecurityAccessAllowed_AccessInformationSubFuncLevelValidWithActiveSecLevels )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   std::shared_ptr<ServiceAccessInfo> pAccessInfo = std::make_shared<ServiceAccessInfo>();

   ASSERT_NE( nullptr, pAccessInfo );
   Validator::setAccessInformationSubFuncLevel( pAccessInfo );
   ASSERT_NE( nullptr, Validator::getAccessInformationSubFuncLevel() );

   security::SecurityLevelConfiguration         levelConfig;
   std::shared_ptr<security::MockSecurityLevel> secLevel { new security::MockSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", levelConfig ) };

   std::list<std::shared_ptr<security::SecurityLevel>> secLevels;

   secLevels.push_back( secLevel );

   Validator::setActiveSecurityLevels( secLevels );
   pAccessInfo->addSecurityLevel( secLevel->getUID() );

   EXPECT_EQ( DIA_SUCCESS, Validator::validateSecurityAccessAllowedSubFunc( *m_testObject, msg ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorSecurityAccessAllowed
 */
TEST_F( UTvalidatorSecurityAccessAllowedSubfunc, test_addValidatorSecurityAccessAllowed_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorSecurityAccessAllowedSubFunc( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
