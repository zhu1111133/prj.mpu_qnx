#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <tests/common/endian.hpp>

#include <string>
#include <vector>

class UtFbVerifier : public testing::Test
{ };

struct Verifiable
{
    static bool valid;
    uint8_t _packing {};

    [[nodiscard]] bool
    Verify(const ::flatbuffers::Verifier&) const noexcept
    {
        return valid;
    }
};

// static because having it as a member caused issues
bool Verifiable::valid = false;

namespace flatbuffers
{
Verifiable
Pack(const Verifiable& v)
{
    return v;
}
}  // namespace flatbuffers

namespace fbverifier_ut
{

/// @brief Tests checking flatbuffers verifier functionality
///
/// @page FlatbuffersVerifierUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbVerifierUT
///      :id: TS_UT_FB_VERIFIER_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * ::flatbuffers::Verifier verifier()
///  * ::flatbuffers::Verifier verifier_check()
///  * ::flatbuffers::Verifier verifier_no_check()
///  * ::flatbuffers::Verifier bad_verifier()
///
/// @endverbatim
/// @}

TEST_F(UtFbVerifier, Check)
{
    // setup
    ::flatbuffers::Verifier verifier(nullptr, 0);

    // test
    EXPECT_TRUE(verifier.Check(true));
    EXPECT_FALSE(verifier.Check(false));
}

TEST_F(UtFbVerifier, VerifyAlignment)
{
    // setup
    ::flatbuffers::Verifier verifier_check(nullptr, 0);
    ::flatbuffers::Verifier verifier_no_check(nullptr, 0, 0, 0, false);

    // test
    EXPECT_FALSE(verifier_check.VerifyAlignment<int>(alignof(int) - 1));
    EXPECT_TRUE(verifier_no_check.VerifyAlignment<int>(alignof(int) - 1));
    EXPECT_TRUE(verifier_check.VerifyAlignment<int>(alignof(int)));
}

TEST_F(UtFbVerifier, Verify_ElemLen)
{
    // setup
    ::flatbuffers::Verifier verifier(nullptr, 10);

    // test
    EXPECT_FALSE(verifier.Verify(10, 11));
    EXPECT_FALSE(verifier.Verify(10, 9));
    EXPECT_TRUE(verifier.Verify(0, 8));
}

TEST_F(UtFbVerifier, Verify_Elem)
{
    // setup
    ::flatbuffers::Verifier verifier(nullptr, 8);

    struct T
    {
        char _[16];
    };

    // test
    EXPECT_FALSE(verifier.Verify<int>(alignof(int) - 1));
    EXPECT_FALSE(verifier.Verify<T>(alignof(int)));
    EXPECT_TRUE(verifier.Verify<int>(alignof(int)));
}

TEST_F(UtFbVerifier, VerifyFromPointer)
{
    // setup
    alignas(8) uint8_t data[8] {};
    ::flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(verifier.VerifyFromPointer(data, sizeof(data) / 2));
}

TEST_F(UtFbVerifier, Verify_BaseOffLen)
{
    // setup
    alignas(8) uint8_t data[8] {};
    ::flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(verifier.Verify(data, 0, sizeof(data) / 2));
}

TEST_F(UtFbVerifier, Verify_BaseOff)
{
    // setup
    alignas(8) uint8_t data[8] {};
    ::flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    EXPECT_TRUE(verifier.Verify<int>(data, 0));
}

TEST_F(UtFbVerifier, VerifyTable)
{
    // setup
    using T = Verifiable;
    T t;
    ::flatbuffers::Verifier verifier(nullptr, 0);

    // test
    EXPECT_TRUE(verifier.VerifyTable<T>(nullptr));
    T::valid = false;
    EXPECT_FALSE(verifier.VerifyTable<T>(&t));
    T::valid = true;
    EXPECT_TRUE(verifier.VerifyTable<T>(&t));
}

TEST_F(UtFbVerifier, VerifyVectorOrString)
{
    // setup
    using UoffT = ::flatbuffers::uoffset_t;
    constexpr int padding = 4;
    alignas(8) uint8_t data[sizeof(UoffT) + sizeof(int) + padding] {};
    void* cur = data;
    cur = tests::store_le<UoffT>(cur, 1);
    cur = tests::store_le<int>(cur, 123);
    ::flatbuffers::Verifier verifier(data, sizeof(data));

    // test
    // ::bad offset
    EXPECT_FALSE(verifier.VerifyVectorOrString(data + sizeof(data), 0));
    // ::bad size
    EXPECT_FALSE(verifier.VerifyVectorOrString(data, FLATBUFFERS_MAX_BUFFER_SIZE));
    // ::success no end
    EXPECT_TRUE(verifier.VerifyVectorOrString(data, sizeof(int)));
    // ::success end
    size_t end;
    EXPECT_TRUE(verifier.VerifyVectorOrString(data, sizeof(int), &end));
    EXPECT_EQ(end, 8);
}

TEST_F(UtFbVerifier, VerifyVectorT)
{
    // setup
    using UoffT = ::flatbuffers::uoffset_t;
    constexpr int padding = 4;
    alignas(8) uint8_t data[sizeof(UoffT) + sizeof(int) + padding] {};
    void* cur = data;
    cur = tests::store_le<UoffT>(cur, 1);
    cur = tests::store_le<int>(cur, 123);
    auto& vec_ref = reinterpret_cast<const ::flatbuffers::Vector<const int*>&>(data);
    ::flatbuffers::Verifier verifier(data, sizeof(data));
    ::flatbuffers::Verifier bad_verifier(data, sizeof(data) - padding);

    // test
    // ::null vector
    const ::flatbuffers::Vector<const int*>* null_vec = nullptr;
    EXPECT_TRUE(verifier.VerifyVector(null_vec));
    // ::bad vector verifier
    EXPECT_FALSE(bad_verifier.VerifyVector(&vec_ref));
    // ::good vector verifier
    EXPECT_TRUE(verifier.VerifyVector(&vec_ref));
}

TEST_F(UtFbVerifier, VerifyString)
{
    // setup
    using UoffT = ::flatbuffers::uoffset_t;
    constexpr int padding = 4;
    alignas(8) uint8_t data[sizeof(UoffT) + sizeof(char) + padding] {};
    void* cur = data;
    cur = tests::store_le<UoffT>(cur, 1);
    cur = tests::store_le<char>(cur, 'a');
    auto& str_ref = reinterpret_cast<::flatbuffers::String&>(data);
    ::flatbuffers::Verifier verifier(data, sizeof(data));
    ::flatbuffers::Verifier bad_verifier(data, sizeof(data) - padding);

    // test
    // ::null string
    EXPECT_TRUE(verifier.VerifyString(nullptr));
    // ::bad string verifier (and no end element)
    EXPECT_FALSE(bad_verifier.VerifyString(&str_ref));
    // ::not null terminated
    data[sizeof(data) - padding] = '\1';
    EXPECT_FALSE(verifier.VerifyString(&str_ref));
    // ::good string
    data[sizeof(data) - padding] = '\0';
    EXPECT_TRUE(verifier.VerifyString(&str_ref));
}

TEST_F(UtFbVerifier, VerifyVectorOfStrings)
{
    // setup
    using VecT = ::flatbuffers::Vector<::flatbuffers::Offset<::flatbuffers::String>>;
    std::vector<std::string> vec_str { "hello" };
    auto fbb = ::flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVectorOfStrings(vec_str));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);
    ::flatbuffers::Verifier verifier(buf_raw + buf_off, buf_size - buf_off);

    // test
    // ::null vector
    EXPECT_TRUE(verifier.VerifyVectorOfStrings(nullptr));
    // ::verify succeeds
    EXPECT_TRUE(verifier.VerifyVectorOfStrings(&vec_ref));
    // ::verify fails (no null terminator)
    const_cast<char*>(vec_ref.Get(0)->c_str())[vec_str[0].size()] = '\1';
    EXPECT_FALSE(verifier.VerifyVectorOfStrings(&vec_ref));
}

TEST_F(UtFbVerifier, VerifyVectorOfTables)
{
    // setup
    using T = Verifiable;
    using VecT = ::flatbuffers::Vector<::flatbuffers::Offset<T>>;
    std::vector<T> vec_ts { T { true } };
    auto fbb = ::flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVectorOfNativeStructs<T, T>(vec_ts));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);
    ::flatbuffers::Verifier verifier(buf_raw + buf_off, buf_size - buf_off);

    // test
    // ::null vector
    EXPECT_TRUE(verifier.VerifyVectorOfTables<T>(nullptr));
    // ::verify succeeds
    T::valid = true;
    EXPECT_TRUE(verifier.VerifyVectorOfTables<T>(&vec_ref));
    // ::verify fails
    T::valid = false;
    EXPECT_FALSE(verifier.VerifyVectorOfTables(&vec_ref));
}

TEST_F(UtFbVerifier, EndTable)
{
    // setup
    ::flatbuffers::Verifier verifier(nullptr, 0);

    // test
    EXPECT_TRUE(verifier.EndTable());
}

TEST_F(UtFbVerifier, GetComputedSize)
{
    // setup
    ::flatbuffers::Verifier verifier(nullptr, 0);

    // test
    EXPECT_EQ(0, verifier.GetComputedSize());
}

}  // namespace fbverifier_ut
