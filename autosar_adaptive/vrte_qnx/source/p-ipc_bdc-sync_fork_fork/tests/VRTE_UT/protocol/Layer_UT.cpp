//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/protocol/Layer.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace protocol;

using namespace ::testing;

namespace test
{
namespace protocol_ut
{

/// @defgroup Layer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Layer_UT
///     :id: TS_UT_Layer
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_interface
///
///     - static inline utils::StringView pipc::protocol::ToString(LayerStateChange change)
///         - equivalence classes testing: not applicable, function returns a string representation for LayerStateChange
///         - boundary testing: not applicable, function returns a string representation for LayerStateChange
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *ToString* is a public function of protocol namespace
///
///     .. doxygengroup:: Layer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Layer_UT : public testing::Test
{
public:
    Layer_UT()
    {
    }
};

/// @addtogroup Layer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: check ToString function**
///
/// **Test Steps**
///     #. Call ToString() with static\_cast\<LayerStateChange\>(0) as parameter, expect that the returned value is LayerStateChange::kValid
///     #. Call ToString() with static\_cast\<LayerStateChange\>(1) as parameter, expect that the returned value is LayerStateChange::kInvalid
///     #. Call ToString() with static\_cast\<LayerStateChange\>(2) as parameter, expect that the returned value is LayerStateChange::kIdle
///
/// **Expected Result**
///     #. ToString function works as intended
///
/// @endverbatim
TEST_F(Layer_UT, ToString)
{
    EXPECT_EQ(ToString(static_cast<LayerStateChange>(0)), pipc::utils::StringView{"LayerStateChange::kValid"});
    EXPECT_EQ(ToString(static_cast<LayerStateChange>(1)), pipc::utils::StringView{"LayerStateChange::kInvalid"});
    EXPECT_EQ(ToString(static_cast<LayerStateChange>(2)), pipc::utils::StringView{"LayerStateChange::kIdle"});
}

} // namespace protocol_ut
} // namespace test
