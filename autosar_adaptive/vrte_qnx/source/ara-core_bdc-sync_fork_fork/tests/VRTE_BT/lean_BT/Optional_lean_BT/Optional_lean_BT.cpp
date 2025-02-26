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

#include "ara/core/optional.h"

#include <iostream>
#include <vector>
#include <type_traits>

#include "ban_heap.h"
#include "ara/core/initialization.h"
#include "ara/core/string_view.h"
#include "ara/core/string.h"

class NonCopyConstructibleType {
    public:
        NonCopyConstructibleType() = default;
        NonCopyConstructibleType(const NonCopyConstructibleType &) = delete;
        NonCopyConstructibleType(NonCopyConstructibleType &&) = default;
        NonCopyConstructibleType & operator=(const NonCopyConstructibleType &) = default;
        NonCopyConstructibleType & operator=(NonCopyConstructibleType &&) = default;
        explicit NonCopyConstructibleType(int i) : i_{i} {}
        template <class... Args>
        NonCopyConstructibleType(std::initializer_list<int> il, Args&&... args) : il_(il), t_(std::forward<Args>(args)...) {
        }

    private:
        int i_;
        std::initializer_list<int> il_;
        std::tuple<int> t_;
};


static_assert(std::is_default_constructible<NonCopyConstructibleType>::value, "NonCopyConstructibleType is not default constructible");
static_assert(not std::is_copy_constructible<NonCopyConstructibleType>::value, "NonCopyConstructibleType is copy constructible");
static_assert(std::is_move_constructible<NonCopyConstructibleType>::value, "NonCopyConstructibleType is not move constructible");
static_assert(std::is_copy_assignable<NonCopyConstructibleType>::value, "NonCopyConstructibleType is not copy assignable");
static_assert(std::is_move_assignable<NonCopyConstructibleType>::value, "NonCopyConstructibleType is not move assignable");


class NonMoveConstructibleType {
    public:
        NonMoveConstructibleType() = default;
        NonMoveConstructibleType(const NonMoveConstructibleType &) = default;
        NonMoveConstructibleType(NonMoveConstructibleType &&) = delete;
        NonMoveConstructibleType & operator=(const NonMoveConstructibleType &) = default;
        NonMoveConstructibleType & operator=(NonMoveConstructibleType &&) = default;
        explicit NonMoveConstructibleType(int i) : i_{i} {}
        template <class... Args>
        NonMoveConstructibleType(std::initializer_list<int> il, Args&&... args) : il_(il), t_(std::forward<Args>(args)...) {
        }

    private:
        int i_;
        std::initializer_list<int> il_;
        std::tuple<int> t_;
};

static_assert(std::is_default_constructible<NonMoveConstructibleType>::value, "NonMoveConstructibleType is not default constructible");
static_assert(std::is_copy_constructible<NonMoveConstructibleType>::value, "NonMoveConstructibleType is copy constructible");
static_assert(not std::is_move_constructible<NonMoveConstructibleType>::value, "NonMoveConstructibleType is not move constructible");
static_assert(std::is_copy_assignable<NonMoveConstructibleType>::value, "NonMoveConstructibleType is not copy assignable");
static_assert(std::is_move_assignable<NonMoveConstructibleType>::value, "NonMoveConstructibleType is not move assignable");

class NonCopyAssignableType {
    public:
        NonCopyAssignableType() = default;
        NonCopyAssignableType(const NonCopyAssignableType &) = default;
        NonCopyAssignableType(NonCopyAssignableType &&) = default;
        NonCopyAssignableType & operator=(const NonCopyAssignableType &) = delete;
        NonCopyAssignableType & operator=(NonCopyAssignableType &&) = default;
        explicit NonCopyAssignableType(int i) : i_{i} {}
        template <class... Args>
        NonCopyAssignableType(std::initializer_list<int> il, Args&&... args) : il_(il), t_(std::forward<Args>(args)...) {
        }

    private:
        int i_;
        std::initializer_list<int> il_;
        std::tuple<int> t_;
};

static_assert(std::is_default_constructible<NonCopyAssignableType>::value, "NonCopyAssignableType is not default constructible");
static_assert(std::is_copy_constructible<NonCopyAssignableType>::value, "NonCopyAssignableType is copy constructible");
static_assert(std::is_move_constructible<NonCopyAssignableType>::value, "NonCopyAssignableType is not move constructible");
static_assert(not std::is_copy_assignable<NonCopyAssignableType>::value, "NonCopyAssignableType is not copy assignable");
static_assert(std::is_move_assignable<NonCopyAssignableType>::value, "NonCopyAssignableType is not move assignable");

class NonMoveAssignableType {
    public:
        NonMoveAssignableType() = default;
        NonMoveAssignableType(const NonMoveAssignableType &) = default;
        NonMoveAssignableType(NonMoveAssignableType &&) = default;
        NonMoveAssignableType & operator=(const NonMoveAssignableType &) = default;
        NonMoveAssignableType & operator=(NonMoveAssignableType &&) = delete;
        explicit NonMoveAssignableType(int i) : i_{i} {}
        template <class... Args>
        NonMoveAssignableType(std::initializer_list<int> il, Args&&... args) : il_(il), t_(std::forward<Args>(args)...) {
        }

    private:
        int i_;
        std::initializer_list<int> il_;
        std::tuple<int> t_;
};

static_assert(std::is_default_constructible<NonMoveAssignableType>::value, "NonMoveAssignableType is not default constructible");
static_assert(std::is_copy_constructible<NonMoveAssignableType>::value, "NonMoveAssignableType is copy constructible");
static_assert(std::is_move_constructible<NonMoveAssignableType>::value, "NonMoveAssignableType is not move constructible");
static_assert(std::is_copy_assignable<NonMoveAssignableType>::value, "NonMoveAssignableType is not copy assignable");
static_assert(not std::is_move_assignable<NonMoveAssignableType>::value, "NonMoveAssignableType is not move assignable");


class Trivial {
    public:
        Trivial() = default;
        Trivial(const Trivial &) = default;
        Trivial(Trivial &&) = default;
        Trivial & operator=(const Trivial &) = default;
        Trivial & operator=(Trivial &&) = default;
        explicit Trivial(int i) {}
        template <class... Args>
        Trivial(std::initializer_list<int> il, Args&&... args) {
        }

};

class NonTrivialCopyConstructible {
    public:
        NonTrivialCopyConstructible() = default;
        NonTrivialCopyConstructible(const NonTrivialCopyConstructible &) {}
        NonTrivialCopyConstructible(NonTrivialCopyConstructible &&) = default;
        NonTrivialCopyConstructible & operator=(const NonTrivialCopyConstructible &) = default;
        NonTrivialCopyConstructible & operator=(NonTrivialCopyConstructible &&) = default;
        explicit NonTrivialCopyConstructible(int i) {}
        template <class... Args>
        NonTrivialCopyConstructible(std::initializer_list<int> il, Args&&... args) {
        }

};

static_assert(not std::is_trivially_copy_constructible<NonTrivialCopyConstructible>::value,"NonTrivialCopyConstructible is trivially copy constructible");

class NonTrivialMoveConstructible {
    public:
        NonTrivialMoveConstructible() = default;
        NonTrivialMoveConstructible(const NonTrivialMoveConstructible &) = default;
        NonTrivialMoveConstructible(NonTrivialMoveConstructible &&) {}
        NonTrivialMoveConstructible & operator=(const NonTrivialMoveConstructible &) = default;
        NonTrivialMoveConstructible & operator=(NonTrivialMoveConstructible &&) = default;
        explicit NonTrivialMoveConstructible(int i) {}
        template <class... Args>
        NonTrivialMoveConstructible(std::initializer_list<int> il, Args&&... args) {
        }

};

static_assert(not std::is_trivially_move_constructible<NonTrivialMoveConstructible>::value,"NonTrivialMoveConstructible is trivially move constructible");

class NonTrivialCopyAndMoveConstructible {
    public:
        NonTrivialCopyAndMoveConstructible() = default;
        NonTrivialCopyAndMoveConstructible(const NonTrivialCopyAndMoveConstructible &) {};
        NonTrivialCopyAndMoveConstructible(NonTrivialMoveConstructible &&) {}
        NonTrivialCopyAndMoveConstructible & operator=(const NonTrivialCopyAndMoveConstructible &) = default;
        NonTrivialCopyAndMoveConstructible & operator=(NonTrivialCopyAndMoveConstructible &&) = default;
        explicit NonTrivialCopyAndMoveConstructible(int i) {}
        template <class... Args>
        NonTrivialCopyAndMoveConstructible(std::initializer_list<int> il, Args&&... args) {
        }

};

static_assert(not std::is_trivially_copy_constructible<NonTrivialCopyAndMoveConstructible>::value,"NonTrivialCopyAndMoveConstructible is trivially copy constructible");
static_assert(not std::is_trivially_move_constructible<NonTrivialCopyAndMoveConstructible>::value,"NonTrivialCopyAndMoveConstructible is trivially move constructible");

using namespace ara::core;
using namespace ara::core::internal;


template<typename T>
void TestOptionalClass() {
    {
        // constexpr Optional() noexcept = default
        Optional<T>{};
    }
    {
        // constexpr Optional(nullopt_t) noexcept
        Optional<T>{nullopt};
    }
    {
        // constexpr Optional(const Optional& /* other */) = default
        if constexpr (std::is_copy_constructible<T>::value) {
            {
                const Optional<T> a{nullopt};
                Optional<T> o{a};
            }
            {
                const Optional<T> a{1};
                Optional<T> o{a};
            }
        }
    }
    {
        //  constexpr Optional(Optional&& /* other */) = default
        if constexpr (std::is_move_constructible<T>::value) {
            {
                Optional<T> a{nullopt};
                Optional<T> o{std::move(a)};
            }
            {
                Optional<T> a{1};
                Optional<T> o{std::move(a)};
            }
        }
    }
    {
        // constexpr explicit Optional(in_place_t, Args&&... args)
        Optional<T>{in_place, 42}; 
    }
    {
        // constexpr explicit Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
        Optional<T>{in_place, std::initializer_list<int>{1}, 1}; 
    }
    {
        // explicit constexpr Optional(U&& u)
        Optional<T>{std::int8_t{1}};
    }
    
    {   
        // explicit Optional(const Optional<U>& other)
        const Optional<std::int8_t> a{std::int8_t{1}};
        Optional<T>{a}; 
    }
    {
        // Optional(const Optional<U>& other)
        const Optional<String> a{"Hi"};
        Optional<StringView>{a}; 
    }
    {
        // Optional(const Optional<U>& other)
        const Optional<StringView> a{"Hi"};
        Optional<StringView>{a}; 
    }
    
    {
        // explicit Optional(Optional<U>&& other)
        Optional<T>{Optional<std::int8_t>{std::int8_t{1}}}; 
    }
    {
        // Optional(Optional<U>&& other)
        Optional<String>{Optional<StringView>("Hi")};
        Optional<StringView>{Optional<String>("Hi")};
    }
    {
        if constexpr (std::is_copy_assignable<T>::value && std::is_copy_constructible<T>::value) {
            // Optional& operator=(const Optional& /* other */) = default;
            {
                const Optional<T> a{nullopt};
                Optional<T> o{nullopt};
                o = a;
            }
            {
                const Optional<T> a{1};
                Optional<T> o{1};
                o = a;
            }
            {
                const Optional<T> a{nullopt};
                Optional<T> o{1};
                o = a;
            }
            {
                const Optional<T> a{1};
                Optional<T> o{nullopt};
                o = a;
            }
            
        }
    }
    {
        if constexpr (std::is_move_assignable<T>::value && std::is_move_constructible<T>::value) {
            // Optional& operator=(Optional&& /* other */) = default;
            {
                Optional<T> a{nullopt};
                Optional<T> o{nullopt};
                o = std::move(a);
            }
            {
                Optional<T> a{1};
                Optional<T> o{1};
                o = std::move(a);
            }
            {
                Optional<T> a{nullopt};
                Optional<T> o{1};
                o = std::move(a);
            }
            {
                Optional<T> a{1};
                Optional<T> o{nullopt};
                o = std::move(a);
            }
        }
    
    }
    {
        // Optional& operator=(U&& other)
        {
            Optional<std::int8_t> a{1};
            a = 2;
        }
        {
            Optional<std::int8_t> a;
            a = 1;
        }
    }
    {
        // Optional& operator=(U&& other) 
        {
            Optional<StringView> a{"Hi"};
            Optional<String> o{};
            o = std::move(a);

        }
        {
            Optional<String> a{"Hi"};
            Optional<StringView> o;
            o = std::move(a);
        }
        {
            Optional<String> a{nullopt};
            Optional<StringView> o{"Hi"};
            o = std::move(a);
        }
        {
            Optional<String> a{"Hi"};
            Optional<StringView> o{"Hi"};
            o = std::move(a);
        }

    }
    {
        // Optional& operator=(const Optional<U>& other)
        {
            const Optional<StringView> a{"Hi"};
            Optional<String> o{};
            o = a;

        }
        {
            const Optional<String> a{"Hi"};
            Optional<StringView> o;
            o = a;
        }
        {
            const Optional<String> a{nullopt};
            Optional<StringView> o{"Hi"};
            o = a;
        }
        {
            const Optional<String> a{"Hi"};
            Optional<StringView> o{"Hi"};
            o = a;
        }
    }
    {
        // T& emplace(Args&&... args)
        Optional<T>{}.emplace(1);
    }
    {
        // T& emplace(std::initializer_list<U> il, Args&&... args)
        Optional<T>{}.emplace(std::initializer_list<int>{1},1);
    }
    {
        // void swap(Optional& other) noexcept
        {
            Optional<int> a;
            Optional<int> b;
            a.swap(b);
        }
        {
            Optional<int> a;
            Optional<int> b(1);
            a.swap(b);
        }
        {
            Optional<int> a(1);
            Optional<int> b;
            a.swap(b);
        }
        {
            Optional<int> a(1);
            Optional<int> b(1);
            a.swap(b);
        }
    }
    {
        // constexpr const T* operator-> const
        const Optional<String> o{"Hi"};
        o->size();
    }
    {
        // constexpr const T* operator-> 
        Optional<String>{"Hi"}->size();
    }
    {
        //constexpr T&& operator*() && 
        *Optional<T>{1};
    }
    {
        //constexpr const T&& operator*()
        const Optional<T> o{1};
        *std::move(o);

    }
    { 
        //constexpr bool has_value() const noexcept
        Optional<T>{}.has_value();
    }   
    {
        // constexpr T value_or(U&& val) const& 
        {
            const Optional<int> o{};
            o.value_or(2);
        }
        {
            const Optional<int> o{1};
            o.value_or(2);
        }
    }
    {
        // constexpr T value_or(U&& val)
        Optional<int>{}.value_or(1);
        Optional<int>{1}.value_or(2);
    }
}

void TestOptionalComparisonOperator() {
    {
        Optional<int> lhs{1};
        Optional<std::int8_t> rhs{2};
        lhs == rhs;
        lhs != rhs;
        lhs < rhs;
        lhs <= rhs;
        lhs > rhs;
        lhs >= rhs;
    }
    {
        Optional<int> lhs{nullopt};
        lhs == nullopt;
        lhs != nullopt;
        lhs < nullopt;
        lhs <= nullopt;
        lhs > nullopt;
        lhs >= nullopt;
    }
    {
        Optional<int> rhs{1};
        nullopt == rhs;
        nullopt != rhs;
        nullopt < rhs;
        nullopt <= rhs;
        nullopt > rhs;
        nullopt >= rhs;
    }
    {
        Optional<int> lhs{1};
        lhs == 2;
        lhs != 2;
        lhs < 2;
        lhs <= 2;
        lhs > 2;
        lhs >= 2;
    }
    {
        Optional<int> rhs{1};
        2 == rhs;
        2 != rhs;
        2 < rhs;
        2 <= rhs;
        2 > rhs;
        2 >= rhs;
    }
}

void TestOptionalSwap() {
    {
        Optional<int> a;
        Optional<int> b;
        swap(a,b);
        a.has_value();
    }
    {
        Optional<int> a;
        Optional<int> b(1);
        swap(a,b);
    }
    {
        Optional<int> a(1);
        Optional<int> b;
        swap(a,b);
    }
    {
        Optional<int> a(1);
        Optional<int> b(1);
        swap(a,b);
    }
}

struct A
{
    explicit A(int) {
    }
};

struct B
{
    template <class... Args>
    B(std::initializer_list<int> il, Args&&... args) {
    }
};

void TestMakeOptional() {
    //  constexpr Optional<std::decay_t<T>> make_optional(T&& v)
    make_optional<int>(1);

    // constexpr Optional<T> make_optional(Args&&... args)
    make_optional<A>(1);
    
    // constexpr Optional<T> make_optional(std::initializer_list<U> il, Args&&... args)
    make_optional<B>({1,2,3});
} 

int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestOptionalClass<NonCopyConstructibleType>();
    TestOptionalClass<const NonCopyConstructibleType>();
    TestOptionalClass<NonMoveConstructibleType>();
    TestOptionalClass<const NonMoveConstructibleType>();
    TestOptionalClass<NonMoveAssignableType>();
    TestOptionalClass<const NonMoveAssignableType>();
    TestOptionalClass<NonCopyAssignableType>();
    TestOptionalClass<const NonCopyAssignableType>();
    TestOptionalClass<Trivial>();
    TestOptionalClass<const Trivial>();
    TestOptionalClass<NonTrivialCopyConstructible>();
    TestOptionalClass<const NonTrivialCopyConstructible>();
    TestOptionalClass<NonTrivialMoveConstructible>();
    TestOptionalClass<const NonTrivialMoveConstructible>();
    TestOptionalClass<NonTrivialCopyAndMoveConstructible>();
    TestOptionalClass<const NonTrivialCopyAndMoveConstructible>();
    TestOptionalComparisonOperator();
    TestOptionalSwap();
    TestMakeOptional();

    // hash(Optional<int>{1}) == hash(Optional<int>{1});
    std::hash<Optional<int>> hash{};
    hash(Optional<int>{1}) == hash(Optional<int>{1});
    hash(Optional<int>{1}) == hash(Optional<int>{});

    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
