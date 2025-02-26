#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <cstring>
#include <tests/common/endian.hpp>

class UtFbMisc : public testing::Test
{ };

namespace misc_ut
{

/// @brief Tests checking various flatbuffers functionality
///
/// @page MiscUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MiscUT
///      :id: TS_UT_MISC
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  Tests the following functions:
///
///  * flatbuffers::IsTheSameAs
///  * flatbuffers::IsInRange
///  * flatbuffers::FieldIndexToOffset
///  * flatbuffers::ElementaryTypeNames
///  * flatbuffers::GetRoot
///  * flatbuffers::GetSizePrefixedRoot
///  * flatbuffers::GetBufferIdentifier
///  * flatbuffers::GetPrefixedSize
///  * flatbuffers::IsFieldPresent
///  * flatbuffers::LookupEnum
///
/// @endverbatim
/// @}

TEST_F(UtFbMisc, IsTheSameAs)
{
    EXPECT_TRUE((flatbuffers::IsTheSameAs<int>(0, 0)));
    EXPECT_TRUE((flatbuffers::IsTheSameAs<double>(0.0, 0.0)));
}

TEST_F(UtFbMisc, IsOutRange)
{
    EXPECT_TRUE((flatbuffers::IsOutRange<int>(21, 9, 10)));
    EXPECT_TRUE((flatbuffers::IsOutRange<int>(21, 10, 9)));

    EXPECT_FALSE((flatbuffers::IsOutRange<int>(5, 1, 9)));
    EXPECT_TRUE((flatbuffers::IsOutRange<int>(5, 9, 1)));
}

TEST_F(UtFbMisc, IsInRange)
{
    EXPECT_TRUE((flatbuffers::IsInRange<int>(10, 9, 11)));
}

TEST_F(UtFbMisc, FieldIndexToOffset)
{
    EXPECT_EQ(4, flatbuffers::FieldIndexToOffset(0));
}

TEST_F(UtFbMisc, ElementaryTypeNames)
{
    static_cast<void>(flatbuffers::ElementaryTypeNames());
}

TEST_F(UtFbMisc, GetRoot)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    alignas(8) uint8_t data[sizeof(UoffT) + sizeof(int)] {};
    void* cur = data;
    // ::root offset
    cur = tests::store_le<UoffT>(cur, sizeof(UoffT));
    void* root_ptr = cur;

    // test
    EXPECT_EQ(root_ptr, flatbuffers::GetRoot<int>(data));
}

TEST_F(UtFbMisc, GetSizePrefixedRoot)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    alignas(8) uint8_t data[sizeof(UoffT) * 2 + sizeof(int)] {};
    void* cur = data;
    // ::total size
    cur = tests::store_le<UoffT>(cur, sizeof(data) - sizeof(UoffT));
    // ::root offset
    cur = tests::store_le<UoffT>(cur, sizeof(UoffT));
    void* root_ptr = cur;

    // test
    EXPECT_EQ(root_ptr, flatbuffers::GetSizePrefixedRoot<int>(data));
}

TEST_F(UtFbMisc, GetBufferIdentifier)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    alignas(8) uint8_t data[sizeof(UoffT) * 2] {};
    void* id_ptr = data + sizeof(UoffT);
    void* id_ptr_sized = data + sizeof(UoffT) * 2;

    // test
    EXPECT_EQ(id_ptr, flatbuffers::GetBufferIdentifier(data, false));
    EXPECT_EQ(id_ptr_sized, flatbuffers::GetBufferIdentifier(data, true));
}

TEST_F(UtFbMisc, BufferHasIdentifier)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    alignas(8) uint8_t data[sizeof(UoffT) + sizeof("test")] {};
    std::strcpy(reinterpret_cast<char*>(data + sizeof(UoffT)), "test");

    // test
    EXPECT_TRUE(flatbuffers::BufferHasIdentifier(data, "test"));
    data[sizeof(UoffT)] = 'a';
    EXPECT_FALSE(flatbuffers::BufferHasIdentifier(data, "test"));
    EXPECT_TRUE(flatbuffers::BufferHasIdentifier(data, "aest"));
}

TEST_F(UtFbMisc, GetBufferStartFromRootPointer)
{
    // setup
    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) alignas(8) uint8_t data[sizeof(SoffT) * 2 + sizeof(VoffT)] {};
    void* cur = data;
    // ::root offset
    cur = tests::store_le<SoffT>(cur, sizeof(SoffT));
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    cur = tests::store_le<VoffT>(cur, 1);
    auto& table_ref = *reinterpret_cast<flatbuffers::Table*>(data + sizeof(SoffT));

    // test
    EXPECT_EQ(data, flatbuffers::GetBufferStartFromRootPointer(&table_ref));
    tests::store_le<SoffT>(data, 0);
    EXPECT_EQ(nullptr, flatbuffers::GetBufferStartFromRootPointer(&table_ref));
}

TEST_F(UtFbMisc, GetPrefixedSize)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    alignas(8) uint8_t data[sizeof(UoffT)] {};
    tests::store_le<UoffT>(data, 123);

    // test
    EXPECT_EQ(123, flatbuffers::GetPrefixedSize(data));
}

TEST_F(UtFbMisc, IsFieldPresent)
{
    // setup
    struct T
    {
        using FlatBuffersVTableOffset = flatbuffers::voffset_t;
    };

    using SoffT = flatbuffers::soffset_t;
    using VoffT = flatbuffers::voffset_t;
    alignas(8) uint8_t data[sizeof(SoffT) + sizeof(VoffT)] {};
    void* cur = data;
    // ::vtable offset
    cur = tests::store_le<SoffT>(cur, -static_cast<int>(sizeof(SoffT)));
    // ::vtable (first field is size in bytes of the vtable)
    cur = tests::store_le<VoffT>(cur, 1);
    auto& table_ref = reinterpret_cast<flatbuffers::Table&>(data);
    T* table_ptr = reinterpret_cast<T*>(&table_ref);

    // test
    EXPECT_TRUE(flatbuffers::IsFieldPresent<T>(table_ptr, 0));
    EXPECT_FALSE(flatbuffers::IsFieldPresent<T>(table_ptr, 1));
}

TEST_F(UtFbMisc, LookupEnum)
{
    // setup
    const char* names[] { "abc", "def", nullptr };

    // test
    EXPECT_EQ(0, flatbuffers::LookupEnum(names, "abc"));
    EXPECT_EQ(1, flatbuffers::LookupEnum(names, "def"));
    EXPECT_EQ(-1, flatbuffers::LookupEnum(names, "ghi"));
}

}  // namespace misc_ut
