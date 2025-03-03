/*!
 * \file
 *
 * \brief     Unit test for MessageValidator
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <gtest/gtest.h>
#include <dia_MessageValidator.h>

namespace dia {

namespace engine {

class UTMessageValidator
   : public ::testing::Test
{
public:
   UTMessageValidator()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

class MyMessageValidator
   : public MessageValidator
{
public:
   MyMessageValidator()
      : MessageValidator()
   {
      DIA_TR_SCOPE();
   }

   tDiaResult validateMessage( const MessageBuffer& /*msg*/, uint8_t const /*f_ValidatorLevel*/ ) override
   {
      return DIA_SUCCESS;
   }

   void onTimeout() override
   {
   }
};

// test only for coverage of constructor and destructor
TEST_F( UTMessageValidator, test_ConstructorDestructor )
{
   MyMessageValidator* testObject { new MyMessageValidator() };

   ASSERT_NE( nullptr, testObject );
   delete testObject;
   testObject = nullptr;
}

} // namespace engine

} // namespace dia
