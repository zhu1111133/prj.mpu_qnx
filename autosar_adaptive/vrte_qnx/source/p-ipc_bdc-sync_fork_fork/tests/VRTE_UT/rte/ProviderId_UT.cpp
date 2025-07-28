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

#include "pipc/session/ProviderId.hpp"
#define private public
#include "pipc/rte/ProviderId.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace rte;
using namespace ::testing;

namespace test
{
namespace rte_UT
{
/// @defgroup ProviderId_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProviderId_UT
///     :id: TS_UT_ProviderId
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking the public methods of the ProviderId class, namely:
///
///         - the field values of the object (both const and non const objects)
///         - the custom equal operator of the class
///         - constructing a provider ID from a custom provider ID
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different equi classes identified for different methods. See extended rationale.
///         - **boundary testing**: applicable. Inferior limits are reached and tested, see extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The fields of the object after its initialisation are being asserted.
///
///     *Extended test techniques rationale*
///
///     - uint8\_t pipc::session::ProviderId::getContext()
///         - equi class testing: not applicable. The method is just a getter that fetches the current context of the provider ID.
///         - boundary testing: not applicable. The method is just a getter that fetches the current context of the provider ID.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     - bool pipc::session::ProviderId::operator\==(const pipc::session::ProviderId \&other)
///         - equi class testing: applicable. Identified equi classes:
///             - this \= other: method returns true
///             - objects' values are equal: method returns true
///             - objects' values (at least one) differ: method returns false
///
///         In this UT, only the last 2 equi classes are being tested, as it focuses more on objects' values rather than objects' addresses.
///         - boundary testing: not applicable. Just a comparison is performed.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     - pipc::rte::CustomProviderId<Format, Context>::CustomProviderId(TArgs \&\&...args)
///         - equi class testing: applicable. Identified equi classes:
///             - args{nullptr}
///             - context matches: object is created
///             - context does not match: object is not created correctly 
///
///         In this UT, only the last 2 equi classes are being tested.
///         - boundary testing: not applicable. Just a comparison is performed.
///         - interface testing: applicable. The constructor is used to create the objects that are further asserted.
///
///     .. doxygengroup:: ProviderId_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ProviderId_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    ProviderId providerId{static_cast<uint64_t>(0xDEAD), static_cast<uint32_t>(0xC0DE), static_cast<uint16_t>(0x12)};
};

/// @addtogroup ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking the main fields of the provider ID (non const object).**
///
/// **Test Steps**
///     #. Check the fields of the providerID:
///         #. its service ID
///         #. its instance ID
///         #. its component ID
///         #. its context
///         
/// **Expected Result**
///     #. Expectation is:
///         #. The service ID is 0xDEAD
///         #. The instance ID is 0xC0DE
///         #. The component ID is 0x12
///         #. The context is 1
///         #. Also dereferencing the pointer works fine to fetch the fields
///
/// @endverbatim
TEST_F(ProviderId_UT, Identity)
{
    ASSERT_EQ(providerId->serviceId, 0xDEAD);
    ASSERT_EQ(providerId->instanceId, 0xC0DE);
    ASSERT_EQ(providerId->componentId, 0x12);
    ASSERT_EQ(providerId.getContext(), 1U);
    // Also check the dereference operator for pointers
    ASSERT_EQ((*providerId).componentId, 0x12);
    ASSERT_EQ((*providerId).instanceId, 0xC0DE);
    ASSERT_EQ((*providerId).serviceId, 0xDEAD);
}

/// @addtogroup ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking the main fields of the provider ID (const object).**
///
/// **Test Steps**
///     #. Create the const provider ID object and initialise it.
///     #. Check the fields of the providerID:
///         #. its service ID
///         #. its instance ID
///         #. its component ID
///         #. its context
///         
/// **Expected Result**
///     #. Expectation is:
///         #. The service ID is 0xDEAD
///         #. The instance ID is 0xC0DE
///         #. The component ID is 0x12
///         #. The context is 1
///         #. Also dereferencing the pointer works fine to fetch the fields
///
/// @endverbatim
TEST_F(ProviderId_UT, ConstAccess)
{
    const ProviderId providerId{static_cast<uint64_t>(0xDEAD),
                                static_cast<uint32_t>(0xC0DE),
                                static_cast<uint16_t>(0x12)};
    ASSERT_EQ(providerId->serviceId, 0xDEAD);
    ASSERT_EQ(providerId->instanceId, 0xC0DE);
    ASSERT_EQ(providerId->componentId, 0x12);
    ASSERT_EQ(providerId.getContext(), 1U);
    // Also check the dereference operator for pointers
    ASSERT_EQ((*providerId).componentId, 0x12);
    ASSERT_EQ((*providerId).instanceId, 0xC0DE);
    ASSERT_EQ((*providerId).serviceId, 0xDEAD);
}

/// @addtogroup ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking the overloaded comparison operators of the provider ID.**
///
/// **Test Steps**
///     #. Create the two different provider ID objects and initialise them with slightly different values:
///         #. The first one (sameProvider) that is compared with the original unit under test component will have the same values
///         #. For the second one (differentProvider), modify its instance ID to be 0xCODF (different than the one that belongs to the other object, 0xCODE) 
///
///
/// **Expected Result**
///     #. Expectation is:
///         #. sameProvider and providerId are equal (the \== custom operator of the class returns true and the \!= custom operator of the class returns false)
///         #. differentProvider and providerId are not equal (the \== custom operator of the class returns false and the \!= custom operator of the class returns true)
///
///
/// @endverbatim
TEST_F(ProviderId_UT, ComparisonOperators)
{
    ProviderId sameProvider{static_cast<uint64_t>(0xDEAD), static_cast<uint32_t>(0xC0DE), static_cast<uint16_t>(0x12)};
    ProviderId differentProvider{static_cast<uint64_t>(0xDEAD),
                                 static_cast<uint32_t>(0xC0DF),
                                 static_cast<uint16_t>(0x12)};

    EXPECT_TRUE(providerId == sameProvider);
    EXPECT_FALSE(providerId != sameProvider);

    EXPECT_FALSE(providerId == differentProvider);
    EXPECT_TRUE(providerId != differentProvider);
}


/// @addtogroup ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking the custom provider ID.**
///
/// **Test Steps**
///     #. Create the custom provider ID with the following values:
///         #. its service ID set to 0xDEAD
///         #. its instance ID set to 0xC0DE
///         #. its component ID set to 0x12
///
///     #. Based on the custom provider ID above, get the session Provider ID.
///     #. Create the first custom provider ID from the session provider ID. Set the context to 1 at the creation.
///     #. Create the second custom provider ID from the session provider ID. Set the context to 2 at the creation.
///
/// **Expected Result**
///     #. Expectation is:
///         #. for a custom provider ID created from a provider ID with the same context, the 2 objects should be equal.
///         #. for a custom provider ID created from a provider ID with a different context, the 2 objects should differ.
///
///
/// @endverbatim
TEST_F(ProviderId_UT, CustomerProviderIdFromProviderId)
{
    pipc::rte::CustomProviderId<ProviderIdFormat, 1U> customProviderId{static_cast<uint64_t>(0xDEAD),
                                                                       static_cast<uint32_t>(0xC0DE),
                                                                       static_cast<uint16_t>(0x12)};

    pipc::session::ProviderId sessionProviderId{static_cast<pipc::session::ProviderId>(customProviderId)};

    // good case, context matches
    const pipc::rte::CustomProviderId<ProviderIdFormat, 1U>* customIdFromProviderId1{
        pipc::rte::CustomProviderId<ProviderIdFormat, 1U>::fromProviderId(sessionProviderId)};
    ASSERT_NE(customIdFromProviderId1, nullptr);
    EXPECT_EQ(*customIdFromProviderId1, customProviderId);

    // context mismatch
    const pipc::rte::CustomProviderId<ProviderIdFormat, 2U>* customIdFromProviderId2{
        pipc::rte::CustomProviderId<ProviderIdFormat, 2U>::fromProviderId(sessionProviderId)};
    EXPECT_EQ(customIdFromProviderId2, nullptr);
}

} // namespace rte_UT
} // namespace test
