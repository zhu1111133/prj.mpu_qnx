/*!
 * \file
 *
 * \brief     Unit test for Validator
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
#include <gtest/gtest.h>

// project headers
#include <dia_MessageBufferUDS.h>
#include <dia_MockValidator.h>
#include <dia_ValidatorComposite.h>

// C++ standard library headers


namespace dia {

namespace engine {

class UTValidatorComposite
   : public ::testing::Test
{
public:
   UTValidatorComposite()
   {
   }

protected:
   void SetUp() override
   {
      m_testObject = std::make_shared<ValidatorComposite>( "TestValidatorComposite" );
      ASSERT_NE( nullptr, m_testObject );
      m_testValidator = std::make_shared<MockValidator>( "TestValidator" );
      ASSERT_NE( nullptr, m_testValidator );
   }

   void TearDown() override
   {
      m_testObject    = nullptr;
      m_testValidator = nullptr;
   }

   std::shared_ptr<ValidatorComposite> m_testObject { nullptr };
   std::shared_ptr<MockValidator>      m_testValidator { nullptr };
};

//-------------------------------------------------------------------------------------------------

//! Call onTimeout
/// Description:
///    If a validator is available we will call onTimeout on this validator
///
/// Expected result:
///    Call onTimeout on validator
TEST_F( UTValidatorComposite, test_onTimeout )
{
   m_testObject->addValidator( m_testValidator );

   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] = { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0], static_cast<uint16_t>( sizeof buffer ), nullptr );

   m_testObject->validateMessage( msg );
   m_testObject->onTimeout();
}

//-------------------------------------------------------------------------------------------------

//! Call onTimeout
/// Description:
///    No validator is available we will call onTimeout on base class
///
/// Expected result:
///    Call onTimeout on validator
TEST_F( UTValidatorComposite, test_onTimeoutNoValidator )
{
   m_testObject->onTimeout();
}

//-------------------------------------------------------------------------------------------------

//! Call onCancel
/// Description:
///    If a validator is available we will call onCancel on this validator
///
/// Expected result:
///    Call onCancel on validator
TEST_F( UTValidatorComposite, test_onCancel )
{
   m_testObject->addValidator( m_testValidator );

   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] = { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0], static_cast<uint16_t>( sizeof buffer ), nullptr );

   m_testObject->validateMessage( msg );
   m_testObject->onCancel();
}

//-------------------------------------------------------------------------------------------------

//! Call onCancel
/// Description:
///    No validator is available we will call onCancel on base class
///
/// Expected result:
///    Call onCancel on validator
TEST_F( UTValidatorComposite, test_onCancelNoValidator )
{
   m_testObject->onCancel();
}

//-------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
