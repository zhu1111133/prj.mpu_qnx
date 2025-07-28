/*!
 * \file
 *
 * \brief     Unit test for ValidatorSecurityAccessAllowedSID
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_MockSecurityLevel.h>
namespace dia {

namespace engine {

class UTvalidatorSecurityAccessAllowedSID
   : public ::testing::Test
{
public:
   UTvalidatorSecurityAccessAllowedSID()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorSecurityAccessAllowedSID();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSID, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSID, test_validateSecurityAccessAllowed_AccessInformationServiceLevelNullptr )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   EXPECT_EQ( DIA_SUCCESS, Validator::validateSecurityAccessAllowedSID( *m_testObject, msg ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSID, test_validateSecurityAccessAllowed_AccessInformationServiceValidNoActiveSecLevels )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   std::shared_ptr<ServiceAccessInfo> pAccessInfo = std::make_shared<ServiceAccessInfo>();

   ASSERT_NE( nullptr, pAccessInfo );
   Validator::setAccessInformationServiceLevel( pAccessInfo );
   ASSERT_NE( nullptr, Validator::getAccessInformationServiceLevel() );

   EXPECT_EQ( DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL, Validator::validateSecurityAccessAllowedSID( *m_testObject, msg ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSecurityAccessAllowedSID, test_validateSecurityAccessAllowed_AccessInformationServiceLevelValidWithActiveSecLevels )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS     msg( byteBuffer );

   std::shared_ptr<ServiceAccessInfo> pAccessInfo = std::make_shared<ServiceAccessInfo>();

   ASSERT_NE( nullptr, pAccessInfo );
   Validator::setAccessInformationServiceLevel( pAccessInfo );
   ASSERT_NE( nullptr, Validator::getAccessInformationServiceLevel() );

   security::SecurityLevelConfiguration         levelConfig;
   std::shared_ptr<security::MockSecurityLevel> secLevel { new security::MockSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", levelConfig ) };

   std::list<std::shared_ptr<security::SecurityLevel>> secLevels;

   secLevels.push_back( secLevel );

   Validator::setActiveSecurityLevels( secLevels );
   pAccessInfo->addSecurityLevel( secLevel->getUID() );

   EXPECT_EQ( DIA_SUCCESS, Validator::validateSecurityAccessAllowedSID( *m_testObject, msg ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msg ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorSecurityAccessAllowedSID
 */
TEST_F( UTvalidatorSecurityAccessAllowedSID, test_addValidatorSecurityAccessAllowed_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorSecurityAccessAllowedSID( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
