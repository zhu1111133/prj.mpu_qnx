/*!
 * \file
 *
 * \brief      UT For LogLevel Comparison
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
// project headers
#include <dia_LogLevel.h>

// 3rd library headers

// C++ standard library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

/// Description:
///    test less than comparator for LogLevel.
///
/// Expected result:
///    return LogLevel shall be compared correctly.
TEST( UTLogLevel, LogLevelLessThanComparator )
{
   EXPECT_TRUE( LogLevel::Debug1 < LogLevel::Debug2 );
   EXPECT_FALSE( LogLevel::Error < LogLevel::Fatal );
   EXPECT_TRUE( LogLevel::Fatal < LogLevel::Error );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test less or equal than comparator for LogLevel.
///
/// Expected result:
///    return LogLevel shall be compared correctly.
TEST( UTLogLevel, LogLevelLessThanEqualToComparator )
{
   EXPECT_TRUE( LogLevel::Debug1 <= LogLevel::Debug2 );
   EXPECT_TRUE( LogLevel::Fatal <= LogLevel::Fatal );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test greater than comparator for LogLevel.
///
/// Expected result:
///    return LogLevel shall be compared correctly.
TEST( UTLogLevel, LogLevelGreaterThanComparator )
{
   EXPECT_FALSE( LogLevel::Debug1 > LogLevel::Debug2 );
   EXPECT_TRUE( LogLevel::Error > LogLevel::Fatal );
   EXPECT_FALSE( LogLevel::Fatal > LogLevel::Error );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test greater or equal than comparator for LogLevel.
///
/// Expected result:
///    return LogLevel shall be compared correctly.
TEST( UTLogLevel, LogLevelGreaterThanEqualToComparator )
{
   EXPECT_FALSE( LogLevel::Debug1 >= LogLevel::Debug2 );
   EXPECT_TRUE( LogLevel::Fatal >= LogLevel::Fatal );
}

} // namespace ukernel

} // namespace dia