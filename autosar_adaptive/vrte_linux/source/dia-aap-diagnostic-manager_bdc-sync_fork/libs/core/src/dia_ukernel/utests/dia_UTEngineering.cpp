/*!
 * \file
 *
 * \brief      UT for Event Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"

#include <dia_Engineering.h>
#include <dia_Event.h>

namespace dia {

namespace ukernel {

class UTEngineering
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTEngineering::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEngineering::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call isEngineeringEvent with several event names.
///
/// Expected result:
///    Function returns true if the event is an engineering event and returns false if
///    event is not an engineering event.
TEST_F( UTEngineering, isEngineeringEvent )
{
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_GET_ACTIVE_SESSION_01" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_GET_ACTIVE_SESSION_02" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_SET_DEFAULT_SESSION" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_SET_PROGRAMMING_SESSION" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_SET_EXTENDED_SESSION" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_READ_SERIAL_NUMBER" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_WRITE_SERIAL_NUMBER" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_CLEAR_DTC" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_READ_DTC" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_REPORT_TEST_RESULT" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_SECURITY_ACCESS_SEED" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_SECURITY_ACCESS_KEY" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_ON_SEED_GENERATED" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_ON_KEY_VALIDATED" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_TP_SPR" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_TP" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_VRTE_TEST_RDBID" ) ) );
   EXPECT_TRUE( isEngineeringEvent( std::make_shared<Event>( "EV_ECU_RESET_HARD" ) ) );

   EXPECT_FALSE( isEngineeringEvent( std::make_shared<Event>( "EV_UNKNOWN_EVENT" ) ) );
}

} // namespace ukernel

} // namespace dia
