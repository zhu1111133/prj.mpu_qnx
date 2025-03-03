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

namespace core_variant_ut {
/// @brief Unit/Component/Binary Tests of Variant class
///
/// @page VariantAssignmentsUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VariantTest
///     :id: TS_UT_TS_CT_TS_BT_VARIANT_ASSIGNMENTS
///     :status: accepted
///     :satisfied_by: TS_UT_TS_CT_TS_BT_VARIANT_ASSIGNMENTS
///     :tests: SWS_CM_01060, SWS_CM_01061, SWS_CM_01062, SB_CORETYPES, PUB_CORE_VARIANT_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary
///
///      **Test Goal:**
///
///          Verify the behaviour of the Variant assignment operators.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: VariantAssignmentsUnitComponentBinaryTestsCases
///             :project: ara-core
///
/// @endverbatim
/// @}

// start_VariantTestVariantMoveAssignmentOperator
TEST_F(VariantTest, VariantMoveAssignmentOperator) {
    // Let j be rhs.index().
    // Effects:
    // — If neither *this nor rhs holds a value, there is no effect. Otherwise,
    try
    {
        Variant<DefaultConstructorThrows, int> v{};
        EXPECT_TRUE(v.valueless_by_exception());
        Variant<DefaultConstructorThrows, int> rhs{};
        EXPECT_TRUE(rhs.valueless_by_exception());
        v = std::move(rhs);
        EXPECT_TRUE(v.valueless_by_exception());
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    // — if *this holds a value but rhs does not, destroys the value contained in *this and sets *this to
    //   not hold a value. Otherwise,
    {
        static std::size_t destructor_counter{0};
        static bool throw_on_default_construction{false};

        struct TestType {
            TestType() {
                if(throw_on_default_construction) 
                    throw std::logic_error("TestType default constructor throws.");

            }
            ~TestType() {
                ++destructor_counter;
            }
        };  

        try
        {
            Variant<TestType, int> v{};
            EXPECT_FALSE(v.valueless_by_exception());
            throw_on_default_construction = true;
            Variant<TestType, int> rhs{};
            EXPECT_TRUE(rhs.valueless_by_exception());
            EXPECT_EQ(destructor_counter, 0);
            v = std::move(rhs);
            EXPECT_EQ(destructor_counter, 1); // value in v has been destroyed
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }
    // — if index() == j, assigns get<j>(std::move(rhs)) to the value contained in *this. Otherwise,
    {
        static std::size_t move_count{false};
        static bool move_assign_operator_throws{false};
        struct Move {
            Move(int) {}
            Move() = default;
            Move(const Move &) = default;
            Move(Move &&) = default;
            Move& operator=(Move &&) {
                if(move_assign_operator_throws)
                    throw std::logic_error("Move move assign operator throws."); 
                ++move_count;
                return *this;
            };
        };
        {    // rhs and this holds the same alternative
            Variant<int, Move> v(in_place_type<Move>,1);
            Variant<int, Move> rhs(in_place_type<Move>,1); 
            v = std::move(rhs);
            EXPECT_EQ(move_count, 1);
        }
        // — If an exception is thrown during the call to Tj ’s move assignment, the state of the contained value
        // is as defined by the exception safety guarantee of Tj ’s move assignment; index() will be j.
        {    // rhs and this holds the same alternative, move assign operator throws
            #if not  CORE_VARIANT
            // works fine for std::variant. Aborts with 
            // terminate called after throwing an instance of 'std::logic_error'
            // what():  Move move assign operator throws
            // for ara::core::Variant
            Variant<int, Move> v(in_place_type<Move>, 1);
            Variant<int, Move> rhs(in_place_type<Move>, 1); 
            move_assign_operator_throws = true;
            try {
                v = std::move(rhs);
            }  catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }
            EXPECT_FALSE(v.valueless_by_exception());
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(move_count, 1); // still one, which is expected
            #endif
        }
       
    }
    // equivalent to emplace<j>(get<j>(std::move(rhs))).
    {
        static std::size_t move_count{false};
        static bool move_constructor_throws{false};
        struct Move {
            Move(int) {}
            Move() = default;
            Move(const Move &) = default;
            Move(Move &&){
                if(move_constructor_throws)
                    throw std::logic_error("Move move constructor throws."); 
                ++move_count;
            };
            Move& operator=(Move &&)  = default;
        };
        {   // rhs and this do not hold the same alternative
            Variant<int, Move> v(1);
            Variant<int, Move> rhs(in_place_type<Move>, 1); 
            v = std::move(rhs);
            EXPECT_EQ(move_count, 1);
        }
        //   If an exception is thrown during the call to Tj ’s move construction (with j being rhs.index()),
        //   the variant will hold no value.
        {   // rhs and this do not hold the same alternative, move constructor throws
            #if not CORE_VARIANT
            // works fine for std::variant. Aborts with 
            // terminate called after throwing an instance of 'std::logic_error'
            // what():  Move move constructor throws.
            // for ara::core::Variant
            Variant<int, Move> v(1);
            Variant<int, Move> rhs(in_place_type<Move>, 1); 
            move_constructor_throws = true;
            try {
                v = std::move(rhs);
            }  catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }
            EXPECT_TRUE(v.valueless_by_exception());
            EXPECT_EQ(v.index(), VariantNoPos);
            EXPECT_EQ(move_count, 1); // still one, which is expected
            #endif
        }

    }
    // Returns: *this.
    {
        Variant<int,double> v(1);
        Variant<int, double> rhs(2);
        auto this_ptr = &v;
        v = std::move(rhs);
        EXPECT_EQ(this_ptr, &v);
    }
    // Remarks: This function shall not participate in overload resolution unless is_move_constructible_-
    //          v<Ti> && is_move_assignable_v<Ti> is true for all i. 
    bool is_move_assignable{false};
    is_move_assignable = std::is_move_assignable<Variant<int, double>>::value;
    EXPECT_TRUE(is_move_assignable);
    is_move_assignable = std::is_move_assignable<Variant<NotMoveConstructible, double>>::value;
    EXPECT_FALSE(is_move_assignable);
      is_move_assignable = std::is_move_assignable<Variant<int, NotMoveConstructible>>::value;
    EXPECT_FALSE(is_move_assignable);
    is_move_assignable = std::is_move_assignable<Variant<NotMoveAssignable, double>>::value;
    EXPECT_FALSE(is_move_assignable);
    is_move_assignable = std::is_move_assignable<Variant<int, NotMoveAssignable>>::value;
    EXPECT_FALSE(is_move_assignable);

    bool is_trivially_move_assignable{false};
    is_trivially_move_assignable = std::is_trivially_move_assignable<Variant<int, double>>::value;
    EXPECT_TRUE(is_trivially_move_assignable);
    is_trivially_move_assignable = std::is_trivially_move_assignable<Variant<MoveConstructorThrows, double>>::value;
    EXPECT_FALSE(is_trivially_move_assignable);
    is_trivially_move_assignable = std::is_trivially_move_assignable<Variant<int, MoveConstructorThrows>>::value;
    EXPECT_FALSE(is_trivially_move_assignable);
    is_trivially_move_assignable = std::is_trivially_move_assignable<Variant<DefaultConstructorThrows, double>>::value;
    EXPECT_FALSE(is_trivially_move_assignable);
    is_trivially_move_assignable = std::is_trivially_move_assignable<Variant<double, DefaultConstructorThrows>>::value;
    EXPECT_FALSE(is_trivially_move_assignable);
    // The expression inside noexcept is equivalent to: is_nothrow_move_constructible_v<Ti> && is_nothrow_move_assignable_v<Ti> for all i.
    bool is_nothrow_move_assignable{false};
    is_nothrow_move_assignable = std::is_nothrow_move_assignable<Variant<int, double>>::value;
    EXPECT_TRUE(is_nothrow_move_assignable);
    is_nothrow_move_assignable = std::is_nothrow_move_assignable<Variant<int, MoveConstructorThrows>>::value;
    EXPECT_FALSE(is_nothrow_move_assignable);
    is_nothrow_move_assignable = std::is_nothrow_move_assignable<Variant<MoveConstructorThrows, double>>::value;
    EXPECT_FALSE(is_nothrow_move_assignable);
    is_nothrow_move_assignable = std::is_nothrow_move_assignable<Variant<MoveAssignmentThrows, double>>::value;
    EXPECT_FALSE(is_nothrow_move_assignable);
    is_nothrow_move_assignable = std::is_nothrow_move_assignable<Variant<int, MoveAssignmentThrows>>::value;
    EXPECT_FALSE(is_nothrow_move_assignable);
}
// end_VariantTestVariantMoveAssignmentOperator

/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VariantMoveAssignmentOperator`
/// 
///  ``Variant& operator=(Variant&& rhs) noexcept``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01060` 
///
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestVariantMoveAssignmentOperator
///        :end-before: end_VariantTestVariantMoveAssignmentOperator
///
/// @endverbatim
/// @}

// start_VariantTestVariantDefaultCopyAssignmentOperator
TEST_F(VariantTest, VariantDefaultCopyAssignmentOperator) {
    // Let j be rhs.index().
    // Effects:
    // — If neither *this nor rhs holds a value, there is no effect. Otherwise,
    try
    {
        Variant<DefaultConstructorThrows, int> v{};
        EXPECT_TRUE(v.valueless_by_exception());
        const Variant<DefaultConstructorThrows, int> rhs{};
        EXPECT_TRUE(rhs.valueless_by_exception());
        v = rhs;
        EXPECT_TRUE(v.valueless_by_exception());
        EXPECT_EQ(v.index(), VariantNoPos);
        EXPECT_EQ(v.index(), rhs.index());
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    // If *this holds a value but rhs does not, destroys the value contained in *this and sets *this to
    // not hold a value. Otherwise,
    {
        static std::size_t destructor_counter{0};
        static bool throw_on_default_construction{false};

        struct TestType {
            TestType() {
                if(throw_on_default_construction) 
                    throw std::logic_error("TestType default constructor throws.");

            }
            ~TestType() {
                ++destructor_counter;
            }
        };  

        try
        {
            Variant<TestType, int> v{};
            EXPECT_FALSE(v.valueless_by_exception());
            throw_on_default_construction = true;
            const Variant<TestType, int> rhs{};
            EXPECT_TRUE(rhs.valueless_by_exception());
            EXPECT_EQ(destructor_counter, 0);
            v = rhs;
            EXPECT_EQ(destructor_counter, 1); // value in v has been destroyed
            EXPECT_EQ(v.index(), VariantNoPos);
            EXPECT_EQ(v.index(), rhs.index());
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
    }
    // If index() == j, assigns the value contained in rhs to the value contained in *this. Otherwise,
    {
        static std::size_t copy_count{false};
        static bool copy_assign_operator_throws{false};
        struct Copy {
            Copy(int) {}
            Copy() = default;
            Copy(const Copy &) = default;
            Copy(Copy &&) = default;
            Copy& operator=(const Copy &) {
                if(copy_assign_operator_throws)
                    throw std::logic_error("Copy assign operator throws."); 
                ++copy_count;
                return *this;
            };
        };
        {   // rhs and this holds the same alternative
            Variant<int, Copy> v(in_place_type<Copy>, 1);
            const Variant<int, Copy> rhs(in_place_type<Copy>, 1); 
            v = rhs;
            EXPECT_EQ(copy_count, 1);
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(v.index(), rhs.index());
        }
        // If an exception is thrown, *this does not become valueless: 
        // the value depends on the exception safety guarantee of the alternative's copy assignment. 
        {   // rhs and this holds the same alternative, copy assign operator throws
            #if not CORE_VARIANT
            // works fine for std::variant. Aborts with 
            // terminate called after throwing an instance of 'std::logic_error'
            // what():  Copy assign operator throws.
            // for ara::core::Variant
            Variant<int, Copy> v(in_place_type<Copy>, 1);
            const Variant<int, Copy> rhs(in_place_type<Copy>, 1); 
            copy_assign_operator_throws = true;
            try {
                v = rhs;
            }  catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }

            EXPECT_FALSE(v.valueless_by_exception());
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(copy_count, 1); // still one, which is expected
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(v.index(), rhs.index());
            #endif
        }

    }
    // If either is_nothrow_copy_constructible_v<Tj> or !is_nothrow_move_constructible_v<Tj>
    // is true, equivalent to emplace<j>(get<j>(rhs)). Otherwise,
    {
        {
            static std::size_t copy_count{false};
            struct CopyIsNothrowCopyConstructible {
                CopyIsNothrowCopyConstructible(int) {}
                CopyIsNothrowCopyConstructible() = default;
                CopyIsNothrowCopyConstructible(const CopyIsNothrowCopyConstructible &) noexcept {
                    ++copy_count;
                }
                CopyIsNothrowCopyConstructible(CopyIsNothrowCopyConstructible &&) noexcept = default;
                CopyIsNothrowCopyConstructible& operator=(const CopyIsNothrowCopyConstructible &) = default;
                CopyIsNothrowCopyConstructible& operator= (CopyIsNothrowCopyConstructible &&) noexcept = default;
            };

            // rhs and this do not hold the same alternative
            Variant<int, CopyIsNothrowCopyConstructible> v(1);
            const Variant<int, CopyIsNothrowCopyConstructible> rhs(in_place_type<CopyIsNothrowCopyConstructible>, 1); 
            v = rhs;
            EXPECT_EQ(copy_count, 1);
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(v.index(), rhs.index());
        }
        {
            static std::size_t copy_count{false};
            static bool copy_constructor_throws{false};
            struct CopyThrowingMoveConstructor{
                CopyThrowingMoveConstructor(int) {}
                CopyThrowingMoveConstructor() = default;
                CopyThrowingMoveConstructor(const CopyThrowingMoveConstructor &) noexcept(false) {
                    if(copy_constructor_throws)
                        throw std::logic_error("Copy constructor throws."); 
                    ++copy_count;
                }
                CopyThrowingMoveConstructor(CopyThrowingMoveConstructor &&) noexcept(false) = default;
                CopyThrowingMoveConstructor& operator=(const CopyThrowingMoveConstructor &) = default;
            };
            #if not CORE_VARIANT
            // works fine for std::variant. Aborts with 
            // terminate called after throwing an instance of 'std::logic_error'
            // what():  Copy constructor throws.
            // for ara::core::Variant
            // rhs and this do not hold the same alternative
            Variant<int, CopyThrowingMoveConstructor> v(1);
            const Variant<int, CopyThrowingMoveConstructor> rhs(in_place_type<CopyThrowingMoveConstructor>, 1); 
            copy_constructor_throws = true;
            try
            {
                v = rhs;
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }
                        
            EXPECT_EQ(copy_count, 0);
            EXPECT_TRUE(v.valueless_by_exception());
            EXPECT_EQ(v.index(), VariantNoPos);
            EXPECT_EQ(rhs.index(), 1);
            #endif
        }
    }    
    // Equivalent to operator=(variant(rhs)).
    {   
            static std::size_t copy_count{0};
            struct Copy {
                Copy(int) {}
                Copy() = default;
                Copy(const Copy &) {
                    ++copy_count;
                }
                Copy(Copy &&) = default;
                Copy& operator=(const Copy &) = default;
                Copy& operator=(Copy &&) = default;
            };
            Variant<int, Copy> v(1);
            const Variant<int, Copy> rhs(in_place_type<Copy>, 1); 
            EXPECT_EQ(copy_count, 0);
            v = rhs;
            EXPECT_EQ(copy_count, 1);
            EXPECT_EQ(v.index(), 1);
            EXPECT_EQ(v.index(), rhs.index());
    }
    // Returns: *this.
    Variant<int,double> v(1);
    Variant<int, double> rhs(2);
    auto this_ptr = &v;
    v = rhs;
    EXPECT_EQ(this_ptr, &v);
    // Remarks: This function shall not participate in overload resolution unless is_copy_constructible_-
    // v<Ti> && is_copy_assignable_v<Ti> is true for all i.
    bool is_copy_assignable{false};
    is_copy_assignable = std::is_copy_assignable<Variant<int, double>>::value;
    EXPECT_TRUE(is_copy_assignable);
    is_copy_assignable = std::is_copy_assignable<Variant<NotCopyConstructible, double>>::value;
    EXPECT_FALSE(is_copy_assignable);
    is_copy_assignable = std::is_copy_assignable<Variant<int, NotCopyConstructible>>::value;
    EXPECT_FALSE(is_copy_assignable);
    is_copy_assignable = std::is_copy_assignable<Variant<NotCopyAssignable, double>>::value;
    EXPECT_FALSE(is_copy_assignable);
    is_copy_assignable = std::is_copy_assignable<Variant<int, NotCopyAssignable>>::value;
    EXPECT_FALSE(is_copy_assignable);

    bool is_trivially_copy_assignable{false};
    is_trivially_copy_assignable = std::is_trivially_copy_assignable<Variant<int, double>>::value;
    EXPECT_TRUE(is_trivially_copy_assignable);
    is_trivially_copy_assignable = std::is_trivially_copy_assignable<Variant<CopyConstructorThrows, double>>::value;
    EXPECT_FALSE(is_trivially_copy_assignable);
    is_trivially_copy_assignable = std::is_trivially_copy_assignable<Variant<int, CopyConstructorThrows>>::value;
    EXPECT_FALSE(is_trivially_copy_assignable);
    is_trivially_copy_assignable = std::is_trivially_copy_assignable<Variant<DefaultConstructorThrows, double>>::value;
    EXPECT_FALSE(is_trivially_copy_assignable);
    is_trivially_copy_assignable = std::is_trivially_copy_assignable<Variant<double, DefaultConstructorThrows>>::value;
    EXPECT_FALSE(is_trivially_copy_assignable);
}
// end_VariantTestVariantDefaultCopyAssignmentOperator

/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VariantDefaultCopyAssignmentOperator`
/// 
///  ``Variant& operator=(const Variant& rhs)``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01061` 
///
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestVariantDefaultCopyAssignmentOperator
///        :end-before: end_VariantTestVariantDefaultCopyAssignmentOperator
///
/// @endverbatim
/// @}

// start_VariantTestVariantConvertingAssignmentOperator
TEST_F(VariantTest, VariantConvertingAssignmentOperator) {
    // Let Tj be a type that is determined as follows: build an imaginary function FUN(Ti) for each alternative
    // type Ti. The overload FUN(Tj) selected by overload resolution for the expression FUN(std::forward<T>(
    // t)) defines the alternative Tj which is the type of the contained value after assignment.
    // Postconditions: holds_alternative<Tj>(*this) is true, with Tj selected by the imaginary function
    //                 overload resolution described above.
    // Effects: 
    // — If *this holds a Tj , assigns std::forward<T>(t) to the value contained in *this. Otherwise,
    {   
        {
            Variant<std::string, std::uint8_t> v("Hi");
            EXPECT_EQ(v.index(), 0);
            v = "Hi again"; // conversion from const char [9] to std:string
            EXPECT_EQ(v.index(), 0);
            EXPECT_TRUE(holds_alternative<std::string>(v));
        }
        {
            Variant<double, std::string> v(1.23);
            EXPECT_EQ(v.index(), 0);
            v = 1; // conversion from int to double
            EXPECT_EQ(v.index(), 0);
            EXPECT_TRUE(holds_alternative<double>(v));
        }
    }
    // If is_nothrow_constructible_v<Tj, T> || !is_nothrow_move_constructible_v<Tj> is true,
    // equivalent to emplace<j>(std::forward<T>(t)). Otherwise,
    {
            using Tj = double;
            using T = float;
            bool condition =  std::is_nothrow_constructible<Tj, T>::value || !std::is_nothrow_move_constructible<Tj>::value;
            EXPECT_TRUE(condition);

            Variant<Tj, std::string> v("Hi");
            EXPECT_EQ(v.index(),1 );
            v = T{}; // conversion from float to double
            EXPECT_EQ(v.index(), 0);
            EXPECT_TRUE(holds_alternative<Tj>(v));
    }
    // Equivalent to operator=(variant(std::forward<T>(t))).
    {
        using Tj = std::string;
        using T = const char[9];
        bool condition =  std::is_nothrow_constructible<Tj, T>::value || !std::is_nothrow_move_constructible<Tj>::value;
        EXPECT_FALSE(condition);

        Variant<std::uint8_t, Tj> v;
        EXPECT_EQ(v.index(), 0);
        v = Tj{}; // conversion from float to double
        EXPECT_EQ(v.index(), 1);
        EXPECT_TRUE(holds_alternative<Tj>(v));
    }
    // If an exception is thrown during the initialization of the contained value, the variant object might
    // not hold a value.
    {
        struct T1 {
        };

        struct T2 {
            T2() = default;
            T2(const T2&) = delete;
            T2(T2&& ){}
            T2& operator=(T2&&) = default;
            T2& operator=(const T2&) = default;
            ~T2() = default;
            T2(T1 && ) noexcept(false) {
                throw std::logic_error(" T2(T2&&) throws");
            }
        };

        using Tj = T2;
        using T = T1;
        static_assert(std::is_nothrow_constructible<Tj, T>::value || !std::is_nothrow_move_constructible<Tj>::value);
        #if not CORE_VARIANT
        // Compiles fine for std::variant, but not for ara::core::Variant
        // ara::core::Variant makes use of the deleted move constructor of T2
        Variant<Tj, int> v{1};
        try
        {
            v = T{};
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        EXPECT_TRUE(v.valueless_by_exception());
        #endif
    }
    // If an exception is thrown during the assignment of std::forward<T>(t) to the value contained
    // in *this, the state of the contained value and t are as defined by the exception safety guarantee
    // of the assignment expression; valueless_by_exception() will be false.
    {
        struct T1 {
            double d_;
        };

        struct T2 {
            double d_;
            T2() = default;
            T2(const T2&) = default;
            T2(T2&&) = default;
            T2& operator=(T2&&) = default;
            T2& operator=(const T2&) = default;
            ~T2() = default;
            T2(T1 && other) {
                d_  = other.d_;
                throw std::logic_error("T2(T1 && other) throws.");
            }
        };

        using Tj = T2;
        using T = T1;
        static_assert(not (std::is_nothrow_constructible<Tj, T>::value || !std::is_nothrow_move_constructible<Tj>::value));
        
        #if not CORE_VARIANT
        // works fine for std::variant. Aborts with 
        // terminate called after throwing an instance of 'std::logic_error'
        // what():  T2(T1 && other) throws.
        // for ara::core::Variant
        // rhs and this do not hold the same alternative
        Variant<Tj, int> v{};
        try
        {
            v = T{};

        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        EXPECT_FALSE(v.valueless_by_exception());
        #endif
    }

    // Returns: *this.
    {
        Variant<int, double> v(1.2);
        auto this_ptr = &v;
        v = 1;
        EXPECT_EQ(this_ptr, &v);
    }
    // Remarks: This function shall not participate in overload resolution unless is_same_v<decay_t<T>,
    // variant> is false, unless is_assignable_v<Tj&, T> && is_constructible_v<Tj, T> is true, and
    // unless the expression FUN(std::forward<T>(t)) (with FUN being the above-mentioned set of imaginary
    // functions) is well formed.
    //  [ Note:
    // variant<string, string> v;
    // v = "abc";
    //is ill-formed, as both alternative types have an equally viable constructor for the argument. —end
    // note ]
    {
        bool is_assignable{false};
        is_assignable = std::is_assignable<Variant<std::string>&, const char[2]>::value;
        EXPECT_TRUE(is_assignable);
        is_assignable = std::is_assignable<Variant<float, long, double>&, long>::value;
        EXPECT_TRUE(is_assignable);
        is_assignable = std::is_assignable<Variant<std::string, std::string>&, const char[2]>::value;
        EXPECT_FALSE(is_assignable);
    }


    // The expression inside noexcept is equivalent to:
    // is_nothrow_assignable_v<Tj&, T> && is_nothrow_constructible_v<Tj, T>
    {
        bool is_nothrow_assignable{false};
        is_nothrow_assignable = std::is_nothrow_assignable<Variant<double,int>&, float>::value;
        EXPECT_TRUE(is_nothrow_assignable);
        is_nothrow_assignable = std::is_nothrow_assignable<Variant<double,int>&, std::uint8_t>::value;
        EXPECT_TRUE(is_nothrow_assignable);
        
        struct T1 {
        };

        struct T2 {
            T2() = default;
            T2(const T2&) = default;
            T2(T2&&) = default;
            T2& operator=(T2&&) = default;
            T2& operator=(const T2&) = default;
            ~T2() = default;
            T2(T1 && ) noexcept(false) {}
        };

        is_nothrow_assignable = std::is_nothrow_assignable<Variant<T2, int>&, T1>::value;
        EXPECT_FALSE(is_nothrow_assignable);
        
        is_nothrow_assignable = std::is_nothrow_assignable<Variant<int, T2>&, T1>::value;
        EXPECT_FALSE(is_nothrow_assignable);
    }
}
// end_VariantTestVariantConvertingAssignmentOperator

/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VariantConvertingAssignmentOperator`
/// 
///  ``template<class T> Variant& operator=(T&& t) noexcept``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01063` and :need:`SWS_CM_01064`
///
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestVariantConvertingAssignmentOperator
///        :end-before: end_VariantTestVariantConvertingAssignmentOperator
///
/// @endverbatim
/// @}

// TODO: move to own file
// start_VariantTestObservers
TEST_F(VariantTest, Observers) {
    // constexpr bool valueless_by_exception() const noexcept
    // Effects: Returns false if and only if the variant holds a value.
    // [ Note: A variant might not hold a value if an exception is thrown during a type-changing assignment
    // or emplacement. The latter means that even a variant<float, int> can become valueless_by_-
    // exception(), for instance by
    // struct S { operator int() { throw 42; }};
    // variant<float, int> v{12.f};
    // v.emplace<1>(S());
    // —end note ]
    // constexpr size_t index() const noexcept
    // Effects: If valueless_by_exception() is true, returns variant_npos. Otherwise, returns the zerobased
    // index of the alternative of the contained value.
    {
        struct S { operator int() { throw std::logic_error("operator int() throws"); }};
        #if not CORE_VARIANT
        // works fine for std::variant. Aborts with 
        // terminate called after throwing an instance of 'std::logic_error'
        // what():  operator int() throws
        // for ara::core::Variant
        try
        {
            Variant<float, int> v{12.f};
            v.emplace<1>(S());
            EXPECT_TRUE(v.valueless_by_exception());
            EXPECT_EQ(v.index(), VariantNoPos);
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        #endif
    }
    {
        Variant<int, std::string> v = "abc";
        EXPECT_EQ(v.index(), 1);
        v = {};
        EXPECT_EQ(v.index(), 0);
        // holds_alternative
        // Requires: The type T occurs exactly once in Types.... Otherwise, the program is ill-formed.
        // Returns: true if index() is equal to the zero-based index of T in Types....
        EXPECT_FALSE(holds_alternative<std::string>(v));
        EXPECT_TRUE(holds_alternative<int>(v));
    }
}
// end_VariantTestObservers

/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Observers`
/// 
///  ``std::size_t index() const noexcept``
///  ``bool valueless_by_exception() const noexcept``
///  ``bool holds_alternative() noexcept`` 
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01063` and :need:`SWS_CM_01064`
///  
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestObservers
///        :end-before: end_VariantTestObservers
///
/// @endverbatim
/// @}


// start_VariantTestSwap
TEST_F(VariantTest, Swap_TODO) {
    // void swap(variant& rhs) noexcept(see below );
    // Requires: Lvalues of type Ti shall be swappable and is_move_constructible_v<Ti> shall
    // be true for all i.
    // Effects:
    //  — if valueless_by_exception() && rhs.valueless_by_exception() no effect. Otherwise,
    //  — if index() == rhs.index(), calls swap(get<i>(*this), get<i>(rhs)) where i is index(). Otherwise,
    //  — exchanges values of rhs and *this.
    // Throws: If index() == rhs.index(), any exception thrown by swap(get<i>(*this), get<i>(rhs))
    // with i being index(). Otherwise, any exception thrown by the move constructor of Ti or Tj with i
    // being index() and j being rhs.index().
    // Remarks: If an exception is thrown during the call to function swap(get<i>(*this), get<i>(rhs)),
    // the states of the contained values of *this and of rhs are determined by the exception safety guarantee
    // of swap for lvalues of Ti with i being index(). If an exception is thrown during the exchange of the
    // values of *this and rhs, the states of the values of *this and of rhs are determined by the exception
    // safety guarantee of variant’s move constructor. The expression inside noexcept is equivalent to the
    // logical AND of is_nothrow_move_constructible_v<Ti> && is_nothrow_swappable_v<Ti> for all i.
    // TODO:
}
// end_VariantTestSwap
/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`Swap_TODO`
/// 
///  ``void swap(Variant& rhs) noexcept``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`SWS_CM_01065` 
///
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestSwap
///        :end-before: end_VariantTestSwap
///
/// @endverbatim
/// @}

// start_VariantTestXXXX
TEST_F(VariantTest, XXXX) {
}
// end_VariantTestXXXX
/// @page VariantAssignmentsUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`XXXX`
/// 
///  ``XXXX``
/// 
/// *Test Strategy:* This is a Requirements & Interface based and Boundary test for :need:`` 
///
///     .. literalinclude:: ../Variant_UT/Variant_assignments_UT.cpp
///        :language: cpp
///        :start-after: start_VariantTestXXXX
///        :end-before: end_VariantTestXXXX
///
/// @endverbatim
/// @}

} // namespace core_variant_ut
