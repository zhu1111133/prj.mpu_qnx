#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <string>

namespace fbstring_ut
{

/// @brief Tests checking flatbuffers string functionality
///
/// @page FlatbuffersStringUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbStringUT
///      :id: TS_UT_FB_STRING_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * flatbuffers::String
///  * flatbuffers::StringLessThan
///  * flatbuffers::GetString
///  * flatbuffers::GetCstring
///
/// @endverbatim
/// @}

class UtFbString : public testing::Test
{ };

/*
 * String Stuff
 * ------------
 *
 * struct String;
 *
 * StringLessThan
 * GetString
 * GetCstring
 */

TEST_F(UtFbString, String_Str)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str = "test";
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateString(str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref = *reinterpret_cast<StrT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(str_ref.str(), str);
}

TEST_F(UtFbString, String_Cstr)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str = "test";
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateString(str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref = *reinterpret_cast<StrT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(str_ref.c_str(), str);
}

#ifdef FLATBUFFERS_HAS_STRING_VIEW
TEST_F(UtFbString, String_StringView)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str = "test";
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateString(str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref = *reinterpret_cast<StrT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(str_ref.string_view(), str);
}
#endif  // FLATBUFFERS_HAS_STRING_VIEW

TEST_F(UtFbString, String_Comparison)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str_a = "test_a", str_b = "test_b";
    flatbuffers::FlatBufferBuilder fbb_a, fbb_b;
    static_cast<void>(fbb_a.CreateString(str_a));
    static_cast<void>(fbb_b.CreateString(str_b));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw_a = fbb_a.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref_a = *reinterpret_cast<StrT*>(buf_raw_a + buf_off);
    std::uint8_t* buf_raw_b = fbb_b.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref_b = *reinterpret_cast<StrT*>(buf_raw_b + buf_off);

    // test
    EXPECT_LT(str_ref_a, str_ref_b);
}

TEST_F(UtFbString, StringLessThan)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    std::string str_a = "test_a";
    std::string str_a_big = "test_a_big";
    std::string str_b = "test_b";

    // test
    EXPECT_TRUE(flatbuffers::StringLessThan(
        str_a.c_str(), static_cast<UoffT>(str_a.size()), str_b.c_str(), static_cast<UoffT>(str_b.size())));
    EXPECT_TRUE(flatbuffers::StringLessThan(
        str_a.c_str(), static_cast<UoffT>(str_a.size()), str_a_big.c_str(), static_cast<UoffT>(str_a_big.size())));
}

TEST_F(UtFbString, GetString)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str = "test";
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateString(str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref = *reinterpret_cast<StrT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(flatbuffers::GetString(&str_ref), str);
    EXPECT_EQ(flatbuffers::GetString(nullptr), "");
}

TEST_F(UtFbString, GetCstring)
{
    // setup
    using StrT = flatbuffers::String;
    std::string str = "test";
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateString(str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    StrT& str_ref = *reinterpret_cast<StrT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(flatbuffers::GetCstring(&str_ref), str);
    EXPECT_EQ(flatbuffers::GetCstring(nullptr), "");
}

}  // namespace fbstring_ut
