/*!
 * \file
 *
 * \brief     Unit test for DummyValidatorAuthentication
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_InterfaceManager.h>
#include <dia_DummyValidatorAuthentication.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTdummyValidatorAuthentication
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTdummyValidatorAuthentication, test_forCoverage )
{
   // create notifier
   std::shared_ptr<IDummyValidatorAuthentication> dummyValidatorAuthentication_sp { std::make_shared<IDummyValidatorAuthentication>() };

   ukernel::setInterface<IValidatorAuthentication>( dummyValidatorAuthentication_sp.get() );

   // query interface
   IValidatorAuthentication* IValidatorAuthentication_p { nullptr };

   ASSERT_EQ( DIA_SUCCESS, ukernel::queryInterface<IValidatorAuthentication>( &IValidatorAuthentication_p ) );
   ASSERT_NE( nullptr, IValidatorAuthentication_p );

   // call interface methods
   uint16_t const        testerAddress { 0U };
   uint8_t const         serviceId { 0U };
   uint8_t const         subFunc { 0U };
   std::vector<uint16_t> dataIDs {};
   uint16_t const        routineId { 0U };
   uint8_t const         memSelection { 0U };

   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationService( testerAddress, serviceId ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationServiceAndSubfunction( testerAddress, serviceId, subFunc ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationDataIdentifiers( testerAddress, serviceId, dataIDs ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationDataIdentifiersDynamicallyDefined( testerAddress, serviceId, dataIDs ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationRoutineControl( testerAddress, serviceId, subFunc, routineId ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationReadDTC( testerAddress, memSelection ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationReadDTC( testerAddress, memSelection ) );
   EXPECT_EQ( DIA_SUCCESS, IValidatorAuthentication_p->validateAuthenticationClearDTC( testerAddress, memSelection ) );
}

} // namespace engine

} // namespace dia
