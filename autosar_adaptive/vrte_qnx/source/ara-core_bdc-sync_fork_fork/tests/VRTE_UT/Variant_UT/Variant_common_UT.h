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

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>
#include <exception>
EXCLUDE_COVERAGE_END

#include "ara/core/variant.h"
#include "ara/core/utility.h"

// ara::core::Variant behaves as *std::variant* 
// CORE_VARIANT toggles the tests to be executed for ara::core::Variant (CORE_VARIANT=1) and std::variant (CORE_VARIANT=0)
#define CORE_VARIANT 0

#if CORE_VARIANT
template< class... Types >
using Variant =  ara::core::Variant<Types...>;
using ara::core::get_if;
using ara::core::holds_alternative;
using ara::core::in_place_type;
using ara::core::in_place_type_t;
using ara::core::in_place_index;
using ara::core::in_place_index_t;
static constexpr std::size_t VariantNoPos = ara::core::INVALID_VARIANT_INDEX;
using ara::core::holds_alternative;
#else
template< class... Types >
using Variant =  std::variant<Types...>;
using std::get_if;
using std::holds_alternative;

using std::in_place_type;
using std::in_place_type_t;
using std::in_place_index;
using std::in_place_index_t;
inline constexpr std::size_t  VariantNoPos = std::variant_npos;
using std::holds_alternative;
#endif

using namespace testing;

extern "C" void abort_handler(int signo);

class VariantTest : public Test {
    void SetUp() override {
        signal(SIGABRT, &abort_handler);
        //GTEST_SKIP() << "Skipping tests for . Tests fail due to incorrect implementation.";
    }

    void TearDown() override {

    }
};

struct T0 {
    constexpr T0() noexcept : i_{24} {}
    int i_;
};

struct DefaultConstructorThrows {
    DefaultConstructorThrows(int) {}
    DefaultConstructorThrows() noexcept(false) {
        throw std::logic_error("default constructor throws logic_error");
    }
    DefaultConstructorThrows(const DefaultConstructorThrows &) {
    }
    DefaultConstructorThrows& operator=(const DefaultConstructorThrows&) = default;
    DefaultConstructorThrows& operator=(DefaultConstructorThrows &&) = default;
    ~DefaultConstructorThrows() {

    }
};

static_assert(not std::is_nothrow_constructible<DefaultConstructorThrows>::value, "DefaultConstructorThrows is nothrow constructible");

struct  ConvertingConstructorThrows {
    ConvertingConstructorThrows(double) noexcept(false) {
         throw std::logic_error("converting constructor throws throws logic_error");
     }
};

struct CopyConstructorThrows {
    CopyConstructorThrows(int) {}
    CopyConstructorThrows() {
    }
    CopyConstructorThrows(const CopyConstructorThrows &) noexcept(false) {
        throw std::logic_error("copy constructor throws logic_error");
    }
    CopyConstructorThrows& operator= (const CopyConstructorThrows&) = default;
};

static_assert(std::is_copy_constructible<CopyConstructorThrows>::value, "CopyConstructorThrows not copy constructible");
static_assert(not std::is_nothrow_copy_constructible<CopyConstructorThrows>::value, "CopyConstructorThrows is nothrow copy constructible");


struct  NotMoveConstructible {
    NotMoveConstructible(NotMoveConstructible &&) = delete;
};

static_assert(not std::is_move_constructible<NotMoveConstructible>::value, "NotMoveConstructible is move constructible");

struct  NotMoveAssignable {
    NotMoveAssignable* operator=(NotMoveAssignable &&) = delete;
};

static_assert(not std::is_move_assignable<NotMoveAssignable>::value, "NotMoveAssignable is move assignable");


struct  NotCopyAssignable {
    NotCopyAssignable* operator=(const NotCopyAssignable &) = delete;
};

static_assert(not std::is_copy_assignable<NotCopyAssignable>::value, "NotCopyAssignable is copy assignable");

struct MoveConstructorThrows {
    MoveConstructorThrows(bool ) {}
    MoveConstructorThrows() {
    }
    MoveConstructorThrows(MoveConstructorThrows &&) noexcept(false) {
        throw std::logic_error("move constructor throws logic_error");
    }
    MoveConstructorThrows& operator= (MoveConstructorThrows&&) = default;
};

static_assert(not std::is_nothrow_move_constructible<NotMoveConstructible>::value, "NotMoveConstructible is nothrow move constructible");

struct MoveAssignmentThrows {
    MoveAssignmentThrows(bool ) {}
    MoveAssignmentThrows() {
    }
    MoveAssignmentThrows(MoveAssignmentThrows &&) noexcept = default;
    MoveAssignmentThrows& operator= (MoveAssignmentThrows&&) noexcept(false) {
        throw std::logic_error("move assignment throws logic_error");
    };
};

struct NotDefaultConstructible {
    NotDefaultConstructible() = delete;
};

static_assert(not std::is_default_constructible<NotDefaultConstructible>::value, "NotDefaultConstructible is default constructible");

struct NotCopyConstructible {
    NotCopyConstructible(const NotCopyConstructible &) = delete;
};

static_assert(not std::is_copy_constructible<NotCopyConstructible>::value,  "NotCopyConstructible is copy constructible");

struct IlArgsStruct {
    std::vector<int> v;
    std::tuple<int, int> t;
    template <class... Args>
    IlArgsStruct(std::initializer_list<int> il, Args&&... args) : v(il), t(std::forward<Args>(args)...) {
    }
};

struct IlArgsStructThrows {
    std::vector<int> v;
    std::tuple<int, int> t;
    template <class... Args>
    IlArgsStructThrows(std::initializer_list<int> il, Args&&... args) : v(il), t(std::forward<Args>(args)...) {
        throw std::logic_error("IlArgsStructThrows logic_error");
    }
};
