/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::IValidatorAuthentication
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_error.h>

#include <interfaces/dia_IMockIValidatorAuthentication.h>
#include "dia_InterfaceManager.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTIValidatorAuthentication
   : public ::testing::Test
{
public:
   UTIValidatorAuthentication()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override
   {
      // set the Interface supplier
      m_spIMockIValidatorAuthentication = std::make_shared<IMockIValidatorAuthentication>();
      ASSERT_NE( nullptr, m_spIMockIValidatorAuthentication );
      ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( m_spIMockIValidatorAuthentication.get() ) );

      // get the Interface pointer
      ASSERT_EQ( DIA_SUCCESS, ukernel::queryInterface<IValidatorAuthentication>( &m_pIValidatorAuthentication ) );
      ASSERT_NE( nullptr, m_pIValidatorAuthentication );
   }

   void TearDown()  override
   {
      m_pIValidatorAuthentication = nullptr;
      ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( m_spIMockIValidatorAuthentication.get() ) );
   }

   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> m_spIMockIValidatorAuthentication { nullptr };

   //! pointer to IValidatorAuthentication, filled from InterfaceManager
   IValidatorAuthentication* m_pIValidatorAuthentication { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationService )
{
   uint8_t const  serviceId { 0x55U };
   uint16_t const testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationService( testerSourceAddress, serviceId ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationService( testerSourceAddress, serviceId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationServiceAndSubfunction )
{
   uint8_t const  serviceId { 0x55U };
   uint8_t const  subFunc { 0x01U };
   uint16_t const testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationServiceAndSubfunction( testerSourceAddress, serviceId, subFunc ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationServiceAndSubfunction( testerSourceAddress, serviceId, subFunc ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationDataIdentifiers )
{
   uint8_t const               serviceId { 0x55U };
   std::vector<uint16_t> const dataIDs { 0x0101U, 0x0202U, 0x0303U };
   uint16_t const              testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationDataIdentifiers( testerSourceAddress, serviceId, dataIDs ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationDataIdentifiers( testerSourceAddress, serviceId, dataIDs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationDataIdentifiersDynamicallyDefined )
{
   uint8_t const               serviceId { 0x55U };
   std::vector<uint16_t> const dataIDs { 0x0101U, 0x0202U, 0x0303U };
   uint16_t const              testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationDataIdentifiersDynamicallyDefined( testerSourceAddress, serviceId, dataIDs ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationDataIdentifiersDynamicallyDefined( testerSourceAddress, serviceId, dataIDs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationRoutineControl )
{
   uint8_t const               serviceId { 0x55U };
   uint16_t const              routineId { 0x0101U };
   uint16_t const              testerSourceAddress { 0U };
   uint8_t const               subFunc { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationRoutineControl( testerSourceAddress, serviceId, subFunc, routineId ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationRoutineControl( testerSourceAddress, serviceId, subFunc, routineId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationReadDTC )
{
   uint8_t const  memSelection { 0x55U };
   uint16_t const testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationReadDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationReadDTC( testerSourceAddress, memSelection ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTIValidatorAuthentication, test_validateAuthenticationClearDTC )
{
   uint8_t const  memSelection { 0x55U };
   uint16_t const testerSourceAddress { 0U };

   EXPECT_CALL( *m_spIMockIValidatorAuthentication, validateAuthenticationClearDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_pIValidatorAuthentication->validateAuthenticationClearDTC( testerSourceAddress, memSelection ) );
}

} // namespace engine

} // namespace dia
