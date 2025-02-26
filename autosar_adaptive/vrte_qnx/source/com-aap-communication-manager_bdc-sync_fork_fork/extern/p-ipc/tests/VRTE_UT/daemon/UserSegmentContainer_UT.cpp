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

// mockins
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"

// File under test
#define private public
#include "pipc/daemon/UserSegmentContainer.hpp"
#undef private

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup UserSegmentContainer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UserSegmentContainer_UT
///     :id: TS_UT_Daemon_UserSegmentContainer
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Scope of this UT is to test the public methods of UserSegmentContainer class. It tests a series of operations, namely:
///
///         - the operators of the class
///         - freeing a certain segment
///         - the allocation of segments
///             - normally (operation succeeds)
///             - filling the container with segments and trying an additional allocation again
///
///
///     *Test techniques rationale:*
///         - **equi class testing** is applicable, different equi classes for different public methods of the class are identified.
///         - **boundary testing method** is applicable, different superior and inferior limits are checked.
///         - **requirement based method** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, different public methods of the class are asserted for their return values.
///
///     *Extended test techniques rationale*
///         
///         - void test::daemon_ut::UserSegmentContainer::allocateSegment(uint16_t userSegmentIdx, uint16_t segmentIdx)
///             - equi class testing: applicable. identified equi classes:
///                 - segmentIdx{out of bounds - greater than the current capacity of the container}: allocation fails
///                 - segmentIdx{in valid range}: allocating normally (operation succeeds)
///
///               In this UT, both of the equi classes above are being tested.
///             - boundary testing: applicable. the superior limit is tested when:
///                 - the container is filled with segments and the attempt to add another segment fails because the capacity is exceeded
///                 - it is attempted to allocate a new segment on an index that is greater than the upper bound of the array (that is *MAX\_SEGMENTS\_ENTRIES*)
///
///             - interface testing: not applicable. the method does not have any return value.
///
///         - pipc::daemon::SdUserSegmentEntry \*pipc::daemon::UserSegmentContainer<16UL>::allocate(uint16_t segmentIdx)
///             - equi class testing: applicable. identified equi classes:
///                 - allocation fails (creation of the segment on the desired index fails): in this case, nullptr is returned
///                 - allocation succeeds: in this case, the desired index is returned
///
///               In this test, both equi classes are being tested.
///             - boundary testing: applicable. When nullptr is returned, the superior limit is reached (the container is full).
///             - interface testing: applicable. The return value of the method is being asserted.
///
///         - pipc::daemon::SdUserSegmentEntry \*pipc::daemon::UserSegmentContainer<16UL>::begin()
///             - equi class testing: applicable. Identified equi classes:
///                 - call if the container has one or more elements: returns the first element
///                 - call if the container is empty: nullptr is returned
///
///               In this UT, only the first equi class is being tested.
///             - boundary testing: not applicable. No superior nor inferior limits are tested.
///             - interface testing: applicable. The first element that is returned by the method is being asserted.
///
///         - pipc::daemon::SdUserSegmentEntry \*pipc::daemon::UserSegmentContainer<16UL>::end()
///             - equi class testing: applicable. Identified equi classes:
///                 - call if the container has one or more elements: returns the last element
///                 - call if the container is empty: nullptr is returned
///
///               In this UT, only the first equi class is being tested.
///             - boundary testing: not applicable. No superior nor inferior limits are tested.
///             - interface testing: applicable. The last element that is returned by the method is being asserted.
///
///
///     .. doxygengroup:: UT_Daemon_UserSegmentContainer_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class UserSegmentContainer_UT : public ::testing::Test
{
public:
    UserSegmentContainer_UT()
    {
    }

    static constexpr int MAX_USER_SEGMENTS_ENTRIES{16};

    /** @brief Unit Under Test. */
    UserSegmentContainer<MAX_USER_SEGMENTS_ENTRIES> userSegments;

    void allocateSegment(uint16_t userSegmentIdx, uint16_t segmentIdx)
    {
        // negative value cannot be present here because of the data type of the parameter (that is uint16_t)
        if (userSegmentIdx >= MAX_USER_SEGMENTS_ENTRIES)
        {
            PIPC_LOG_ERROR() << "Cannot allocate a new segment on an index which is out of bounds";
            return;
        }
        EXPECT_EQ(userSegments.entries_[userSegmentIdx].segmentIdx, InvalidSegmentIdx);
        EXPECT_EQ(userSegments.allocate(segmentIdx), &(userSegments.entries_[userSegmentIdx]));
        EXPECT_EQ(userSegments.entries_[userSegmentIdx].segmentIdx, segmentIdx);
    }
};

// clang-format off
/// @addtogroup UT_Daemon_UserSegmentContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the operators of the UserSegmentContainer class.**
///
/// **Test Steps**
///     #. Compare the first element of the container with its first entry.
///     #. Redo the comparison for a const user segment container object.
///
/// **Expected Result:**
///     #. Expectation is that both const and non const comparison operators of the class work accordingly. 
///
/// @endverbatim
// clang-format on
TEST_F(UserSegmentContainer_UT, iterators)
{
    const UserSegmentContainer<16> constUserSegments;
    EXPECT_EQ(userSegments.begin(), &(userSegments.entries_[0]));
    EXPECT_EQ(constUserSegments.begin(), &(constUserSegments.entries_[0]));

    EXPECT_EQ(userSegments.end(), &(userSegments.entries_[16]));
    EXPECT_EQ(constUserSegments.end(), &(constUserSegments.entries_[16]));
}

// clang-format off
/// @addtogroup UT_Daemon_UserSegmentContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the allocation of the segments.**
///
/// **Test Steps**
///     #. Allocate 3 segments on the first 3 positions of the container.
///     #. Then allocate segments on each position of the container until it's filled.
///     #. Try to allocate an additional segment: this will fail because of the overflow (the container is full).
///     #. Free 3 segments, from positions 1, 4 and 11.
///     #. Reallocate the 3 segments on the positions from the above step. This will work because the container is not full anymore (after the previous step).
///     #. Try to allocate a new segment into the container. This will fail, because after the previous steps, the container is again full.
///     #. Try to allocate a segment on a position that is not part of the container (by using an index that is out of bounds).
///
/// **Expected Result:**
///     #. Expectation is that the allocation and deallocation of an user segment from the container works accordingly.
///
/// @endverbatim
// clang-format on
TEST_F(UserSegmentContainer_UT, allocate)
{
    // Allocate 3 segments
    allocateSegment(0, 12);
    allocateSegment(1, 14);
    allocateSegment(2, 22);

    // Allocate until full
    for (uint16_t i = 3; i < MAX_USER_SEGMENTS_ENTRIES; i++)
    {
        allocateSegment(i, static_cast<uint16_t>(i * 10U));
    }

    // segment allocate sould fail now
    EXPECT_EQ(userSegments.allocate(99), nullptr);

    // free 3 segments
    userSegments.entries_[1].segmentIdx  = InvalidSegmentIdx;
    userSegments.entries_[4].segmentIdx  = InvalidSegmentIdx;
    userSegments.entries_[11].segmentIdx = InvalidSegmentIdx;

    // 3 more segments can be allocated
    allocateSegment(1, 101);
    allocateSegment(4, 102);
    allocateSegment(11, 103);

    // segment allocate should fail now
    EXPECT_EQ(userSegments.allocate(104), nullptr);

    // call also in the case when the index is out of bounds
    const uint16_t out_of_bounds_idx = MAX_USER_SEGMENTS_ENTRIES + 10;
    allocateSegment(out_of_bounds_idx, static_cast<uint16_t>(104));
}

} // namespace daemon_ut
} // namespace test
