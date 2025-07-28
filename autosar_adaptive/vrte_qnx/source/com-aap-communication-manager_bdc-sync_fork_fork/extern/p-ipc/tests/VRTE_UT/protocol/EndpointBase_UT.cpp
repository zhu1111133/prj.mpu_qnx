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

// Unit under Test
#define private public
#define protected public
#include "pipc/protocol/EndpointBase.hpp"
#undef private
#undef protected

#include "Layers.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc::protocol;

namespace test
{
namespace protocol_ut
{
// clang-format off
/// @defgroup EndpointBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EndpointBase_UT
///     :id: TS_UT_EndpointBase
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_equi_class, test_interface
///
///     - bool pipc::protocol::EndpointBase::isSame\<size\_t NLayer\>(const EndpointBase& other) const
///         - equivalence classes testing: applicable, different modifications made to the endpointBase before calling *isSame* such as different srcPort, different sessionId, different socket file descriptor
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *isSame* is a public function of the EndpointBase class and it is tested
///
///     - constexpr TTransportLayer& pipc::protocol::EndPointBase::getTransportLayer()
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM   
///         - interface testing: applicable, *getTransportLayer* is a public function of the EndpointBase class and it is tested
///
///     - constexpr TSessionLayer& pipc::protocol::EndPointBase::getSessionLayer()
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, boundary testing is not in scope of this UT
///         - interface testing: applicable, *getSessionLayer* is a public function of the EndpointBase class and it is tested
///
///     - constexpr TAppLayer& pipc::protocol::EndPointBase::getAppLayer()
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getAppLayer* is a public function of the EndpointBase class and it is tested
///
///     - constexpr TNetworkLayer& pipc::protocol::EndPointBase::getNetworkLayer()
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getNetWorkLayer* is a public function of the EndpointBase class and it is tested
///
///     - ReturnCode pipc::protocol::EndpointBase::send\<typename T, size\_t NLayer\>(const T& sdu)
///         - equivalence classes testing: applicable, two partitions can be identified, *valid* and *invalid* values,
///           only *valid* values are sent
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *send\<typename T, size\_t NLayer\>* is a public function of EndpointBase class and it is tested
///
///     - static constexpr Message<T, NLayer> pipc::protocol::EndpointBase::createMessage()
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *createMessage* is a public function of the EndpointBase class and it is tested
///
///     - constexpr const TNetworkLayer& pipc::protocol::EndpointBase::getNetworkLayer() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getNetWorkLayer* is a public function of the EndpointBase class and it is tested
///
///     - constexpr const TSessionLayer& pipc::protocol::EndpointBase::getSessionLayer() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this UT
///         - requirement based testing: not applicable, boundary testing is not in scope of this UT
///         - interface testing: applicable, *getSessionLayer* is a public function of the EndpointBase class and it is tested
///
///     .. doxygengroup:: EndpointBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class EndpointBase_UT : public ::testing::Test
{
public:
    EndpointBase_UT()
    {
    }

    /** @brief Unit under Test. */
    using EndpointBase_Class = EndpointBase<NetworkLayer, TransportLayer, UserLayer, UserLayer>;
};

/// @addtogroup EndpointBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of isSame in different cases**
///
/// **Test Steps**
///     #. Create EndpointBase objects.
///     #. Call isSame in cases 1 to 5.
///         - Case 1: Similar objects (same default values), expect true
///         - Case 2: Different objects (TransportLayer), expect false
///         - Case 3: Different objects (SessionLayer), expect false
///         - Case 4: Different objects (AppLayer), expect false
///         - Case 5: Different objects, check only NetworkLayer, expect false
///
/// **Expected Result**
///     #. For similar objects, the result is true.
///     #. For different objects, the result is false.
///
/// @endverbatim
TEST_F(EndpointBase_UT, isSame)
{   
    // Create test objects.
    EndpointBase_Class endpointBase1;
    EndpointBase_Class endpointBase2;

    // Case 1: Similar objects (same default values)
    EXPECT_TRUE(endpointBase1.isSame<static_cast<size_t>(LayerType::kApp)>(endpointBase2));

    // Case 2: Different objects (TransportLayer)
    endpointBase1.getTransportLayer().srcPort_ = 5;
    endpointBase2.getTransportLayer().srcPort_ = 4;
    EXPECT_FALSE(endpointBase1.isSame<static_cast<size_t>(LayerType::kApp)>(endpointBase2));

    // Case 3: Different objects (SessionLayer)
    endpointBase1.getSessionLayer().sessionId_ = 5;
    endpointBase2.getSessionLayer().sessionId_ = 4;
    EXPECT_FALSE(endpointBase1.isSame<static_cast<size_t>(LayerType::kApp)>(endpointBase2));

    // Case 4: Different objects (AppLayer)
    endpointBase1.getAppLayer().sessionId_ = 5;
    endpointBase2.getAppLayer().sessionId_ = 4;
    EXPECT_FALSE(endpointBase1.isSame<static_cast<size_t>(LayerType::kApp)>(endpointBase2));

    // Case 5: Different objects, check only NetworkLayer.
    endpointBase1.getNetworkLayer().socket_ = 5;
    endpointBase2.getNetworkLayer().socket_ = 4;
    EXPECT_FALSE(endpointBase1.isSame<static_cast<size_t>(LayerType::kNetwork)>(endpointBase2));
}

/// @addtogroup EndpointBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send SDU**
///
/// **Test Steps**
///     #. Create EndpointBase object.
///     #. Call send and save the result
///     #. Expect the result (ReturnCode of send) is kOk (sending was successful)
///
/// **Expected Result**
///     #. The sending was successful (ReturnCode is kOk)
///
/// @endverbatim
TEST_F(EndpointBase_UT, Send_SDU)
{ 
    // Create test objects.
    EndpointBase_Class endpointBase;

    // Call send with kNetwork Layer.
    auto result = endpointBase.send<uint8_t, static_cast<size_t>(LayerType::kNetwork)>(5);

    EXPECT_EQ(result, pipc::ReturnCode::kOk);
}

/// @addtogroup EndpointBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of createMessage**
///
/// **Test Steps**
///     #. Create EndpointBase and Message objects.
///     #. Call createMessage and save the result (result is an object of type pipc::protocol::Message with default values)
///
/// **Expected Result**
///     #. Return of createMessage is equal to the Message object created in first step (default values)
///
/// @endverbatim
TEST_F(EndpointBase_UT, CreateMessage)
{
    EndpointBase_Class endpointBase;
    pipc::protocol::Message<uint8_t, 1, NetworkLayer, TransportLayer, UserLayer, UserLayer> message;

    auto result = endpointBase.createMessage<uint8_t, 1>();
    EXPECT_EQ(result, message);
}

/// @addtogroup EndpointBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of const getNetworkLayer**
///
/// **Test Steps**
///     #. Create const EndpointBase and NetworkLayer objects.
///     #. Set networkLayer socket fd to 0
///     #. Call getNetworkLayer and save the result (default value is 0).
///
/// **Expected Result**
///     #. Return value of getNetworkLayer and networkLayer are equal.
///
/// @endverbatim
TEST_F(EndpointBase_UT, Const_GetNetworkLayer)
{
    const EndpointBase_Class endpointBase;
    NetworkLayer networkLayer;

    networkLayer.socket_ = 0;
    auto result = endpointBase.getNetworkLayer();
    EXPECT_EQ(result, networkLayer);
}

/// @addtogroup EndpointBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of const getSessionLayer**
///
/// **Test Steps**
///     #. Create const EndpointBase and UserLayer objects.
///     #. Set userLayer.sessionId\_ to 0.
///     #. Call getSessionLayer and save the result (default value is 0).
///
/// **Expected Result**
///     #. Return value of getSessionLayer and userLayer are equal.
///
/// @endverbatim
TEST_F(EndpointBase_UT, Const_GetSessionLayer)
{
    const EndpointBase_Class endpointBase;
    UserLayer userLayer;

    userLayer.sessionId_ = 0;
    auto result = endpointBase.getSessionLayer();
    EXPECT_EQ(result, userLayer);
}

} // namespace protocol_ut
} // namespace test
