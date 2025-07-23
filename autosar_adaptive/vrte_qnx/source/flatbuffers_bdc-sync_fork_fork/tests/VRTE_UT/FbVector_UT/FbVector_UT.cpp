#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <tests/common/cast.hpp>
#include <tests/common/endian.hpp>
#include <tests/common/warnings.hpp>

#include <type_traits>
#include <vector>

class UtFbVector : public testing::Test
{ };

/*
 * Vector Stuff
 * ------------
 *
 * struct VectorIterator<T, It>;
 * struct VectorReverseIterator<It>;
 * struct Vector<T>;
 * struct VectorOfAny;
 *
 * VectorCast
 * VectorLength
 *
 * data()
 */

namespace fbvector_ut
{

/// @brief Tests checking flatbuffers vector functionality
///
/// @page FlatbuffersVectorUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbVectorUT
///      :id: TS_UT_FB_VECTOR_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * flatbuffers::Vector
///  * flatbuffers::VectorIterator
///  * flatbuffers::VectorReverseIterator
///  * flatbuffers::VectorOfAny
///  * flatbuffers::VectorCast
///  * flatbuffers::VectorLength
///  * flatbuffers::data
///
/// @endverbatim
/// @}

TEST_F(UtFbVector, Iterator_Typedefs)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;

    // test
    EXPECT_TRUE((std::is_same<ItT::iterator_category, std::random_access_iterator_tag>::value));
    EXPECT_TRUE((std::is_same<ItT::value_type, int>::value));
    EXPECT_TRUE((std::is_same<ItT::difference_type, std::ptrdiff_t>::value));
    EXPECT_TRUE((std::is_same<ItT::pointer, int*>::value));
    EXPECT_TRUE((std::is_same<ItT::reference, int&>::value));
}

TEST_F(UtFbVector, Iterator_Constructor)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int val = 12345;

    // test
    ItT it_ok { reinterpret_cast<std::uint8_t*>(&val), 0 };
    ItT it_zero {};
    ItT it_move { std::move(it_ok) };
    EXPECT_EQ(it_move, it_ok);
    ItT it_copy { tests::as_const(it_ok) };
    EXPECT_EQ(it_copy, it_ok);
}

TEST_F(UtFbVector, Iterator_Assignment)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int val = 12345;
    auto it_null = ItT {};
    auto it_ok = ItT { reinterpret_cast<std::uint8_t*>(&val), 0 };

    // test
    ItT temp;
    temp = tests::as_const(it_ok);
    EXPECT_EQ(it_ok, temp);
    temp = std::move(it_null);
    EXPECT_EQ(it_null, temp);
}

TEST_F(UtFbVector, Iterator_Comparison)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2];
    auto it_a = ItT { reinterpret_cast<std::uint8_t*>(&buf[0]), 0 };
    auto it_b = ItT { reinterpret_cast<std::uint8_t*>(&buf[1]), 0 };

    // test
    EXPECT_EQ(it_a, it_a);
    EXPECT_NE(it_a, it_b);
    EXPECT_LT(it_a, it_b);
}

TEST_F(UtFbVector, Iterator_Access)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int val = 12345;
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&val), 0 };

    // test
    EXPECT_EQ(val, it.operator*());
    EXPECT_EQ(val, it.operator->());
}

TEST_F(UtFbVector, Iterator_IncDecPre)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2] { 12345, 54321 };
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&buf), 0 };

    // test
    EXPECT_EQ(buf[0], *it);
    EXPECT_EQ(buf[1], *(++it));
    EXPECT_EQ(buf[1], *it);
    EXPECT_EQ(buf[0], *(--it));
    EXPECT_EQ(buf[0], *it);
}

TEST_F(UtFbVector, Iterator_IncDecPost)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2] { 12345, 54321 };
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&buf), 0 };

    // test
    EXPECT_EQ(buf[0], *it);
    EXPECT_EQ(buf[0], *(it++));
    EXPECT_EQ(buf[1], *it);
    EXPECT_EQ(buf[1], *(it--));
    EXPECT_EQ(buf[0], *it);
}

TEST_F(UtFbVector, Iterator_Difference)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2] { 12345, 54321 };
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&buf), 0 };
    auto it2 = it + 1;

    // test
    EXPECT_EQ(1, it2 - it);
}

TEST_F(UtFbVector, Iterator_IncDecAssign)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2] { 12345, 54321 };
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&buf), 0 };

    // test
    EXPECT_EQ(buf[0], *it);
    EXPECT_EQ(buf[1], *(it += 1));
    EXPECT_EQ(buf[1], *it);
    EXPECT_EQ(buf[0], *(it -= 1));
    EXPECT_EQ(buf[0], *it);
}

TEST_F(UtFbVector, Iterator_IncDecBinary)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    int buf[2] { 12345, 54321 };
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&buf), 0 };

    // test
    EXPECT_EQ(buf[0], *it);
    EXPECT_EQ(buf[1], *(it = it + 1));
    EXPECT_EQ(buf[1], *it);
    EXPECT_EQ(buf[0], *(it = it - 1));
    EXPECT_EQ(buf[0], *it);
}

TEST_F(UtFbVector, ReverseIterator_Access)
{
    // setup
    using ItT = flatbuffers::VectorIterator<int, int>;
    using RitT = flatbuffers::VectorReverseIterator<ItT>;
    int val = 12345;
    auto it = ItT { reinterpret_cast<std::uint8_t*>(&val), 0 };
    auto rit = RitT { it };

    // test
    EXPECT_EQ(val, rit.operator*());
    EXPECT_EQ(val, rit.operator->());
}

TEST_F(UtFbVector, Vector_Typedefs)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    using ItT = flatbuffers::VectorIterator<int, int>;
    using CitT = flatbuffers::VectorIterator<int, int>;
    using RitT = flatbuffers::VectorReverseIterator<ItT>;
    using RcitT = flatbuffers::VectorReverseIterator<CitT>;

    // test
    EXPECT_TRUE((std::is_same<VecT::iterator, ItT>::value));
    EXPECT_TRUE((std::is_same<VecT::const_iterator, CitT>::value));
    EXPECT_TRUE((std::is_same<VecT::reverse_iterator, RitT>::value));
    EXPECT_TRUE((std::is_same<VecT::const_reverse_iterator, RcitT>::value));
}

TEST_F(UtFbVector, Vector_Iterator)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    std::vector<int> elems { 1, 2, 3 };
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(elems.data(), elems.size()));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    // (c)begin
    EXPECT_EQ(*vec_ref.begin(), elems.front());
    EXPECT_EQ(*tests::as_const(vec_ref).begin(), elems.front());
    EXPECT_EQ(*vec_ref.cbegin(), elems.front());
    // (c)end
    EXPECT_EQ(*(--vec_ref.end()), elems.back());
    EXPECT_EQ(*(--tests::as_const(vec_ref).end()), elems.back());
    EXPECT_EQ(*(--vec_ref.cend()), elems.back());
    // (c)rbegin
    EXPECT_EQ(*vec_ref.rbegin(), elems.back());
    EXPECT_EQ(*tests::as_const(vec_ref).rbegin(), elems.back());
    EXPECT_EQ(*vec_ref.crbegin(), elems.back());
    // (c)rend; cannot be tested, does not compile
    // EXPECT_EQ(*(--vec_ref.rend()), elems.front())
    // EXPECT_EQ(*(--tests::as_const(vec_ref).rend()), elems.front());
    // EXPECT_EQ(*(--vec_ref.crend()), elems.front());
}

TEST_F(UtFbVector, Vector_Size)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    std::vector<int> elems { 1, 2, 3 };
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(elems.data(), elems.size()));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(vec_ref.size(), 3);
    WARNINGS_PUSH();
    WARNINGS_DISABLE_DEPRECATED_DECLARATIONS();
    EXPECT_EQ(vec_ref.Length(), 3);
    WARNINGS_POP();
}

TEST_F(UtFbVector, Vector_Data)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    int elem = 12345;
    int elem_le;
    tests::store_le(&elem_le, elem);
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(elem_le, vec_ref.data()[0]);
    EXPECT_EQ(elem_le, tests::as_const(vec_ref).data()[0]);
    EXPECT_EQ(elem_le, reinterpret_cast<int*>(vec_ref.Data())[0]);
    EXPECT_EQ(elem_le, reinterpret_cast<const int*>(tests::as_const(vec_ref).Data())[0]);
}

TEST_F(UtFbVector, Vector_GetValue)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    using VecT = flatbuffers::Vector<int*>;
    std::vector<int*> elems { (int*)1, (int*)2, (int*)3 };
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(elems.data(), elems.size()));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    for (UoffT i = 0; i < static_cast<UoffT>(elems.size()); ++i)
    {
        EXPECT_EQ(vec_ref[i], elems[i]);
        EXPECT_EQ(vec_ref.Get(i), elems[i]);
        EXPECT_EQ(vec_ref.GetMutableObject(i), elems[i]);
    }
}

TEST_F(UtFbVector, Vector_GetCast)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    int elem = 12345;
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    using E = std::memory_order;
    using U = unsigned char;
    EXPECT_EQ(vec_ref.GetEnum<E>(0), static_cast<E>(elem));
    EXPECT_EQ(vec_ref.GetAs<U>(0), reinterpret_cast<U*>(elem));
    EXPECT_EQ(vec_ref.GetAsString(0), reinterpret_cast<flatbuffers::String*>(elem));
    EXPECT_EQ(vec_ref.GetStructFromOffset(0), vec_ref.Data());
}

TEST_F(UtFbVector, Vector_Mutate)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    int elem = 12345;
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    int new_val = 54321;
    int new_val_le;
    tests::store_le(&new_val_le, new_val);
    vec_ref.Mutate(0, new_val_le);
    EXPECT_EQ(vec_ref[0], new_val);
}

TEST_F(UtFbVector, Vector_MutateOffset)
{
    // setup
    using OffT = flatbuffers::uoffset_t;
    using VecT = flatbuffers::Vector<OffT>;
    OffT elem = 12345;
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    OffT new_val = static_cast<OffT>(buf_raw - vec_ref.Data());
    OffT new_val_le;
    tests::store_le(&new_val_le, new_val);
    vec_ref.MutateOffset(0, buf_raw);
    EXPECT_EQ(vec_ref[0], new_val);
}

TEST_F(UtFbVector, Vector_LookupByKey)
{
    // TODO: LookupByKey flatbuffers.h:344
}

TEST_F(UtFbVector, VectorOfAny_Size)
{
    // setup
    using VecT = flatbuffers::VectorOfAny;
    std::vector<int> elems { 1, 2, 3 };
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(elems.data(), elems.size()));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(vec_ref.size(), 3);
}

TEST_F(UtFbVector, VectorOfAny_Data)
{
    // setup
    using VecT = flatbuffers::VectorOfAny;
    int elem = 12345;
    int elem_le;
    tests::store_le(&elem_le, elem);
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    EXPECT_EQ(elem_le, reinterpret_cast<int*>(vec_ref.Data())[0]);
    EXPECT_EQ(elem_le, reinterpret_cast<const int*>(tests::as_const(vec_ref).Data())[0]);
}

TEST_F(UtFbVector, VectorCast)
{
    struct T
    { };

    struct U : T
    { };

    using OffT = flatbuffers::Offset<U>;
    using VecT = flatbuffers::Vector<OffT>;
    OffT elem = 12345;
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(&elem, 1));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);

    // test
    auto* vec_addr = reinterpret_cast<void*>(&vec_ref);
    EXPECT_EQ(vec_addr, (flatbuffers::VectorCast<T, U>(&vec_ref)));
    EXPECT_EQ(vec_addr, (flatbuffers::VectorCast<T, U>(&tests::as_const(vec_ref))));
}

TEST_F(UtFbVector, VectorLength)
{
    // setup
    using VecT = flatbuffers::Vector<int>;
    std::vector<int> elems { 1, 2, 3 };
    auto fbb = flatbuffers::FlatBufferBuilder();
    static_cast<void>(fbb.CreateVector(elems.data(), elems.size()));
    size_t buf_size, buf_off;
    std::uint8_t* buf_raw = fbb.ReleaseRaw(buf_size, buf_off);
    VecT& vec_ref = *reinterpret_cast<VecT*>(buf_raw + buf_off);
    VecT* vec_null = nullptr;

    // test
    EXPECT_EQ(elems.size(), flatbuffers::VectorLength(&vec_ref));
    EXPECT_EQ(0, flatbuffers::VectorLength(vec_null));
}

TEST_F(UtFbVector, Data)
{
    // setup
    std::vector<int> elems { 1, 2, 3 };
    std::vector<int> elems_empty;

    // test
    static_cast<void>(flatbuffers::data(elems_empty));
    static_cast<void>(flatbuffers::data(tests::as_const(elems_empty)));
    EXPECT_EQ(elems.data(), flatbuffers::data(elems));
    EXPECT_EQ(elems.data(), flatbuffers::data(tests::as_const(elems)));
}

}  // namespace fbvector_ut
