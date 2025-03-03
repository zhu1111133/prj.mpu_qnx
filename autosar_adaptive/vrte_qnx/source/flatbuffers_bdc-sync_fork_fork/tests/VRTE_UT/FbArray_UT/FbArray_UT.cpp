#include <flatbuffers/flatbuffers.h>
#include <gtest/gtest.h>

#include <tests/common/cast.hpp>
#include <string>
#include <type_traits>
#include <vector>

class UtFbArray : public testing::Test
{ };

/*
 * Array Stuff
 * -----------
 *
 * struct Array<T, u16>;
 * struct Array<Offset<T>, u16>;
 */

namespace array_ut
{

/// @brief Tests checking flatbuffers array functionality
///
/// @page ArrayUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ArrayUT
///      :id: TS_UT_ARRAY_UT
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
///  Test the flatbuffers::Array class together with its methods.
///
/// @endverbatim
/// @}

TEST_F(UtFbArray, ArrayT_Typedefs)
{
    // setup
    using ScalarT = int;
    using NonScalarT = std::string;
    using ArrScalarT = flatbuffers::Array<ScalarT, 10>;
    using ArrNonScalarT = flatbuffers::Array<NonScalarT, 10>;

    // test
    // ::return_type
    EXPECT_TRUE((std::is_same<ArrScalarT::return_type, ScalarT>::value));
    EXPECT_TRUE((std::is_same<ArrNonScalarT::return_type, const NonScalarT*>::value));
    // ::const_iterator
    using ItScalarT = flatbuffers::VectorIterator<ScalarT, ScalarT>;
    using ItNonScalarT = flatbuffers::VectorIterator<NonScalarT, const NonScalarT*>;
    EXPECT_TRUE((std::is_same<ArrScalarT::const_iterator, ItScalarT>::value));
    EXPECT_TRUE((std::is_same<ArrNonScalarT::const_iterator, ItNonScalarT>::value));
    // ::const_reverse_iterator
    using RitScalarT = flatbuffers::VectorReverseIterator<ItScalarT>;
    using RitNonScalarT = flatbuffers::VectorReverseIterator<ItNonScalarT>;
    EXPECT_TRUE((std::is_same<ArrScalarT::const_reverse_iterator, RitScalarT>::value));
    EXPECT_TRUE((std::is_same<ArrNonScalarT::const_reverse_iterator, RitNonScalarT>::value));
}

TEST_F(UtFbArray, ArrayT_Iterator)
{
    // setup
    using ArrT = flatbuffers::Array<int, 3>;
    std::vector<int> elems { 1, 2, 3 };
    auto& arr = reinterpret_cast<ArrT&>(elems.front());

    // test
    // (c)begin
    EXPECT_EQ(*arr.begin(), elems.front());
    EXPECT_EQ(*tests::as_const(arr).begin(), elems.front());
    EXPECT_EQ(*arr.cbegin(), elems.front());
    // (c)end
    EXPECT_EQ(*(--arr.end()), elems.back());
    EXPECT_EQ(*(--tests::as_const(arr).end()), elems.back());
    EXPECT_EQ(*(--arr.cend()), elems.back());
    // (c)rbegin
    EXPECT_EQ(*arr.rbegin(), elems.back());
    EXPECT_EQ(*tests::as_const(arr).rbegin(), elems.back());
    EXPECT_EQ(*arr.crbegin(), elems.back());
    // (c)rend; cannot be tested, does not compile
    // EXPECT_EQ(*(--arr.rend()), elems.front());
    // EXPECT_EQ(*(--tests::as_const(arr).rend()), elems.front());
    // EXPECT_EQ(*(--arr.crend()), elems.front());
}

TEST_F(UtFbArray, ArrayT_Size)
{
    // setup
    using ArrT = flatbuffers::Array<int, 3>;
    std::vector<int> elems { 1, 2, 3 };
    auto& arr = reinterpret_cast<ArrT&>(elems.front());

    // test
    EXPECT_EQ(arr.size(), 3);
}

TEST_F(UtFbArray, ArrayT_Data)
{
    // setup
    using ArrT = flatbuffers::Array<int, 3>;
    std::vector<int> elems { 1, 2, 3 };
    auto& arr = reinterpret_cast<ArrT&>(elems.front());

    // test
    // ::front
    EXPECT_EQ(elems.front(), arr.data()[0]);
    EXPECT_EQ(elems.front(), tests::as_const(arr).data()[0]);
    EXPECT_EQ(elems.front(), reinterpret_cast<int*>(arr.Data())[0]);
    EXPECT_EQ(elems.front(), reinterpret_cast<const int*>(tests::as_const(arr).Data())[0]);
    // ::back
    EXPECT_EQ(elems.back(), arr.data()[2]);
    EXPECT_EQ(elems.back(), tests::as_const(arr).data()[2]);
    EXPECT_EQ(elems.back(), reinterpret_cast<int*>(arr.Data())[2]);
    EXPECT_EQ(elems.back(), reinterpret_cast<const int*>(tests::as_const(arr).Data())[2]);
}

TEST_F(UtFbArray, ArrayT_GetValue)
{
    // setup
    using UoffT = flatbuffers::uoffset_t;
    using ArrScalarT = flatbuffers::Array<int, 3>;
    using ArrNonScalarT = flatbuffers::Array<std::string, 3>;
    std::vector<int> elems_scalar { 1, 2, 3 };
    std::vector<std::string> elems_non_scalar { "1", "2", "3" };
    auto& arr_scalar = reinterpret_cast<ArrScalarT&>(elems_scalar.front());
    auto& arr_non_scalar = reinterpret_cast<ArrNonScalarT&>(elems_non_scalar.front());

    // test
    for (UoffT i = 0; i < static_cast<UoffT>(elems_scalar.size()); ++i)
    {
        // scalar
        EXPECT_EQ(arr_scalar[i], elems_scalar[i]);
        EXPECT_EQ(arr_scalar.Get(i), elems_scalar[i]);
        EXPECT_TRUE(std::is_void<decltype(std::declval<ArrScalarT>().GetMutablePointer(i))>::value);

        // non-scalar
        EXPECT_EQ(arr_non_scalar[i], &elems_non_scalar[i]);
        EXPECT_EQ(arr_non_scalar.Get(i), &elems_non_scalar[i]);
        EXPECT_EQ(arr_non_scalar.GetMutablePointer(i), &elems_non_scalar[i]);
    }
}

TEST_F(UtFbArray, ArrayT_GetCast)
{
    // setup
    using ArrT = flatbuffers::Array<int, 3>;
    std::vector<int> elems { 1, 2, 3 };
    auto& arr = reinterpret_cast<ArrT&>(elems.front());

    // test
    using E = std::memory_order;
    EXPECT_EQ(arr.GetEnum<E>(0), static_cast<E>(elems.front()));
}

TEST_F(UtFbArray, ArrayT_Mutate)
{
    // setup
    using ArrScalarT = flatbuffers::Array<int, 3>;
    using ArrNonScalarT = flatbuffers::Array<std::string, 3>;
    std::vector<int> elems_scalar { 1, 2, 3 };
    std::vector<std::string> elems_non_scalar { "1", "2", "3" };
    auto& arr_scalar = reinterpret_cast<ArrScalarT&>(elems_scalar.front());
    auto& arr_non_scalar = reinterpret_cast<ArrNonScalarT&>(elems_non_scalar.front());

    // test
    // ::scalar
    int scalar_val = 32;
    arr_scalar.Mutate(0, scalar_val);
    EXPECT_EQ(arr_scalar[0], scalar_val);
    EXPECT_EQ(elems_scalar[0], scalar_val);
    // ::non-scalar
    std::string non_scalar_val = "hello";
    arr_non_scalar.Mutate(0, non_scalar_val);
    EXPECT_EQ(*arr_non_scalar[0], non_scalar_val);
    EXPECT_EQ(elems_non_scalar[0], non_scalar_val);
}

TEST_F(UtFbArray, ArrayOff_Typedefs)
{
    // setup
    using OffT = flatbuffers::Offset<void>;
    using ArrT = flatbuffers::Array<OffT, 10>;

    // test
    EXPECT_TRUE((std::is_same<ArrT::return_type, const void*>::value));
}

TEST_F(UtFbArray, ArrayOff_Data)
{
    // setup
    using OffT = flatbuffers::Offset<void>;
    using ArrT = flatbuffers::Array<OffT, 10>;
    alignas(8) uint8_t data;
    auto& arr = reinterpret_cast<ArrT&>(data);

    // test
    EXPECT_EQ(&data, arr.Data());
}

TEST_F(UtFbArray, ArrayOff_Subscript)
{
    // setup
    using OffT = flatbuffers::Offset<void>;
    using ArrT = flatbuffers::Array<OffT, 10>;
    alignas(8) uint8_t data;
    auto& arr = reinterpret_cast<ArrT&>(data);

    // test
    EXPECT_EQ(nullptr, arr[0]);
}

}  // namespace array_ut
