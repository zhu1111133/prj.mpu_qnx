/*!
 * \file
 *
 * \brief     Unit test for ValidatorMaxLength
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_InterfaceManager.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MockServiceAccessInfo.h>
#include <dia_MockMessageBuffer.h>
#include <interfaces/dia_IMockValidationResultListener.h>

namespace dia {

namespace engine {

class UTValidatorMaxLength
   : public ::testing::Test
{
public:
   UTValidatorMaxLength()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorMaxLength_0x22();
      ASSERT_NE( nullptr, m_testObject );

      m_mockServiceAccessInfo_p = std::make_shared<MockServiceAccessInfo>();
      ASSERT_NE( nullptr, m_mockServiceAccessInfo_p );

      Validator::setAccessInformationSubFuncLevel( m_mockServiceAccessInfo_p );
   }

   void TearDown() override
   {
      // cleanup
      Validator::setAccessInformationSubFuncLevel( nullptr );
      m_mockServiceAccessInfo_p = nullptr;
   }

   std::shared_ptr<Validator>             m_testObject;
   std::shared_ptr<MockServiceAccessInfo> m_mockServiceAccessInfo_p;
};

//-----------------------------------------------------------------------------

TEST_F( UTValidatorMaxLength, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorMaxLength_0x22, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorMaxLength, test_DataFromAccessInfoSubFunctionLevel_nullptr )
{
   // cleanup
   Validator::setAccessInformationSubFuncLevel( nullptr );
   m_mockServiceAccessInfo_p = nullptr;

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
