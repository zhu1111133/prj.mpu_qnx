//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "gtest/gtest.h"

#undef USE_ARA_CORE
#define USE_ARA_CORE true


#if USE_ARA_CORE

#include <memory>

#include "ara/core/optional.h"
using namespace ara::core;
#define opt_t Optional

#else

#include <optional>
#define opt_t std::optional
#define nullopt std::nullopt
#define in_place std::in_place

#endif

// The following function and test case were added for Problem work item 48296
int foo(Optional<const std::unique_ptr<int>> ptr) {
    return **ptr;
}

namespace core_optional_ctor_ut {
/// @brief Unit/Component/Binary Tests for Optional class constructor functionality
///
/// @page OptionalCtorUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalCtorTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALCTOR
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALCTOR
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222466, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behavior of the Optional class constructors for different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalCtorUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class move constructor with converting const.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Moveconstructor_ConvertingConst_RemoveConstness)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Move into Optional with converting const     Constness is removed.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Moveconstructor_ConvertingConst_RemoveConstness) {
    std::unique_ptr<int> ptr_ = std::make_unique<int>(42);

    EXPECT_EQ(42, foo(std::move(ptr_)));
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class copy constructor with nothrow copy constructible T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, CopyConstructor_NothrowCopyConstructibleT_IsNothrow)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================= ====================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ====================================
///     1     Check nothrow copy constructibility of int        Copy constructor is nothrow.
///     2     Check nothrow copy constructibility of struct T   Copy constructor may throw.
/// ========= ================================================= ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, CopyConstructor_NothrowCopyConstructibleT_IsNothrow) {
    struct S {
        S(const S&) noexcept(false);
    };

    ASSERT_TRUE(std::is_nothrow_copy_constructible<int>::value);
    ASSERT_TRUE(std::is_nothrow_copy_constructible<opt_t<int>>::value);

    ASSERT_FALSE(std::is_nothrow_copy_constructible<S>::value);
    ASSERT_FALSE(std::is_nothrow_copy_constructible<opt_t<S>>::value);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class move constructor with nothrow move constructible T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, MoveConstructor_NothrowMoveConstructibleT_IsNothrow)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================== ====================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================
///     1     Check nothrow move constructibility of int         Move constructor is nothrow.
///     2     Check nothrow move constructibility of struct T    Move constructor may throw.
/// ========= ================================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, MoveConstructor_NothrowMoveConstructibleT_IsNothrow) {
    struct S {
        S(S&&) noexcept(false);
    };

    ASSERT_TRUE(std::is_nothrow_move_constructible<int>::value);
    ASSERT_TRUE(std::is_nothrow_move_constructible<opt_t<int>>::value);

    ASSERT_FALSE(std::is_nothrow_move_constructible<S>::value);
    ASSERT_FALSE(std::is_nothrow_copy_constructible<opt_t<S>>::value);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the storage requirements of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept = default
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Storage_requirements)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ======================================================================= ====================================
/// Test Step Description                                                             Expected Result
/// ========= ======================================================================= ====================================
///     1     Create empty and non-empty Optionals with int type                      Both Optionals have the same size.
///     2     Create empty and non-empty Optionals with user-defined type (struct S)  Both Optionals have the same size.
/// ========= ======================================================================= ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Storage_requirements) {
    // An Optional is not allowed to use additional storage
    struct S {
        S(int a, int b) : x(a), y(b) {
        }
        int x;
        int y;
    };
    {
        opt_t<int> o1;
        opt_t<int> o2(4);
        ASSERT_EQ(sizeof(o1), sizeof(o2));
    }
    {
        opt_t<S> o1;
        opt_t<S> o2(S{4, 5});
        ASSERT_EQ(sizeof(o1), sizeof(o2));
    }
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the conditionally deleted constructors of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Constructors_Conditionally_deleted)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===========================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===========================================================
///     1     Check copy and move constructibility         Conditionally deleted if T is not copy/move constructible.
///     2     Check copy and move assignability            Conditionally deleted if T is not copy/move assignable.
/// ========= ============================================ ===========================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Constructors_Conditionally_deleted) {
    struct NotCopyConstructible {
        NotCopyConstructible(const NotCopyConstructible&) = delete;
    };
    struct NotMoveConstructible {
        NotMoveConstructible(NotMoveConstructible&&) = delete;
    };
    struct NotCopyAssignable {
        NotCopyAssignable& operator=(const NotCopyAssignable&) = delete;
    };
    struct NotMoveAssignable {
        NotMoveAssignable& operator=(NotMoveAssignable&&) = delete;
    };
    struct NotAssignable {
        NotAssignable(const NotAssignable&) = delete;
        NotAssignable(NotAssignable&&) = delete;
        NotAssignable& operator=(const NotAssignable&) = delete;
        NotAssignable& operator=(NotAssignable&&) = delete;
    };

    ASSERT_FALSE(std::is_copy_constructible<NotCopyConstructible>::value);
    ASSERT_FALSE(std::is_copy_constructible<opt_t<NotCopyConstructible>>::value);

    ASSERT_FALSE(std::is_move_constructible<NotMoveConstructible>::value);
    ASSERT_FALSE(std::is_move_constructible<opt_t<NotMoveConstructible>>::value);

    ASSERT_FALSE(std::is_copy_assignable<NotCopyAssignable>::value);
    ASSERT_FALSE(std::is_copy_assignable<opt_t<NotCopyAssignable>>::value);

    ASSERT_FALSE(std::is_move_assignable<NotMoveAssignable>::value);
    ASSERT_FALSE(std::is_move_assignable<opt_t<NotMoveAssignable>>::value);

    ASSERT_FALSE(std::is_copy_constructible<NotAssignable>::value);
    ASSERT_FALSE(std::is_copy_constructible<opt_t<NotAssignable>>::value);
    ASSERT_FALSE(std::is_move_constructible<NotAssignable>::value);
    ASSERT_FALSE(std::is_move_constructible<opt_t<NotAssignable>>::value);
    ASSERT_FALSE(std::is_copy_assignable<NotAssignable>::value);
    ASSERT_FALSE(std::is_copy_assignable<opt_t<NotAssignable>>::value);
    ASSERT_FALSE(std::is_move_assignable<NotAssignable>::value);
    ASSERT_FALSE(std::is_move_assignable<opt_t<NotAssignable>>::value);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the constexpr construction of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Construction_Is_Constexpr)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =================================================
///     1     Create constexpr Optionals                   Optionals are constructed at compile-time as
///                                                        static assertions are evaluated at compile-time.
/// ========= ============================================ =================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Construction_Is_Constexpr) {
    using O = opt_t<int>;
    {
        constexpr O o;
        static_assert(!o, "");
    }
    {
        constexpr O o(1);
        static_assert(*o == 1, "");
        constexpr O o2(o);
        static_assert(*o2 == 1, "");
    }
    {
        constexpr O o(1);
        static_assert(*o == 1, "");
        constexpr O o2(std::move(o));
        static_assert(*o2 == 1, "");
    }
}

int instantiation_count = 0;
struct counting_struct {
    counting_struct() {
        instantiation_count++;
    }
    counting_struct(int val) : v(val) {
        instantiation_count++;
    }
    ~counting_struct() {
        instantiation_count--;
    }

    counting_struct(counting_struct const& x) : v(x.v) {
        instantiation_count++;
    }

    counting_struct(counting_struct&& x) : v(x.v) {
        x.v = 0;
        instantiation_count++;
    }

    int v = 0;
};


int RandomInt() {
    std::srand(static_cast<int>(std::time(nullptr)));
    return static_cast<int>(std::rand());
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class constructor with int.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Default_Constructor_Int_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create Optional with default constructor     Optional is initialized with int.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Default_Constructor_Int_Success) {
    int i = RandomInt();
    opt_t<int> o(i);
    ASSERT_EQ(i, *o);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class copy constructor with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Copy_NullOpt_OptionalIsUninitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create Optional with nullopt                 Optional is uninitialized.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Copy_NullOpt_OptionalIsUninitialized) {
    opt_t<int> o1{nullopt};
    ASSERT_FALSE(o1);

    opt_t<int> o2(nullopt);
    ASSERT_FALSE(o2);

    opt_t<int> o3 = nullopt;
    ASSERT_FALSE(o3);

    opt_t<int> o4 = {nullopt};
    ASSERT_FALSE(o4);
}

struct il_args_struct {
    std::vector<int> v;
    std::tuple<int, int> t;
    template <class... Args>
    il_args_struct(std::initializer_list<int> il, Args&&... args) : v(il), t(std::forward<Args>(args)...) {
    }
};

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class constructor with initializer list and additional args.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Ctor_IL_Args_Successful)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================== =============================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =============================================
///     1     Create Optional with initializer list and args Optional is initialized with provided values.
/// ========= ============================================== =============================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Ctor_IL_Args_Successful) {
    {
        opt_t<il_args_struct> o(in_place, {1, 2}, 3, 4);
        ASSERT_TRUE(o);
        ASSERT_EQ((o->v)[0], 1);
        ASSERT_EQ((o->v)[1], 2);
        ASSERT_EQ(std::get<0>(o->t), 3);
        ASSERT_EQ(std::get<1>(o->t), 4);
    }
    {
        opt_t<il_args_struct> o{in_place, {1, 2}, 3, 4};
        ASSERT_TRUE(o);
        ASSERT_EQ((o->v)[0], 1);
        ASSERT_EQ((o->v)[1], 2);
        ASSERT_EQ(std::get<0>(o->t), 3);
        ASSERT_EQ(std::get<1>(o->t), 4);
    }
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class copy and move assignment from another Optional.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Assignment_FromOptional_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================= =======================================================
/// Test Step Description                                   Expected Result
/// ========= ============================================= =======================================================
///     1     Create Optionals with assignment from another Instantiation count is updated, and values are correct.
/// ========= ============================================= =======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Assignment_FromOptional_Success) {
    opt_t<int> o1 = 1;
    opt_t<int> o2 = o1;
    opt_t<int> o3 = std::move(o1);

    ASSERT_TRUE(o1);
    ASSERT_EQ(1, *o1);

    ASSERT_TRUE(o2);
    ASSERT_EQ(1, *o2);

    ASSERT_TRUE(o3);
    ASSERT_EQ(1, *o3);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class constructors from various types (int, vector, Optional<int>).
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Construction_FromInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===============================================
///     1     Create Optionals with construction from int, Optionals are initialized with provided values.
///           vector, and Optional<int>.
/// ========= ============================================ ===============================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Construction_FromInt_Success) {
    int i1 = 1;
    opt_t<int> o1{i1};
    ASSERT_TRUE(o1);
    ASSERT_EQ(1, *o1);

    opt_t<int> o2 = i1;
    ASSERT_TRUE(o2);
    ASSERT_EQ(1, *o2);

    opt_t<int> o3 = {i1};
    ASSERT_TRUE(o3);
    ASSERT_EQ(1, *o3);

    opt_t<int> o4 = std::move(i1);
    ASSERT_TRUE(o4);
    ASSERT_EQ(1, *o4);

    int i2 = 1;
    opt_t<int> o5 {std::move(i2)};
    ASSERT_TRUE(o5);
    ASSERT_EQ(1, *o5);

    int i3 = 1;
    opt_t<int> o6 = {std::move(i3)};
    ASSERT_TRUE(o6);
    ASSERT_EQ(1, *o6);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class construction from vectors.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Construction_FromVector_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================== ======================================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ======================================================
///     1     Create Optionals with construction from vector Optionals are initialized with provided vector values.
/// ========= ============================================== ======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Construction_FromVector_Success) {
    std::vector<int> v1 = {1,2,3};
    opt_t<std::vector<int>> o1{v1};
    ASSERT_TRUE(o1);
    ASSERT_EQ(3, o1->at(2));

    opt_t<std::vector<int>> o2 = v1;
    ASSERT_TRUE(o2);
    ASSERT_EQ(3, o2->at(2));

    opt_t<std::vector<int>> o3 = {v1};
    ASSERT_TRUE(o3);
    ASSERT_EQ(3, o3->at(2));

    opt_t<std::vector<int>> o4 = std::move(v1);
    ASSERT_TRUE(o4);
    ASSERT_EQ(3, o4->at(2));

    std::vector<int> v2 = {1, 2, 3};
    opt_t<std::vector<int>> o5 {std::move(v2)};
    ASSERT_TRUE(o5);
    ASSERT_EQ(3, o5->at(2));

    std::vector<int> v3 = {1, 2, 3};
    opt_t<std::vector<int>> o6 = {std::move(v3)};
    ASSERT_TRUE(o6);
    ASSERT_EQ(3, o6->at(2));
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class construction from Optional<int>.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Construction_FromOptionalInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ==============================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==============================================================
///     1     Create Optionals with construction from      Optionals are initialized with provided Optional<int> values.
///           Optional<int>.
/// ========= ============================================ ==============================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Construction_FromOptionalInt_Success) {
    opt_t<int> i1 = 4;

    opt_t<opt_t<int>> o1{i1};
    ASSERT_TRUE(o1);
    ASSERT_TRUE(*o1);
    ASSERT_EQ(4, **o1);

    opt_t<opt_t<int>> o2 = i1;
    ASSERT_TRUE(o2);
    ASSERT_TRUE(*o2);
    ASSERT_EQ(4, **o2);

    opt_t<opt_t<int>> o3 = {i1};
    ASSERT_TRUE(o3);
    ASSERT_TRUE(*o3);
    ASSERT_EQ(4, **o3);

    opt_t<opt_t<int>> o4 = std::move(i1);
    ASSERT_TRUE(o4);
    ASSERT_TRUE(*o4);
    ASSERT_EQ(4, **o4);

    opt_t<int> i2 = 4;
    opt_t<opt_t<int>> o5 {std::move(i2)};
    ASSERT_TRUE(o5);
    ASSERT_TRUE(*o5);
    ASSERT_EQ(4, **o5);

    opt_t<int> i3 = 4;
    opt_t<opt_t<int>> o6 = {std::move(i3)};
    ASSERT_TRUE(o6);
    ASSERT_TRUE(*o6);
    ASSERT_EQ(4, **o6);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of copy assignment from Optional<int>.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(const Optional& other)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, CopyAssignment_FromOptint_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================================
///     1     Create Optionals with copy assignment from   Instantiation count is updated, and values are correct.
///           another Optional<int>.
/// ========= ============================================ =======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, CopyAssignment_FromOptint_Success) {
    opt_t<int> val1;
    opt_t<int> newval1(val1);
    ASSERT_FALSE(val1);
    ASSERT_FALSE(newval1);

    opt_t<int> val2{2};
    opt_t<int> newval2(val2);
    ASSERT_TRUE(val2);
	ASSERT_EQ(2, *val2);
    ASSERT_TRUE(newval2);
	ASSERT_EQ(2, *newval2);

    opt_t<int> val3;
    auto newval3 = val3;
    ASSERT_FALSE(val3);
    ASSERT_FALSE(newval3);

    int x = 42;
    opt_t<int> val4{x};
    auto newval4 = val4;
    ASSERT_TRUE(val4);
	ASSERT_EQ(x, *val4);
    ASSERT_TRUE(newval4);
	ASSERT_EQ(x, *newval4);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of move assignment from Optional<int>.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, MoveAssignment_FromOptint_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================================
///     1     Create Optionals with move assignment from   Instantiation count is updated, and values are correct.
///           another Optional<int>.
/// ========= ============================================ =======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, MoveAssignment_FromOptint_Success) {
    opt_t<int> val1;
    opt_t<int> newval1(std::move(val1));
    ASSERT_FALSE(val1);
    ASSERT_FALSE(newval1);

    opt_t<int> val2{1};
    opt_t<int> newval2(std::move(val2));
    ASSERT_TRUE(val2);
	ASSERT_EQ(1, *val2);
    ASSERT_TRUE(newval2);
	ASSERT_EQ(1, *newval2);

    int y = 42;
    opt_t<int> val3 {in_place, y};
    auto newval3 = std::move(val3);
    ASSERT_TRUE(val3);
	ASSERT_EQ(y, *val3);
    ASSERT_TRUE(newval3);
	ASSERT_EQ(y, *newval3);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the instantiation count with copy constructors of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, CopyAssignment_InstantiationCount_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create Optionals with copy assignment        Instantiation count is updated.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, CopyAssignment_InstantiationCount_Success) {
    instantiation_count = 0;

    opt_t<counting_struct> co1;
    auto co2 = co1;
    ASSERT_FALSE(co1);
    ASSERT_FALSE(co2);
    ASSERT_EQ(0, instantiation_count);

    opt_t<counting_struct> co3{in_place, 9};
    auto co4 = co3;
    ASSERT_TRUE(co3);
    ASSERT_TRUE(co4);
    ASSERT_EQ(2, instantiation_count);
    ASSERT_EQ(9, co3->v);
    ASSERT_EQ(9, co4->v);

    opt_t<counting_struct> co5 = {};
    ASSERT_FALSE(co5);
    ASSERT_EQ(2, instantiation_count);

    opt_t<counting_struct> co6 {};
    ASSERT_FALSE(co6);
    ASSERT_EQ(2, instantiation_count);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of move assignment from Optional<int> with instantiation count.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, MoveAssignment_InstantiationCount_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================================
///     1     Create Optionals with move assignment        Instantiation count is updated, and values are correct.
///           from another Optional<int>.
/// ========= ============================================ =======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, MoveAssignment_InstantiationCount_Success) {
    instantiation_count = 0;

    opt_t<counting_struct> co1;
    auto co2 = std::move(co1);
    ASSERT_FALSE(co1);
    ASSERT_FALSE(co2);
    ASSERT_EQ(0, instantiation_count);

    opt_t<counting_struct> co3{in_place, 9};
    auto co4 = std::move(co3);
    ASSERT_TRUE(co3);
    ASSERT_TRUE(co4);
    ASSERT_EQ(2, instantiation_count);
    ASSERT_EQ(0, co3->v);
    ASSERT_EQ(9, co4->v);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class in-place construction with an instantiation count variable.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Construction_Inplace_InstantiationcountIncreases)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================================
///     1     Create Optionals with in-place construction  Instantiation count is updated, and values are correct.
///           and check instantiation count.
/// ========= ============================================ =======================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Construction_Inplace_InstantiationcountIncreases) {
    instantiation_count = 0;

    opt_t<counting_struct> t1;
    ASSERT_EQ(0, instantiation_count);

    auto t2 = t1;
    ASSERT_EQ(0, instantiation_count);

    auto t3 = std::move(t1);
    ASSERT_EQ(0, instantiation_count);

    opt_t<counting_struct> t4 {in_place};
    ASSERT_EQ(1, instantiation_count);

    auto t5 = t4;
    ASSERT_EQ(2, instantiation_count);

    auto t6 = std::move(t4);
    ASSERT_EQ(3, instantiation_count);
}

template <typename T>
constexpr bool nothrow_def_const_opt = std::is_nothrow_default_constructible<opt_t<T>>::value;

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify if the behavior of the Optional class default constructor is nothrow default constructible.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Constructor_IsNothrowDefaultConstructible)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================ ==================================================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ==================================================
///     1     Check if the Optional class default constructor  Nothrow default constructible property is checked.
///           is nothrow default constructible.
/// ========= ================================================ ==================================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Constructor_IsNothrowDefaultConstructible) {
    struct Trivial {};
    struct NonTrivialCopyAssign {
        NonTrivialCopyAssign& operator=(const NonTrivialCopyAssign&) {
            return *this;
        }
        NonTrivialCopyAssign& operator=(NonTrivialCopyAssign&&) = default;
    };

    struct NonTrivialMoveAssign {
        NonTrivialMoveAssign& operator=(const NonTrivialMoveAssign&) = default;
        NonTrivialMoveAssign& operator=(NonTrivialMoveAssign&&) {
            return *this;
        };
    };

    struct NonTrivialAssign {
        NonTrivialAssign& operator=(const NonTrivialAssign&) {
            return *this;
        }
        NonTrivialAssign& operator=(NonTrivialAssign&&) {
            return *this;
        }
    };

    struct NonTrivialDestructor {
        ~NonTrivialDestructor() {
        }
    };

    struct NonTrivial {
        ~NonTrivial() {
        }
        NonTrivial& operator=(const NonTrivial&) {
            return *this;
        }
        NonTrivial& operator=(NonTrivial&&) {
            return *this;
        }
    };

    ASSERT_TRUE(nothrow_def_const_opt<int>);
    ASSERT_TRUE(nothrow_def_const_opt<Trivial>);
    ASSERT_TRUE(nothrow_def_const_opt<NonTrivialCopyAssign>);
    ASSERT_TRUE(nothrow_def_const_opt<NonTrivialMoveAssign>);
    ASSERT_TRUE(nothrow_def_const_opt<NonTrivialAssign>);
    ASSERT_TRUE(nothrow_def_const_opt<NonTrivialDestructor>);
    ASSERT_TRUE(nothrow_def_const_opt<NonTrivial>);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the triviality of the destructor of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Destructor_IsTrivial)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= =============================================== ====================================
/// Test Step Description                                     Expected Result
/// ========= =============================================== ====================================
///     1     Check trivial destructibility of T              Destructor is trivial.
///     2     Check non-trivial destructibility of T          Destructor is not trivial.
/// ========= =============================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Destructor_IsTrivial) {
    struct TriviallyDestructible {};
    struct NotTriviallyDestructible {
        ~NotTriviallyDestructible();
    };
    ASSERT_TRUE(std::is_trivially_destructible<TriviallyDestructible>::value);
    ASSERT_FALSE(std::is_trivially_destructible<NotTriviallyDestructible>::value);
    ASSERT_TRUE(std::is_trivially_destructible<opt_t<TriviallyDestructible>>::value);
    ASSERT_FALSE(std::is_trivially_destructible<opt_t<NotTriviallyDestructible>>::value);
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the triviality of the constructor of the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(Optional&&)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Constructor_IsTrivial)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================== ====================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ====================================
///     1     Check triviality of copy and move constructors Trivially copy constructible.
///     2     Check triviality of destructibility            Non-trivially destructible.
///     3     Check triviality of copy and move assignment   Non-trivially move constructible.
/// ========= ============================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Constructor_IsTrivial) {
    struct NonTrivialMoveCtor {
        NonTrivialMoveCtor(const NonTrivialMoveCtor&) = default;
        NonTrivialMoveCtor(NonTrivialMoveCtor&& o) : _x(std::move(o._x)) {
        }
        NonTrivialMoveCtor(int x) : _x(x){}
        NonTrivialMoveCtor(std::initializer_list<int>&, int x) : _x(x){};

        int _x;
    };
    struct NonTrivialCopyCtor {
        NonTrivialCopyCtor(NonTrivialCopyCtor&&) = default;
        NonTrivialCopyCtor(const NonTrivialCopyCtor& o) : _x(o._x){}
        NonTrivialCopyCtor(int x) : _x(x){}
        NonTrivialCopyCtor(std::initializer_list<int>&, int x) : _x(x){};
        int _x;
    };
    struct NonTrivialDtor {
        ~NonTrivialDtor();
    };
    struct TrivialCtors {
        TrivialCtors(const TrivialCtors&) = default;
        TrivialCtors(TrivialCtors&& o) = default;
        TrivialCtors(int x) : _x(x){}
        TrivialCtors(std::initializer_list<int>&, int x) : _x(x){};

        int _x;
    };

    ASSERT_TRUE(std::is_trivially_copy_constructible<opt_t<NonTrivialMoveCtor>>::value);
    ASSERT_FALSE(std::is_trivially_move_constructible<opt_t<NonTrivialMoveCtor>>::value);

    {
        opt_t<NonTrivialMoveCtor> o;
        ASSERT_FALSE(o);

        opt_t<NonTrivialMoveCtor> o2{in_place, 9};
        ASSERT_TRUE(o2);
        ASSERT_EQ(9, o2->_x);

        opt_t<NonTrivialMoveCtor> o3{in_place, {1,2}, 3};
        ASSERT_TRUE(o3);
        ASSERT_EQ(3, o3->_x);

        opt_t<NonTrivialMoveCtor> o4(std::move(o3));
        ASSERT_TRUE(o4);
        ASSERT_EQ(3, o4->_x);

        opt_t<NonTrivialMoveCtor> o5(std::move(o));
        ASSERT_FALSE(o5);
    }

    ASSERT_TRUE(std::is_trivially_move_constructible<opt_t<NonTrivialCopyCtor>>::value);
    ASSERT_FALSE(std::is_trivially_copy_constructible<opt_t<NonTrivialCopyCtor>>::value);

    {
        opt_t<NonTrivialCopyCtor> o;
        ASSERT_FALSE(o);

        opt_t<NonTrivialCopyCtor> o2{in_place, 9};
        ASSERT_TRUE(o2);
        ASSERT_EQ(9, o2->_x);

        opt_t<NonTrivialCopyCtor> o3{in_place, {1,2}, 3};
        ASSERT_TRUE(o3);
        ASSERT_EQ(3, o3->_x);

        opt_t<NonTrivialCopyCtor> o4(o3);
        ASSERT_TRUE(o4);
        ASSERT_EQ(3, o4->_x);

        opt_t<NonTrivialCopyCtor> o5(o);
        ASSERT_FALSE(o5);
    }

    ASSERT_FALSE(std::is_trivially_copy_constructible<opt_t<NonTrivialDtor>>::value);
    ASSERT_FALSE(std::is_trivially_move_constructible<opt_t<NonTrivialDtor>>::value);

    ASSERT_TRUE(std::is_trivially_copy_constructible<opt_t<TrivialCtors>>::value);
    ASSERT_TRUE(std::is_trivially_move_constructible<opt_t<TrivialCtors>>::value);
    {
        opt_t<TrivialCtors> o;
        ASSERT_FALSE(o);

        opt_t<TrivialCtors> o2{in_place, 9};
        ASSERT_TRUE(o2);
        ASSERT_EQ(9, o2->_x);

        opt_t<TrivialCtors> o3{in_place, {1,2}, 3};
        ASSERT_TRUE(o3);
        ASSERT_EQ(3, o3->_x);

        opt_t<TrivialCtors> o4(o3);
        ASSERT_TRUE(o4);
        ASSERT_EQ(3, o4->_x);
    }
}

/// @page OptionalCtorUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class converting constructors.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
///    ``ara::core::Optional::Optional(const Optional<U>& other)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ctor_ut::TEST(OptionalCtorTest, Constructor_ConvertingConstruction_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================= ====================================
/// Test Step Description                                   Expected Result
/// ========= ============================================= ====================================
///     1     Construct Optional from custom defined type   Conversion is successful.
/// ========= ============================================= ====================================
///
/// @endverbatim
/// @}
TEST(OptionalCtorTest, Constructor_ConvertingConstruction_Success) {
    {
        struct Bar {
            explicit Bar(Bar&&) {
            }
            Bar() = default;
        };

        Bar x;
        opt_t<Bar> o(std::move(x));
        ASSERT_TRUE(o);
    }
    {
        opt_t<int> o(1);
        opt_t<double> o2(o);
        ASSERT_TRUE(o2);
        ASSERT_EQ(1.0, *o2);
    }
    {
        opt_t<int> o;
        opt_t<double> o2(o);
        ASSERT_FALSE(o2);
    }
    {
        struct Foo {
            explicit Foo(double) {}
        };

        opt_t<int> o(1);
        opt_t<Foo> o2(o);

        ASSERT_TRUE(o2);

        opt_t<int> o3;
        opt_t<Foo> o4(o3);

        ASSERT_FALSE(o4);
    }
    {
        opt_t<int> o(1);
        opt_t<double> o2(std::move(o));
        ASSERT_TRUE(o2);
        ASSERT_EQ(1.0, *o2);
    }
    {
        opt_t<int> o;
        opt_t<double> o2(std::move(o));
        ASSERT_FALSE(o2);
    }
    {
        struct Foo {
            explicit Foo(int&&) {}
        };

        opt_t<int> o(1);
        opt_t<Foo> o2(std::move(o));
        ASSERT_TRUE(o2);

        opt_t<int> o3;
        opt_t<Foo> o4(std::move(o3));

        ASSERT_FALSE(o4);
    }
}

#undef opt_t

}  // namespace core_optional_ctor_ut
