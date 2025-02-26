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

// mockins
#include "mockins/pipc/psx/AccessControlList.hpp"
#include "mockins/pipc/shmem/File.hpp"

// File under test
#define private public
#include "pipc/daemon/SegmentContainer.hpp"
#undef private

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup SegmentContainer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SegmentContainer_UT
///     :id: TS_UT_SegmentContainer
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Scope of this UT is to test the public methods of SegmentContainer class. It tests a series of operations, namely:
///
///         - the operators of the class
///         - freeing a certain segment
///         - the allocation of segments
///             - normally (operation succeeds)
///             - filling the container with segments and trying an additional allocation again
///
///
///     *Test techniques rationale:*
///
///         - **equi class testing** is applicable, different equi classes for different public methods of the class are identified.
///         - **boundary testing method** is applicable, different superior and inferior limits are checked.
///         - **requirement based method** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, different public methods of the class are asserted for their return values.
///
///     *Extended test techniques rationale*
///         
///         - void test::daemon\_ut::SegmentContainer\_UT::allocateSegment(uint16\_t segmentIdx)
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
///         - void test::daemon\_ut::SegmentContainer\_UT::freeSegment(uint16\_t segmentIdx)
///             - equi class testing: applicable. identified equi classes:
///                 - segmentIdx{out of bounds - greater than the current size of the container}: cannot free out of bounds (unallocated) segment
///                 - segmentIdx{in valid range}
///                     - freeing normally (operation succeeds)
///                     - freeing if the container is empty (freeing fails, since the container is empty, nothing to free)
///
///
///               In this UT, both of the equi classes above are being tested.
///             - boundary testing: applicable. the inferior limit is tested when attempting to free the first element (from index 0) but the container is empty; the superior limit is reached when attempting to free a segment from an index which is out of bounds.
///             - interface testing: not applicable. the method does not have any return value.
///
///         - uint16\_t pipc::daemon::SegmentContainer\<Capacity\>::allocate(pipc::utils::StringView path, size\_t size)
///             - equi class testing: applicable. identified equi classes:
///                 - allocation fails (creation of the segment on the desired index fails): in this case, the invalid index is returned
///                 - allocation succeeds: in this case, the desired index is returned
///
///               In this UT, both equi classes are being tested.
///             - boundary testing: applicable. When the invalid index is returned, the superior limit is reached.
///             - interface testing: applicable. The return value of the method is being asserted.
///
///         - pipc::daemon::Segment \&pipc::daemon::SegmentContainer\<Capacity\>::operator\[\](uint16\_t index)
///             - equi class testing: applicable. identified equi classes:
///                 - retrieve a segment that is in the valid range of the container
///                 - retrieve a segment that is out of bounds (its index is greater than the current size of the container)
///
///               In this UT, only the first equi class is being tested.
///             - boundary testing: not applicable, as the second equi class (that is not being tested here) leads to reaching the upper limit.
///             - interface testing: applicable. The return value of the method is being asserted.
///
///     .. doxygengroup:: UT_Daemon_SegmentContainer_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class SegmentContainer_UT : public ::testing::Test
{
public:
    using Permission = utils::Permission;

    static constexpr int MAX_SEGMENTS_ENTRIES{16};

    SegmentContainer_UT()
    {
    }
    /** @brief Unit Under Test. */
    SegmentContainer<MAX_SEGMENTS_ENTRIES> segments;

    void freeSegment(uint16_t segmentIdx)
    {
        // negative value cannot be present here because of the data type of the parameter (that is uint16_t)
        if (segmentIdx >= segments.entries_.size() || segments.entries_.size() == 0)
        {
            PIPC_LOG_ERROR() << "Container segment index out of bounds";
            return;
        }
        EXPECT_TRUE(segments.entries_[segmentIdx].hasValue_);
        EXPECT_CALL(segments.entries_[segmentIdx].acl_, resetPermissions);
        EXPECT_CALL(segments.entries_[segmentIdx].file_, close);
        EXPECT_CALL(segments.entries_[segmentIdx].file_, unlink);

        segments.free(segmentIdx);
        EXPECT_FALSE(segments.entries_[segmentIdx].hasValue_);
    }

    void allocateSegment(uint16_t segmentIdx)
    {
        // negative value cannot be present here because of the data type of the parameter (that is uint16_t)
        if (segmentIdx >= MAX_SEGMENTS_ENTRIES)
        {
            PIPC_LOG_ERROR() << "Container segment index out of bounds";
            return;
        }
        EXPECT_CALL(segments.entries_[segmentIdx].file_, create_(_, _, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(segments.entries_[segmentIdx].file_, getFd).WillRepeatedly(Return(9));
        EXPECT_CALL(segments.entries_[segmentIdx].acl_, setFd(9));
        EXPECT_CALL(segments.entries_[segmentIdx].acl_, addPermissionEntry(_, _, _, _))
            .WillRepeatedly(Return(ReturnCode::kOk));
        EXPECT_EQ(segments.allocate(pipc::utils::StringView{""}, 1111), segmentIdx);
    }
};

// clang-format off
/// @addtogroup UT_Daemon_SegmentContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the operators of the SegmentContainer class.**
///
/// **Test Steps**
///     #. Compare the first element of the container with its first entry.
///     #. Redo the comparison for a const segment container object.
///
/// **Expected Result:**
///     #. Expectation is that both const and non const comparison operators of the class work accordingly. 
///
/// @endverbatim
// clang-format on
TEST_F(SegmentContainer_UT, operators)
{
    EXPECT_EQ(&(segments[1]), &(segments.entries_[1]));

    const SegmentContainer<MAX_SEGMENTS_ENTRIES> constSegments;
    EXPECT_EQ(&(constSegments[1]), &(constSegments.entries_[1]));
}

// clang-format off
/// @addtogroup UT_Daemon_SegmentContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the deallocation (free method) of the segments.**
///
/// **Test Steps**
///     #. Allocate two segments on the first and on the second position of the container.
///     #. Free the second segment.
///     #. Try to free an unallocated segment which is not part of the container (by using an index that is out of bounds).
///
/// **Expected Result:**
///     #. Expectation is that the deallocation of a segment from the container works accordingly.
///
/// @endverbatim
// clang-format on
TEST_F(SegmentContainer_UT, free)
{
    allocateSegment(0);
    allocateSegment(1);
    freeSegment(1);
    // add also for index out of bounds
    const uint16_t idx_out_of_bounds = MAX_SEGMENTS_ENTRIES + 10;
    freeSegment(idx_out_of_bounds);
}

// clang-format off
/// @addtogroup UT_Daemon_SegmentContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the allocation of the segments.**
///
/// **Test Steps**
///     #. Allocate 3 segments on the first 3 positions of the container.
///     #. Then allocate segments on each position of the container until it's filled.
///     #. Try to allocate an additional segment: this will fail because of the overflow (the container is full).
///     #. Free 3 segments, from positions 1, 4 and 11.
///     #. Reallocate the 3 segments on the positions from the above step. This will work because the container is not full anymore (after the previous step).
///     #. Try to allocate a segment on a position that is not part of the container (by using an index that is out of bounds).
///     #. Try to allocate a new segment into the container. This will fail, because after the previous steps, the container is again full.
///
/// **Expected Result:**
///     #. Expectation is that the allocation and deallocation of a segment from the container works accordingly.
///
/// @endverbatim
// clang-format on
TEST_F(SegmentContainer_UT, allocate)
{
    // Allocate 3 segments
    allocateSegment(0);
    allocateSegment(1);
    allocateSegment(2);

    // Allocate until full
    for (uint16_t i = 3; i < MAX_SEGMENTS_ENTRIES; i++)
    {
        allocateSegment(i);
    }

    // segment allocate should fail now
    EXPECT_EQ(segments.allocate(pipc::utils::StringView{""}, 1111), InvalidSegmentIdx);

    // free 3 segments
    freeSegment(1);
    freeSegment(4);
    freeSegment(11);

    // 3 more segments can be allocated
    allocateSegment(1);
    allocateSegment(4);
    allocateSegment(11);

    // add also for index out of bounds
    const uint16_t idx_out_of_bounds = MAX_SEGMENTS_ENTRIES + 10;
    allocateSegment(idx_out_of_bounds);

    // segment allocate should fail now
    EXPECT_EQ(segments.allocate(pipc::utils::StringView{""}, 1111), InvalidSegmentIdx);
}

} // namespace daemon_ut
} // namespace test
