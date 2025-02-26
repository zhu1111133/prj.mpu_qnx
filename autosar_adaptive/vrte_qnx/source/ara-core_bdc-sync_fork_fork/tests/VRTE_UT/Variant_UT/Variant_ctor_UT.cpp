// ===========================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the
// communication of its contents to others without express authorization is
// prohibited. Offenders will be held liable for the payment of damages. All
// rights reserved in the event of the grant of a patent, utility model or
// design.
// ===========================================================================

#include "Variant_common_UT.h"

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace core_variant_ut {
/// @brief Unit/Component/Binary Tests of Variant class
///
/// @page VariantCtorUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VariantTest
///     :id: TS_UT_TS_CT_TS_BT_VARIANT_CTOR
///     :status: accepted
///     :satisfied_by: TS_UT_TS_CT_TS_BT_VARIANT_CTOR
///     :tests: SWS_CM_01050, SWS_CM_01051, SWS_CM_01052, SWS_CM_01053, SWS_CM_01054, SWS_CM_01055, SWS_CM_01056, SWS_CM_01057,
///             SWS_CM_01058, SWS_CM_01059, SB_CORETYPES, PUB_CORE_VARIANT_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary
///
///      **Test Goal:**
///
///          Verify the behaviour of the Variant constructors.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: VariantCtorUnitComponentBinaryTestsCases
///             :project: ara-core
///
/// @endverbatim
/// @}

// start_VariantTestDefaultConstructor
TEST_F(VariantTest, DefaultConstructor) {
    // Effects: Constructs a variant holding a value-initialized value of type T0
    {
        // Boundary: Variant of one alternative
        Variant<T0> a;

        // Postconditions: valueless_by_exception() is false and index() is 0
        EXPECT_FALSE(a.valueless_by_exception());
        EXPECT_EQ(a.index(), 0);

        // The expression inside noexcept is equivalent to is_nothrow_default_constructible<T0>::value
        bool is_nothrow_constructible = std::is_nothrow_constructible<Variant<T0>>::value;
        EXPECT_TRUE(is_nothrow_constructible); 
        is_nothrow_constructible = std::is_nothrow_constructible<Variant<DefaultConstructorThrows>>::value;
        EXPECT_FALSE(is_nothrow_constructible);
    }

    {
        Variant<T0, float, std::string> a;

        // Postconditions: valueless_by_exception() is false and index() is 0
        EXPECT_FALSE(a.valueless_by_exception());
        EXPECT_EQ(a.index(), 0);

        // The expression inside noexcept is equivalent to is_nothrow_default_constructible<T0>::value
        bool  is_nothrow_constructible = std::is_nothrow_constructible<Variant<T0, float, std::string>>::value;
        EXPECT_TRUE(is_nothrow_constructible); 
        is_nothrow_constructible = std::is_nothrow_constructible<Variant<DefaultConstructorThrows, float, std::string>>::value;
        EXPECT_FALSE(is_nothrow_constructible);
    }

    // Throws: Any exception thrown by the value-initialization of T0
    std::string exception_message;
    try {
        Variant<DefaultConstructorThrows, float, std::string> b;
        EXPECT_TRUE(b.valueless_by_exception());
    } catch (const std::exception & ex) {
        exception_message = ex.what();
    }
    EXPECT_EQ(exception_message, std::string("default constructor throws logic_error"));

    // This function shall not participate in overload resolution unless is_default_constructible<T0>::value is true
    #if CORE_VARIANT // std::variant does not compile which is also making sure that the default constructor does not participate in overload resolution
    bool is_default_constructible = std::is_default_constructible<Variant<NotDefaultConstructible, float, std::string>>::value;
    EXPECT_FALSE(is_default_constructible);
    #endif
}
// end_VariantTestDefaultConstructor
/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`DefaultConstructor`
/// 
///  :cpp:func:`ara::core::Variant::Variant`
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01051` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestDefaultConstructor
///        :end-before: end_VariantTestDefaultConstructor
///
/// @endverbatim
/// @}

// start_VariantTestMoveConstructor
TEST_F(VariantTest, MoveConstructor) {
    // Effects: If w holds a value, initializes the variant to hold the same alternative as w and direct-initializes
    // the contained value. Otherwise, initializes the variant to not hold a value.
    {   // Boundary: Variant of one alternative
        Variant<int> a(42);
        Variant<int> b(std::move(a)); 
        EXPECT_EQ(a.index(), 0);
        EXPECT_EQ(b.index(), 0);
    }
    {   // First alternative 
        Variant<int, float, std::string> a(42);
        Variant<int, float, std::string> b(std::move(a)); 
        EXPECT_EQ(a.index(), 0);
        EXPECT_EQ(b.index(), 0);
    }
    {   // Second alternative 
        Variant<int, float, std::string> a(3.14f);
        Variant<int, float, std::string> b(std::move(a)); 
        EXPECT_EQ(a.index(), 1);
        EXPECT_EQ(b.index(), 1);
    }
    {   // Third alternative
        Variant<int, float, std::string> a(std::string("hi"));
        Variant<int, float, std::string> b(std::move(a)); 
        EXPECT_EQ(a.index(), 2);
        EXPECT_EQ(b.index(), 2);
    }
    {
        // Throws: Any exception thrown by move-constructing any Ti for all i.
        // This block of test code works fine for std::variant but not for 
        // ara::core::Variant. The process aborts for ara::core::Variant with message:
        // Terminate called after throwing an instance of 'std::logic_error'
        // what():  move constructor throws logic_error
        // Aborted
        #if not CORE_VARIANT
        Variant<double, std::string, MoveConstructorThrows> a(1.1);
        std::string exception_message;
        try{
            a = MoveConstructorThrows{1};
        }
        catch (const std::logic_error& ex){
            exception_message = ex.what();
        }
        EXPECT_EQ(exception_message, std::string("move constructor throws logic_error"));

        EXPECT_EQ(a.index(), VariantNoPos);
        EXPECT_TRUE(a.valueless_by_exception());

        Variant<double, std::string, MoveConstructorThrows> b(std::move(a)); 
        EXPECT_EQ(b.index(), VariantNoPos);
        EXPECT_TRUE(b.valueless_by_exception());
        #endif
    }
    {
        // Remarks: The expression inside noexcept is equivalent to the logical AND of is_nothrow_move_-
        // constructible_v<Ti> for all i. This function shall not participate in overload resolution unless
        // is_move_constructible_v<Ti> is true for all i.

        // all alternatives are nothrow move constructible
        bool is_nothrow_move_constructible = std::is_nothrow_move_constructible<Variant<int, double>>::value;
        EXPECT_TRUE(is_nothrow_move_constructible);
        // first alternative is not nothrow move constructible
        is_nothrow_move_constructible = std::is_nothrow_move_constructible<Variant<MoveConstructorThrows, double>>::value;
        EXPECT_FALSE(is_nothrow_move_constructible);
        // second alternative is not nothrow move constructible
        is_nothrow_move_constructible = std::is_nothrow_move_constructible<Variant<double, MoveConstructorThrows>>::value;
        EXPECT_FALSE(is_nothrow_move_constructible);
        // middle alternative is not nothrow move constructible
        is_nothrow_move_constructible = std::is_nothrow_move_constructible<Variant<double, MoveConstructorThrows, int>>::value;
        EXPECT_FALSE(is_nothrow_move_constructible);

        // all alternatives are move constructible
        bool is_move_constructible = std::is_move_constructible<Variant<int, double>>::value;
        EXPECT_TRUE(is_move_constructible);
        // first alternative is not move constructible
        is_move_constructible = std::is_nothrow_move_constructible<Variant<NotMoveConstructible, double>>::value;
        EXPECT_FALSE(is_move_constructible);
        // second alternative is not move constructible
        is_move_constructible = std::is_nothrow_move_constructible<Variant<double, NotMoveConstructible>>::value;
        EXPECT_FALSE(is_move_constructible);
        // middle alternative is not move constructible
        is_nothrow_move_constructible = std::is_nothrow_move_constructible<Variant<double, NotMoveConstructible, int>>::value;
        EXPECT_FALSE(is_move_constructible);
    }
}
// end_VariantTestMoveConstructor

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MoveConstructor`
/// 
///  :cpp:func:`void ara::core::Variant::Variant(Variant &&)`
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01052` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestMoveConstructor
///        :end-before: end_VariantTestMoveConstructor
///
/// @endverbatim
/// @}

// start_VariantTestCopyConstructor
TEST_F(VariantTest, CopyConstructor) {
    // Effects: If other holds a value, initializes the variant to hold the same alternative as other and direct-initializes
    // the contained value with. Otherwise, initializes the variant to not hold a value.
    {   // Boundary: Variant of one alternative
        const Variant<int> v(42);
        Variant<int> copy_of_v(v); 
        EXPECT_EQ(v.index(), 0);
        EXPECT_EQ(copy_of_v.index(), 0);
    }
    { 
        const Variant<int, float, std::string> v(42);
        Variant<int, float, std::string> copy_of_v(v); 
        EXPECT_EQ(v.index(), 0);
        EXPECT_EQ(copy_of_v.index(), 0);
    }
    {
        const Variant<int, float, std::string> v(3.14f);
        Variant<int, float, std::string> copy_of_v(v); 
        EXPECT_EQ(v.index(), 1);
        EXPECT_EQ(copy_of_v.index(), 1);
    }
    {
        const Variant<int, float, std::string> v(std::string("string"));
        Variant<int, float, std::string> copy_of_v(v); 
        EXPECT_EQ(v.index(), 2);
        EXPECT_EQ(copy_of_v.index(), 2);
    }
    {
        // Throws: Any exception thrown by direct-initializing any Ti for all i
        // This block of test code works fine for std::variant but not for 
        // ara::core::Variant. The process aborts for ara::core::Variant with message:
        // terminate called after throwing an instance of 'std::logic_error'
        // what():  copy constructor throws logic_error
        // Aborted
        #if not CORE_VARIANT
        Variant<double, std::string, CopyConstructorThrows> v(1.1);
        std::string exception_message;
        try{
            v = CopyConstructorThrows{1};
        }
        catch (const std::logic_error& ex){
            exception_message = ex.what();
        }
        EXPECT_EQ(exception_message, std::string("copy constructor throws logic_error"));

        EXPECT_EQ(v.index(), VariantNoPos);
        EXPECT_TRUE(v.valueless_by_exception());

        Variant<double, std::string, CopyConstructorThrows> copy_of_v(v); 
        EXPECT_EQ(copy_of_v.index(), VariantNoPos);
        EXPECT_TRUE(copy_of_v.valueless_by_exception());
        #endif
    }
    { 
        // This function shall not participate in overload resolution unless is_copy_constructible_-
        // v<Ti> is true for all i.
        // all types are copy constructible 
        bool is_copy_constructible = std::is_copy_constructible<Variant<double, float, int>>::value;
        EXPECT_TRUE(is_copy_constructible);
        // first type in variant is NotCopyConstructible
        is_copy_constructible = std::is_copy_constructible<Variant<NotCopyConstructible, double>>::value;
        EXPECT_FALSE(is_copy_constructible);
        // last type in in variant is NotCopyConstructible
        is_copy_constructible = std::is_copy_constructible<Variant<double, NotCopyConstructible>>::value;
        EXPECT_FALSE(is_copy_constructible);
        // the middle type is NotCopyConstructible
        is_copy_constructible = std::is_copy_constructible<Variant<double, NotCopyConstructible, int>>::value;
        EXPECT_FALSE(is_copy_constructible);
    }
}
// end_VariantTestCopyConstructor

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CopyConstructor`
/// 
///  :cpp:func:`void ara::core::Variant::Variant(Variant const&)`
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01053` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestCopyConstructor
///        :end-before: end_VariantTestCopyConstructor
///
/// @endverbatim
/// @}

// start_VariantTestConvertingConstructor
TEST_F(VariantTest, ConvertingConstructor) {
    // Let Tj be a type that is determined as follows: build an imaginary function FUN(Ti) for each alternative
    // type Ti. The overload FUN(Tj ) selected by overload resolution for the expression FUN(std::forward<T>(
    // t)) defines the alternative Tj which is the type of the contained value after construction.
    // Effects: Initializes *this to hold the alternative type Tj and direct-initializes the contained value as if
    // direct-non-list-initializing it with std::forward<T>(t).
    // Postconditions: holds_alternative<Tj >(*this) is true.
    {   // conversion from int to double
        Variant<double, std::string> v(42);
        EXPECT_TRUE(holds_alternative<double>(v));
        EXPECT_FALSE(holds_alternative<std::string>(v));
    }
    {   // conversion from const char[2] to string
        Variant<float, std::string> v("hi");
        EXPECT_TRUE(holds_alternative<std::string>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }

    // Throws: Any exception thrown by the initialization of the selected alternative Tj.
    std::string exception_message;
    try {
        Variant<ConvertingConstructorThrows, std::string> v(42);
        EXPECT_TRUE(v.valueless_by_exception());
    } catch(const std::exception & ex) {
        exception_message = ex.what();
    }
    
    EXPECT_EQ(exception_message, std::string("converting constructor throws throws logic_error"));

    // Remarks: This function shall not participate in overload resolution unless is_same_v<decay_t<T>,
    // variant> is false, unless decay_t<T> is neither a specialization of in_place_type_t nor a special-
    // ization of in_place_index_t, unless is_constructible_v<Tj , T> is true, and unless the expression
    // FUN(std::forward<T>(t)) (with FUN being the above-mentioned set of imaginary functions) is well
    // formed.
    // Variant<string, string> v("abc"); is ill-formed, as both alternative types have an 
    // equally viable constructor for the argument.

    bool is_constructible = std::is_constructible<Variant<std::string, std::string>, const char[2]>::value;
    EXPECT_FALSE(is_constructible);
    is_constructible = std::is_constructible<Variant<std::string, std::string>, std::string>::value;
    EXPECT_FALSE(is_constructible);

    // The expression inside noexcept is equivalent to is_nothrow_constructible_v<Tj , T>.
    bool is_nothrow_constructible = std::is_nothrow_constructible<float, int>::value;
    EXPECT_TRUE(is_nothrow_constructible);
    is_nothrow_constructible = std::is_nothrow_constructible<Variant<float, std::string>, int>::value;
    EXPECT_TRUE(is_nothrow_constructible);
}
// end_VariantTestConvertingConstructor

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ConvertingConstructor`
/// 
///  ``template<typename T> Variant(T &&)``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01054` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestConvertingConstructor
///        :end-before: end_VariantTestConvertingConstructor
///
/// @endverbatim
/// @}

// start_VariantTestExplicitConvertingConstructorWithSpecifiedAlternative
TEST_F(VariantTest, ExplicitConvertingConstructorWithSpecifiedAlternative) {
    // Effects: Initializes the contained value as if direct-non-list-initializing an object of type T with the
    // arguments std::forward<Args>(args)....
    // Postconditions: holds_alternative<T>(*this) is true.
    {
        Variant<std::string, int, float> v{in_place_type<std::string>, 4, 'A'};
        EXPECT_TRUE(holds_alternative<std::string>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }

    {
        Variant<int, std::string, float> v{in_place_type<std::string>, 4, 'A'};
        EXPECT_TRUE(holds_alternative<std::string>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }
    {
        Variant<int, float, std::string> v{in_place_type<std::string>, 4, 'A'};
        EXPECT_TRUE(holds_alternative<std::string>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }


    // Throws: Any exception thrown by calling the selected constructor of T.
    // This block of test code works fine for std::variant but not for 
    // ara::core::Variant. The process aborts for ara::core::Variant with message:
    // terminate called after throwing an instance of 'std::length_error'
    // what():  basic_string::_M_create
    // Aborted
    #if not CORE_VARIANT 
    std::string exception_message;
    try {
        Variant<int, std::string> v(in_place_type<std::string>, std::numeric_limits<std::size_t>::max(),'A');
        EXPECT_TRUE(v.valueless_by_exception());
    } catch(const std::exception & ex) {
        exception_message = ex.what();
    }
    
    #ifdef __QNX__
    EXPECT_EQ(exception_message, std::string("basic_string"));
    #else
    EXPECT_EQ(exception_message, std::string("basic_string::_M_create"));
    #endif
    #endif

    // Remarks: This function shall not participate in overload resolution unless there is exactly one occurrence
    // of T in Types... and is_constructible_v<T, Args...> is true.

    // is_constructible_v<T, Args...> is true but T occurs more then once
    bool T_is_constructible =  std::is_constructible<int, int>::value;
    EXPECT_TRUE(T_is_constructible);
    bool variant_is_constructible = std::is_constructible<Variant<int, int>, in_place_type_t<int>, int>::value;
    EXPECT_FALSE(variant_is_constructible);

    // T occurs exactly once
    variant_is_constructible = std::is_constructible<Variant<int, double>, in_place_type_t<int>, int>::value;
    EXPECT_TRUE(variant_is_constructible);

    // is_constructible_v<T, Args...> is false
    T_is_constructible = std::is_constructible<std::string, int, T0>::value;
    EXPECT_FALSE(T_is_constructible);
    variant_is_constructible = std::is_constructible<Variant<std::string, double>, in_place_type_t<std::string>, int, T0>::value;
    EXPECT_FALSE(variant_is_constructible);
}
// end_VariantTestExplicitConvertingConstructorWithSpecifiedAlternative

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ExplicitConvertingConstructorWithSpecifiedAlternative`
/// 
///   ``template< class T, class... Args > explicit Variant ( std::in_place_type_t<T> , Arg&&... )``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01055` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestExplicitConvertingConstructorWithSpecifiedAlternative
///        :end-before: end_VariantTestExplicitConvertingConstructorWithSpecifiedAlternative
///
/// @endverbatim
/// @}

// start_VariantTestExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList
TEST_F(VariantTest, ExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList) {
    // Effects: Initializes the contained value as if direct-non-list-initializing an object of type T with the
    // arguments il, std::forward<Args>(args)....
    // Postconditions: holds_alternative<T>(*this) is true

    {
        Variant<IlArgsStruct, int, float> v{in_place_type<IlArgsStruct>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_TRUE(holds_alternative<IlArgsStruct>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }

    {
        Variant<int, IlArgsStruct, float> v{in_place_type<IlArgsStruct>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_TRUE(holds_alternative<IlArgsStruct>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }
    {
        Variant<int, float, IlArgsStruct> v{in_place_type<IlArgsStruct>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_TRUE(holds_alternative<IlArgsStruct>(v));
        EXPECT_FALSE(holds_alternative<int>(v));
        EXPECT_FALSE(holds_alternative<float>(v));
    }

    // Throws: Any exception thrown by calling the selected constructor of T.
    std::string exception_message;
    try {
        Variant<int, float, IlArgsStructThrows> v{in_place_type<IlArgsStructThrows>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_TRUE(v.valueless_by_exception());
    } catch(const std::exception & ex) {
        exception_message = ex.what();
    }
    
    EXPECT_EQ(exception_message, std::string("IlArgsStructThrows logic_error"));

    // Remarks: This function shall not participate in overload resolution unless there is exactly one occurrence
    // of T in Types... and is_constructible_v<T, initializer_list<U>&, Args...> is true.
    
    // is_constructible_v<T, initializer_list<U>&, Args...> is true but T occurs more then once
    bool T_is_constructible =  std::is_constructible<IlArgsStruct, std::initializer_list<int>, int, int>::value;
    EXPECT_TRUE(T_is_constructible);
    bool variant_is_constructible = std::is_constructible<Variant<IlArgsStruct, IlArgsStruct>, in_place_type_t<IlArgsStruct>, std::initializer_list<int>, int, int>::value;
    EXPECT_FALSE(variant_is_constructible);

    // T occurs exactly once
    variant_is_constructible = std::is_constructible<Variant<IlArgsStruct, double>, in_place_type_t<IlArgsStruct>, std::initializer_list<int>, int, int>::value;
    EXPECT_TRUE(variant_is_constructible);

    // is_constructible_v<T, initializer_list<U>&, Args... is false
    T_is_constructible = std::is_constructible<IlArgsStruct, std::initializer_list<T0>, T0>::value;
    EXPECT_FALSE(T_is_constructible);
    variant_is_constructible = std::is_constructible<Variant<IlArgsStruct, double>, in_place_type_t<IlArgsStruct>, std::initializer_list<T0>, T0>::value;
    EXPECT_FALSE(variant_is_constructible);
}
// end_VariantTestExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList`
///
///   ``template< class T, class U, class... Args > explicit Variant ( std::in_place_type_t<T> , std::initializer_list<U> , Arg&&... )``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01056` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList
///        :end-before: end_VariantTestExplicitConvertingConstructorWithSpecifiedAlternativeAndInitializerList
///
/// @endverbatim
/// @}

// start_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndex
TEST_F(VariantTest, ExplicitConvertingConstructorWithAlternativeSpecifiedByIndex) {
    // Effects: Initializes the contained value as if direct-non-list-initializing an object of type TI with the
    // arguments std::forward<Args>(args)....
    // Postconditions: index() is I.

    {
        constexpr std::size_t I = 0;
        Variant<std::string, int, float> v{in_place_index<I>, 4, 'A'};
        EXPECT_EQ(v.index(), I);
    }
    {
        constexpr std::size_t I = 1;
        Variant<int, std::string, float> v{in_place_index<I>, 4, 'A'};
        EXPECT_EQ(v.index(), I);
    }
    {
        constexpr std::size_t I = 2;
        Variant<int, float, std::string> v{in_place_index<I>, 4, 'A'};
        EXPECT_EQ(v.index(), I);
    }

    // Throws: Any exception thrown by calling the selected constructor of TI.
    // This block of test code works fine for std::variant but not for 
    // ara::core::Variant. The process aborts for ara::core::Variant with message:
    // terminate called after throwing an instance of 'std::length_error'
    // what():  basic_string::_M_create
    // Aborted
    #if not CORE_VARIANT
    std::string exception_message;
    try {
        Variant<int, std::string> v(in_place_index<1>, std::numeric_limits<std::size_t>::max(),'A');
        EXPECT_TRUE(v.valueless_by_exception());
    } catch(const std::exception & ex) {
        exception_message = ex.what();
    }
    
    #ifdef __QNX__
    EXPECT_EQ(exception_message, std::string("basic_string"));
    #else
    EXPECT_EQ(exception_message, std::string("basic_string::_M_create"));
    #endif
    #endif

    // Remarks: This function shall not participate in overload resolution unless
    // — I is less than sizeof...(Types) and
    // — is_constructible_v<TI , Args...> is true

    // is_constructible_v<TI , Args...> is true and I is equals than sizeof...(Types)
    bool T_is_constructible =  std::is_constructible<std::string, int, char>::value;
    EXPECT_TRUE(T_is_constructible);
    bool variant_is_constructible = std::is_constructible<Variant<int, float, std::string>, in_place_index_t<3>, int, char>::value;
    EXPECT_FALSE(variant_is_constructible);

    // is_constructible_v<TI , Args...> is true and I is greater than sizeof...(Types)
    variant_is_constructible = std::is_constructible<Variant<int, float, std::string>, in_place_index_t<4>, int, char>::value;
    EXPECT_FALSE(variant_is_constructible);

    // is_constructible_v<TI , Args...> is false and I is less than sizeof...(Types)
    T_is_constructible =  std::is_constructible<std::string, T0>::value;
    EXPECT_FALSE(T_is_constructible);
    variant_is_constructible = std::is_constructible<Variant<int, float, std::string>, in_place_index_t<2>, T0>::value;
    EXPECT_FALSE(variant_is_constructible);
}
// end_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndex

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ExplicitConvertingConstructorWithAlternativeSpecifiedByIndex`
///
///      ``template< std::size_t I, class... Args > explicit Variant ( std::in_place_index_t<I> , Arg&&... )``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01057` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndex
///        :end-before: end_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndex
///
/// @endverbatim
/// @}

// start_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList
TEST_F(VariantTest, ExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList) {
    // Effects: Initializes the contained value as if direct-non-list-initializing an object of type TI with the
    // arguments il, std::forward<Args>(args)....
    // Postconditions: index() is I.
    {
        constexpr std::size_t I = 0;
        Variant<IlArgsStruct, int, float> v{in_place_index<I>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_EQ(v.index(), I);
    }
    {
        constexpr std::size_t I = 1;
        Variant<int, IlArgsStruct, float> v{in_place_index<I>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_EQ(v.index(), I);
    }
    {
        constexpr std::size_t I = 2;
        Variant<int, float, IlArgsStruct> v{in_place_index<I>, {1,2,3,4,5,6}, 7, 8};
        EXPECT_EQ(v.index(), I);
    }

    // Throws: Any exception thrown by calling the selected constructor of TI.
    std::string exception_message;
    try {
        Variant<int, IlArgsStructThrows> v(in_place_index<1>, {1,2,3,4,5,6}, 7, 8);
        EXPECT_TRUE(v.valueless_by_exception());
    } catch(const std::exception & ex) {
        exception_message = ex.what();
    }
    EXPECT_EQ(exception_message, std::string("IlArgsStructThrows logic_error"));

    // Remarks: This function shall not participate in overload resolution unless
    // — I is less than sizeof...(Types) and
    // — is_constructible_v<TI , initializer_list<U>&, Args...> is true.

    // is_constructible_v<T, initializer_list<U>&, Args...> is true I is equals than sizeof...(Types)
    bool T_is_constructible =  std::is_constructible<IlArgsStruct, std::initializer_list<int>, int, int>::value;
    EXPECT_TRUE(T_is_constructible);
    bool variant_is_constructible = std::is_constructible<Variant<int, float, IlArgsStruct>, in_place_index_t<3>, std::initializer_list<int>, int, int>::value;
    EXPECT_FALSE(variant_is_constructible);

    // is_constructible_v<T, initializer_list<U>&, Args...> is true and I is greater than sizeof...(Types)
    variant_is_constructible = std::is_constructible<Variant<int, float, IlArgsStruct>, in_place_index_t<4>, std::initializer_list<int>, int, int>::value;
    EXPECT_FALSE(variant_is_constructible);

    // is_constructible_v<TI , Args...> is false and I is less than sizeof...(Types)
    T_is_constructible = std::is_constructible<IlArgsStruct, std::initializer_list<T0>, T0>::value;
    EXPECT_FALSE(T_is_constructible);
    variant_is_constructible = std::is_constructible<Variant<int, float, IlArgsStruct>, in_place_index_t<2>, std::initializer_list<T0>, T0>::value;
    EXPECT_FALSE(variant_is_constructible);
}
// end_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList
/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList`
///
///   ``template< std::size_t I, class U, class... Args > explicit Variant ( std::in_place_index_t<I> , std::initializer_list<U> , Arg&&... )``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01058` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList
///        :end-before: end_VariantTestExplicitConvertingConstructorWithAlternativeSpecifiedByIndexAndInitializerList
///
/// @endverbatim
/// @}

// start_VariantTestDestructor
TEST_F(VariantTest, Destructor) {
    // Effects: If valueless_by_exception() is false, destroys the currently contained value.

    static bool tracking_destructor_destructor_called = false;  
    struct  TrackingDestructor {
    ~TrackingDestructor() {
            tracking_destructor_destructor_called = true;
        }
    };

    {   
        EXPECT_FALSE(tracking_destructor_destructor_called);
        // If valueless_by_exception() is false
        Variant<TrackingDestructor, int, double> v; // T0 is active
        EXPECT_EQ(v.valueless_by_exception(), false);
        EXPECT_FALSE(tracking_destructor_destructor_called);
    }

    EXPECT_TRUE(tracking_destructor_destructor_called);

    tracking_destructor_destructor_called = false;
    struct  TrackingDestructorConstructorThrows {
    TrackingDestructorConstructorThrows() {
        throw std::logic_error("Tracking destructor constructor throws");
    }
    ~TrackingDestructorConstructorThrows() {
            tracking_destructor_destructor_called = true;
        }
    };

    {
        // If valueless_by_exception() is true
        try {
            EXPECT_FALSE(tracking_destructor_destructor_called);
            Variant<TrackingDestructorConstructorThrows, int, double> v; // T0 is active
            EXPECT_TRUE(v.valueless_by_exception());
        } catch (const std::exception & ex) {

        }
        EXPECT_FALSE(tracking_destructor_destructor_called);
    }
    // Remarks: If is_trivially_destructible_v<Ti> == true for all Ti then this destructor shall be a
    // trivial destructor
    bool is_trivially_destructible = std::is_trivially_destructible<Variant<int, double, float>>::value;
    EXPECT_TRUE(is_trivially_destructible);
    
    is_trivially_destructible = std::is_trivially_destructible<Variant<TrackingDestructor, int, float>>::value;
    EXPECT_FALSE(is_trivially_destructible);

    is_trivially_destructible = std::is_trivially_destructible<Variant<int, TrackingDestructor, float>>::value;
    EXPECT_FALSE(is_trivially_destructible);
    
    is_trivially_destructible = std::is_trivially_destructible<Variant<int, float, TrackingDestructor>>::value;
    EXPECT_FALSE(is_trivially_destructible);
}
// end_VariantTestDestructor

/// @page VariantCtorUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Destructor`
///
///  :cpp:func:`ara::core::Variant::~Variant`
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01059` 
///
///     .. literalinclude:: ../Variant_UT/Variant_ctor_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestDestructor
///        :end-before: end_VariantTestDestructor
///
/// @endverbatim
/// @}

} // namespace core_variant_ut
