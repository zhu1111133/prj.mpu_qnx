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
#include "pipc/protocol/EndpointEntry.hpp"
#undef private
#undef protected

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc::protocol;

namespace test
{
namespace protocol_ut
{
struct TestEndpoint
{
    ~TestEndpoint()
    {
        init = false;
    }

    volatile bool init{true};
};

// clang-format off
/// @defgroup EndpointEntry_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EndpointEntry_UT
///     :id: TS_UT_EndpointEntry
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_equi_class, test_interface, test_boundary
///
///     - bool pipc::protocol::EndpointEntry::isValid() const
///         - equivalence classes testing: applicable, used in different scenarios such as, immediate invalidation, call incrementRefCount then invalidate, overflow refCount then call isValid
///         - boundary testing: applicable overflowing of refCount then calling isValid was checked
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *isValid* is a public function of the EndpointEntry class and it is tested
///
///     - bool pipc::protocol::EndpointEntry::tryAllocate()
///         - equivalence classes testing: not applicable, function does not have arguments, functions just tries to allocate the entry
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *tryAllocate* is a public function of the EndpointEntry class and it is tested
///
///     - TEndpoint& pipc::protocol::EndpointEntry::getEndpoint()
///         - equivalence classes testing: not applicable, function return reference to internal endpoint entry
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *getEndpoint* is a public function of EndpointEntry class and it is tested
///
///     - void pipc::protocol::EndpointEntry::invalidate()
///         - equivalence classes testing: applicable, called invalidate in different scenarios such as immediate invalidation and increment refCount then invalidate
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirement are not present, but they are tested in COM
///         - interface testing: applicable, *invalidate* is a public function of EndpointEntry class and it is tested
///
///     - void pipc::protocol::EndpointEntry::incrementRefCount()
///         - equivalence classes testing: applicable, called *incrementRefCount* is normal use case and when trying to overflow refCount
///         - boundary testing: applicable, overflowing of refCount was checked
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *incrementRefCount* is a public function of EndpointEntry class and it is tested
///
///     - void pipc::protocol::EndpointEntry::decrementRefCount()
///         - equivalence classes testing: not applicable, although multiple scenarios can be identified, only the *normal* use case is tested
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirement are not present, but they are tested in COM
///         - interface testing: applicable *decrementRefCount* is a public function of EndpointEntry class and it is tested
///
///     .. doxygengroup:: EndpointEntry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class EndpointEntry_UT : public ::testing::Test
{
public:
    EndpointEntry_UT()
    {
        // Make sure the TestEndpoint init flag is false before construction
        endpointEntry.getEndpoint().init = false;
    }

    /** @brief Unit under Test. */
    EndpointEntry<TestEndpoint> endpointEntry;
};

/// @addtogroup EndpointEntry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: initial state (default values)**
///
/// **Test Steps**
///     #. Object endpointEntry of type EndpointEntry is initialised in the constructor of UT
///     #. Call isValid() on default constructed endpointEntry
///     #. Expect that the return is false
///     #. Expect that refCount is 0 by default
///
/// **Expected Results**
///     #. Initial values are the expected ones
///
/// @endverbatim
TEST_F(EndpointEntry_UT, initialState)
{
    ASSERT_FALSE(endpointEntry.isValid());
    ASSERT_EQ(endpointEntry.refCount_, 0U);
}

/// @addtogroup EndpointEntry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: allocation and invalidation in different scenarios**
///
/// **Test Steps**
///     - Immediate invalidation
///         #. Call tryAllocate(), expect the return is true
///         #. Assert that endpointEntry.getEndpoint().init is true
///         #. Assert that refCount is incremented by 1 (default was 0, now it should be 1)
///         #. Call invalidate()
///         #. Call isValid(), expect the return is false
///         #. Assert that endpointEntry.getEndpoint().init is false (refCount is 0)
///         #. Assert that the refCount was decremented by 1 and now it is 0
///
///     - Increment refCount and then invalidate
///         #. Call tryAllocate(), expect the return is true
///         #. Assert that endpointEntry.getEndpoint().init is true
///         #. Call incrementRefCount()
///         #. Assert that refCount is increment by 1 (previous value was 1, now it should be 2)
///         #. Call invalidate()
///         #. Call isValid(), expect the return is false
///         #. Assert that endpointEntry.getEndpoint().init is true (refCount > 0)
///         #. Assert that the refCount was decremented by 1 and now it is 1
///         #. Call decrementRefCount()
///         #. Assert that refCount was decremented by 1 and now it is 0
///         #. Call isValid(), expect the return is false
///         #. Assert that endpointEntry.getEndpoint().init is false (refCount is 0)
///
/// **Expected Results**
///     #. The test passes and the behaviour of the endpointEntry is the expected one detailed in test steps
///
/// @endverbatim
TEST_F(EndpointEntry_UT, allocation_invalidation)
{
    // Immediate invalidation
    {
        ASSERT_TRUE(endpointEntry.tryAllocate());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 1U);

        endpointEntry.invalidate();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_FALSE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 0U);
    }

    // Increment refCount and then invalidate
    {
        ASSERT_TRUE(endpointEntry.tryAllocate());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        endpointEntry.incrementRefCount();
        ASSERT_EQ(endpointEntry.refCount_, 2U);

        endpointEntry.invalidate();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 1U);

        endpointEntry.decrementRefCount();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_FALSE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 0U);
    }
}

/// @addtogroup EndpointEntry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the limitation of increment is working**
///
/// **Test Steps**
///     #. Call tryAllocate(), expect the return is true
///     #. Assert that endpointEntry.getEndpoint().init is true
///     #. Set refCount to maximum value (std::numeric\_limit\s<uint32\_t>::max())
///     #. Call incrementRefCount() to increment refCount by 1, overflowing
///     #. Call isValid(), expect the return is false
///
/// **Expected Result**
///     #. The endpoint is marked invalid.
///
/// @endverbatim
TEST_F(EndpointEntry_UT, count_invalidation)
{
    // Increment refCount to maximum value and then invalidate
    {
        ASSERT_TRUE(endpointEntry.tryAllocate());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        endpointEntry.refCount_ = std::numeric_limits<uint32_t>::max();
        endpointEntry.incrementRefCount();
        ASSERT_FALSE(endpointEntry.isValid());
    }
}

} // namespace protocol_ut
} // namespace test
