//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// (c) [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gtest/gtest.h>

#include <algorithm>  // otherwise error when calling std::all_of on Linux

#include "ara/core/core_error_domain.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/variant_internal.hpp"
#include "ara/core/optional.h"
#include "ara/core/optional_error.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"
EXCLUDE_COVERAGE_END

#define private public
#include "init/resolver.cpp"   // NOLINT (build/include)
#include "init/scanner.cpp"    // NOLINT (build/include)
#include "initialization.cpp"  // NOLINT (build/include)
#undef private

#include <ara/core/initialization.h>

using namespace ara::core;

/// @brief InitDeinit Unit Test
///
/// @defgroup INITDEINIT_UNIT_TEST InitDeinit Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InitDeinit_UT
///     :id: TS_UNIT_INITDEINIT
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_INITDEINIT
///     :tests: SC_ARA_CORE_InitializationFramework, SWS_CORE_10001, SWS_CORE_10002
///
///     **Test Scope**
///
///     | InitDeinit Framework functions are tested.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: InitDeinit_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

extern int g_init_count;
extern int g_deinit_count;

// Test suites
class InitDeinit_UT : public testing::Test {};

class TestManager : public init::Manager {};

/// @traceid{SWS_CORE_10001}
TEST_F(InitDeinit_UT, Init) {
    const Result<void> res = Initialize();
    EXPECT_EQ(res.HasValue(), true);
    EXPECT_TRUE(init::Manager::instance()->isInitialized());
}

/// @traceid{SWS_CORE_10002}
TEST_F(InitDeinit_UT, Deinit) {
    const Result<void> res = Deinitialize();
    EXPECT_EQ(res.HasValue(), true);
    EXPECT_FALSE(init::Manager::instance()->isInitialized());
}

/// @traceid{SWS_CORE_10001}
TEST_F(InitDeinit_UT, MultiInit) {
    init::Manager::setInstance(new TestManager());
    Result<void> r1, r2, r3;
    g_init_count = 0;

    r1 = Initialize();
    EXPECT_EQ(r1.HasValue(), true);
    EXPECT_EQ(g_init_count, 1);

    init::Manager::setInstance(new TestManager());

    r2 = Initialize();
    EXPECT_EQ(r2.HasValue(), true);
    EXPECT_EQ(g_init_count, 2);

    r3 = Initialize();
    EXPECT_EQ(r3.HasValue(), true);

    EXPECT_EQ(g_init_count, 2);
}

/// @traceid{SWS_CORE_10002}
TEST_F(InitDeinit_UT, MultiDeinit) {
    init::Manager::setInstance(new TestManager());
    Initialize();

    Result<void> r1, r2, r3;
    g_deinit_count = 0;

    r1 = Deinitialize();
    r2 = Deinitialize();
    r3 = Deinitialize();

    EXPECT_EQ(r1.HasValue(), true);
    EXPECT_EQ(r2.HasValue(), true);
    EXPECT_EQ(r3.HasValue(), true);
    EXPECT_EQ(g_deinit_count, 1);
}
// v======================== init::Resolver ==================================v

// ------------------- (De)Init functions used for testing ---------------------

static inline bool init_ready(Set<String>* features, Set<String>& needed) {
    return (std::all_of(needed.cbegin(), needed.cend(),
                        [features](String s) { return features->find(s) != features->end(); }));
}

void init_dep(Set<String>* features, Result<InitializationStatus>* result) {
    features->insert("test_init_dep");
    *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
}

void init_error(Set<String>* features, Result<InitializationStatus>* result) {
    (void)features;
    *result = Result<InitializationStatus>{ErrorCode(future_errc::broken_promise, 5)};
}

void __attribute__((no_reorder)) init_dep_need_done(Set<String>* features, Result<InitializationStatus>* result) {
    Set<String> needed{"test_init_done"};

    if (init_ready(features, needed)) {
        features->insert("test_init_dep_need_done");
        *result = Result<InitializationStatus>{InitializationStatus::DONE};
    } else {
        features->insert("test_init_dep_need_deferred");
        *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
    }
}

void __attribute__((no_reorder)) init_done(Set<String>* features, Result<InitializationStatus>* result) {
    features->insert("test_init_done");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

// The Result here returns an Int instead of an enum (which would be wrong in an application)
void init_evil(Set<String>* features, Result<int>* result) {
    (void)features;
    *result = Result<int>{666};
}

void deinit_good(Result<void>* result) {
    *result = Result<void>{};
}

void deinit_bad(Result<void>* result) {
    *result = Result<void>(ErrorCode(future_errc::broken_promise, 3));
}

// -------------------------------------------------------------------------

TEST_F(InitDeinit_UT, InitDep) {
    Set<init::DeInitFunc> funcs;

    /*
     * For this test to succeed, in init_dep_need_done needs to be called twice,
     * e.g.:
     *  1. init_dep_need_done
     *  2. init_done
     *  3. init_dep_need_done
     * The problem is, that std::set is ordered, so the function, that is first
     * in memory gets called first.
     *
     * The following test checks that the order is correct for the test.
     */
    EXPECT_GT(init_done, init_dep_need_done);

    funcs.emplace(init_done, nullptr);
    funcs.emplace(init_dep_need_done, nullptr);

    Set<String> features;
    auto rt = init::Resolver().initialize_ara_apis(funcs, features);

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_NE(features.find("test_init_dep_need_deferred"), features.end());
    EXPECT_NE(features.find("test_init_done"), features.end());
    EXPECT_NE(features.find("test_init_dep_need_done"), features.end());
}

TEST_F(InitDeinit_UT, InvokeInitError) {
    Set<init::DeInitFunc> funcs;
    funcs.emplace(init_error, nullptr);

    Set<String> features;
    auto rt = init::Resolver().initialize_ara_apis(funcs, features);

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::future_errc::broken_promise));
    EXPECT_EQ(rt.Error().SupportData(), 5);
}

TEST_F(InitDeinit_UT, InvokeInitMalformedEnum) {
    Set<init::DeInitFunc> funcs;

    // init_evil has an int instead of the enum as a result
    funcs.emplace(reinterpret_cast<::InitializationFunc>(init_evil), nullptr);
    Set<String> features;

    auto rt = init::Resolver().initialize_ara_apis(funcs, features);

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(CoreInitErrc::kInitializationFuncError));
}

TEST_F(InitDeinit_UT, InvokeInitDep) {
    Set<init::DeInitFunc> funcs;
    funcs.emplace(init_dep, nullptr);

    Set<String> features;
    auto rt = init::Resolver().initialize_ara_apis(funcs, features);

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(CoreInitErrc::kInitDependencyResolutionError));

    EXPECT_NE(features.find("test_init_dep"), features.end());
}

TEST_F(InitDeinit_UT, InvokeInitDone) {
    Set<init::DeInitFunc> funcs;
    funcs.emplace(init_done, deinit_good);
    auto resolver = init::Resolver();

    Set<String> features;
    auto rt_init = resolver.initialize_ara_apis(funcs, features);

    EXPECT_EQ(rt_init.HasValue(), true);
    EXPECT_NE(features.find("test_init_done"), features.end());

    auto rt_deinit = resolver.deinitialize_ara_apis();
    EXPECT_EQ(rt_deinit.HasValue(), true);
}

TEST_F(InitDeinit_UT, InvokeDeInitError) {
    Set<init::DeInitFunc> funcs;
    funcs.emplace(init_done, deinit_bad);
    auto resolver = init::Resolver();
    Set<String> features;

    resolver.initialize_ara_apis(funcs, features);
    auto rt = resolver.deinitialize_ara_apis();

    EXPECT_EQ(rt.HasValue(), false);
    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::future_errc::broken_promise));
    EXPECT_EQ(rt.Error().SupportData(), 3);
}

/**
 * Complex case:
 *   @startuml
 *   (*) --> "init_a"
 *   (*) --> "init_b"
 *   "init_a" --> "init_c"
 *   "init_a" --> "init_d"
 *   "init_b" --> "init_d"
 *   @enduml
 * Possible orders: abcd, abdc, bacd, badc
 */
static String g_order{""};

void a(Set<String>* features, Result<InitializationStatus>* result) {
    g_order += "a";
    features->insert("a");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

void b(Set<String>* features, Result<InitializationStatus>* result) {
    g_order += "b";
    features->insert("b");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

void c(Set<String>* features, Result<InitializationStatus>* result) {
    Set<String> needed{"a"};

    if (init_ready(features, needed)) {
        g_order += "c";
        features->insert("c");
        *result = Result<InitializationStatus>{InitializationStatus::DONE};
    } else {
        *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
    }
}

void d(Set<String>* features, Result<InitializationStatus>* result) {
    Set<String> needed{"a", "b"};

    if (init_ready(features, needed)) {
        g_order += "d";
        features->insert("d");
        *result = Result<InitializationStatus>{InitializationStatus::DONE};
    } else {
        *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
    }
}

void ax(Result<void>* result) {
    g_order += "a";
    *result = Result<void>{};
}

void bx(Result<void>* result) {
    g_order += "b";
    *result = Result<void>{};
}

void cx(Result<void>* result) {
    g_order += "c";
    *result = Result<void>{};
}

void dx(Result<void>* result) {
    g_order += "d";
    *result = Result<void>{};
}

TEST_F(InitDeinit_UT, ComplexOrdering) {
    Set<init::DeInitFunc> funcs;
    funcs.emplace(a, ax);
    funcs.emplace(b, bx);
    funcs.emplace(c, cx);
    funcs.emplace(d, dx);
    auto resolver = init::Resolver();

    Set<String> features;
    auto rti = resolver.initialize_ara_apis(funcs, features);

    EXPECT_EQ(rti.HasValue(), true);
    EXPECT_TRUE(g_order == "abcd" || g_order == "abdc" || g_order == "bacd" || g_order == "badc");

    g_order = "";
    auto rt = resolver.deinitialize_ara_apis();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_TRUE(g_order == "dcba" || g_order == "cdba" || g_order == "dcab" || g_order == "cdab");
}

// v======================== init::Scanner ==================================v

TEST_F(InitDeinit_UT, ScannerEmpty) {
    init::Scanner sc{"huhu_123", "haha_123"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_EQ(sc._funcs.size(), 0);
}

TEST_F(InitDeinit_UT, ScannerMallocFree) {
    init::Scanner sc{"malloc", "free"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_EQ(sc._funcs.size(), 1);

    // Sanity check
    EXPECT_NE(reinterpret_cast<void*>(malloc), reinterpret_cast<void*>(free));

    EXPECT_EQ(reinterpret_cast<void*>(sc._funcs.begin()->_init), reinterpret_cast<void*>(malloc));
    EXPECT_EQ(reinterpret_cast<void*>(sc._funcs.begin()->_deinit), reinterpret_cast<void*>(free));
}

TEST_F(InitDeinit_UT, ScannerDlopenDlsym) {
    init::Scanner sc{"dlopen", "dlsym"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_EQ(sc._funcs.size(), 1);

    EXPECT_EQ(reinterpret_cast<void*>(sc._funcs.begin()->_init), reinterpret_cast<void*>(dlopen));
    EXPECT_EQ(reinterpret_cast<void*>(sc._funcs.begin()->_deinit), reinterpret_cast<void*>(dlsym));
}

TEST_F(InitDeinit_UT, ScannerOnlyInit) {
    init::Scanner sc{"dlopen", "ThisSymbolShouldNotExist94949"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), false);
    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(::CoreInitErrc::kInitDeinitNotFound));
}

TEST_F(InitDeinit_UT, FailedInit) {
    init::Manager::setInstance(new TestManager());

    auto im = init::Manager::instance();
    init::Scanner sc{"dlopen", "ThisSymbolShouldNotExist94949"};

    im->initialize(sc);
    EXPECT_EQ(im->init_rt_.HasValue(), false);
}

TEST_F(InitDeinit_UT, FailedDeinit) {
    init::Manager::setInstance(new TestManager());
    init::Manager::instance()->deinit_rt_ = Result<void>::FromError(::CoreErrc::kInvalidArgument);

    auto r1 = Initialize();
    EXPECT_EQ(r1.HasValue(), false);

    auto r2 = Deinitialize();
    EXPECT_EQ(r2.HasValue(), false);
}

TEST_F(InitDeinit_UT, FailedResolverDeinit) {
    init::Manager::setInstance(new TestManager());
    auto im = init::Manager::instance();

    Initialize();
    im->resolver_._deinit_funcs = {
        [](ara::core::Result<void>* res) { *res = Result<void>::FromError(::CoreErrc::kInvalidArgument); }};
    EXPECT_EQ(im->deinit_rt_.HasValue(), true);

    Deinitialize();
    EXPECT_EQ(im->deinit_rt_.HasValue(), false);
}
