#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <tests/common/endian.hpp>

class UtFbIndirectHelper : public testing::Test
{ };

namespace indirect_helper_ut
{

/// @brief Tests checking flatbuffers indirect helper functionality
///
/// @page IndirectHelperUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IndirectHelperUT
///      :id: TS_UT_INDIRECT_HELPER
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
///  The flatbuffers::IndirectHelper class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief checks the default type of IndirectHelper
TEST_F(UtFbIndirectHelper, Default_Typedefs)
{
    // setup
    using ValT = std::uint32_t;
    using IdhT = flatbuffers::IndirectHelper<ValT>;

    // test
    EXPECT_TRUE((std::is_same<IdhT::return_type, ValT>::value));
    EXPECT_TRUE((std::is_same<IdhT::mutable_return_type, ValT>::value));
    // linker error when accessed, but can't use inline variable because C++17
    // EXPECT_EQ(IdhT::element_stride, sizeof(ValT));
}

/// @brief checks the read method
TEST_F(UtFbIndirectHelper, Default_Read)
{
    // setup
    using ValT = std::uint32_t;
    using IdhT = flatbuffers::IndirectHelper<ValT>;
    ValT value = 12345;
    unsigned char buf_le[sizeof(value)];
    tests::store_le(buf_le, value);

    // test
    EXPECT_EQ(value, IdhT::Read(reinterpret_cast<uint8_t*>(buf_le), 0));
}

/// @brief checks the type of the offset
TEST_F(UtFbIndirectHelper, Offset_Typedefs)
{
    // setup
    using ValT = std::uint32_t;
    using IdhT = flatbuffers::IndirectHelper<flatbuffers::Offset<ValT>>;

    // test
    EXPECT_TRUE((std::is_same<IdhT::return_type, const ValT*>::value));
    EXPECT_TRUE((std::is_same<IdhT::mutable_return_type, ValT*>::value));
    // linker error when accessed, but can't use inline variable because C++17
    // EXPECT_EQ(IdhT::element_stride, sizeof(flatbuffers::uoffset_t));
}

/// @brief checks the read method of the offset
TEST_F(UtFbIndirectHelper, Offset_Read)
{
    // setup
    using IdhT = flatbuffers::IndirectHelper<flatbuffers::Offset<std::uint32_t>>;
    flatbuffers::uoffset_t offset = sizeof(offset);
    std::uint32_t value = 12345;
    unsigned char buf_le[sizeof(offset) + sizeof(value)];
    tests::store_le(buf_le, offset);
    tests::store_le(buf_le + sizeof(offset), value);

    // test
    auto* value_addr = reinterpret_cast<const std::uint32_t*>(buf_le + sizeof(offset));
    EXPECT_EQ(value_addr, IdhT::Read(reinterpret_cast<uint8_t*>(buf_le), 0));
}

/// @brief checks the type from a pointer
TEST_F(UtFbIndirectHelper, Pointer_Typedefs)
{
    // setup
    using ValT = std::uint32_t;
    using IdhT = flatbuffers::IndirectHelper<const ValT*>;

    // test
    EXPECT_TRUE((std::is_same<IdhT::return_type, const ValT*>::value));
    EXPECT_TRUE((std::is_same<IdhT::mutable_return_type, ValT*>::value));
    // linker error when accessed, but can't use inline variable because C++17
    // EXPECT_EQ(IdhT::element_stride, sizeof(ValT));
}

/// @brief checks the read method from a pointer
TEST_F(UtFbIndirectHelper, Pointer_Read)
{
    // setup
    using ValT = std::uint32_t;
    using IdhT = flatbuffers::IndirectHelper<const ValT*>;
    ValT value = 12345;
    unsigned char buf_le[sizeof(value)];
    tests::store_le(buf_le, value);

    // test
    auto* value_addr = reinterpret_cast<const std::uint32_t*>(buf_le);
    EXPECT_EQ(value_addr, IdhT::Read(reinterpret_cast<uint8_t*>(buf_le), 0));
}

}  // namespace indirect_helper_ut
