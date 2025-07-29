#include <flatbuffers/flatbuffers.h>
#include <gtest/gtest.h>

class UtFbOffset : public testing::Test
{ };

namespace fboffset_ut
{

/// @brief Tests checking flatbuffers offset functionality
///
/// @page FlatbuffersOffsetUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FlatbuffersOffset_UT
///      :id: TS_UT_OFFSET
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
/// @endverbatim
/// @}

TEST_F(UtFbOffset, Constructor_Default)
{
    // setup
    flatbuffers::Offset<int> off;

    // test
    EXPECT_EQ(off.o, 0);
}

TEST_F(UtFbOffset, Constructor_WithValue)
{
    // setup
    flatbuffers::uoffset_t off_val { 15 };
    flatbuffers::Offset<int> off { off_val };

    // test
    EXPECT_EQ(off.o, off_val);
}

TEST_F(UtFbOffset, Union)
{
    // setup
    flatbuffers::Offset<int> off;
    off.o = 20;

    // test
    EXPECT_EQ(off.o, off.Union().o);
}

TEST_F(UtFbOffset, IsNull)
{
    // setup
    flatbuffers::Offset<int> off_zero { 0 };
    flatbuffers::Offset<int> off_nonzero { 1 };

    // test
    EXPECT_EQ(off_zero.o, 0);
    EXPECT_NE(off_nonzero.o, 0);
    EXPECT_TRUE(off_zero.IsNull());
    EXPECT_FALSE(off_nonzero.IsNull());
}

}  // namespace fboffset_ut
