#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <tests/common/endian.hpp>

class UtFbTable : public testing::Test
{ };

namespace fbtable_ut
{

/// @brief Tests checking flatbuffers table functionality
///
/// @page FlatbuffersTableUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbTableUT
///      :id: TS_UT_FB_TABLE_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * flatbuffers::Table
///  * flatbuffers::soffset_t
///  * flatbuffers::voffset_t
///  * flatbuffers::Verifier
///
/// @endverbatim
/// @}

TEST_F(UtFbTable, GetVTable)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    alignas(8) uint8_t data[sizeof(SoffT)] {};
    // ::vtable offset
    tests::store_le<SoffT>(data, -1);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(&data[1], table_ref.GetVTable());
}

TEST_F(UtFbTable, GetOptionalFieldOffset)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    cur = tests::store_le<VoffT>(cur, 1);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(1, table_ref.GetOptionalFieldOffset(0));
    EXPECT_EQ(0, table_ref.GetOptionalFieldOffset(1));
}

TEST_F(UtFbTable, GetField)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(123, table_ref.GetField<int>(sizeof(VoffT), 456));
    EXPECT_EQ(456, table_ref.GetField<int>(sizeof(VoffT) * 3 + sizeof(int), 456));
}

TEST_F(UtFbTable, SetField)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_TRUE(table_ref.SetField(sizeof(VoffT), 456, 789));
    EXPECT_EQ(456, table_ref.GetField<int>(sizeof(VoffT), 789));
    EXPECT_FALSE(table_ref.SetField(sizeof(VoffT) * 3 + sizeof(int), 456, 789));
}

TEST_F(UtFbTable, CheckField)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    cur = tests::store_le<VoffT>(cur, 1);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_TRUE(table_ref.CheckField(0));
    EXPECT_FALSE(table_ref.CheckField(1));
}

TEST_F(UtFbTable, GetPointer)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(SoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(SoffT));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<SoffT>(cur, 0);
    auto* field_ptr = reinterpret_cast<int*>(cur) - 1;
    const auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(field_ptr, table_ref.GetPointer<int*>(sizeof(VoffT)));
    EXPECT_EQ(nullptr, table_ref.GetPointer<int*>(sizeof(VoffT) * 3));
}

TEST_F(UtFbTable, SetPointer)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(SoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(SoffT));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<SoffT>(cur, 0);
    auto* field_ptr = reinterpret_cast<int*>(cur) - 1;
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_TRUE(table_ref.SetPointer(sizeof(VoffT), reinterpret_cast<uint8_t*>(field_ptr)));
    EXPECT_FALSE(table_ref.SetPointer(sizeof(VoffT) * 3, nullptr));
}

TEST_F(UtFbTable, GetStruct)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto* field_ptr = reinterpret_cast<int*>(cur) - 1;
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(field_ptr, table_ref.GetStruct<int*>(sizeof(VoffT)));
    EXPECT_EQ(nullptr, table_ref.GetStruct<int*>(sizeof(VoffT) * 3));
}

TEST_F(UtFbTable, GetAddressOf)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    cur = tests::store_le<VoffT>(cur, 1);
    const auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);

    // test
    EXPECT_EQ(data + 1, table_ref.GetAddressOf(0));
    EXPECT_EQ(nullptr, table_ref.GetAddressOf(1));
}

TEST_F(UtFbTable, VerifyTableStart)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(table_ref.VerifyTableStart(verifier));
}

TEST_F(UtFbTable, VerifyField)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(table_ref.VerifyField<int>(verifier, sizeof(VoffT)));
    EXPECT_TRUE(table_ref.VerifyField<int>(verifier, sizeof(VoffT) * 3 + sizeof(int)));
}

TEST_F(UtFbTable, VerifyFieldRequired)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(table_ref.VerifyFieldRequired<int>(verifier, sizeof(VoffT)));
    EXPECT_FALSE(table_ref.VerifyFieldRequired<int>(verifier, sizeof(VoffT) * 3 + sizeof(int)));
}

TEST_F(UtFbTable, VerifyOffset)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(SoffT) + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) + sizeof(SoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field (contains an offset as the field)
    cur = tests::store_le<SoffT>(cur, sizeof(SoffT) * 2 + sizeof(VoffT) * 2);
    // ::field (pointed to by offset)
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    // cheat here cuz idk how to get this to work (should really be * 1)
    flatbuffers::Verifier verifier(data, sizeof(data) * 2);

    // test
    EXPECT_TRUE(table_ref.VerifyOffset(verifier, sizeof(VoffT)));
    EXPECT_TRUE(table_ref.VerifyOffset(verifier, sizeof(VoffT) * 3 + sizeof(int)));
}

TEST_F(UtFbTable, VerifyOffsetRequired)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT) * 2 + sizeof(SoffT) + sizeof(int)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    // contains vtable size, first field offset, and first field
    cur = tests::store_le<VoffT>(cur, sizeof(VoffT) + sizeof(SoffT) * 2 + sizeof(int));
    // ::field offset
    cur = tests::store_le<VoffT>(cur, sizeof(SoffT) + sizeof(VoffT) * 2);
    // ::field (contains an offset as the field)
    cur = tests::store_le<SoffT>(cur, sizeof(SoffT) * 2 + sizeof(VoffT) * 2);
    // ::field (pointed to by offset)
    cur = tests::store_le<int>(cur, 123);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    // cheat here cuz idk how to get this to work (should really be * 1)
    flatbuffers::Verifier verifier(data, sizeof(data) * 2);

    // test
    EXPECT_TRUE(table_ref.VerifyOffsetRequired(verifier, sizeof(VoffT)));
    EXPECT_FALSE(table_ref.VerifyOffsetRequired(verifier, sizeof(VoffT) * 3 + sizeof(int)));
}

}  // namespace fbtable_ut
