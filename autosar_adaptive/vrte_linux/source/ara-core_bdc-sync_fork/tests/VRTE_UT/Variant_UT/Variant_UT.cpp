//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
/// @copyright (c) 2021-2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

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

/// @brief Unit Test of class Variant
///
/// @defgroup Variant_Unit_Test Variant Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: variant_Test
///     :id: TS_UNIT_VARIANT
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_VARIANT
///     :tests: SC_ARA_CORE_Variant, SWS_CORE_01601, SWS_CORE_01696
///
///     **Test Scope**
///
///     | Verify the behaviour of Variant class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Variant_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

class variant_Test : public Test {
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

bool variant_Test::DTorTest::dtorWasCalled = false;
int variant_Test::DoubleDelete::dtorCalls = 0;
int variant_Test::DoubleDelete::ctorCalls = 0;

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of all Variant class constructors.
///
/// @endverbatim

TEST_F(variant_Test, Ctor) {
    EXPECT_NO_THROW((ara::core::Variant<int, double>(ara::core::in_place_index_t<0>(), 1)));
    EXPECT_NO_THROW((ara::core::Variant<double, int>(ara::core::in_place_type_t<int>(), 2)));
    EXPECT_NO_THROW((ara::core::Variant<double, int>()));
    EXPECT_NO_THROW((ara::core::Variant<int>(1)));
    EXPECT_NO_THROW((ara::core::Variant<int, float>(5)));
    EXPECT_NO_THROW((ara::core::Variant<int, float>(2.5f)));
    EXPECT_NO_THROW((ara::core::Variant<int, float, double>(2.5f)));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class default constructor.
///
/// @endverbatim

TEST_F(variant_Test, DefaultCTor) {
    EXPECT_THAT(sut.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class in-place construction.
///
/// @endverbatim

TEST_F(variant_Test, InPlaceCTor) {
    EXPECT_NO_THROW((ara::core::Variant<int, float, InirListClass>(ara::core::in_place_index_t<2>(), {1, 2, 3}, 4.5f)));
    EXPECT_NO_THROW(
        (ara::core::Variant<int, float, InirListClass>(ara::core::in_place_type_t<InirListClass>(), {4, 5, 6}, 7.8f)));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class converting constructors.
///
/// @endverbatim

TEST_F(variant_Test, ConvertingCTor) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class Emplace() method.
///
/// @endverbatim

TEST_F(variant_Test, emplaceValidElement) {
    sut.emplace<ComplexClass>(123, 456.789f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(123));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(456.789f));

    sut.emplace<2>(321, 987.654f);
    ASSERT_THAT(sut.get<ComplexClass>(), Ne(nullptr));
    EXPECT_THAT(sut.get<ComplexClass>()->a, Eq(321));
    EXPECT_THAT(sut.get<ComplexClass>()->b, Eq(987.654f));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class Emplace() method passing an initializer_list.
///
/// @endverbatim

TEST_F(variant_Test, emplaceValidElement_initializerList) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Emplace() method with successive invocations on same instance.
///
/// @endverbatim

TEST_F(variant_Test, emplaceSecondValidElement) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: variant_Test
///      :status: draft
///
///      **Expected Result:**
///
///      | Compile-time test that is expected to fail, and is hence disabled.
///
/// @endverbatim

TEST_F(variant_Test, DISABLED_emplaceInvalidElement) {
    // this is a compile time check, if you uncomment this the compiler will
    // fail
    //    EXPECT_THAT(sut.emplace< unsigned int >(0), Eq(false));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Emplace() method with different type than contained in variant.
///
/// @endverbatim

TEST_F(variant_Test, emplaceWhenAlreadyDifferentTypeAssigned) {
    sut.emplace<int>(123);  // int is set
    EXPECT_THAT(sut.index(), Eq(0));
    sut.emplace<int>(456);  // change int
    EXPECT_EQ(*sut.get<int>(), 456);
    sut.emplace<float>(123.0f);  // change float
    EXPECT_THAT(sut.index(), Eq(1));
    EXPECT_EQ(*sut.get<float>(), 123.0f);
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Emplace() method with different initializer_list type than contained in variant.
///
/// @endverbatim

TEST_F(variant_Test, emplaceWhenAlreadyDifferentTypeAssigned_mixWithInitializerList) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Emplace() method with multiple different types contained in variant.
///
/// @endverbatim

TEST_F(variant_Test, emplaceWhenAlreadyDifferentTypeAssignedExtra) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get() method on uninitialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, getOnUninitializedVariant) {
    EXPECT_THAT(sut.get<float>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get() method on initialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, getVariantWithCorrectValue) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.get<float>(), Ne(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get() method using wrong type.
///
/// @endverbatim

TEST_F(variant_Test, getVariantWithIncorrectValue) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.get<int>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of const get() method on uninitialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, constGetOnUninitializedVariant) {
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<float>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of const get() method on initialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, constGetVariantWithCorrectValue) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<float>(), Ne(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of const get() method using wrong type.
///
/// @endverbatim

TEST_F(variant_Test, constGetVariantWithIncorrectValue) {
    sut.emplace<float>(123.12f);
    EXPECT_THAT(const_cast<const decltype(sut)*>(&sut)->get<int>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of valueless_by_exception() method.
///
/// @endverbatim

TEST_F(variant_Test, valuelessByException) {
    // ara::core::Variant<int, float, ComplexClass> sut;
    EXPECT_THAT(sut.valueless_by_exception(), Eq(true));
    sut.emplace<float>(123.12f);
    EXPECT_THAT(sut.valueless_by_exception(), Eq(false));
    // EXPECT_THROW(sut.emplace_at_index<1>("BrownCow"), ara::core::CoreException);  // TODO: there will be no exception
    // here EXPECT_THAT(sut.valueless_by_exception(), Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify Variant instance index value when uninitialized.
///
/// @endverbatim

TEST_F(variant_Test, indexWhenUninitialized) {
    EXPECT_THAT(sut.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify Variant instance index value when initialized.
///
/// @endverbatim

TEST_F(variant_Test, indexWhenInitialized) {
    sut.emplace<float>(1231.22f);
    EXPECT_THAT(sut.index(), Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class Swap() method.
///
/// @endverbatim

TEST_F(variant_Test, swap) {
    ara::core::Variant<int, float, ComplexClass> sut1, sut2;
    sut1.emplace<int>(1);
    sut2.emplace<int>(2);
    sut1.swap(sut2);
    EXPECT_EQ(sut1.index(), 0);
    EXPECT_EQ(sut2.index(), 0);
    EXPECT_EQ(*sut1.get_at_index<0>(), 2);
    EXPECT_EQ(*sut2.get_at_index<0>(), 1);

    ara::core::Variant<int, float, DeleteMoveCtorClass> sut3, sut4;
    sut3.emplace<int>(3);
    sut4.emplace<int>(4);
    // sut3.swap(sut4);  // This will cause error in compile time because of DeleteMoveCtorClass

    ara::core::Variant<int, float, ComplexClass> sut5, sut6;
    sut5.emplace<int>(5);
    sut6.emplace<float>(6.6f);
    EXPECT_EQ(sut5.index(), 0);
    EXPECT_EQ(sut6.index(), 1);
    sut5.swap(sut6);
    EXPECT_EQ(sut5.index(), 1);
    EXPECT_EQ(sut6.index(), 0);
    EXPECT_THAT(*sut5.get_at_index<1>(), Eq(6.6f));
    EXPECT_EQ(*sut6.get_at_index<0>(), 5);

    ara::core::Variant<int, float> sut7, sut8;
    EXPECT_EQ(sut7.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut8.index(), ara::core::INVALID_VARIANT_INDEX);
    sut7.swap(sut8);
    EXPECT_EQ(sut7.index(), ara::core::INVALID_VARIANT_INDEX);
    EXPECT_EQ(sut8.index(), ara::core::INVALID_VARIANT_INDEX);
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get_if() method on uninitialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, get_ifWhenUninitialized) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get_if() method on initialized Variant instance.
///
/// @endverbatim

TEST_F(variant_Test, get_ifInitializedWithCorrectValue) {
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

    // Extra: changing member of Variant without using emplace
    *mem_ptr = 4.5f;
    const_mem_ptr = sut.get_if<float>(&tmp);
    EXPECT_EQ(*const_mem_ptr, 4.5f);
    *ptr = 4.89f;
    const_ptr = ara::core::get_if<float>(&sut);
    EXPECT_EQ(*const_ptr, 4.89f);
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get_if() method invoked with incorrect type.
///
/// @endverbatim

TEST_F(variant_Test, get_ifInitializedWithIncorrectValue) {
    sut.emplace<float>(12.1f);
    int tmp;
    EXPECT_THAT(sut.get_if<int>(&tmp), Eq(&tmp));
    EXPECT_EQ(ara::core::get_if<int>(&sut), nullptr);

    const int* const_mem_ptr = sut.get_if<int>(&tmp);
    const int* const_ptr = ara::core::get_if<int>(&sut);
    EXPECT_EQ(const_mem_ptr, &tmp);
    EXPECT_EQ(const_ptr, nullptr);
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Variant class destructor.
///
/// @endverbatim

TEST_F(variant_Test, DTorIsCalled) {
    DTorTest::dtorWasCalled = false;
    {
        ara::core::Variant<int, DTorTest> schlomo;
        schlomo.emplace<DTorTest>();
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of destructor post an Emplace() call.
///
/// @endverbatim

TEST_F(variant_Test, DTorIsCalledAfterEmplace) {
    {
        ara::core::Variant<int, float, DTorTest, double> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy constructor passing a value.
///
/// @endverbatim

TEST_F(variant_Test, CopyCTorWithValue) {
    ara::core::Variant<int, char> schlomo;
    schlomo.emplace<int>(123);
    ara::core::Variant<int, char> ignatz(schlomo);
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    EXPECT_THAT(*ignatz.get<int>(), Eq(123));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy constructor without passing a value.
///
/// @endverbatim

TEST_F(variant_Test, CopyCTorWithoutValue) {
    ara::core::Variant<int, char> schlomo;
    ara::core::Variant<int, char> ignatz(schlomo);
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignment operator, passing a value.
///
/// @endverbatim

TEST_F(variant_Test, CopyAssignmentWithValue) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> schlomo;
        schlomo.emplace<int>(447);
        ignatz = schlomo;
    }
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignment operator, passing a value.
///
/// @endverbatim

TEST_F(variant_Test, CopyAssignment_FirstType_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<int>(6);

    ara::core::Variant<int, char> schlomo;
    schlomo.emplace<int>(447);
    ignatz = schlomo;

    ASSERT_THAT(schlomo.get<int>(), Ne(nullptr));
    ASSERT_THAT(*schlomo.get<int>(), Eq(447));
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignment operator, without passing a value.
///
/// @endverbatim

TEST_F(variant_Test, CopyAssignmentWithoutValue) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> schlomo;
        ignatz = schlomo;
    }
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignment operator when assigning self.
///
/// @endverbatim

TEST_F(variant_Test, CopyAssignment_Self_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    ignatz = ignatz;
    ASSERT_THAT(ignatz.index(), Eq(1));
    ASSERT_THAT(ignatz.get<char>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<char>(), Eq('c'));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignment operator when both variants are uninitialized.
///
/// @endverbatim

TEST_F(variant_Test, CopyAssignment_Uninitialized_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ara::core::Variant<int, char> schlomo;
    ignatz = schlomo;

    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
    ASSERT_THAT(schlomo.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(schlomo.get<char>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move constructor, by passing a value.
///
/// @endverbatim

TEST_F(variant_Test, MoveCTorWithValue) {
    ara::core::Variant<int, char> schlomo;
    schlomo.emplace<int>(123);
    ara::core::Variant<int, char> ignatz(std::move(schlomo));
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    EXPECT_THAT(*ignatz.get<int>(), Eq(123));
    EXPECT_THAT(schlomo.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move constructor, without passing a value.
///
/// @endverbatim

TEST_F(variant_Test, MoveCTorWithoutValue) {
    ara::core::Variant<int, char> schlomo;
    ara::core::Variant<int, char> ignatz(std::move(schlomo));
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignment operator, by passing a value.
///
/// @endverbatim

TEST_F(variant_Test, MoveAssignmentWithValue) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> schlomo;
        schlomo.emplace<int>(447);
        ignatz = std::move(schlomo);
    }
    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignment operator, passing a value.
///
/// @endverbatim

TEST_F(variant_Test, MoveAssignment_FirstType_Success) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<int>(6);

    ara::core::Variant<int, char> schlomo;
    schlomo.emplace<int>(447);
    ignatz = std::move(schlomo);

    ASSERT_THAT(ignatz.get<int>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<int>(), Eq(447));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignment operator, without passing a value.
///
/// @endverbatim

TEST_F(variant_Test, MoveAssignmentWithoutValue) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    {
        ara::core::Variant<int, char> schlomo;
        ignatz = std::move(schlomo);
    }
    ASSERT_THAT(ignatz.get<int>(), Eq(nullptr));
    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignment operator when assigning self.
///
/// @endverbatim

TEST_F(variant_Test, MoveAssignment_Self_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ignatz.emplace<char>('c');
    ignatz = std::move(ignatz);
    ASSERT_THAT(ignatz.index(), Eq(1));
    ASSERT_THAT(ignatz.get<char>(), Ne(nullptr));
    ASSERT_THAT(*ignatz.get<char>(), Eq('c'));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignment operator when both variants are uninitialized.
///
/// @endverbatim

TEST_F(variant_Test, MoveAssignment_Uninitialized_NoEffect) {
    ara::core::Variant<int, char> ignatz;
    ara::core::Variant<int, char> schlomo;
    ignatz = std::move(schlomo);

    ASSERT_THAT(ignatz.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(ignatz.get<char>(), Eq(nullptr));
    ASSERT_THAT(schlomo.index(), Eq(ara::core::INVALID_VARIANT_INDEX));
    ASSERT_THAT(schlomo.get<char>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of destructor upon invocation of copy constructor.
///
/// @endverbatim

TEST_F(variant_Test, DTorOnCopyCTor) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> schlomo(ignatz);
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of destructor upon invocation of copy assignment operator.
///
/// @endverbatim

TEST_F(variant_Test, DTorOnCopyAssignment) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> schlomo;
            schlomo.emplace<int>(123);
            schlomo = ignatz;
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of destructor upon invocation of move constructor.
///
/// @endverbatim

TEST_F(variant_Test, DTorOnMoveCTor) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> schlomo(std::move(ignatz));
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of destructor upon invocation of move assignment operator.
///
/// @endverbatim

TEST_F(variant_Test, DTorOnMoveAssignment) {
    {
        ara::core::Variant<int, DTorTest> ignatz;
        ignatz.emplace<DTorTest>();
        DTorTest::dtorWasCalled = false;
        {
            ara::core::Variant<int, DTorTest> schlomo;
            schlomo.emplace<int>(123);
            schlomo = std::move(ignatz);
            EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
        }
        EXPECT_THAT(DTorTest::dtorWasCalled, Eq(true));
        DTorTest::dtorWasCalled = false;
    }
    EXPECT_THAT(DTorTest::dtorWasCalled, Eq(false));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior upon direct assignment of value contained inside Variant class.
///
/// @endverbatim

TEST_F(variant_Test, DirectValueAssignment) {
    ara::core::Variant<int, float> schlomo;
    schlomo = 123;
    EXPECT_THAT(schlomo.index(), Eq(0));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior upon direct assignment of value not contained inside Variant class.
///
/// @endverbatim

TEST_F(variant_Test, DirectValueAssignmentWhenAlreadyAssignedWithDifferentType) {
    ara::core::Variant<int, float> schlomo;
    schlomo = 123;
    schlomo = 123.01f;
    EXPECT_THAT(schlomo.index(), Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of holds_alternative() method for type contained in variant instance.
///
/// @endverbatim

TEST_F(variant_Test, HoldsAlternativeForCorrectType) {
    ara::core::Variant<int, float> schlomo;
    schlomo = 123;
    EXPECT_THAT(ara::core::holds_alternative<int>(schlomo), Eq(true));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///      **Expected Result:**
///
///      | Verify behavior of holds_alternative() method for type not contained in variant instance.
///
/// @endverbatim

TEST_F(variant_Test, HoldsAlternativeForIncorrectType) {
    ara::core::Variant<int, float> schlomo;
    schlomo = 123;
    EXPECT_THAT(ara::core::holds_alternative<float>(schlomo), Eq(false));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of emplace_at_index() method for type contained in variant instance.
///
/// @endverbatim

TEST_F(variant_Test, SameTypeVariantAndEmplaceWithIndex) {
    ara::core::Variant<int, float, int> schlomo;

    schlomo.emplace_at_index<2>(123);
    EXPECT_THAT(*schlomo.get_at_index<2>(), Eq(123));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of emplace_at_index() at the index of type contained in variant instance.
///
/// @endverbatim

TEST_F(variant_Test, SameTypeVariantIndex) {
    ara::core::Variant<int, float, int> schlomo;

    schlomo.emplace_at_index<1>(1.23f);
    EXPECT_THAT(schlomo.index(), Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of get_at_index() for an invalid index.
///
/// @endverbatim

TEST_F(variant_Test, GetInvalidIndex) {
    ara::core::Variant<int, float, int> schlomo;

    schlomo.emplace_at_index<2>(123);
    EXPECT_THAT(schlomo.get_at_index<1>(), Eq(nullptr));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of const get_at_index() for a valid index.
///
/// @endverbatim

TEST_F(variant_Test, ConstGetValidIndex) {
    ara::core::Variant<int, float, int> schlomo;
    const ara::core::Variant<int, float, int>* ignatz = &schlomo;

    schlomo.emplace_at_index<2>(4123);
    EXPECT_THAT(*ignatz->get_at_index<2>(), Eq(4123));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify construction of in-place variant instance using in_place_index_t.
///
/// @endverbatim

TEST_F(variant_Test, InPlaceAtIndexCTorEmplace) {
    ara::core::Variant<int, float, int> schlomo(ara::core::in_place_index_t<0>(), 445);

    ASSERT_THAT(schlomo.index(), Eq(0));
    EXPECT_THAT(*schlomo.get_at_index<0>(), Eq(445));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify construction of in-place variant instance using in_place_type_t.
///
/// @endverbatim

TEST_F(variant_Test, InPlaceAtTypeCTorEmplace) {
    ara::core::Variant<int, float, double> schlomo(ara::core::in_place_type_t<double>(), 90.12);

    ASSERT_THAT(schlomo.index(), Eq(2));
    EXPECT_THAT(*schlomo.get_at_index<2>(), Eq(90.12));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor non-invocation when wrong type is deleted from variant instance.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorDeleteUsingWrongType) {
    DoubleDelete::dtorCalls = 0;
    { ara::core::Variant<int, DoubleDelete> schlomo(ara::core::in_place_type_t<int>(), 90); }

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(0));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when correct type is deleted, upon emplacement into variant instance.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorUsingCorrectTypeWithEmplace) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> schlomo;
        schlomo.emplace<DoubleDelete>();
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation upon in-place emplacement of variant instance.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorUsingCorrectTypeWithInPlace) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    { ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()}; }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when a variant instance is copy constructed.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorWithCopyCTor) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut{schlomo};
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(2));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when 2 variant instances are copy assigned by value.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorWithCopyAssignmentTwoVariantsWithValue) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut{ara::core::in_place_type_t<DoubleDelete>()};
        sut = schlomo;
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(2));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(3));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when a variant instance is move constructed by using another.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorWithMove) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> sut = std::move(schlomo);
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when a variant instance is move assigned into another.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorWithMoveAssignment) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> sut;
        ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()};
        sut = std::move(schlomo);
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(1));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify destructor invocation when 2 variant instances are move assigned by value.
///
/// @endverbatim

TEST_F(variant_Test, ComplexDTorWithMoveAssignmentTwoVariantsWithValue) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    {
        ara::core::Variant<int, DoubleDelete> sut{ara::core::in_place_type_t<DoubleDelete>()};
        ara::core::Variant<int, DoubleDelete> schlomo{ara::core::in_place_type_t<DoubleDelete>()};
        sut = std::move(schlomo);
    }

    EXPECT_THAT(DoubleDelete::ctorCalls, Eq(2));
    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(2));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior when a variant instance is moved into another containing different types.
///
/// @endverbatim

TEST_F(variant_Test, MoveVariantIntoVariantOfDifferentType) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    ara::core::Variant<DoubleDelete, ComplexClass> sut1, sut2;
    sut1.emplace<DoubleDelete>();
    sut2.emplace<ComplexClass>(12, 12.12f);

    sut1 = std::move(sut2);

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior when a variant instance is copied into another containing different types.
///
/// @endverbatim

TEST_F(variant_Test, CopyVariantIntoVariantOfDifferentType) {
    DoubleDelete::ctorCalls = 0;
    DoubleDelete::dtorCalls = 0;
    ara::core::Variant<DoubleDelete, ComplexClass> sut1, sut2;
    sut1.emplace<DoubleDelete>();
    sut2.emplace<ComplexClass>(12, 12.12f);

    sut1 = sut2;

    EXPECT_THAT(DoubleDelete::dtorCalls, Eq(1));
}

// AZB Defect 9234 - Fix Validation Test-Case
/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior with converting assignment operator for trivial types.
///
/// @endverbatim

TEST_F(variant_Test, ConvertingAssignmentTrivial) {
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

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the ara::core::swap() method exchanges the state of lhs argument with that of rhs.
///
/// @endverbatim

TEST_F(variant_Test, SwapOverload) {
    ara::core::Variant<int, int> v1{1}, v2{2};

    EXPECT_EQ(*v1.get_at_index<0>(), 1);
    EXPECT_EQ(*v2.get_at_index<0>(), 2);

    ara::core::swap(v1, v2);

    EXPECT_EQ(*v1.get_at_index<0>(), 2);
    EXPECT_EQ(*v2.get_at_index<0>(), 1);
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of destructor when aborting.
///
/// @endverbatim

TEST(Variant, Dtor_WrongIndex_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_dtor = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;
    };

    ASSERT_EXIT(failing_dtor(), testing::KilledBySignal(SIGABRT), ".*Could not call destructor for variant element.*");
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of move constructor when aborting.
///
/// @endverbatim

TEST(Variant, Move_WrongIndex_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_move = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> schlomo = std::move(ignatz);
    };

    ASSERT_EXIT(failing_move(), testing::KilledBySignal(SIGABRT),
                ".*Could not call move constructor for variant element.*");
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of move assignment when aborting.
///
/// @endverbatim

TEST(Variant, MoveAssign_WrongIndex_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_move_assign = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> schlomo;
        schlomo.emplace<int>(1);
        schlomo.m_type_index = 2;
        schlomo = std::move(ignatz);
    };

    ASSERT_EXIT(failing_move_assign(), testing::KilledBySignal(SIGABRT),
                ".*Could not call move assignment for variant element.*");
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of copy constructor when aborting.
///
/// @endverbatim

TEST(Variant, Copy_WrongIndex_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_copy = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> schlomo = ignatz;
    };

    ASSERT_EXIT(failing_copy(), testing::KilledBySignal(SIGABRT),
                ".*Could not call copy constructor for variant element.*");
}

/// @addtogroup Variant_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of copy assignment when aborting.
///
/// @endverbatim

TEST(Variant, CopyAssign_WrongIndex_Aborts) {
    signal(SIGABRT, &abort_handler);

    auto failing_copy_assign = []() {
        ara::core::Variant<int, char> ignatz;
        ignatz.emplace<int>(1);
        ignatz.m_type_index = 2;

        ara::core::Variant<int, char> schlomo;
        schlomo.emplace<int>(1);
        schlomo.m_type_index = 2;
        schlomo = ignatz;
    };

    ASSERT_EXIT(failing_copy_assign(), testing::KilledBySignal(SIGABRT),
                ".*Could not call copy assignment for variant element.*");
}
