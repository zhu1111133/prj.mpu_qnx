//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/protocol/DefaultLayer.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace protocol;

namespace test
{
namespace protocol_ut
{


/// @defgroup Protocol_DefaultLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Protocol_DefaultLayer_UT
///     :id: TS_UT_Protocol_DefaultLayer_Test
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_interface
///
///     - inline bool pipc::protocol::DefaultLayer::operator==(DefaultLayer) const
///         - equivalence classes testing: not applicable, default values are used and it is a simple check
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, the equality operator is a public function of the DefaultLayer class and it is tested
///
///     .. doxygengroup:: Protocol_DefaultLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Protocol_DefaultLayer_UT : public testing::Test
{
public:
    Protocol_DefaultLayer_UT()
    {
    }
};

/// @addtogroup Protocol_DefaultLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test equality operator**
///
/// **Test Steps**
///     #. Declare two DefaultLayer variables, defaultLayer1 and defaultLayer2
///     #. defaultLayer1 = defaultLayer2
///     #. Expect that the layers are identical (equal) by calling equality operator
///
/// **Expected Result**
///     #. The layers are identical (equal) by calling equality operator
///
/// @endverbatim
TEST_F(Protocol_DefaultLayer_UT, EqualityOperator)
{
    DefaultLayer defaultLayer1;
    DefaultLayer defaultLayer2;

    defaultLayer1 = defaultLayer2;

    EXPECT_TRUE(defaultLayer1 == defaultLayer2);
}

} // namespace protocol_ut
} // namespace test
