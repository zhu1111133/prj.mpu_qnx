#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <tests/common/cast.hpp>

namespace fbstruct_ut
{

/// @brief Tests checking flatbuffers Struct functionality
///
/// @page FlatbuffersStructUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbStructUT
///      :id: TS_UT_FB_STRUCT_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * flatbuffers::Struct
///
/// @endverbatim
/// @}

class UtFbStruct : public testing::Test
{ };

TEST_F(UtFbStruct, GetField)
{
    // setup
    unsigned char value = 123;
    alignas(8) uint8_t data = value;
    auto& struct_ref = reinterpret_cast<flatbuffers::Struct&>(data);

    // test
    EXPECT_EQ(value, struct_ref.GetField<unsigned char>(0));
}

TEST_F(UtFbStruct, GetStruct)
{
    // setup
    unsigned char value = 123;
    alignas(8) uint8_t data = value;
    auto& struct_ref = reinterpret_cast<flatbuffers::Struct&>(data);

    // test
    EXPECT_EQ(value, *struct_ref.GetStruct<const unsigned char*>(0));
}

TEST_F(UtFbStruct, GetAddressOf)
{
    // setup
    alignas(8) uint8_t data = 123;
    auto& struct_ref = reinterpret_cast<flatbuffers::Struct&>(data);

    // test
    EXPECT_EQ(&data, struct_ref.GetAddressOf(0));
    EXPECT_EQ(&data, tests::as_const(struct_ref).GetAddressOf(0));
}

}  // namespace fbstruct_ut
