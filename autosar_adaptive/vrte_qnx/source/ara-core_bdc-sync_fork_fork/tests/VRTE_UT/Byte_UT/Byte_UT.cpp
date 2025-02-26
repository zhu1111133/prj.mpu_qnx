//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <iterator>
#include <new>
#include <random>
#include <type_traits>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/utility.h"

using ara::core::Byte;

using ::testing::Eq;
using ::testing::Ne;

namespace core_byte_ut {

uint8_t RandomUint8t() {
    return static_cast<uint8_t>(std::rand() % UINT8_MAX);
}

/// @brief Unit/Component/Binary Tests of class Byte
///
/// @page ByteUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ByteTest
///     :id: TS_UT_TS_CT_TS_BT_BYTE
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_BYTE
///     :tests: SWS_CORE_04200, SWS_CORE_10100, SWS_CORE_10101, SWS_CORE_10102, SWS_CORE_10103, SWS_CORE_10104, SWS_CORE_10105,
///             SWS_CORE_10106, SWS_CORE_10107, SWS_CORE_10108, SWS_CORE_10109, SWS_CORE_10110, SB_CORETYPES,
///             SC_ARA_CORE_UTILITY, PUB_CORE_UTILITY_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary
///
///     **Test Goal:**
///
///         Verify the behaviour of the Byte data-type implementation. All members and methods of the class are tested.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///     .. doxygenpage:: ByteUnitComponentBinaryTestsCases
///         :project: ara-core
///
/// @endverbatim
/// @}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the correctness of expected type-traits/properties from the ``ara::core::Byte`` class.
///
/// *Members under Test:*
///
/// :cpp:class:`ara::core::internal::Byte`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, Byte_CheckTypeProperties_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_10100`, :need:`SWS_CORE_10101`, :need:`SWS_CORE_10105`, :need:`SWS_CORE_10106` and :need:`SWS_CORE_10107`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether the type Byte is an integral type.    | False.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Determine whether the type Byte name same type as   | False.                                     |
/// |          | char, signed char, uint8_t, wchar_t, char32_t,      |                                            |
/// |          | char16_t and char8_t.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether it's possible to convert a char,      | False.                                     |
/// |          | uint8_t, signed char, int and unsigned int types to |                                            |
/// |          | the type Byte.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if Byte is a trivial type, for which the      | True.                                      |
/// |          | default behavior of copying and moving is sufficient|                                            |
/// |          | for proper behavior.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Checks whether the type Byte is a standard layout   | True.                                      |
/// |          | type, i.e., has a well-defined memory layout, making|                                            |
/// |          | it suitable for operations like memcpy and allowing |                                            |
/// |          | C-style interoperability.                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Check whether it's possible to default-construct an | True.                                      |
/// |          | object of type Byte without throwing any exceptions.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Check whether an object of type Byte can be created | True.                                      |
/// |          | by copying another object of the same type without  |                                            |
/// |          | throwing any exceptions.                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Check whether an object of type Byte can be created | True.                                      |
/// |          | by moving (transferring ownership) from another     |                                            |
/// |          | object of the same type without throwing any        |                                            |
/// |          | exceptions.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Check whether an object of type Byte can be safely  | True.                                      |
/// |          | copied and moved without the risk of throwing       |                                            |
/// |          | exceptions.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Check whether swapping two objects of type Byte can | True.                                      |
/// |          | be performed without throwing exceptions.           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  11      | Check whether an object of type Byte is trivially   | True.                                      |
/// |          | destructible. This ensures that it can be destroyed |                                            |
/// |          | without any special operations implying that the    |                                            |
/// |          | destructor does not have any side effects.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  12      | Check whether it's possible to convert an object of | False.                                     |
/// |          | type Byte to a bool, char, uint8_t, signed char,    |                                            |
/// |          | int or unsigned int.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  13      | Check whether an instance of an object of data type | True.                                      |
/// |          | Byte is defined to be exactly 1 byte in size.       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, Byte_CheckTypeProperties_Success) {
    // SWS_CORE_10100 - not an integral type
    EXPECT_FALSE(std::is_integral<Byte>::value);

    // SWS_CORE_10101 - size of an instance shall be 1
    EXPECT_TRUE(sizeof(Byte) == 1);

    // SWS_CORE_10105 - destructor is trivial
    EXPECT_TRUE(std::is_trivially_destructible<Byte>::value);

    // "is not a character type"
    bool isChar = std::is_same<Byte, char>::value;
    EXPECT_FALSE(isChar);
    bool isSignedChar = std::is_same<Byte, signed char>::value;
    EXPECT_FALSE(isSignedChar);
    bool isUnsignedChar = std::is_same<Byte, uint8_t>::value;
    EXPECT_FALSE(isUnsignedChar);
    bool isWchar = std::is_same<Byte, wchar_t>::value;
    EXPECT_FALSE(isWchar);
#ifdef __cpp_unicode_characters
    bool isChar32 = std::is_same<Byte, char32_t>::value;
    EXPECT_FALSE(isChar32);
    bool isChar16 = std::is_same<Byte, char16_t>::value;
    EXPECT_FALSE(isChar16);
#endif
#ifdef __cpp_char8_t
    bool isChar8 = std::is_same<Byte, char8_t>::value;
    EXPECT_FALSE(isChar8);
#endif

    // SWS_CORE_10106 - not implicitly convertible from any other type, including uint8_t
    bool isConvertibleFromChar = std::is_convertible<char, Byte>::value;
    EXPECT_FALSE(isConvertibleFromChar);
    bool isConvertibleFromUnsignedChar = std::is_convertible<uint8_t, Byte>::value;
    EXPECT_FALSE(isConvertibleFromUnsignedChar);
    bool isConvertibleFromSignedChar = std::is_convertible<signed char, Byte>::value;
    EXPECT_FALSE(isConvertibleFromSignedChar);
    bool isConvertibleFromInt = std::is_convertible<int, Byte>::value;
    EXPECT_FALSE(isConvertibleFromInt);
    bool isConvertibleFromUnsignedInt = std::is_convertible<unsigned, Byte>::value;
    EXPECT_FALSE(isConvertibleFromUnsignedInt);

    EXPECT_TRUE(std::is_trivial<Byte>::value);
    EXPECT_TRUE(std::is_trivially_copy_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_move_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_copy_assignable<Byte>::value);
    EXPECT_TRUE(std::is_trivially_move_assignable<Byte>::value);

    EXPECT_TRUE(std::is_trivially_copyable<Byte>::value);  // with memcpy() etc.
    EXPECT_TRUE(std::is_standard_layout<Byte>::value);     // fully compatible with C

    EXPECT_TRUE(std::is_nothrow_copy_constructible<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_move_constructible<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_copy_assignable<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_move_assignable<Byte>::value);
    EXPECT_TRUE(std::is_nothrow_destructible<Byte>::value);

    // SWS_CORE_10107 - Byte is not implicitly convertible to any other type, including bool
    // Obviously, we cannot check this for "any" type, so we only check for POD-types.
    bool isConvertibleToBool = std::is_convertible<Byte, bool>::value;
    EXPECT_FALSE(isConvertibleToBool);
    bool isConvertibleToChar = std::is_convertible<Byte, char>::value;
    EXPECT_FALSE(isConvertibleToChar);
    bool isConvertibleToUnsignedChar = std::is_convertible<Byte, uint8_t>::value;
    EXPECT_FALSE(isConvertibleToUnsignedChar);
    bool isConvertibleToSignedChar = std::is_convertible<Byte, signed char>::value;
    EXPECT_FALSE(isConvertibleToSignedChar);
    bool isConvertibleToInt = std::is_convertible<Byte, int>::value;
    EXPECT_FALSE(isConvertibleToInt);
    bool isConvertibleToUnsignedInt = std::is_convertible<Byte, unsigned>::value;
    EXPECT_FALSE(isConvertibleToUnsignedInt);
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that it is possible to convert a ``Byte`` instance into an ``unsigned char`` using a ``static_cast`` operation.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::Byte::Byte(unsigned char)`
///
/// :cpp:func:`unsigned char ara::core::internal::Byte::operator unsigned char() const`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, StaticCastToUChar_ConstAndNonConst_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_10103` and :need:`SWS_CORE_10108`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Declare a variable named val of type uint8_t and    |                                            |
/// |          | assign to it a random 8-bit unsigned integer value. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an object of type Byte named b using the     |                                            |
/// |          | value stored in the variable val.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Declare a variable ch of type uint8_t and assign it | A static_cast of a Byte instance into an   |
/// |          | the value of b after a static_cast to uint8_t. Check| uint8_t holds the same value.              |                                            |
/// |          | whether the value of ch is equal to that of val.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Repeat steps 1-3 to check if the static_cast from   | A static_cast of a const Byte instance to  |
/// |          | Byte to ``uchar`` can be used in const expressions. | a const unsigned char holds the same value,|
/// |          |                                                     | proving it can also be used in const exprs.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, StaticCastToUChar_ConstAndNonConst_Success) {
    uint8_t val = RandomUint8t();
    Byte b{val};
    uint8_t ch = static_cast<uint8_t>(b);
    EXPECT_THAT(ch, Eq(val));

    const unsigned char test_val = 'c';
    const Byte c{test_val};
    const unsigned char test_res = static_cast<unsigned char>(c);
    EXPECT_THAT(test_res, Eq(test_val));

    // unsigned char and uint8_t have the same width/range of values on almost all target platforms (32/64 bit)
    static_assert(static_cast<uint8_t>(Byte{0x01}) == 0x01, "Conversion to unsigned char failed!");
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the permissible value range of a Byte class instance, based on the size of its underlying data-type.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::Byte::Byte(unsigned char)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, ValueExceedingBounderies_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements and Boundary value test, for :need:`SWS_CORE_10102` and :need:`SWS_CORE_10103`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara::core::Byte object and assign 0 to it.| A Byte object is created(b1) & set with 0. |
/// |          | Check if proper initialization is done.             | Byte object is initialized with 0.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara::core::Byte object & assign max value | A Byte object is created(b2) & set with the|
/// |          | to it. Check if proper initialization is done.      | max value.It is initialized with the value.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an uint64_t variable and store b2 in it.     | An uint64_t variable is created (max) and  |
/// |          | Update this variable by increasing 1 to itself.     | value of b2 is stored in it. max is updated|
/// |          |                                                     | by 1.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an unsigned char variable & store max in it. | An unsigned char variable is created(tmp) &|
/// |          | Create an ara::core::Byte object & assign tmp value | value of max is stored in it.A Byte object |
/// |          | to it. Now check if the value of b3 is equal to 0.  | is created(b3) & set with the tmp value.The|
/// |          |                                                     | value of b3 is equals to 0.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(ByteTest, ValueExceedingBounderies_Success) {
    ara::core::Byte b1{static_cast<unsigned char>(0)};
    EXPECT_EQ(static_cast<unsigned char>(b1), static_cast<unsigned char>(0));

    ara::core::Byte b2{std::numeric_limits<unsigned char>::max()};
    EXPECT_EQ(static_cast<unsigned char>(b2), std::numeric_limits<unsigned char>::max());

    uint64_t max = static_cast<unsigned char>(b2);
    max += 1;
    unsigned char tmp = static_cast<unsigned char>(max);
    ara::core::Byte b3{tmp};
    EXPECT_EQ(static_cast<unsigned char>(b3), static_cast<unsigned char>(0));
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the default construction behavior of Byte class.
///
/// *Methods under Test:*
///
/// :cpp:func:`void ara::core::internal::Byte::Byte(unsigned char)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, SetAndGet_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements and Interface-based test for :need:`SWS_CORE_10103`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create four instances of ara::core::Byte with values| Four instances of core Byte (a, b, c1 & c2)|
/// |          | 0x41, 0x42, 'C' & 0x43.                             | are created & values are set.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the values of a, b & c1. Check whether the| Value of a is equal to 'A'. Value of b is  |
/// |          | value of a is equals to b & value of c1 is equals to| equal to 'B'. Value of c1 is equal to 'C'. |
/// |          | c2.                                                 | a is not equal to b but c1 is equal to c2. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(ByteTest, SetAndGet_Success) {
    ara::core::Byte a{0x41};
    ara::core::Byte b{static_cast<uint8_t>(0x42)};
    ara::core::Byte c1{'C'}, c2{0x43};

    EXPECT_EQ(static_cast<unsigned char>(a), 'A');
    EXPECT_EQ(static_cast<unsigned char>(b), 'B');
    EXPECT_EQ(static_cast<unsigned char>(c1), 'C');

    EXPECT_NE(a, b);
    EXPECT_EQ(c1, c2);
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the value of the underlying memory remains unchanged after constructing a Byte object using placement ``new()`` operator
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::Byte::Byte`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, Byte_UponDefaultConstruction_HasIndeterminateValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_10104`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Declare an 8-bit unsigned integer variable buf and  |                                            |
/// |          | initialize it with the value 0x55.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Allocate memory for a Byte object using placement   | The new Byte instance is constructed using |
/// |          | new at the address of buf. The memory occupied by   | the memory of buf.                         |
/// |          | buf will be used to construct a Byte object.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check that the value of buf is equal to 0x55,       | Check must return TRUE.                    |
/// |          | verifying that the original value of buf is retained|                                            |
/// |          | after the placement new operation.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, Byte_UponDefaultConstruction_HasIndeterminateValue) {
    uint8_t buf = 0x55;
    Byte* b = new (&buf) Byte;
    static_cast<void>(b);

    EXPECT_THAT(buf, Eq(0x55));
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Byte type is default-constructible.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::Byte::Byte`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, Byte_IsDefaultConstructible_Success)
///    :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface-based test for :need:`SWS_CORE_10104`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify with type-trait checks and by creation of    | The type-trait checks must return TRUE and |
/// |          | default-constructed Byte objects that the type can  | the default-constructed Byte objects can   |
/// |          | be default-constructed.                             | be created without compilation errors.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, Byte_IsDefaultConstructible_Success) {
    Byte b1;
    Byte b2{};

    EXPECT_TRUE(std::is_nothrow_default_constructible<Byte>::value);
    EXPECT_TRUE(std::is_trivially_default_constructible<Byte>::value);

    static_cast<void>(b1);
    static_cast<void>(b2);
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a Byte instance, constructed at the address of a pre-initialized variable, contains zero upon value initialization.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::internal::Byte::Byte`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, Byte_UponValueInitialization_ZeroInitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Declare an 8-bit unsigned integer variable buf and  |                                            |
/// |          | initialize it with the value 0x55.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Dynamically allocate memory for a Byte object at    | The new default-constructed Byte instance  |
/// |          | the address of buf using placement new. The memory  | is created at the memory of buf.           |
/// |          | occupied by buf is reused to construct a Byte       |                                            |
/// |          | object using the default constructor.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the Byte object constructed at the    | Check must return TRUE since the default   |
/// |          | address of buf contains zero after initialization.  | constructor was invoked.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, Byte_UponValueInitialization_ZeroInitialized) {
    uint8_t buf = 0x55;
    Byte* b = new (&buf) Byte();
    static_cast<void>(b);

    EXPECT_THAT(buf, Eq(0));
}

// Return a temporary Byte instance, i.e. an rvalue
Byte getByte() noexcept {
    return Byte{1};
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify all the compiler-generated special member functions for the Byte class by assigning one Byte object to another and checking for equality under various conditions.
///
/// *Methods under Test:*
///
/// ``ara::core::internal::Byte(const Byte&)``
///
/// ``ara::core::internal::Byte(Byte&&)``
///
/// ``Byte& ara::core::internal::Byte::operator=(const Byte&)``
///
/// ``Byte& ara::core::internal::Byte::operator=(Byte&&)``
///
/// ``ara::core::internal::~Byte()``
///
/// :cpp:func:`bool ara::core::internal::operator==(Byte b1, Byte b2)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, AssignmentOperator_EqualityComparison_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Byte object, b1, with the value 0x7f       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Copy construct a Byte object b2 from b1             | b2 is equal to b1                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an rvalue Byte containing the same value as  | b3 is equal to b1                          |
/// |          | b1 and move construct a new Byte object b3 from it  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create a Byte object b4 from a different value than | Before the assignment, b4 is not equal to  |
/// |          | b1. Copy assign b1 to it.                           | b1. Afterwards it is.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create a Byte object b5 from a different value than | Before the assignment, b5 is not equal to  |
/// |          | b1. Move assign b4 to it.                           | b1. Afterwards it is.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, AssignmentOperator_EqualityComparison_Success) {
    unsigned char c = 0x7f;
    unsigned char c2 = 0x6f;
    Byte b1{c};

    Byte b2{b1};
    EXPECT_THAT(b1, Eq(b2));

    Byte b3{Byte{c}};
    EXPECT_THAT(b1, Eq(b3));

    Byte b4{c2};
    EXPECT_NE(b1, b4);
    b4 = b1;
    EXPECT_THAT(b1, Eq(b4));

    Byte b5{c2};
    EXPECT_NE(b1, b5);
    b5 = std::move(b4);
    EXPECT_THAT(b1, Eq(b2));
}

/// @page ByteUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the comparison operator-overloads of the ``Byte`` class.
///
/// *Methods under Test:*
///
/// :cpp:func:`bool ara::core::internal::operator==(Byte b1, Byte b2)`
///
/// :cpp:func:`bool ara::core::internal::operator!=(Byte b1, Byte b2)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_byte_ut::TEST(ByteTest, ComparisonOperator_DifferentValueInstances_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_10109` and :need:`SWS_CORE_10110`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create five Byte objects, b1 to b5, with the values |                                            |
/// |          | 0, 1, 1, 255 and 255 respectively.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether the value of b1 is not equal to b2.   | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the value of b1 is not equal to b4.   | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check whether the value of b2 is not equal to b1.   | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check whether the value of b2 is equal to b2.       | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Check whether the value of b2 is not equal to b3.   | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Check whether the value of b2 is not equal to b4.   | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Check whether the value of b4 is equal to b5.       | True.                                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Check if b2 is equal to a newly created Byte object | True.                                      |
/// |          | with the value 0x01.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Check if b2 is equal to a temporary Byte object     | True.                                      |
/// |          | returned by the function getByte().                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ByteTest, ComparisonOperator_DifferentValueInstances_Success) {
    Byte b1{0};
    Byte b2{1};
    Byte b3{1};
    Byte b4{255};
    Byte b5{255};

    EXPECT_THAT(b1, Ne(b2));
    EXPECT_THAT(b1, Ne(b4));

    EXPECT_THAT(b2, Ne(b1));
    EXPECT_THAT(b2, Eq(b2));
    EXPECT_THAT(b2, Eq(b3));
    EXPECT_THAT(b2, Ne(b4));

    EXPECT_THAT(b4, Eq(b5));

    EXPECT_THAT(b2, Eq(getByte()));
    EXPECT_THAT(b2, Eq(Byte{0x01}));
}

} // namespace core_byte_ut
