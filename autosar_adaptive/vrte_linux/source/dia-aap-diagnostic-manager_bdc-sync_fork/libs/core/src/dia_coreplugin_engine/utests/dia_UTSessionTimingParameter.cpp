/*!
 * \file
 *
 * \brief      unit test for class SessionTimingParameter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_EngineServerConfiguration.h"

#include <limits.h>
#include <gtest/gtest.h>

namespace dia {

namespace engine {

class dia_UnitTestSessionTimingParameter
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

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set values to min. Expect min.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestConstructorParameterRange_min )
{
   engine::SessionTimingParameter sessionTimingParam( 0, 0, 0, 0 );

   EXPECT_EQ( 0U, sessionTimingParam.getP2Value() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ExtValueIn_ms() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ExtValueIn_10ms() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ThresholdValueIn_ms() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ExtThresholdValueIn_ms() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set values to min plus 1, resp plus 10. Expect min plus 1, resp. plus 10.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestConstructorParameterRange_min_plus_one )
{
   engine::SessionTimingParameter sessionTimingParam( 1, 10, 1, 1 );

   EXPECT_EQ( 1U, sessionTimingParam.getP2Value() );
   EXPECT_EQ( 10U, sessionTimingParam.getP2ExtValueIn_ms() );
   EXPECT_EQ( 1U, sessionTimingParam.getP2ExtValueIn_10ms() );
   EXPECT_EQ( 1U, sessionTimingParam.getP2ThresholdValueIn_ms() );
   EXPECT_EQ( 1U, sessionTimingParam.getP2ExtThresholdValueIn_ms() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set values to max-1. Expect max-1.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestConstructorParameterRange_max_minus_one )
{
   engine::SessionTimingParameter sessionTimingParam( 65535 - 1, 655350 - 1, 65535 - 1, 655350 - 1 );

   EXPECT_EQ( 65534U, sessionTimingParam.getP2Value() );
   EXPECT_EQ( 655349U, sessionTimingParam.getP2ExtValueIn_ms() );
   EXPECT_EQ( 65534U, sessionTimingParam.getP2ExtValueIn_10ms() );
   EXPECT_EQ( 65534U, sessionTimingParam.getP2ThresholdValueIn_ms() );
   EXPECT_EQ( 655349U, sessionTimingParam.getP2ExtThresholdValueIn_ms() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set values to max values. Expect max values.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestConstructorParameterRange_max )
{
   // set values to max values
   engine::SessionTimingParameter sessionTimingParam( 65535, 655350, 65535, 655350 );

   EXPECT_EQ( 65535U, sessionTimingParam.getP2Value() );
   EXPECT_EQ( 655350U, sessionTimingParam.getP2ExtValueIn_ms() );
   EXPECT_EQ( 65535U, sessionTimingParam.getP2ExtValueIn_10ms() );
   EXPECT_EQ( 65535U, sessionTimingParam.getP2ThresholdValueIn_ms() );
   EXPECT_EQ( 655350U, sessionTimingParam.getP2ExtThresholdValueIn_ms() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set values to max value+1 for P2Ext, expect correction to max value.
 * Hint:
 *    generates Warning_ 'invalid value for p2Ext (655351), will be limited to max allowed value (655350)'
 *    generates Warning: 'invalid value for p2ExtThreshold (655351), will be limited to max allowed value (655350)'
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestConstructorParameterRange_max_plus_one_P2Ext )
{
   engine::SessionTimingParameter sessionTimingParam( 65535, 655350 + 1, 65535, 655350 + 1 );

   EXPECT_EQ( 65535U, sessionTimingParam.getP2Value() );
   EXPECT_EQ( 655350U, sessionTimingParam.getP2ExtValueIn_ms() );
   EXPECT_EQ( 65535U, sessionTimingParam.getP2ExtValueIn_10ms() );
   EXPECT_EQ( 65535U, sessionTimingParam.getP2ThresholdValueIn_ms() );
   EXPECT_EQ( 655350U, sessionTimingParam.getP2ExtThresholdValueIn_ms() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set threshold values to 0, expect 0.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestGetValueReducedByThreshold_0 )
{
   engine::SessionTimingParameter sessionTimingParam( 50, 5000, 0, 0 );

   EXPECT_EQ( 50U, sessionTimingParam.getP2ValueReducedByThreshold() );
   EXPECT_EQ( 5000U, sessionTimingParam.getP2ExtValueReducedByThreshold() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set threshold values to 1, 1, expect P2TimingValue-1 and P2ExtTimingValue-1
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestGetValueReducedByThreshold_1 )
{
   engine::SessionTimingParameter sessionTimingParam( 50, 5000, 1, 1 );

   EXPECT_EQ( 49U, sessionTimingParam.getP2ValueReducedByThreshold() );
   EXPECT_EQ( 4999U, sessionTimingParam.getP2ExtValueReducedByThreshold() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set threshold values to same values than P2TimingValue and P2ExtTimingValue
 * expect 0 in both cases.
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestGetValueReducedByThreshold_Max )
{
   engine::SessionTimingParameter sessionTimingParam( 50, 5000, 50, 5000 );

   EXPECT_EQ( 0U, sessionTimingParam.getP2ValueReducedByThreshold() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ExtValueReducedByThreshold() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 * Set threshold values to higher values than P2TimingValue and P2ExtTimingValue
 * expect 0 in both cases.
 * Hint:
 *    generates error trace: 'invalid combination of P2ServerMax(50) and P2ServerThreshold(51)'
 *    generates error trace: 'invalid combination of P2ExtServerMax(5000) and P2ExtServerThreshold(5001)'
 *
 */
TEST_F( dia_UnitTestSessionTimingParameter, TestGetValueReducedByThreshold_Max_plusOne )
{
   engine::SessionTimingParameter sessionTimingParam( 50, 5000, 51, 5001 );

   EXPECT_EQ( 0U, sessionTimingParam.getP2ValueReducedByThreshold() );
   EXPECT_EQ( 0U, sessionTimingParam.getP2ExtValueReducedByThreshold() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of equals operator
///
/// Expected result:
///    Return true when equal, false otherwise
TEST_F( dia_UnitTestSessionTimingParameter, EqualOperatorSuccess )
{
   engine::SessionTimingParameter sessionTimingParam1( 0, 0, 0, 0 );
   engine::SessionTimingParameter sessionTimingParam2( 1, 10, 1, 1 );
   engine::SessionTimingParameter sessionTimingParam3( 1, 10, 1, 1 );

   EXPECT_EQ( false, sessionTimingParam1 == sessionTimingParam2 );
   EXPECT_EQ( true, sessionTimingParam1 != sessionTimingParam2 );
   EXPECT_EQ( true, sessionTimingParam2 == sessionTimingParam3 );
   EXPECT_EQ( false, sessionTimingParam2 != sessionTimingParam3 );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
