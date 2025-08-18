// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/ctx/resolver.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_PLATFORM__UCM_LIB_CTX__RESOLVER_H_
#define UCM_PLATFORM__UCM_LIB_CTX__RESOLVER_H_

#include <cstring>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

//#if !defined(__linux__) && !defined(__CTC__) && !defined(__CODE_COVERAGE_ANNOTATION__)
//#define UCM_RESOLVER_IFUNC_ALLOW 1
//#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ctx {

void symbol_resolver_rst() noexcept;

void* symbol_resolver(const char* name, void* fallback) noexcept;

// clang-format off
template<typename _Func>
class FuncVoid final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ctx__Resolver, funcvoid);
#endif

public:
    using value_type = _Func;

    template<typename _Type,
        std::enable_if_t<std::is_same<_Func, _Type>::value, bool> = true>
    explicit FuncVoid(_Type fptr) noexcept
    {
        using fnctype = void (*)(void);
        static_assert(sizeof(fnctype) == sizeof(void*), "Unsupported pointers");
        fptr_[0] = fptr;
        std::memcpy(vptr_, fptr_, sizeof(void*));
    }

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    FuncVoid(FuncVoid&&)      = default;
    FuncVoid(const FuncVoid&) = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    FuncVoid& operator=(FuncVoid&&)      = default;
    FuncVoid& operator=(const FuncVoid&) = default;

    ~FuncVoid() = default;

    void setrptr(void* rptr) noexcept
    {
        rptr_[0] = rptr;
        std::memcpy(fptr_, rptr_, sizeof(void*));
    }

    void* getvptr() const noexcept { return vptr_[0]; }
    _Func getfptr() const noexcept { return fptr_[0]; }

    static _Func resolve(const char* name, _Func fptr) noexcept
    {
        FuncVoid<_Func> fconv{fptr};
        fconv.setrptr(symbol_resolver(name, fconv.getvptr()));
        return fconv.getfptr();
    }

private:
    void* vptr_[1]{};
    void* rptr_[1]{};
    _Func fptr_[1]{};
};
// clang-format on


}  // namespace ctx
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_PLATFORM__UCM_LIB_CTX__RESOLVER_H_
