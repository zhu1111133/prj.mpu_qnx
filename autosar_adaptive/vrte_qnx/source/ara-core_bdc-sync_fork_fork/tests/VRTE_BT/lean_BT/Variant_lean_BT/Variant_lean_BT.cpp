//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <vector>

#include "ara/core/initialization.h"
#include "ara/core/variant.h"
#include "ban_heap.h"


class InitListClass {
   public:
    InitListClass(std::initializer_list<int> il, float a) : il_(il), a_(a) {
    }
    std::initializer_list<int> il_;
    float a_;
};

void TestVariantClass() {

// Class Variant public APIs
// Constructors

    // Variant() = default;
    {
        ara::core::Variant<int, double> test_variant{};
    }
    // Variant(const in_place_index_t<N>& index, CTorArguments&&... args) noexcept
    {
        float test_val{3.14f};
        ara::core::Variant<int, float, double> test_variant{ara::core::in_place_index_t<1>{}, test_val};
    }
    // explicit Variant(in_place_index_t<ClassIndex> index, std::initializer_list<U> f_inir, CTorArguments&&... f_args)
    {
        ara::core::Variant<int, float, InitListClass> test_variant{ara::core::in_place_index_t<2>{}, {1,2,3}, 3.14f};
    }
    // Variant(const in_place_type_t<T>& type, CTorArguments&&... args) noexcept;
    {
        int test_val{2};
        ara::core::Variant<int, float> test_variant{ara::core::in_place_type_t<int>{}, test_val};
    }
    // explicit Variant(in_place_type_t<T>, std::initializer_list<U> f_inir, CTorArguments&&... f_args)
    {
        ara::core::Variant<int, float, InitListClass> test_variant{ara::core::in_place_type_t<InitListClass>{}, {1,2,3}, 3.14f};
    }
    // Variant(const Variant& rhs) noexcept
    {
        const ara::core::Variant<int, float> copy_variant;
        ara::core::Variant<int, float> test_variant1{copy_variant};

        // tests (m_type_index != INVALID_VARIANT_INDEX) case in variant.inl for Variant(const Variant& rhs) noexcept
        ara::core::Variant<int, float, std::string> test_variant2{3.14f};
        const ara::core::Variant<int, float, std::string> testingVariant = test_variant2;  // compiler optimizes the copy assign away into a copy ctor call
    }
    // Variant(Variant&& rhs) noexcept
    {
        ara::core::Variant<int, float> test_variant{std::move(ara::core::Variant<int, float>{3.14f})};
    }
    // Variant(T&& rhs) noexcept
    {
        ara::core::Variant<int, float> test_variant{2};
    }

// Operator=

    // Variant& operator=(const Variant& rhs) noexcept;
    {
        const ara::core::Variant<int, float> copy_variant{3.14f};
        ara::core::Variant<int, float> test_variant1;
        test_variant1 = copy_variant;

        ara::core::Variant<int, float> test_variant2{3.14f};
        test_variant2 = test_variant1;

        // N == index case in variant_internal.hpp for call_at_index<N, T, args..>::copy()
        ara::core::Variant<float, int> test_variant3{2.11f};
        ara::core::Variant<float, int> test_variant4{0.611f};
        test_variant4 = test_variant3;
    }
    // Variant& operator=(Variant&& rhs) noexcept
    {
        ara::core::Variant<int, float> move_variant{3.14f};
        ara::core::Variant<int, float> test_variant1;
        test_variant1 = std::move(move_variant);

        ara::core::Variant<int, float> test_variant2{2.11f};
        test_variant2 = std::move(test_variant1);

        // N == index case in variant_internal.hpp for call_at_index<N, T, args..>::move()
        ara::core::Variant<int, float> test_variant3{11};
        ara::core::Variant<int, float> test_variant4{1};
        test_variant4 = std::move(test_variant3);
    }
    // operator=(T&& rhs) noexcept
    {
        ara::core::Variant<int, float> test_variant1;
        test_variant1 = 1;
        test_variant1 = 3.14f;

        ara::core::Variant<int, float> test_variant2 = 3.14f;
        test_variant2 = static_cast<int>(2); // static cast to avoid implicit-cast by compiler
    }

// Emplace

    // template <std::size_t TypeIndex, typename... CTorArguments> void emplace(CTorArguments&&... args) noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant;
        test_variant.emplace<2>("TestString");
    }
    // template <typename T, typename... CTorArguments> void emplace(CTorArguments&&... args) noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant;
        test_variant.emplace<std::string>("TestString");
        test_variant.emplace<int>(1);
    }
    // template <std::size_t ClassIndex, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)
    {
        float test_val = 7.8f;
        ara::core::Variant<int, float, InitListClass> test_variant;
        test_variant.emplace<2>({4, 5, 6}, test_val);
    }
    // template <class T, class U, class... CTorArguments> void emplace(std::initializer_list<U> f_inir, CTorArguments&&... f_args)
    {
        float test_val = 7.8f;
        ara::core::Variant<int, float, InitListClass> test_variant;
        test_variant.emplace<InitListClass>({4, 5, 6}, test_val);
    }

// Emplace At Index

    // template <std::size_t TypeIndex, typename... CTorArguments> void emplace_at_index(CTorArguments&&... args) noexcept
    {
        float test_val = 7.8f;
        ara::core::Variant<int, float, std::string> test_variant;
        test_variant.emplace_at_index<1>(test_val);
    }

// Get At Index

    // typename internal::get_type_at_index<0, TypeIndex, Types...>::type* get_at_index() noexcept;
    {
        int test_val{1};
        ara::core::Variant<int, float, std::string> test_variant;
        test_variant.emplace<int>(test_val);
        auto outPtr1 = test_variant.get_at_index<0>();
        auto outPtr2 = test_variant.get_at_index<1>(); // nullptr case
    }
    // const typename internal::get_type_at_index<0, TypeIndex, Types...>::type* get_at_index() const noexcept;
    {
        float test_val{3.14f};
        //ara::core::Variant<int, float, std::string> test_variant;
        //test_variant.emplace<float>(test_val);
        //const ara::core::Variant<int, float, std::string> testingVariant = test_variant;
        const ara::core::Variant<int, float, std::string> testingVariant{test_val};
        auto outPtr1 = testingVariant.get_at_index<1>();
        auto outPtr2 = testingVariant.get_at_index<2>(); // nullptr case
    }

// Get

    // const T* get() const noexcept
    {
        const ara::core::Variant<int, float, std::string> test_variant1;
        const auto outPtr1 = test_variant1.get<int>();

        const ara::core::Variant<int, float, std::string> test_variant2{"Hello!"};
        const auto outPtr2 = test_variant2.get<std::string>();
    }
    // T* get() noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant1;
        auto outPtr1 = test_variant1.get<std::string>();

        ara::core::Variant<int, float, std::string> test_variant2{3.14f};
        auto outPtr2 = test_variant2.get<float>();
    }

// Get If

    // T* get_if(T* defaultValue) noexcept
    {
        float defaultValue{3.14f};
        // This instance is uninitialized
        ara::core::Variant<int, float, std::string> test_variant1;
        auto outPtr1 = test_variant1.get_if<float>(&defaultValue);

        // This instance is initialized with the same type as the one trying to be retrieved
        ara::core::Variant<int, float, std::string> test_variant2{3.14f};
        auto outPtr2 = test_variant2.get_if<float>(&defaultValue);

        // This instance is initialized with a different type as the one trying to be retrieved
        ara::core::Variant<int, float, std::string> test_variant3{"Hello!"};
        auto outPtr3 = test_variant3.get_if<float>(&defaultValue);
    }
    // const T* get_if(const T* defaultValue) const noexcept
    {
        const float defaultValue{3.14f};
        // This instance is uninitialized
        const ara::core::Variant<int, float, std::string> test_variant1;
        const auto outPtr1 = test_variant1.get_if<float>(&defaultValue);

        // This instance is initialized with the same type as the one trying to be retrieved
        const ara::core::Variant<int, float, std::string> test_variant2{3.14f};
        const auto outPtr2 = test_variant2.get_if<float>(&defaultValue);

        // This instance is initialized with a different type as the one trying to be retrieved
        const ara::core::Variant<int, float, std::string> test_variant3{"Hello!"};
        const auto outPtr3 = test_variant3.get_if<float>(&defaultValue);
    }

// Valueless By Exception

    // constexpr bool valueless_by_exception() const noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant;
        bool outVal = test_variant.valueless_by_exception();
    }

// Index

    // constexpr size_t index() const noexcept
    {
        //int test_val{1};
        ara::core::Variant<int, float, std::string> test_variant(3.14f);
        const size_t outVal = test_variant.index();
    }

// Swap

    // void swap(Variant& rhs) noexcept
    {
        ara::core::Variant<int, float, std::string> lhs;
        ara::core::Variant<int, float, std::string> rhs;
        lhs.swap(rhs);

        ara::core::Variant<int, float, std::string> test_variant1(3.14f);
        ara::core::Variant<int, float, std::string> test_variant2("Hello!");
        test_variant1.swap(test_variant2);
    }

// // Non-member APIs
// Max

    // constexpr T max(const T& a)
    {
        const int a{5};
        int output = ara::core::internal::max(a) ;
    }
    // constexpr T max(const T& a, const T& b)
    {
        const int a{5};
        const int b{6};
        int output = ara::core::internal::max(a, b) ;
    }
    // constexpr T max(const T& a, const T& b, const Targs&... args)
    {
        const int a{5};
        const int b{6};
        const int c{7};
        int output = ara::core::internal::max(a, b, c) ;
    }

// Holds Alternative

    // constexpr bool holds_alternative(const Variant<Types...>& f_variant) noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant{12};
        bool outVal = ara::core::holds_alternative<int>(test_variant);
    }

// Get If

    // constexpr T* get_if(Variant<Types...>* f_variant_ptr) noexcept
    {
        ara::core::Variant<int, float, std::string> test_variant{12};
        auto outVal = ara::core::get_if<int>(&test_variant);
    }
    // constexpr const T* get_if(const Variant<Types...>* f_variant_ptr) noexcept
    {
        const ara::core::Variant<int, float, std::string> test_variant{12};
        const auto outVal = ara::core::get_if<int>(&test_variant);
    }

// Swap

    // void swap(Variant<Ts...>& lhs, Variant<Ts...>& rhs) noexcept(noexcept(lhs.swap(rhs)))
    {
        ara::core::Variant<int, float, std::string> lhs;
        ara::core::Variant<int, float, std::string> rhs;
        ara::core::swap(lhs, rhs);

        ara::core::Variant<int, float, std::string> test_variant1(5);
        ara::core::Variant<int, float, std::string> test_variant2("Hello!");
        ara::core::swap(test_variant1, test_variant2);
    }
}

int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestVariantClass();
    
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
