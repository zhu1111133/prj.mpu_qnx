//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/core/string.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>
EXCLUDE_COVERAGE_END

#define private public
#include <ara/core/variant.h>
#undef private

using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

using namespace testing;

namespace core_variant_ut {
/// @brief Unit/Component/Binary Tests of Variant class
///
/// @page VariantUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VariantTest
///     :id: TS_UT_TS_CT_TS_BT_VARIANT
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_VARIANT
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222474, SWS_AUTOSAR_CORETYPES_EXT_222475, SWS_AUTOSAR_CORETYPES_EXT_222476,
///             SWS_CM_01063, SWS_CM_01064, SWS_CORE_01696, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_VARIANT_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the Variant data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: VariantUnitComponentBinaryTestsCases
///             :project: ara-core
///
/// @endverbatim
/// @}

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

class VariantTest : public Test {
   public:
    void SetUp() override {
        internal::CaptureStderr();
    }

    void TearDown() override {
        std::string output = internal::GetCapturedStderr();
        if (Test::HasFailure()) {
            std::cout << output << std::endl;
        }
    }

    class ComplexClass {
       public:
        ComplexClass(int a, float b) : a(a), b(b) {
        }

        int a;
        float b;
    };

    class InirListClass {
       public:
        InirListClass(std::initializer_list<int> vec, float a) : vec(vec), a(a) {
        }

        std::vector<int> vec;
        float a;
    };

    struct DTorTest {
        ~DTorTest() {
            dtorWasCalled = true;
        }
        static bool dtorWasCalled;
    };

    class DoubleDelete {
       public:
        DoubleDelete() : doDtorCall{true} {
            ctorCalls++;
        }
        ~DoubleDelete() {
            Delete();
        }
        DoubleDelete(const DoubleDelete& rhs) : doDtorCall{false} {
            *this = rhs;
        }
        DoubleDelete(DoubleDelete&& rhs) : doDtorCall{false} {
            *this = std::move(rhs);
        }

        DoubleDelete& operator=(const DoubleDelete& rhs) {
            if (this != &rhs) {
                Delete();
                doDtorCall = rhs.doDtorCall;
            }
            return *this;
        }

        DoubleDelete& operator=(DoubleDelete&& rhs) {
            if (this != &rhs) {
                Delete();
                doDtorCall = std::move(rhs.doDtorCall);
                rhs.doDtorCall = false;
            }
            return *this;
        }

        void Delete() {
            if (doDtorCall) {
                dtorCalls++;
            }
        }
        static int dtorCalls;
        static int ctorCalls;

       private:
        bool doDtorCall;
    };

    class DeleteMoveCtorClass {
       public:
        DeleteMoveCtorClass(int a, float b) : a(a), b(b) {
        }
        explicit DeleteMoveCtorClass(ComplexClass&&) = delete;
        DeleteMoveCtorClass& operator=(DeleteMoveCtorClass&&) = delete;

        int a;
        float b;
    };

    ara::core::Variant<int, float, ComplexClass> sut;
    ara::core::Variant<int, float, InirListClass> inir_sut;
};

bool VariantTest::DTorTest::dtorWasCalled = false;
int VariantTest::DoubleDelete::dtorCalls = 0;
int VariantTest::DoubleDelete::ctorCalls = 0;

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that all the Variant class constructors, except the ones that accept a ``std::initializer_list`` argument, are non-throwing.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::Variant()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstructorTestNoThrow_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Variant class instance of int and double   | A Variant class instance of type int and   |
/// |          | type and assign some values to it using             | double has been created.                   |
/// |          | in_place_index_t method to fill in various values.  |                                            |
/// |          | Check whether Constructor does not throw any error. | Object has been created successfully       |
/// |          |                                                     | without any error or exeception thrown.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Try with different data type values like double,    | Object has been created successfully       |
/// |          | float, int. Check for similar exception or error    | without any error or exeception thrown.    |
/// |          | thrown.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConstructorTestNoThrow_Success) {
    EXPECT_NO_THROW((ara::core::Variant<int, double>(ara::core::in_place_index_t<0>(), 1)));
    EXPECT_NO_THROW((ara::core::Variant<double, int>(ara::core::in_place_type_t<int>(), 2)));
    EXPECT_NO_THROW((ara::core::Variant<double, int>()));
    EXPECT_NO_THROW((ara::core::Variant<int>(1)));
    EXPECT_NO_THROW((ara::core::Variant<int, float>(5)));
    EXPECT_NO_THROW((ara::core::Variant<int, float>(2.5f)));
    EXPECT_NO_THROW((ara::core::Variant<int, float, double>(2.5f)));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``INVALID_VARIANT_INDEX`` is returned when a Variant instance is default-constructed.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::Variant()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_DefaultConstructorTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of int, float | A Variant class instance is created but    |
/// |          | and ComplexClass.                                   | not initialized.                           |
/// |          | Check for the index of sut using index method.      | The index of sut is equals to              |
/// |          |                                                     | INVALID_VARIANT_INDEX.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_DefaultConstructorTest_Success) {
    EXPECT_THAT(sut.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class in-place-type and in-place-index construction using initializer lists.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(in_place_type_t<T>, std::initializer_list<U> f_inir, CTorArguments&&... f_args)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(in_place_index_t<ClassIndex> index, std::initializer_list<U> f_inir, CTorArguments&&... f_args)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_InPlaceTypeAndIndexConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class(InirListClass) with an integer vector| A class with an integer vector & float is  |
/// |          | (vec) & float (a) using an initializer lists.       | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance of int, float and   | An instance of Variant class is created &  |
/// |          | InirListClass. Initialize this with a vector, a     | initialized with the provided test values. |
/// |          | float and an integer value.                         | Since the types T (int, float) are POD and |
/// |          | Check if this throws any exception or error.        | non-throwing, no exception is thrown during|
/// |          |                                                     | the construction.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_InPlaceTypeAndIndexConstruction_Success) {
    EXPECT_NO_THROW((ara::core::Variant<int, float, InirListClass>(ara::core::in_place_index_t<2>(), {1, 2, 3}, 4.5f)));
    EXPECT_NO_THROW(
        (ara::core::Variant<int, float, InirListClass>(ara::core::in_place_type_t<InirListClass>(), {4, 5, 6}, 7.8f)));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class converting constructor for ``POD`` and ``non-POD`` types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(T&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConvertingConstructor_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a constant pointer to a character array (s) &| A character array is created and value is  |
/// |          | assign value("abc") to it.                          | assigned to it.                            |
/// |          | Create a string variable (str) & assign s to it.    | Create a string variable and value is      |
/// |          | Create ara core Variant instances (v1 & v2) with    | assigned to it. Two variant instances of   |
/// |          | u16type1 & u16type2.                                | type u16type1 & u16type2 are created.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create ara core Variant instance (v1) with string & | A Variant instance has been created &      |
/// |          | pointer to character array. Initialize it with str. | Initialized.                               |
/// |          | Check the const char* value of v1.                  | const char* value is equals to nullptr.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a string variable (test1) & assign value of  | A string variable is created & initialized.|
/// |          | v1's string in it. Check if the test1 is equal to   | test1 is equal to str.                     |
/// |          | str.                                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create ara core Variant instance (v2) with string & | A Variant instance has been created &      |
/// |          | pointer to character array.Initialize it with "abc".| Initialized.                               |
/// |          | Check the std string value of v2.                   | std string value is equals to nullptr.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Create a string variable (test2) & assign value of  | A string variable is created & initialized.|
/// |          | v2's char const* in it. Check if the test2 is equal | test2 is equal to str.                     |
/// |          | to str.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create ara core Variant instance (v3) with string & | A Variant instance has been created &      |
/// |          | pointer to character array.Initialize it with s.    | Initialized.                               |
/// |          | Check the std string value of v3.                   | std string value is equals to nullptr.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create a string variable (test3) & assign value of  | A string variable is created & initialized.|
/// |          | v3's char const* in it. Check if the test3 is equal | test3 is equal to str.                     |
/// |          | to str.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Create ara core Variant instance (v4) with bool, int| A Variant instance has been created &      |
/// |          | & float. Initialize it with an int (10).            | Initialized.                               |
/// |          | Check the float value of v4.                        | float value of v4 is equals to nullptr.    |
/// |          | Check the int value of v4.                          | Integer value of v4 is equals to 10.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  9       | Create ara core Variant instance (v5) with long,    | A Variant instance has been created &      |
/// |          | double & float. Initialize it with an float (3.14f).| Initialized.                               |
/// |          | Check the double value of v5.                       | double value of v5 is equals to nullptr.   |
/// |          | Check the float value of v5.                        | float value of v5 is equals to 3.14f.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  10      | Create ara core Variant instance (v6) with bool,    | A Variant instance has been created &      |
/// |          | double & float. Initialize it with true.            | Initialized.                               |
/// |          | Check the float value of v6.                        | float value of v6 is equals to nullptr.    |
/// |          | Check the bool value of v6.                         | bool value of v6 is equals to true.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConvertingConstructor_Success) {
    const char* s = "abc";
    std::string str = s;

    // OK, chooses string over const char*
    ara::core::Variant<std::string, const char*> v1{str};
    EXPECT_THAT(v1.get<const char*>(), Eq(nullptr));
    std::string test1 = *v1.get<std::string>();
    EXPECT_EQ(test1, str);

    // OK, chooses const char* over string
    ara::core::Variant<std::string, const char*> v2{static_cast<const char*>("abc")};
    EXPECT_THAT(v2.get<std::string>(), Eq(nullptr));
    std::string test2 = *v2.get<const char*>();
    EXPECT_EQ(test2, str);

    // OK, chooses const char* over string
    ara::core::Variant<std::string, const char*> v3{s};
    EXPECT_THAT(v3.get<std::string>(), Eq(nullptr));
    std::string test3 = *v3.get<const char*>();
    EXPECT_EQ(test3, str);

    // OK, chooses int
    ara::core::Variant<bool, int, float> v4{10};
    EXPECT_THAT(v4.get<float>(), Eq(nullptr));
    EXPECT_EQ(*v4.get<int>(), 10);

    // OK, chooses float
    ara::core::Variant<long, double, float> v5{3.14f};  // NOLINT (runtime/int)
    EXPECT_THAT(v5.get<double>(), Eq(nullptr));
    EXPECT_EQ(*v5.get<float>(), 3.14f);

    // OK, chooses bool
    ara::core::Variant<bool, double, float> v6{true};
    EXPECT_THAT(v6.get<float>(), Eq(nullptr));
    EXPECT_EQ(*v6.get<bool>(), true);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class ``Emplace()`` method.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<std::size_t TypeIndex, typename... CTorArguments> void emplace(CTorArguments&&... args)`
///
/// :cpp:func:`template\<typename T, typename... CTorArguments> void emplace(CTorArguments&&... args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceMethodValidElement_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of int & float| A Variant class instance is created &      |
/// |          | of type ComplexClass.                               | initialized.                               |
/// |          | Emplace an instance of Complex class with int (123) | New values are assigned using emplace      |
/// |          | & float (456.789).                                  | method.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the updated values for both data members. | Both the data members has been updated and |
/// |          |                                                     | verified using Expect calls.               |
/// |          | Insert some different value in the second member (b)| The 2nd data member (b) is also updated    |
/// |          | using emplace method.                               | with the latest value which is confirmed   |
/// |          | Check for the updated value.                        | by the Expect call.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceMethodValidElement_Success) {
    sut.emplace<ComplexClass>(123, 456.789f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(123));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(456.789f));

    sut.emplace<2>(321, 987.654f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(321));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(987.654f));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class ``Emplace()`` methods by passing a ``std::initializer_list`` arguments.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<std::size_t ClassIndex, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)`
///
/// :cpp:func:`template\<class T, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceValidElementUsingInitializerList_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class(InirListClass) with an integer vector| A class with an integer vector & float is  |
/// |          | (vec) & float (a) using an initializer lists.       | created using initializer lists.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (inir_sut) of int,  | A Variant class instance is created &      |
/// |          | float and InirListClass.                            | initialized.                               |
/// |          | Emplace an instance of InirListClass with a vector  | New values are assigned using emplace      |
/// |          | (1,2,3) & float (4.5f).                             | method.                                    |
/// |          | Check if the instance created is not a null pointer.| The Instance is not a null pointer.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a Vector of type int (expect_v) & assign it  | A vector is created which has some value   |
/// |          | with some value (1,2,3).                            | assigned.                                  |
/// |          | Check if the vector from instance created has the   | The Vector has same value as expect_v.     |
/// |          | same value as expect_v.                             |                                            |
/// |          | Check for the value of float from the instance.     | The float value is equal to 4.5f.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Assign new values {4, 5, 6} & 7.8f to inir_sut using| New values has been assigned to inir_sut's |
/// |          | emplace method.                                     | instance.                                  |
/// |          | Check if the instance create is not a null pointer. | The Instance is not a null pointer.        |
/// |          | Update the expect_v value to {4,5,6}. Then check for| The value of vector is now updated to the  |
/// |          | the value of vector in the inir_sut instance.       | new value, this is confirmed by Expect call|
/// |          | Check for the value of float in the inir_sut.       | The float value is equal to the updated    |
/// |          |                                                     | value, this is confirmed by Expect call.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceValidElementUsingInitializerList_Success) {
    inir_sut.emplace<2>({1, 2, 3}, 4.5f);
    ASSERT_NE(inir_sut.get<InirListClass>(), nullptr);
    std::vector<int> expect_v{1, 2, 3};
    EXPECT_EQ(inir_sut.get<InirListClass>()->vec, expect_v);
    EXPECT_EQ(inir_sut.get<InirListClass>()->a, 4.5f);

    inir_sut.emplace<InirListClass>({4, 5, 6}, 7.8f);
    ASSERT_NE(inir_sut.get<InirListClass>(), nullptr);
    expect_v = {4, 5, 6};
    EXPECT_EQ(inir_sut.get<InirListClass>()->vec, expect_v);
    EXPECT_EQ(inir_sut.get<InirListClass>()->a, 7.8f);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``Emplace()`` method with successive invocations on the same Variant instance.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename... CTorArguments> void emplace(CTorArguments&&... args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceSecondValidElementTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of int & float| A Variant class instance is created &      |
/// |          | of type ComplexClass.                               | initialized.                               |
/// |          | Emplace an instance of Complex class with int (123) | New values are assigned using emplace      |
/// |          | & float (456.789f).                                 | method.                                    |
/// |          | Again emplace an instance of Complex class with the | New values are assigned using emplace      |
/// |          | new int (912) & a new float (65.03f).               | method.                                    |
/// |          | Check if the instance is not a null pointer.        | The created instance is not a null pointer.|
/// |          | Check for the latest value of both int & float.     | The newest value is reflected in the sut.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Emplace a new instance of Complex class with int(219| New values are assigned using emplace      |
/// |          | ) & float (3.56f).                                  | method.                                    |
/// |          | Check if the instance is not a null pointer.        | The created instance is not a null pointer.|
/// |          | Check for the latest value of both int & float.     | The newest value is reflected in the sut.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceSecondValidElementTest_Success) {
    sut.emplace<ComplexClass>(123, 456.789f);
    sut.emplace<ComplexClass>(912, 65.03f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(912));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(65.03f));

    sut.emplace<ComplexClass>(219, 3.56f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(219));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(3.56f));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``Emplace()`` method with a type **not** contained inside the variant.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename... CTorArguments> void emplace(CTorArguments&&... args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssigned_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault-Injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of int & float| A Variant class instance is created &      |
/// |          | of type ComplexClass.                               | initialized.                               |
/// |          | Emplace an instance of Complex class with int (123).| New values are assigned using emplace      |
/// |          | Check for the index of the sut instance.            | method. The index of sut instance is 0.    |
/// |          | Again emplace a new value of int (456) in the same  | Newest value assigned using emplace is     |
/// |          | index. Check for the latest updated value.          | updated to 456.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Emplace a new instance of a float value (123.0f) &  | 123.0f is assigned using emplace method.   |
/// |          | Check for the index.                                | The new index is equal to 1.               |
/// |          | Check for the latest updated float value.           | The float value is now updated to 123.0f.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssigned_Success) {
    sut.emplace<int>(123);  // int is set
    EXPECT_THAT(sut.index(), Eq(0));
    sut.emplace<int>(456);  // change int
    EXPECT_EQ(*sut.get<int>(), 456);
    sut.emplace<float>(123.0f);  // change float
    EXPECT_THAT(sut.index(), Eq(1));
    EXPECT_EQ(*sut.get<float>(), 123.0f);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``Emplace()`` method with a ``std::initializer_list`` type **not** contained inside the variant.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<std::size_t ClassIndex, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)`
///
/// :cpp:func:`template\<class T, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssignedWithInitializerList_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault-Injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class(InirListClass) with an integer vector| A class with an integer vector & float is  |
/// |          | (vec) & float (a) using an initializer lists.       | created using initializer lists.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (inir_sut) of int,  | A Variant class instance is created &      |
/// |          | float and InirListClass.                            | initialized.                               |
/// |          | Emplace an instance of InirListClass with a vector  | New values are assigned using emplace      |
/// |          | (1,2,3) & float (4.5f).                             | method.                                    |
/// |          | Check if the instance created is not a null pointer.| The Instance is not a null pointer.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a Vector of type int (expect_v) & assign it  | A vector is created which has some value   |
/// |          | with some value (1,2,3).                            | assigned.                                  |
/// |          | Check if the vector from instance created has the   | The Vector has same value as expect_v.     |
/// |          | same value as expect_v.                             |                                            |
/// |          | Check for the value of float from the instance      | The float value is equal to 4.5f.          |
/// |          | created, it should be equal to 4.5f.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Assign inir_sut's 1st index with the new float value| New values has been assigned to inir_sut's |
/// |          | Check for the index in inir_sut's instance.         | instance.                                  |
/// |          | Check instance's float value is the new updated     | The Instance is not a null pointer.        |
/// |          | value.                                              | The value of vector is now updated to the  |
/// |          |                                                     | new value, this is confirmed by Expect call|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Assign inir_sut's 2nd index with the new int value. | 2nd index is updated with new int value.   |
/// |          | Check for the value of float in the inir_sut.       | The integer's updated value is 2.          |
/// |          | Check for the index in inir_sut's instance.         |                                            |
/// |          | Check instance's float value is the new updated     |                                            |
/// |          | value.                                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssignedWithInitializerList_Success) {
    inir_sut.emplace<2>({1, 2, 3}, 4.5f);
    ASSERT_NE(inir_sut.get<InirListClass>(), nullptr);
    std::vector<int> expect_v{1, 2, 3};
    EXPECT_EQ(inir_sut.get<InirListClass>()->vec, expect_v);
    EXPECT_EQ(inir_sut.get<InirListClass>()->a, 4.5f);

    inir_sut.emplace<1>(1.5f);
    EXPECT_EQ(inir_sut.index(), 1);
    EXPECT_EQ(*inir_sut.get<float>(), 1.5f);

    inir_sut.emplace<int>(2);
    EXPECT_EQ(inir_sut.index(), 0);
    EXPECT_EQ(*inir_sut.get<int>(), 2);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``Emplace()`` method with multiple different types contained inside the variant.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename T, typename... CTorArguments> void emplace(CTorArguments&&... args)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssignedExtra_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and boundary-value test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Variant class instance (sut2) of uint8_t,  | A Variant class instance is created &      |
/// |          | uint16_t and uint64_t.                              | initialized.                               |
/// |          | Emplace a value (123) in uint8_t of sut2.           | New value is assigned using emplace method.|
/// |          | Check for the index of sut2                         | Index of sut2 is equals to 0.              |
/// |          | Extract the value of uint8_t at 0th index of sut2.  | The value at 0th index is 123.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Emplace a value (456) in uint16_t of sut2.          | New value is assigned using emplace method.|
/// |          | Check for the index of sut2.                        | Index of sut2 is equals to 1.              |
/// |          | Extract the value of uint16_t at 1st index of sut2. | The value at 1st index is 456.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Emplace a value (789) in uint64_t of sut2.          | New value is assigned using emplace method.|
/// |          | Check for the index of sut2.                        | Index of sut2 is equals to 2.              |
/// |          | Extract the value of uint64_t at 2nd index of sut2. | The value at 1st index is 789.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_EmplaceWhenAlreadyDifferentTypeAssignedExtra_Success) {
    ara::core::Variant<uint8_t, uint16_t, uint64_t> sut2;
    sut2.emplace<uint8_t>(static_cast<uint8_t>(123));
    EXPECT_EQ(sut2.index(), 0);
    EXPECT_EQ(*sut2.get_if<uint8_t>(0), static_cast<uint8_t>(123));

    sut2.emplace<uint16_t>(static_cast<uint16_t>(456));
    EXPECT_EQ(sut2.index(), 1);
    EXPECT_EQ(*sut2.get_if<uint16_t>(0), static_cast<uint16_t>(456));

    sut2.emplace<uint64_t>(789);
    EXPECT_EQ(sut2.index(), 2);
    EXPECT_EQ(*sut2.get_if<uint64_t>(0), static_cast<uint64_t>(789));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get()`` method on an uninitialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetOnUninitializedVariant_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of float type.| A Variant class instance is created.       |
/// |          | Check for the float value of the sut instance.      | The float instance is a null pointer as it |
/// |          |                                                     | is not initialized.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetOnUninitializedVariant_Success) {
    EXPECT_THAT(sut.get<float>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get()`` method on an initialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetVariantWithCorrectValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of float type | A Variant class instance is created &      |
/// |          | and assign some value (123.12f) to it.              | initialized.                               |
/// |          | Check for the float value of the sut instance.      | The float instance is not a null pointer as|
/// |          |                                                     | it is initialized.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetVariantWithCorrectValue_Success) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.get<float>(), Ne(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get()`` method using a wrong type **not** contained in the variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetVariantWithIncorrectValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut) of float type | A Variant class instance is created &      |
/// |          | and assign some value (123.12f) to it.              | initialized.                               |
/// |          | Check for the int value of the sut instance.        | The int instance is a null pointer as it is|
/// |          |                                                     | not initialized.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetVariantWithIncorrectValue_Success) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.get<int>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``const get()`` method on an uninitialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstGetOnUninitializedVariant_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class temporary instance(sut) using| A Variant class instance is created &      |
/// |          | decltype.                                           | initialized.                               |
/// |          | Use get function to check the float data in sut.    | The float value is uninitialized and hence |
/// |          |                                                     | it is a null pointer.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConstGetOnUninitializedVariant_Success) {
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<float>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``const get()`` method on an initialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstGetVariantWithCorrectValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Update the float value in sut with some data (123.12| The float value is updated in the sut data.|
/// |          | f).                                                 |                                            |
/// |          | Create a Variant class temporary instance(sut) using| A Variant class instance is created &      |
/// |          | decltype.                                           | initialized.                               |
/// |          | Use get function to check the float data in sut.    | The float value is now initialized & hence |
/// |          |                                                     | it is a not null pointer.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConstGetVariantWithCorrectValue_Success) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<float>(), Ne(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``const get()`` method using the wrong type not present inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstGetVariantWithIncorrectValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Update the float value in sut with some data (123.12| The float value is updated in the sut data.|
/// |          | f).                                                 |                                            |
/// |          | Create a Variant class temporary instance(sut) using| A Variant class instance is created &      |
/// |          | decltype.                                           | initialized.                               |
/// |          | Use get function to check the int data in sut.      | The int data is not initialized & hence it |
/// |          |                                                     | is a null pointer.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConstGetVariantWithIncorrectValue_Success) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<int>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``valueless_by_exception()`` method on uninitialized and initialized Variant instances.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::valueless_by_exception() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ValuelessByExceptionTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CM_01064`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check whether the variant holds any data using      | The variant does not hold any data and the |
/// |          | the valueless_by_exception() method.                | the API returns false.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Update the float value in sut with some valid data. | The float value is updated in the sut data.|
/// |          | Check again whether the variant holds any data using| The variant now holds the updated data and |
/// |          | the valueless_by_exception() method.                | the API returns false.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ValuelessByExceptionTest_Success) {
    EXPECT_THAT(sut.valueless_by_exception(), Eq(true));
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.valueless_by_exception(), Eq(false));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``index()`` API when the Variant instance is uninitialized.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_IndexWhenUninitialized_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CM_01063`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class temporary instance (sut).    | An Instance of Variant class is created.   |
/// |          | Check the index of sut using index() method.        | The Index is equals to ara core            |
/// |          |                                                     | INVALID_VARIANT_INDEX.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_IndexWhenUninitialized_Success) {
    EXPECT_THAT(sut.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``index()`` API when the Variant instance is initialized.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_IndexWhenInitialized_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CM_01063`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Class (ComplexClass) with two data members | A class with two data members has been     |
/// |          | int (a) & float (b).                                | created.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a Variant class instance (sut).              | A Variant class instance is created.       |
/// |          | Update the float value in sut with some data(1231.22|                                            |
/// |          | f).                                                 |                                            |
/// |          | Check for the index of sut using index() method.    | The index of sut is equal to 1.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_IndexWhenInitialized_Success) {
    sut.emplace<float>(1231.22f);
    EXPECT_THAT(sut.index(), Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class-member ``swap()`` API on instances holding different types & values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::swap(Variant &rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_SwapMethodTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface, Equivalence-class and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// .. list-table:: Swap Member Function Equivalence Classes
///    :widths: auto
///    :header-rows: 1
///
///    * - Equivalence Partition
///      - Impact on Value
///      - Impact on Index
///    * - Same types, different values
///      - Values are swapped
///      - Indices **remain the same**
///    * - Different types, different values
///      - Values are swapped
///      - Indices are **also swapped**
///    * - 1 default & 1 value-initialized instance
///      - Values are swapped
///      - Indices are swapped, one is ``INVALID_VARIANT_INDEX``
///    * - Both default-initialized instances
///      - No Values are swapped
///      - No Indices swapped, both are ``INVALID_VARIANT_INDEX``
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two instance of Variant class (sut1 & sut2)  | Two Variant instances has been created &   |
/// |          | with float, int & ComplexClass.                     | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Emplace the two int values (1 & 2) in sut1 & sut2   | Two Variant class instances (sut1 & sut2)  |
/// |          | respectively using emplace method.                  | are created. Both the instances are swapped|
/// |          | f). Swap both the instances using swap method.      | The index of sut1 & sut2 is equal to 0.    |
/// |          | Check for the index of sut1 & sut2 using index()    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the value of int at index 0, using            | The values at sut1 & sut2's 0th index is   |
/// |          | get_at_index() method.                              | equal to 2 & 1 respectively. The values has|
/// |          | f).                                                 | been swapped.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create two instance of Variant class (sut5 & sut6)  | Two Variant instances has been created &   |
/// |          | with float, int & ComplexClass.                     | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Emplace the two int values (5 & 6.6f) in sut5 & sut6| Two Variant class instances (sut1 & sut2)  |
/// |          | 's int and float value respectively using emplace.  | are created. The index of sut5 & sut6 is   |
/// |          | Check for the index of sut5 & sut6 using index().   | equal to 0 & 1. Both the instancces are    |
/// |          | Swap both the instances using swap method.          | swapped. Now the index of sut5 & sut6 is 0 |
/// |          | Again Check for the index of sut5 & sut6 using      | & 1 respectively.                          |
/// |          | index() method.                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Check for the float's value of sut5 at index 1 using| The float's value of sut5 at index 1 is    |
/// |          | get_at_index() method.                              | 6.6f.                                      |
/// |          | Check for the int's value of sut6 at index 0 using  | The int's value of sut6 at index 0 is 5.   |
/// |          | get_at_index() method.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Create two instance of Variant class (sut7 & sut8)  | Two Variant instances has been created.    |
/// |          | with float & int.                                   | Index for both the instances are invalid & |
/// |          | Check the indexes of sut7 & sut8 using index method.| is equals to INVALID_VARIANT_INDEX.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  8       | Swap the two instances of Variant class(sut7 & sut8)| Two Variant instances has been swapped.    |
/// |          | using ara core swap() method.                       | Index for both the instances are invalid & |
/// |          | Check the indexes of sut7 & sut8 using index method.| is equals to INVALID_VARIANT_INDEX.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_SwapMethodTest_Success) {
    // Same types, different values
    ara::core::Variant<int, float, ComplexClass> sut1, sut2;
    sut1.emplace<int>(1);
    sut2.emplace<int>(2);
    sut1.swap(sut2);
    EXPECT_EQ(sut1.index(), 0);
    EXPECT_EQ(sut2.index(), 0);
    EXPECT_EQ(*sut1.get_at_index<0>(), 2);
    EXPECT_EQ(*sut2.get_at_index<0>(), 1);

    // Different types, different values
    ara::core::Variant<int, float, ComplexClass> sut3, sut4;
    sut3.emplace<int>(5);
    sut4.emplace<float>(6.6f);
    EXPECT_EQ(sut3.index(), 0);
    EXPECT_EQ(sut4.index(), 1);
    sut3.swap(sut4);
    EXPECT_EQ(sut3.index(), 1);
    EXPECT_EQ(sut4.index(), 0);
    EXPECT_THAT(*sut3.get_at_index<1>(), Eq(6.6f));
    EXPECT_EQ(*sut4.get_at_index<0>(), 5);

    // 1 default & 1 value-initialized instance
    ara::core::Variant<int, float> sut5, sut6;
    EXPECT_EQ(sut5.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut6.index(), ara::core::INVALID_VARIANT_INDEX);
    sut5.emplace<int>(11);
    EXPECT_EQ(sut5.index(), 0);
    sut5.swap(sut6);
    EXPECT_EQ(sut5.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut6.index(), 0);

    // Both default-initialized instances
    ara::core::Variant<int, float> sut7, sut8;
    EXPECT_EQ(sut7.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut8.index(), ara::core::INVALID_VARIANT_INDEX);
    sut7.swap(sut8);
    EXPECT_EQ(sut7.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut8.index(), ara::core::INVALID_VARIANT_INDEX);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of member and non-member ``get_if()`` methods on an uninitialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_if(T* defaultValue) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::get_if(const T* defaultValue) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(const Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetifWhenUninitialized_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222476`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of Variant class (sut) & emplace | A Variant instance has been created &      |
/// |          | 12.1f to float value.                               | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a float type variable (tmp).                 | Two pointers (mem_ptr & const_mem_ptr )have|
/// |          | Create a float pointer (mem_ptr) & assign pointer of| been created which stores the address of   |
/// |          | tmp if float is present in sut. Create another const| tmp if float is present. const_mem_ptr is a|
/// |          | float pointer (const_mem_ptr) and store the value of| const float pointer.                       |
/// |          | tmp if float is present in sut.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a float pointers (ptr) & store the address of| Two pointers (ptr & const_ptr ) have been  |
/// |          | sut if float is present. Create another const float | created which stores the address of both   |
/// |          | pointer (const_ptr) and store the address of sut if | sut if float is present. const_ptr is a    |
/// |          | float is present.                                   | constant float pointer.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check the values of the pointers (mem_ptr , ptr ,   | The value at the pointer is equal to 12.1f.|
/// |          | const_mem_ptr & const_ptr) using value at (*)       |                                            |
/// |          | operator.                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Change the value of mem_ptr (tmp) to 4.5f. Update   | The value at the pointer mem_ptr is now    |
/// |          | the value of const_mem_ptr with the same and check  | equal to 4.5f. const_mem_ptr is also       |
/// |          | if the value is updated or not.                     | updated with the same value.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Change the value of ptr (sut) to 4.89f. Update the  | The value at the pointer ptr is now equal  |
/// |          | value of const_ptr with the same and check if the   | to 4.89f. const_ptr is also updated with   |
/// |          | value is updated or not.                            | the same value.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetifWhenUninitialized_Success) {
    float tmp;
    float* mem_ptr = sut.get_if<float>(&tmp);
    const float* const_mem_ptr = sut.get_if<float>(&tmp);
    float* ptr = ara::core::get_if<float>(&sut);
    const float* const_ptr = ara::core::get_if<float>(&sut);

    EXPECT_EQ(mem_ptr, &tmp);
    EXPECT_EQ(const_mem_ptr, &tmp);
    EXPECT_EQ(ptr, nullptr);
    EXPECT_EQ(const_ptr, nullptr);

    tmp = 1.2f;
    sut.emplace<float>(7.8f);
    mem_ptr = sut.get_if<float>(&tmp);
    const_mem_ptr = sut.get_if<float>(&tmp);
    ptr = ara::core::get_if<float>(&sut);
    const_ptr = ara::core::get_if<float>(&sut);

    EXPECT_NE(mem_ptr, &tmp);
    EXPECT_NE(const_mem_ptr, &tmp);
    EXPECT_NE(ptr, nullptr);
    EXPECT_NE(const_ptr, nullptr);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of member and non-member ``get_if()`` methods on a value-initialized Variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_if(T* defaultValue) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::get_if(const T* defaultValue) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(const Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetifInitializedWithCorrectValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222476`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of Variant class (sut) & emplace | A Variant instance has been created &      |
/// |          | 12.1f to float value.                               | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a float type variable (tmp).                 | Two pointers (mem_ptr & const_mem_ptr )have|
/// |          | Create a float pointer (mem_ptr) & assign pointer of| been created which stores the address of   |
/// |          | tmp if float is present in sut. Create another const| tmp if float is present. const_mem_ptr is a|
/// |          | float pointer (const_mem_ptr) and store the value of| const float pointer.                       |
/// |          | tmp if float is present in sut.                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a float pointers (ptr) & store the address of| Two pointers (ptr & const_ptr ) have been  |
/// |          | sut if float is present. Create another const float | created which stores the address of both   |
/// |          | pointer (const_ptr) and store the address of sut if | sut if float is present. const_ptr is a    |
/// |          | float is present.                                   | constant float pointer.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check the values of the pointers (mem_ptr , ptr ,   | The value at the mem_ptr & const_mem_ptr is|
/// |          | const_mem_ptr & const_ptr).                         | equal to &tmp. The value at the ptr &      |
/// |          |                                                     | const_ptr is nullptr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Change the value of tmp to 1.2f. Update the value of| The value at the tmp is now equal to 1.2f. |
/// |          | sut to 7.8f using emplace.                          | The value at the sut is now equal to 7.8f. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Update the value of pointers mem_ptr & const_mem_ptr| The pointers (mem_ptr, ptr, const_ptr &    |
/// |          | with sut if float is present in tmp.                | const_mem_ptr ) are now updated with the   |
/// |          | Update the value of pointers ptr & const_ptr with   | latest value.                              |
/// |          | with sut if float is present in sut.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Check the values of pointers (mem_ptr,ptr, const_ptr| The value at mem_ptr & const_mem_ptr is not|
/// |          | & const_mem_ptr ).                                  | equal to address of tmp. Also, the value at|
/// |          |                                                     | ptr & const_ptr is null pointer.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetifInitializedWithCorrectValue_Success) {
    sut.emplace<float>(12.1f);
    float tmp;
    float* mem_ptr = sut.get_if<float>(&tmp);
    const float* const_mem_ptr = sut.get_if<float>(&tmp);
    float* ptr = ara::core::get_if<float>(&sut);
    const float* const_ptr = ara::core::get_if<float>(&sut);

    EXPECT_EQ(*mem_ptr, 12.1f);
    EXPECT_EQ(*const_mem_ptr, 12.1f);
    EXPECT_EQ(*ptr, 12.1f);
    EXPECT_EQ(*const_ptr, 12.1f);

    // Change active variant member value through the returned pointers, repeat checks
    *mem_ptr = 4.5f;
    const_mem_ptr = sut.get_if<float>(&tmp);
    EXPECT_EQ(*const_mem_ptr, 4.5f);
    *ptr = 4.89f;
    const_ptr = ara::core::get_if<float>(&sut);
    EXPECT_EQ(*const_ptr, 4.89f);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get_if()`` method invoked with incorrect type not present inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_if(T* defaultValue) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::get_if(const T* defaultValue) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::get_if(const Variant<Types...>* f_variant_ptr) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, GetIfAPI_CalledWithIncorrectType_ReturnsNullptr)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based, Fault-Injection and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222476`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of Variant class (sut) & emplace | A Variant instance has been created &      |
/// |          | 12.1f to float value.                               | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a integer type variable (tmp).               | The int value for sut instance is equals to|
/// |          | Check the int value of sut instance using get_if()  | tmp. The int value for sut instance using  |
/// |          | method on tmp. Check the int value of sut using ara | ara core get_if() call, is nullptr.        |
/// |          | core get_if() method.                               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create two const int pointers (const_mem_ptr &      | The boolean value (dtorWasCalled) is true  |
/// |          | const_ptr ). Assign the value of get_if of int type | when the destructor is called.             |
/// |          | for tmp to const_mem_ptr & the value of get_if of   | Both the int pointers are updated.         |
/// |          | int of sut to const_ptr.                            | const_mem_ptr is equals to the address of  |
/// |          | Check for both the values.                          | tmp & const_ptr is a null pointer.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, GetIfAPI_CalledWithIncorrectType_ReturnsNullptr) {
    sut.emplace<float>(12.1f);
    int tmp;
    EXPECT_THAT(sut.get_if<int>(&tmp), Eq(&tmp));
    EXPECT_EQ(ara::core::get_if<int>(&sut), nullptr);

    const int* const_mem_ptr = sut.get_if<int>(&tmp);
    const int* const_ptr = ara::core::get_if<int>(&sut);
    EXPECT_EQ(const_mem_ptr, &tmp);
    EXPECT_EQ(const_ptr, nullptr);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Variant class Destructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_CalledWhenOutOfScope_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant with DtorTest structure &| A Variant instance has been created.       |
/// |          | int (VarInst). Emplace the DTorTest structure in the|                                            |
/// |          | created instance (VarInst).                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | When the Variant object goes out of scope, check for| The boolean value (dtorWasCalled) is true  |
/// |          | the boolean value (dtorWasCalled) is true which     | when the destructor is called.             |
/// |          | confirms that the destructor has been called        |                                            |
/// |          | successfully.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_CalledWhenOutOfScope_Success) {
    DTorTest::dtorWasCalled = false;
    {
        ara::core::Variant<int, DTorTest> VarInst;
        VarInst.emplace<DTorTest>();
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of destructor post an ``Emplace()`` call.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_CalledWhenOutOfScopeAfterEmplace_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance has been created.       |
/// |          | DtorTest structure & int, float and double.         |                                            |
/// |          | Emplace the DTorTest structure in the created       |                                            |
/// |          | instance (ignatz).                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Update the value of dtorWasCalled to false. When the| The boolean value (dtorWasCalled) is true  |
/// |          | Variant object goes out of scope, check for the     | when the destructor is called.             |
/// |          | boolean value (dtorWasCalled) is true which confirms|                                            |
/// |          | that the destructor has been called successfully.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_CalledWhenOutOfScopeAfterEmplace_Success) {
    {
        ara::core::Variant<int, float, DTorTest, double> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy constructor, when passed a variant instance containing a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(const Variant& rhs) noexcept;
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_CopyConstructorWithValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (123) in the VarInst's int type. | int is initialized for VarInst's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A new Variant instance (ignatz) has been   |
/// |          | int & char. Initialize ignatz with VarInst using    | created & initialzied with VarInst using a |
/// |          | copy constructor.                                   | copy constructor.                          |
/// |          | Check whether the integer in ignatz is not a nullptr| The pointer for integer of ignatz is not a |
/// |          | Also check the value of integer for ignatz.         | null pointer and contains value - 123.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_CopyConstructorWithValue_Success) {
    ara::core::Variant<int, char> VarInst;
    VarInst.emplace<int>(123);
    ara::core::Variant<int, char> ignatz(VarInst);
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    EXPECT_THAT(*ignatz.get<int>(), Eq(123));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy constructor when passed an empty variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(const Variant& rhs) noexcept;
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyConstructor_PassedAnInstanceWithoutValue_InvalidIndex)
///   :project: ara-core
///
/// *Test Strategy:* This is a boundary-value and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A new Variant instance (ignatz) has been   |
/// |          | int & char. Initialize ignatz with VarInst using    | created & initialzied with VarInst using a |
/// |          | copy constructor.                                   | copy constructor.                          |
/// |          | Check whether the index of ignatz is invalid index  | ignatz's Index is INVALID_VARIANT_INDEX.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyConstructor_PassedAnInstanceWithoutValue_InvalidIndex) {
    ara::core::Variant<int, char> VarInst;
    ara::core::Variant<int, char> ignatz(VarInst);
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy assignment operator, when the variant instances contain active values of different types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyAssignment_OperandsHaveDifferentActiveTypes_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's Char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (447) in the VarInst's int type. | int is initialized for VarInst's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of VarInst to ignatz.              | The value of VarInst has been asssiged to  |
/// |          | Check whether the integer in ignatz is not a nullptr| ignatz The pointer for integer of ignatz is|
/// |          | Also check the value of integer for ignatz.         | not a null pointer & contains value - 447. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyAssignment_OperandsHaveDifferentActiveTypes_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> VarInst;
        VarInst.emplace<int>(447);
        ignatz = VarInst;
    }
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy assignment operator, when the variant instances contain an active value of the same type.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyAssignment_OperandsHaveSameActiveTypes_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (6) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (447) in the VarInst's int type. | int is initialized for VarInst's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of VarInst to ignatz.              | The value of VarInst has been asssiged to  |
/// |          | Check whether the int in VarInst is not a nullptr.  | ignatz The pointer for integer of VarInst  |
/// |          | Also check the value of integer for VarInst.        | is not a null pointer & contains int - 447.|
/// |          | Check whether the integer in ignatz is not a nullptr| The pointer for integer of ignatz is not a |
/// |          | Also check the value of integer for ignatz.         | null pointer & contains value - 447.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///4
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyAssignment_OperandsHaveSameActiveTypes_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<int>(6);

    ara::core::Variant<int, char> VarInst;
    VarInst.emplace<int>(447);
    ignatz = VarInst;

    ASSERT_THAT(VarInst.get<int>(), Ne(nullptr));
    ASSERT_THAT(*VarInst.get<int>(), Eq(447));
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy assignment operator, when the ``rhs`` operand is an empty variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyAssignment_RhsOperandIsEmpty_InvalidIndexSet)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class, boundary-value and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of VarInst to ignatz.              | The value of VarInst has been asssiged to  |
/// |          | Check for the index of ignatz.                      | ignatz. The Index is INVALID_VARIANT_INDEX.|
/// |          | Also check the char's value for ignatz.             | Char's value in ignatz is a null pointer.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyAssignment_RhsOperandIsEmpty_InvalidIndexSet) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> VarInst;
        ignatz = VarInst;
    }
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy assignment operator when assigned to itself.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyAssignment_SelfAssignment_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class, boundary-value and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign the value of ignatz to itself.               | The value of ignatz has been asssiged to   |
/// |          | Check for the index of ignatz.                      | itself. The Index is equal to 1.           |
/// |          | Check the char's value for ignatz.                  | ignatz's Char's value is not a null pointer|
/// |          |                                                     | and is equal to 'c'.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyAssignment_SelfAssignment_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    ignatz = ignatz;
    ASSERT_THAT(ignatz.index(), Eq(1));
    ASSERT_THAT(ignatz.get<char>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<char>(), Eq('c'));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy assignment operator when both operands are uninitialized variants.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, CopyAssignment_BothOperandsAreUninitialized_NoEffect)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign the value of VarInst to ignatz.              | The value of ignatz has been asssiged to   |
/// |          | Check for the index of ignatz.                      | VarInst.The Index is INVALID_VARIANT_INDEX.|
/// |          | Check the char's value for ignatz.                  | ignatz's Char's value is a null pointer.   |
/// |          | Check for the index of VarInst.                     | VarInst's Index is INVALID_VARIANT_INDEX.  |
/// |          | Check the char's value for VarInst.                 | VarInst's Char's value is a null pointer.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, CopyAssignment_BothOperandsAreUninitialized_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ara::core::Variant<int, char> VarInst;
    ignatz = VarInst;

    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
    ASSERT_THAT(VarInst.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(VarInst.get<char>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move constructor, by passing a variant instance holding a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(Variant&& rhs) noexcept;
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_MoveConstructorWithValue_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (123) in the VarInst's int type. | Int is initialized for VarInst's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Use std::move with VarInst to initialize ignatz.    | ignatz is initialized with VarInst using   |
/// |          |                                                     | std::move.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the index of VarInst.                     | The Index is equal to INVALID_VARIANT_INDEX|
/// |          | Check the int's value for ignatz.                   | ignatz's Int's value is not a null pointer |
/// |          |                                                     | and is equal to 123.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_MoveConstructorWithValue_Success) {
    ara::core::Variant<int, char> VarInst;
    VarInst.emplace<int>(123);
    ara::core::Variant<int, char> ignatz(std::move(VarInst));
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    EXPECT_THAT(*ignatz.get<int>(), Eq(123));
    EXPECT_THAT(VarInst.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move constructor, when an empty instance is passed as argument.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(Variant&& rhs) noexcept;
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveConstructor_EmptyInstancePassed_InvalidIndexSet)
///   :project: ara-core
///
/// *Test Strategy:* This is a boundary-value and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Use std::move with VarInst to initialize ignatz.    | ignatz is initialized with VarInst using   |
/// |          |                                                     | std::move.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the index of ignatz.                      | The Index is equal to INVALID_VARIANT_INDEX|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveConstructor_EmptyInstancePassed_InvalidIndexSet) {
    ara::core::Variant<int, char> VarInst;
    ara::core::Variant<int, char> ignatz(std::move(VarInst));
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move assignment operator, when both variant instances have different active value types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveAssignment_OperandsHaveDifferentActiveTypes_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (447) in the VarInst's int type. | Int is initialized for VarInst's instance. |
/// |          | Use std::move with assignement operator with VarInst| ignatz is initialized with VarInst using   |
/// |          | to initialize ignatz.                               | assignment operator and std::move.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the int's value for ignatz.                   | ignatz's Int's value is not a null pointer |
/// |          |                                                     | and is equal to 447.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveAssignment_OperandsHaveDifferentActiveTypes_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> VarInst;
        VarInst.emplace<int>(447);
        ignatz = std::move(VarInst);
    }
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move assignment operator, when both variant instances have the same active value types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveAssignment_OperandsHaveSameActiveTypes_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (6) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (447) in the VarInst's int type. | Int is initialized for VarInst's instance. |
/// |          | Use std::move with assignement operator with VarInst| ignatz is initialized with VarInst using   |
/// |          | to initialize ignatz.                               | assignment operator and std::move.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the int's value for ignatz.                   | ignatz's Int's value is not a null pointer |
/// |          |                                                     | and is equal to 447.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveAssignment_OperandsHaveSameActiveTypes_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<int>(6);

    ara::core::Variant<int, char> VarInst;
    VarInst.emplace<int>(447);
    ignatz = std::move(VarInst);

    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move assignment operator, when the ``rhs`` operand is an empty variant instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveAssignment_RhsOperandIsEmpty_InvalidIndexSet)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class, boundary-value and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Use std::move with assignment operator with VarInst | ignatz is initialized with VarInst using   |
/// |          | to initialize ignatz.                               | assignment operator and std::move.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the int's value for ignatz.                   | ignatz's Int's value is a null pointer and |
/// |          |                                                     | the Index is equal to INVALID_VARIANT_INDEX|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveAssignment_RhsOperandIsEmpty_InvalidIndexSet) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> VarInst;
        ignatz = std::move(VarInst);
    }
    ASSERT_THAT(ignatz.get<int>(), Eq(nullptr));
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move assignment operator when assigned to itself.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveAssignment_SelfAssignment_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class, boundary-value and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value ('c') in the ignatz's char type. | Char is initialized for ignatz's instance. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std::move with assignment operator with ignatz  | ignatz is initialized with itself using    |
/// |          | to initialize itself.                               | assignment operator and std::move.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the Index of ignatz. Also Check the int's | ignatz's Index is 1 and its Char value is  |
/// |          | value for ignatz.                                   | not a null pointer, its value is 'c'.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveAssignment_SelfAssignment_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    ignatz = std::move(ignatz);
    ASSERT_THAT(ignatz.index(), Eq(1));
    ASSERT_THAT(ignatz.get<char>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<char>(), Eq('c'));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move assignment operator when both operands are uninitialized variants.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, MoveAssignment_BothOperandsAreUninitialized_NoEffect)
///   :project: ara-core
///
/// *Test Strategy:* This is an equivalence-class and Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use std::move with assignment operator with VarInst | ignatz is initialized with VarInst using   |
/// |          | to initialize ignatz.                               | assignment operator and std::move.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the Index of ignatz. Also Check the Char's| ignatz's Index is INVALID_VARIANT_INDEX and|
/// |          | value for ignatz.                                   | it's Char value is a null pointer.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check for the Index of VarInst. Also Check the Char | VarInst's Index is INVALID_VARIANT_INDEX & |
/// |          | value for VarInst.                                  | it's Char value is a null pointer.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, MoveAssignment_BothOperandsAreUninitialized_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ara::core::Variant<int, char> VarInst;
    ignatz = std::move(VarInst);

    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
    ASSERT_THAT(VarInst.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(VarInst.get<char>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of destructor after the invocation of copy constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_InvokedAfterCopyConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance has been created.       |
/// |          | DtorTest structure & int.                           |                                            |
/// |          | Emplace the DTorTest structure in the created       |                                            |
/// |          | instance (ignatz).                                  |                                            |
/// |          | Set the dtorWasCalled value from struct to false.   | dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | DtorTest structure & int.                           | initialized.                               |
/// |          | Emplace the int and DTorTest structure in the       |                                            |
/// |          | created instance (ignatz) using copy constructor.   |                                            |
/// |          | Check the dtorWasCalled value.                      | dtorWasCalled is equal to false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | When the VarInst goes out of scope, check for the   | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled) is true which confirms| when the destructor is called.             |
/// |          | that the destructor for VarInst has been called.    |                                            |
/// |          | Again set the boolean value(dtorWasCalled) to false.| dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | When the ignatz goes out of scope, check for the    | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled).                      | when the destructor is called successfully.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_InvokedAfterCopyConstruction_Success) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> VarInst(ignatz);
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of destructor after the invocation of copy assignment operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_InvokedAfterCopyAssignment_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance has been created.       |
/// |          | DtorTest structure & int.                           |                                            |
/// |          | Emplace the DTorTest structure in the created       |                                            |
/// |          | instance (ignatz).                                  |                                            |
/// |          | Set the dtorWasCalled value from struct to false.   | dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | DtorTest structure & int.                           | Initialized using copy assignment operator.|
/// |          | Emplace the int value (123) in VarInst.             |                                            |
/// |          | Assign ignatz to VarInst using copy assignment      |                                            |
/// |          | operator (=). Check the dtorWasCalled value.        | dtorWasCalled is equal to false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | When the VarInst goes out of scope, check for the   | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled) is true which confirms| when the destructor is called.             |
/// |          | that the destructor for VarInst has been called.    |                                            |
/// |          | Again set the boolean value(dtorWasCalled) to false.| dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | When the ignatz goes out of scope, check for the    | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled).                      | when the destructor is called successfully.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_InvokedAfterCopyAssignment_Success) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> VarInst;
            VarInst.emplace<int>(123);
            VarInst = ignatz;
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of destructor after the invocation of move constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_InvokedAfterMoveConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance has been created.       |
/// |          | DtorTest structure & int.                           |                                            |
/// |          | Emplace the DTorTest structure in the created       |                                            |
/// |          | instance (ignatz).                                  |                                            |
/// |          | Set the dtorWasCalled value from struct to false.   | dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | DtorTest structure & int.                           | Initialized using std::move constructor.   |
/// |          | Initialize VarInst with ignatz using std::move      |                                            |
/// |          | constructor. Check the dtorWasCalled value.         | dtorWasCalled is equal to false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | When the VarInst goes out of scope, check for the   | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled) is true which confirms| when the destructor is called.             |
/// |          | that the destructor for VarInst has been called.    |                                            |
/// |          | Again set the boolean value(dtorWasCalled) to false.| dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | When the ignatz goes out of scope, check for the    | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled).                      | when the destructor is called successfully.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_InvokedAfterMoveConstruction_Success) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> VarInst(std::move(ignatz));
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of destructor after the invocation of move assignment operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Destructor_InvokedAfterMoveAssignment_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a structure (DTorTest). Create a static bool | A structure is created. A boolean variable |
/// |          | variable (dtorWasCalled) and set it to false by     | is created and initialized to false.       |
/// |          | default.                                            |                                            |
/// |          | In the destructor of the struct, reset the          |                                            |
/// |          | dtorWasCalled value to true.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (ignatz) with   | A Variant instance has been created.       |
/// |          | DtorTest structure & int.                           |                                            |
/// |          | Emplace the DTorTest structure in the created       |                                            |
/// |          | instance (ignatz).                                  |                                            |
/// |          | Set the dtorWasCalled value from struct to false.   | dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | DtorTest structure & int.                           | Initialized using copy assignment operator.|
/// |          | Emplace the int value (123) in VarInst.             |                                            |
/// |          | Inizialize VarInst with ignatz using std::move using|                                            |
/// |          | copy assignment operator (=).                       |                                            |
/// |          | Check the dtorWasCalled value.                      | dtorWasCalled is equal to false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | When the VarInst goes out of scope, check for the   | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled) is true which confirms| when the destructor is called.             |
/// |          | that the destructor for VarInst has been called.    |                                            |
/// |          | Again set the boolean value(dtorWasCalled) to false.| dtorWasCalled is set to false.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | When the ignatz goes out of scope, check for the    | The boolean value (dtorWasCalled) is true  |
/// |          | boolean value (dtorWasCalled).                      | when the destructor is called successfully.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Destructor_InvokedAfterMoveAssignment_Success) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> VarInst;
            VarInst.emplace<int>(123);
            VarInst = std::move(ignatz);
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of converting assignment operator on an empty Variant, when assigned a value of a type contained inside.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(T&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, ConvertingAssignment_ValueOfTypeContainedInside_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and its|
/// |          | int & float.                                        | current index is INVALID_VARIANT_INDEX     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign 123 directly using assignment operator (=) to| VarInst's active index is now 0 since an   |
/// |          | VarInst. Check the index and contained value post   | integer was assigned & the assigned value  |
/// |          | assignment.                                         | is returned when get() is called.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, ConvertingAssignment_ValueOfTypeContainedInside_Success) {
    // Arrange
    ara::core::Variant<int, float> VarInst;
    EXPECT_THAT(VarInst.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    // Act
    VarInst = 123;
    // Assert
    EXPECT_THAT(VarInst.index(), Eq(0));
    EXPECT_THAT(*VarInst.get<int>(), Eq(123));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of converting assignment operator when successively assigned values of different types contained inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(T&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, ConvertingAssignment_ConsecutiveTypeValuesAssigned_ActiveIndexAndValuesChange)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and its|
/// |          | int & float.                                        | current index is INVALID_VARIANT_INDEX     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign 123 directly using assignment operator (=) to| VarInst's active index is now 0 since an   |
/// |          | VarInst. Check the index and contained value post   | integer was assigned & the assigned int    |
/// |          | assignment.                                         | value is returned when get() is called.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign 123.01 (float) again using the assignment    | VarInst's active index is now 1 since a    |
/// |          | operator. Check the index and contained value post  | float was assigned & the assigned float    |
/// |          | assignment.                                         | value is returned when get() is called.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, ConvertingAssignment_ConsecutiveTypeValuesAssigned_ActiveIndexAndValuesChange) {
    ara::core::Variant<int, float> VarInst;
    EXPECT_THAT(VarInst.index(), Eq(ara::core::INVALID_VARIANT_INDEX));

    // First Assignment, active type is now int
    VarInst = 123;
    EXPECT_THAT(VarInst.index(), Eq(0));
    EXPECT_THAT(*VarInst.get<int>(), Eq(123));

    // Second Assignment, active type is now float
    VarInst = 123.01f;
    EXPECT_THAT(VarInst.index(), Eq(1));
    EXPECT_THAT(*VarInst.get<float>(), Eq(123.01f));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``holds_alternative()`` method for a type contained inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::holds_alternative(const Variant<Types...>& f_variant) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_HoldsAlternativeForCorrectType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222476`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | float & int. Assign 123 (Int value) directly using  | holds the assigned value.                  |
/// |          | assignment operator (=) to VarInst.                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if variant's instance holds the assigned int  | The variant instance holds the value type  |
/// |          | type using the holds_alternative() method.          | integer, API returns true.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_HoldsAlternativeForCorrectType_Success) {
    ara::core::Variant<int, float> VarInst;
    VarInst = 123;
    EXPECT_THAT(ara::core::holds_alternative<int>(VarInst), Eq(true));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``holds_alternative()`` method for a type not contained inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::holds_alternative(const Variant<Types...>& f_variant) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_HoldsAlternativeForIncorrectType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222476`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created and    |
/// |          | float & int. Assign 123 (Int value) directly using  | holds the assigned value.                  |
/// |          | assignment operator (=) to VarInst.                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if variant's instance holds a floating point  | The variant instance holds the value type  |
/// |          | type using the holds_alternative() method.          | integer, API returns false.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_HoldsAlternativeForIncorrectType_Success) {
    ara::core::Variant<int, float> VarInst;
    VarInst = 123;
    EXPECT_THAT(ara::core::holds_alternative<float>(VarInst), Eq(false));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``emplace_at_index()`` and ``get_at_index()`` methods for types contained inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::emplace_at_index(CTorArguments&&... args) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::get_at_index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_SameTypeVariantAndEmplaceWithIndex_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created with   |
/// |          | int, float & int.                                   | the emplaced integer value at the provided |
/// |          | Assign 123 (Int value) at index 2 using predefined  | index.                                     |
/// |          | method emplace_at_index() on VarInst.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if variant's instance holds the same value    | The variant's instance holds the same value|
/// |          | using the get_at_index method for 2nd Index.        | at 2nd Index.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_SameTypeVariantAndEmplaceWithIndex_Success) {
    ara::core::Variant<int, float, int> VarInst;
    VarInst.emplace_at_index<2>(123);
    EXPECT_THAT(*VarInst.get_at_index<2>(), Eq(123));

    VarInst.emplace_at_index<1>(1.23f);
    EXPECT_THAT(VarInst.index(), Eq(1));
    EXPECT_THAT(*VarInst.get_at_index<1>(), Eq(1.23f));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get_at_index()`` for an invalid index.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_at_index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_GetInvalidIndex_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int, float & int.                                   |                                            |
/// |          | Assign 123 (Int value) at index 2 using predefined  |                                            |
/// |          | method emplace_at_index() on VarInst.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |          | Check if variant's instance holds any value using   | The API returns a null pointer since the   |
/// |          | the get_at_index() method at index 1.               | current active index is 2.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_GetInvalidIndex_Success) {
    ara::core::Variant<int, float, int> VarInst;

    VarInst.emplace_at_index<2>(123);
    EXPECT_THAT(VarInst.get_at_index<1>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get_at_index()`` on a const Variant instance, for a valid index.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_at_index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstGetValidIndex_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int, float & int.                                   |                                            |
/// |          | Create an constant pointer for ara core Variant     | Another Variant instance (ignatz) has been |
/// |          | instance (ignatz) with int, float & int.            | created.                                   |
/// |          | Assign the reference of VarInst to ignatz.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign 4123 (Int value) at index 2 using predefined |                                            |
/// |          | method emplace_at_index() on VarInst.               |                                            |
/// |          | Check if variant's instance (ignatz) holds the same | The variant's instance holds the same value|
/// |          | value using the get_at_index method for 2nd Index.  | (4123) at 2nd Index & returned by the API. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
TEST_F(VariantTest, Variant_ConstGetValidIndex_Success) {
    ara::core::Variant<int, float, int> VarInst;
    const ara::core::Variant<int, float, int>* ignatz = &VarInst;

    VarInst.emplace_at_index<2>(4123);
    EXPECT_THAT(*ignatz->get_at_index<2>(), Eq(4123));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``get_at_index()`` on a const Variant instance, for an invalid index.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::get_at_index() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConstGetInvalidIndex_Fails)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222475`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int, float & int.                                   |                                            |
/// |          | Assign 4123 (Int value) at index 2 using predefined | The created Variant instance (ignatz) holds|
/// |          | method emplace_at_index() on VarInst.               | the integer value 4123, as assigned.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a new const Variant instance ignatz and copy |                                            |
/// |          | assign VarInst to ignatz.                           | get_at_index method returns a nullptr since|
/// |          | Check if variant's instance (ignatz) holds the same | the value is expected to be at index 2 but |
/// |          | value using the get_at_index method for 1st Index.  | we retrieved the value at invalid index 1. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
TEST_F(VariantTest, Variant_ConstGetInvalidIndex_Fails) {
    ara::core::Variant<int, float, int> VarInst;
    VarInst.emplace_at_index<2>(123);
    const ara::core::Variant<int, float, int> ignatz = VarInst;

    EXPECT_THAT(ignatz.get_at_index<1>(), Eq(nullptr));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the in-place construction of a Variant member using ``in_place_index_t`` tag.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(const in_place_index_t<N>& index, CTorArguments&&... args) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Constructor_InPlaceIndexArgument_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int, float & int.                                   |                                            |
/// |          | Assign the some value(445) at index 0 using ara core| VarInst is initialized with int (445) at   |
/// |          | in_place_index_t().                                 | index.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the index of VarInst.                     | The active Index of the variant is equal to|
/// |          | Check for the value of int at index 0 using method -| 0 and the value at index 0 is 445.         |
/// |          | get_at_index.                                       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Constructor_InPlaceIndexArgument_Success) {
    ara::core::Variant<int, float, int> VarInst(ara::core::in_place_index_t<0>(), 445);

    ASSERT_THAT(VarInst.index(), Eq(0));
    EXPECT_THAT(*VarInst.get_at_index<0>(), Eq(445));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the in-place construction of a Variant member using ``in_place_type_t`` tag.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: Variant(const in_place_type_t<T>& type, CTorArguments&&... args) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Constructor_InPlaceTypeArgument_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int, float & double.                                |                                            |
/// |          | Assign the some value (90.12) for type double using | VarInst is initialized with int (445) at   |
/// |          | ara core in_place_type_t().                         | index.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the index of VarInst.                     | The active Index of the variant is equal to|
/// |          | Check for the value of double at index 2 using      | 2 and the value at index 2 is 90.12.       |
/// |          | get_at_index().                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Constructor_InPlaceTypeArgument_Success) {
    ara::core::Variant<int, float, double> VarInst(ara::core::in_place_type_t<double>(), 90.12);

    ASSERT_THAT(VarInst.index(), Eq(2));
    EXPECT_THAT(*VarInst.get_at_index<2>(), Eq(90.12));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the non-active, non-POD type member is not invoked when the Variant is destroyed.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, DestructorOfNonActiveNonPODMember_NotInvokedUponDestruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls from DoubleDelete class to 0.  | dtorCalls is updated to 0.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int & class DoubleDelete.                           |                                            |
/// |          | Assign the some value (90) for type integer using   | VarInst is initialized with int (445) at   |
/// |          | ara core in_place_type_t().                         | index.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of dtorCalls when the VarInst   | The Index of variant's instance is equal to|
/// |          | goes out of scope.                                  | 2 and the value at index 2 is 90.12.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, DestructorOfNonActiveNonPODMember_NotInvokedUponDestruction_Success) {
    DoubleDelete::dtorCalls = 0;
    { ara::core::Variant<int, DoubleDelete> VarInst(ara::core::in_place_type_t<int>(), 90); }

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(0));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked when the Variant is destroyed.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, DestructorOfActiveNonPODMember_InvokedUponDestruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int & class DoubleDelete.                           |                                            |
/// |          | Emplace DoubleDelete in the VarInst using emplace() |                                            |
/// |          | method.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls.       | The value of ctorCalls & dtorCalls should  |
/// |          | the VarInst goes out of scope.                      | be equal to 1.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, DestructorOfActiveNonPODMember_InvokedUponDestruction_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> VarInst;
        VarInst.emplace<DoubleDelete>();
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon its ``in_place_type`` emplacement inside the Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(const in_place_type_t<T>& type, CTorArguments&&... args) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtor_InvokedAfterInPlaceTypeConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int & class DoubleDelete. Initialize it with a      |                                            |
/// |          | DoubleDelete default value using in_place_type_t.   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls & dtorCalls should  |
/// |          | the VarInst goes out of scope.                      | be equal to 1.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtor_InvokedAfterInPlaceTypeConstruction_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    { ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()}; }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon copy-construction from another Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtor_InvokedAfterCopyConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | The copy initialized Variant instance has  |
/// |          | int & class DoubleDelete. Initialize it with        | been created successfully.                 |
/// |          | DoubleDelete using in_place_type_t.                 |                                            |
/// |          | Create an ara core Variant instance (sut) with int &|                                            |
/// |          | DoubleDelete class, copy initialize it with VarInst |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls must be 1 and the   |
/// |          | both Variant instances go out of scope.             | value of dtorCalls should be equal to 2.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtor_InvokedAfterCopyConstruction_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut{VarInst};
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(2));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon copy-assignment from another Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtor_InvokedAfterCopyAssignment_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created &      |
/// |          | int & class DoubleDelete.Initialize it with         | initialized.                               |
/// |          | DoubleDelete using in_place_type_t.                 |                                            |
/// |          | Create an ara core Variant instance (sut) with int &|                                            |
/// |          | DoubleDelete class. Initialize it with DoubleDelete |                                            |
/// |          | using in_place_type_t.                              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls must be 2 and the   |
/// |          | both Variant instances go out of scope.             | value of dtorCalls should be equal to 3.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtor_InvokedAfterCopyAssignment_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut{ara::core::in_place_type_t<DoubleDelete>()};
        sut = VarInst;
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(2));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(3));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon move-construction from another Variant.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: Variant(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtor_InvokedAfterMoveConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance has been created.       |
/// |          | int & class DoubleDelete.Initialize it with         |                                            |
/// |          | DoubleDelete using in_place_type_t.                 |                                            |
/// |          | Create an ara core Variant instance (sut) with int &|                                            |
/// |          | DoubleDelete class. Initialize it with VarInst using|                                            |
/// |          | std::move.                                          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls and dtorCalls should|
/// |          | both Variant instances go out of scope.             | BOTH be equal to 1.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtor_InvokedAfterMoveConstruction_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut{std::move(VarInst)};
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon move-assignment from another Variant (one operand is value-initialized).
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtorCalledAfterMoveAssign_OneOperandValueInitialized_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (sut) with int  | A Variant instance has been created.       |
/// |          | & class DoubleDelete.                               |                                            |
/// |          | Create an ara core Variant instance (VarInst) with  |                                            |
/// |          | int & DoubleDelete class. Initialize it with        |                                            |
/// |          | DoubleDelete using in_place_type_t method.          |                                            |
/// |          | Assign VarInst to sut using std::move.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls and dtorCalls should|
/// |          | both Variant instances go out of scope.             | BOTH be equal to 1.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtorCalledAfterMoveAssign_OneOperandValueInitialized_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> sut;
        ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()};
        sut = std::move(VarInst);
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon move-assignment from another Variant (both operands are value-initialized).
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtorCalledAfterMoveAssign_BothOperandsValueInitialized_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (sut) with int  | Two Variant instances has been created &   |
/// |          | & class DoubleDelete.Initialize it with DoubleDelete| Initialized.                               |
/// |          | using in_place_type_t method.                       |                                            |
/// |          | Create an ara core Variant instance (VarInst) with  |                                            |
/// |          | int & DoubleDelete class. Initialize it with        |                                            |
/// |          | DoubleDelete using in_place_type_t method.          |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign VarInst to sut instance using std::move.     | sut has been updated with VarInst's value. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of ctorCalls & dtorCalls after  | The value of ctorCalls and dtorCalls should|
/// |          | both Variant instances go out of scope.             | BOTH be equal to 2.                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtorCalledAfterMoveAssign_BothOperandsValueInitialized_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> sut{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> VarInst{ara::core::in_place_type_t<DoubleDelete>()};
        sut = std::move(VarInst);
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(2));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(2));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon move-assignment from another Variant with different active types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtorInvoked_MoveVariantIntoVariantWithDifferentType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create ara core Variant instances (sut1 & sut2) with| Two Variant instances has been created &   |
/// |          | DoubleDelete & ComplexClass classes.                | Initialized.                               |
/// |          | Initialize sut1 with DoubleDelete using emplace.    |                                            |
/// |          | Initialize sut2 with ComplexClass with 12 & 12.12f  |                                            |
/// |          | as int and float values using emplace.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign sut2 to sut1 instance using std::move.       | sut1 has been updated with sut2's value.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check for the value of dtorCalls.                   | The value of dtorCalls is equal to 1.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtorInvoked_MoveVariantIntoVariantWithDifferentType_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    ara::core::Variant<DoubleDelete, ComplexClass> sut1, sut2;
    sut1.emplace<DoubleDelete>();
    sut2.emplace<ComplexClass>(12, 12.12f);

    sut1 = std::move(sut2);

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor of the active, non-POD type member is invoked upon copy-assignment from another Variant with different active types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, NonPODDtorInvoked_CopyVariantIntoVariantWithDifferentType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Update the dtorCalls & ctorCalls from DoubleDelete  | ctorCalls & dtorCalls are updated to 0.    |
/// |          | class to 0.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create ara core Variant instances (sut1 & sut2) with| Two Variant instances has been created &   |
/// |          | DoubleDelete & ComplexClass classes.                | Initialized.                               |
/// |          | Initialize sut1 with DoubleDelete using emplace.    |                                            |
/// |          | Initialize sut2 with ComplexClass with 12 & 12.12f  |                                            |
/// |          | as int and float values using emplace.              |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Copy assign sut2 into the sut1 instance.            | sut1 has been updated with sut2's value.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check for the value of dtorCalls.                   | The value of dtorCalls is equals to 1.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, NonPODDtorInvoked_CopyVariantIntoVariantWithDifferentType_Success) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    ara::core::Variant<DoubleDelete, ComplexClass> sut1, sut2;
    sut1.emplace<DoubleDelete>();
    sut2.emplace<ComplexClass>(12, 12.12f);

    sut1 = sut2;

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the converting assignment operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(T&& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_ConvertingAssignmentTrivial_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222474`, and a regression-test for AZB #9234.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two structure u16type1 & u16type2. u16type1  | Two structures are created and members are |
/// |          | will have two std string members (one & two).       | initialized.                               |
/// |          | u16type2 will have one std string member (three).   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create ara core Variant instances (v1 & v2) with    | Two Variant instances has been created &   |
/// |          | u16type1 & u16type2.                                | Initialized.                               |
/// |          | Check the index of v1 & v2.                         | Index of v1 & v2 is INVALID_VARIANT_INDEX. |
/// |          | Create an object of u16type2 (id). Update member    | An u16type2 object is created (id) & it's  |
/// |          | three with string "Hello". Assign id to v1.         | value is updated to "Hello".               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a u16type2 variable (result) and store the   | An u16type2 type variable is created(result|
/// |          | value of v1's u16type2 in it. Check for the index of| ). Index of v1 is equals to 1 & result's   |
/// |          | v1 & the value of result's three.                   | three value is equal to "Hello".           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Use std::move to update the id's data to v2. Then   | Index of v2 is equals to 0 & result's      |
/// |          | store the value of v2's u16type2 type in it. Check  | three value is equal to "Hello".           |
/// |          | for the index of v2 & the value of result's three.  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_ConvertingAssignmentTrivial_Success) {
    struct u16type1 {
        std::string one;
        std::string two;
    };

    struct u16type2 {
        std::string three;
        /* old implementation of the converting ctor needed
         * a user defined dtor for structs with trivial types.
         */
        // ~u16typeid2() {}
    };

    ara::core::Variant<u16type1, u16type2> v1;
    ara::core::Variant<u16type2, u16type1> v2;

    ASSERT_THAT(v1.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(v2.index(), Eq(ara::core::INVALID_VARIANT_INDEX));

    u16type2 id;
    id.three = "Hello!";

    v1 = id;
    u16type2 result = *v1.get<u16type2>();
    EXPECT_EQ(result.three, "Hello!");
    EXPECT_EQ(v1.index(), 1);

    v2 = std::move(id);
    result = *v2.get<u16type2>();
    EXPECT_EQ(result.three, "Hello!");
    EXPECT_EQ(v2.index(), 0);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``ara::core::swap()`` API overload for different permutations of operands.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: swap(Variant<Ts...>& lhs, Variant<Ts...>& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST_F(VariantTest, Variant_SwapOverload_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface, equivalence-class and Requirements-based test for :need:`SWS_CORE_01696`.
///
/// .. list-table:: Swap Overload Equivalence Classes
///    :widths: auto
///    :header-rows: 1
///
///    * - Equivalence Partition
///      - Impact on Value
///      - Impact on Index
///    * - Both Operands are empty
///      - None
///      - None, both are ``INVALID_VARIANT_INDEX``
///    * - Both Operands have values with the same active type
///      - Values are swapped
///      - Indices **remain the same**
///    * - Both Operands have values with different active types
///      - Values are swapped
///      - Indices are **also swapped**
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two ara core Variant instances (v1 & v2) with| A Variant instance (ignatz) has been       |
/// |          | int & int.                                          | created with int and char.                 |
/// |          | Initialize both the instances with an int value (1  | Both the ignatz's instances are initialized|
/// |          | & 2 respectively).                                  | with some value.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use ara::core::swap() method to swap both v1 & v2.  | The values from both instances are swapped.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the 0th Index for both the instances (v1 & v2)| The int values for both the instances are  |
/// |          |                                                     | now swapped.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(VariantTest, Variant_SwapOverload_Success) {
    // Both operands are empty
    ara::core::Variant<int, float> v1, v2;
    ASSERT_THAT(v1.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(v2.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ara::core::swap(v1, v2);
    ASSERT_THAT(v1.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(v2.index(), Eq(ara::core::INVALID_VARIANT_INDEX));

    // Both operands hold values of the same active type
    // Indices remain same after swap(), only values are exchanged
    ara::core::Variant<int, std::string> v3{11}, v4{100};
    ASSERT_THAT(v3.index(), Eq(0));
    EXPECT_EQ(*v3.get_at_index<0>(), 11);
    ASSERT_THAT(v4.index(), Eq(0));
    EXPECT_EQ(*v4.get_at_index<0>(), 100);

    ara::core::swap(v3, v4);
    ASSERT_THAT(v3.index(), Eq(0));
    EXPECT_EQ(*v3.get_at_index<0>(), 100);
    ASSERT_THAT(v4.index(), Eq(0));
    EXPECT_EQ(*v4.get_at_index<0>(), 11);

    // Operands hold values of different active types
    // Both Indices and Values are exchanged after swap()
    std::string test_str = "Hello!";
    ara::core::Variant<int, std::string> v5{212}, v6{test_str};
    ASSERT_THAT(v5.index(), Eq(0));
    EXPECT_EQ(*v5.get_at_index<0>(), 212);
    ASSERT_THAT(v6.index(), Eq(1));
    EXPECT_EQ(*v6.get_at_index<1>(), test_str);

    ara::core::swap(v5, v6);
    ASSERT_THAT(v5.index(), Eq(1));
    EXPECT_EQ(*v5.get_at_index<1>(), test_str);
    ASSERT_THAT(v6.index(), Eq(0));
    EXPECT_EQ(*v6.get_at_index<0>(), 212);
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the destructor when the index value of the Variant is intentionally corrupted.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::~Variant() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST(Variant, Destructor_WrongIndexIntentionallySet_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// |          | Update the value of ignatz's m_type_index to 2.     | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if the ara core Abort is called when the      | Abort is called when VarInst is destroyed  |
/// |          | lambda function is called.                          | since the active index was 1 and not 2.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Variant, Destructor_WrongIndexIntentionallySet_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_dtor = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;
    };

    ASSERT_EXIT(failing_dtor(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::Variant<T>\\]\\[FATAL\\] Destructor - Could not be invoked on the current active type");
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the move-constructor when the index value of the Variant is intentionally corrupted.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::Variant(Variant&& f_rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST(Variant, MoveCtor_WrongIndexIntentionallySet_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// |          | Update the value of ignatz's m_type_index to 2.     | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created & ignatz is assigned to it.        |
/// |          | Assign the value of ignatz to VarInst using std move|                                            |
/// |          | and assignment operator.                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the ara core Abort is called when the      | Abort is called since the assignment tries |
/// |          | lambda function is called.                          | to put an integer (index 1, active type)   |
/// |          |                                                     | into a char (index 2, corrupted)           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Variant, MoveCtor_WrongIndexIntentionallySet_Aborts ) {
    signal(SIGABRT, &abort_handler);

    auto failing_move = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> VarInst = std::move(ignatz);
    };

    ASSERT_EXIT(failing_move(), testing::KilledBySignal(SIGABRT),
        "\\[core-types\\]\\[internal::Variant<T>\\]\\[FATAL\\] moveConstructor\\(\\) - Construction would exceed the bounds of the Variant instance size");
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of move-assignment operator when the index value of the Variant is intentionally corrupted.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(Variant&& f_rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST(Variant, MoveAssignment_WrongIndexIntentionallySet_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// |          | Update the value of ignatz's m_type_index to 2.     | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created & ignatz is assigned to it.        |
/// |          | Emplace some value (1) in the VarInst's int type.   | Int is initialized for ignatz's instance.  |
/// |          | Update the value of VarInst's m_type_index to 2.    | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of ignatz to VarInst using         | Trying to update the value of VarInst with |
/// |          | std::move and assignment operator.                  | ignatz.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the ara core Abort is called when the      | Abort is called since the assignment tries |
/// |          | lambda function is called.                          | to put an integer (index 1, active type)   |
/// |          |                                                     | into a char (index 2, corrupted)           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Variant, MoveAssignment_WrongIndexIntentionallySet_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_move_assign = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> VarInst;
        VarInst.emplace<int>(1);
        VarInst.m_type_index = 2;
        VarInst = std::move(ignatz);
    };

    ASSERT_EXIT(failing_move_assign(), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[internal::Variant<T>\\]\\[FATAL\\] move\\(\\) - Assignment would exceed the bounds of the Variant instance size");
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the copy-constructor when the index value of the Variant is intentionally corrupted.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::Variant(const Variant& f_rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST(Variant, CopyCtor_WrongIndexIntentionallySet_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// |          | Update the value of ignatz's m_type_index to 2.     | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char. Asssign ignatz value to VarInst.        | created & ignatz is assigned to it.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the ara core Abort is called when the      | Abort is called since the assignment tries |
/// |          | lambda function is called.                          | to put an integer (index 1, active type)   |
/// |          |                                                     | into a char (index 2, corrupted)           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Variant, CopyCtor_WrongIndexIntentionallySet_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_copy = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> VarInst = ignatz;
    };

    ASSERT_EXIT(failing_copy(), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[internal::Variant<T>\\]\\[FATAL\\] copyConstructor\\(\\) - Construction would exceed the bounds of the Variant instance size");
}

/// @page VariantUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of copy-assignment operator when the index value of the Variant is intentionally corrupted.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Variant::operator=(const Variant& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_variant_ut::TEST(Variant, CopyAssignment_WrongIndexIntentionallySet_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a fault-injection test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Variant instance (ignatz) with   | A Variant instance (ignatz) has been       |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the ignatz's int type.    | Int is initialized for ignatz's instance.  |
/// |          | Update the value of ignatz's m_type_index to 2.     | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an ara core Variant instance (VarInst) with  | A Variant instance (VarInst) has been      |
/// |          | int & char.                                         | created with int and char.                 |
/// |          | Emplace some value (1) in the VarInst's int type.   | Int is initialized for VarInst's instance. |
/// |          | Update the value of VarInst's m_type_index to 2.    | m_type_index is updated to 2.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of VarInst to ignatz. Check if the | Abort is called since the assignment tries |
/// |          | Abort() API is called when the lambda function is   | to put an integer (index 1, active type)   |
/// |          | invoked.                                            | into a char (index 2, corrupted)           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Variant, CopyAssignment_WrongIndexIntentionallySet_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_copy_assign = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> VarInst;
        VarInst.emplace<int>(1);
        VarInst.m_type_index = 2;
        VarInst = ignatz;
    };

    ASSERT_EXIT(failing_copy_assign(), testing::KilledBySignal(SIGABRT),
                "\\[core-types\\]\\[internal::Variant<T>\\]\\[FATAL\\] copy\\(\\) - Assignment would exceed the bounds of the Variant instance size");
}

} // namespace core_variant_ut
