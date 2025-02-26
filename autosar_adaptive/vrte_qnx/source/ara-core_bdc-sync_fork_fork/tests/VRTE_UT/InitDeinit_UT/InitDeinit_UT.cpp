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
#include <gtest/gtest.h>

#include <algorithm>  // otherwise error when calling std::all_of on Linux
#include "ara/core/core_error_domain.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/variant_internal.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"
#include "lib_count.h"
EXCLUDE_COVERAGE_END

#define private public
#include "SysCalls.h"
#include "init/scanner.h"
#include "init/resolver.h"
#include "init/manager.h"
#undef private

#include <ara/core/initialization.h>

using namespace ara::core;

/// @brief Initialize/De-initialize Framework Unit/Component Tests
///
/// @page Initialize/De-initializeUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InitDeinit_UT
///     :id: TS_UT_TS_CT_INITDEINIT
///     :status: accepted
///     :satisfied_by: UT_CT_TESTFILE_INITDEINIT
///     :tests: SWS_CORE_10001, SWS_CORE_10002, SWS_AUTOSAR_CORETYPES_EXT_222384, SWS_AUTOSAR_CORETYPES_EXT_222558, SC_ARA_CORE_INIT_FRAMEWORK
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj, test_equi_class
///
///      **Test Goal:**
///
///          Initialization/De-initialization Framework internal implementation, together with public APIs, are tested.
///          External services provided by other middleware modules are simulated as a shared library called "lib_count.so",
///          which is then linked against this test-application.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: InitDeinitUnitComponentBinaryTestsCases
///            :project: ara-core
///
/// @endverbatim
/// @}

extern int g_init_count;
extern int g_deinit_count;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace core_initdeinit_ut {
// Test suites
class InitDeinit_UT : public testing::Test {
    public:
        void SetUp() override {
            signal(SIGABRT, &abort_handler);
        }
        void TearDown() override {

        }
};

class TestManager : public init::Manager {};

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the internal state variable of the Manager class inside the Initialization Framework is set when the Initialize() API is invoked.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Initialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InitializeConstr_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_10001`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Invoke the Initialize API call and store the return | The returned Result contains a value. The  |
/// |          | value. Check if the returned Result contains a      | Manager instance is Initialized.           |
/// |          | value. Check if the Manager instance is             |                                            |
/// |          | Initialized or not, using the isInitialized method. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InitializeConstr_Success) {
    const Result<void> res = Initialize();
    EXPECT_EQ(res.HasValue(), true);
    EXPECT_TRUE(init::Manager::instance()->isInitialized());
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the internal state variable of the Manager class inside the Initialization Framework is cleared when the Deinitialize() API is invoked.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Deinitialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_Deinit_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_10002`.
///
/// +----------+-------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                    |    Expected Result                         |
/// +==========+=======================================================+============================================+
/// |  1       | Invoke the Deinitialize API call & store the returned | The returned value has some value in it.   |
/// |          | Result. Check if the returned Result contains a       | Manager instance is not Initialized, as    |
/// |          | value. Check if the Manager instance is               | deinit has been called.                    |
/// |          | Initialized or not, using isInitialized method.       |                                            |
/// +----------+-------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_Deinit_Success) {
    const Result<void> res = Deinitialize();
    EXPECT_EQ(res.HasValue(), true);
    EXPECT_FALSE(init::Manager::instance()->isInitialized());
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the internal state of the Manager class inside the Initialization Framework behaves in an idempotent manner when the Initialize() API is invoked multiple times in succession.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Initialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_MultiInit_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222384`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Invoke the Initialize API multiple times and        | The returned Result contains a value after |
/// |          | check if the returned Result contains a value.      | each call and the call counter has been    |
/// |          | Verify that the function was actually called        | incremented.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_MultiInit_Success) {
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

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the internal state of the Manager class inside the Initialization Framework behaves in an idempotent manner when the Deinitialize() API is invoked multiple times in succession.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Deinitialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_MultiDeinit_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Invoke the Initialize API multiple times and        | The returned Result contains a value after |
/// |          | check if the returned Result contains a value.      | each call and the call counter has been    |
/// |          | Verify that the function was only called once       | incremented once.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_MultiDeinit_Success) {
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

// ================================= init::Resolver ====================================

// ------------------- (De)Init functions used for testing [BEGIN] ---------------------

static inline bool init_ready(Vector<String>* features, Vector<String>& needed) {
    return (std::all_of(needed.cbegin(), needed.cend(),
                        [features](String s) { return std::find(features->begin(), features->end(),s) != features->end(); }));
}

void init_dep(Vector<String>* features, Result<InitializationStatus>* result) {
    features->push_back("test_init_dep");
    *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
}

void init_error(Vector<String>* features, Result<InitializationStatus>* result) {
    (void)features;
    *result = Result<InitializationStatus>{ErrorCode(future_errc::broken_promise, 5)};
}

void __attribute__((no_reorder)) init_dep_need_done(Vector<String>* features, Result<InitializationStatus>* result) {
    Vector<String> needed{"test_init_done"};

    if (init_ready(features, needed)) {
        features->push_back("test_init_dep_need_done");
        *result = Result<InitializationStatus>{InitializationStatus::DONE};
    } else {
        features->push_back("test_init_dep_need_deferred");
        *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
    }
}

void __attribute__((no_reorder)) init_done(Vector<String>* features, Result<InitializationStatus>* result) {
    features->push_back("test_init_done");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

// The Result here returns an Int instead of an enum (which would be wrong in an application)
void init_evil(Vector<String>* features, Result<int>* result) {
    (void)features;
    *result = Result<int>{666};
}

void deinit_good(Result<void>* result) {
    *result = Result<void>{};
}

void deinit_bad(Result<void>* result) {
    *result = Result<void>(ErrorCode(future_errc::broken_promise, 3));
}

// --------------------- (De)Init functions used for testing [END] -----------------------
//
/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the test function symbols are inserted appropriately into the internal data manager class, and can be resolved by the Resolver class after through invocation.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InitDependency_Success)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is a Fault Injection & Equivalence class based test.
/// The equivalence class used here is that of valid initialization functions.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc.Insert parameter| A vector is created (funcs) & parameters   |
/// |          | init_done & nullptr at the beginning of the vector &| are inserted.                              |
/// |          | assign that value to it.                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Append to the vector an init::DeInitFunc containing | The value of funcs is updated with         |
/// |          | init_dep_need_done & nullptr and copy the vector    | init_dep_need_done & nullptr               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Call initialize_ara_apis on a resolver object with  | The Result returned by initialize_ara_apis |
/// |          | the vector of DeInit functions                      | contains a value.                          |
/// |          |                                                     | The features_ vector of the resolver       |
/// |          |                                                     | contains the correct strings               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Repeat step 3 with the copy of of the functions     | See step 3                                 |
/// |          | vector.                                             |                                            |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InitDependency_Success) {
    Vector<init::DeInitFunc> funcs;


    EXPECT_GT(init_done, init_dep_need_done);

    auto it = funcs.emplace(funcs.begin(), init_done, nullptr);
    funcs.emplace(it, init_dep_need_done, nullptr);
    Vector<init::DeInitFunc> funcs_reint = funcs; //copy of funcs 


    init::Resolver resolver;
    auto rt = resolver.initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_dep_need_deferred"), resolver.features_.end());
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_done"), resolver.features_.end());
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_dep_need_done"), resolver.features_.end());

    auto rt_reinit= resolver.initialize_ara_apis(std::move(funcs_reint));
    EXPECT_EQ(rt_reinit.HasValue(), true);
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_dep_need_deferred"), resolver.features_.end());
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_done"), resolver.features_.end());
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_dep_need_done"), resolver.features_.end());
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Resolver class returns an error if an initialization function returns an error.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitError_BrokenPromiseCase)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is a Fault Injection & Equivalence class based test.
/// The equivalence class used here is that of initialization functions returning an error.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc.Insert parameter| A vector is created (funcs) & parameters   |
/// |          | init_error & nullptr at the beginning of the vector.| are inserted.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call initialize_ara_apis on a resolver object with  | The Result returned by initialize_ara_apis |
/// |          | the vector of DeInit functions                      | contains the Error returned by init_error. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitError_BrokenPromiseCase) {
    Vector<init::DeInitFunc> funcs;
    funcs.emplace(funcs.begin(),init_error, nullptr);

    auto rt = init::Resolver().initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::future_errc::broken_promise));
    EXPECT_EQ(rt.Error().SupportData(), 5);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Initialization Framework returns an error when it is passed a wrong function type.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitMalformedEnum_InitializationFuncErrorCase)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is a Fault Injection & Equivalence class based test.
/// The equivalence class used here is that of initialization functions returning the wrong type.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc.Insert parameter| A vector is created (funcs) & parameters   |
/// |          | reinterpret_cast<::InitializationFunc>(init_evil) & | are inserted.                              |
/// |          | nullptr at the beginning of the vector.             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call initialize_ara_apis on a resolver object with  | The error value is kInvalidArgument and    |
/// |          | the vector of DeInit functions                      | SupportData is equal to                    |
/// |          |                                                     | CoreInitErrc::kInitializationFuncError.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitMalformedEnum_InitializationFuncErrorCase) {
    Vector<init::DeInitFunc> funcs;

    // init_evil has an int instead of the enum as a result
    funcs.emplace(funcs.begin(), reinterpret_cast<::InitializationFunc>(init_evil), nullptr);

    auto rt = init::Resolver().initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(CoreInitErrc::kInitializationFuncError));
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Initialization Framework returns an Error if a dependency chain cannot be resolved.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitDep_InitDependencyResolutionErrorCase)
///   :project: ara-core
///
/// *Test Strategy:* This is a Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc.Insert parameter| A vector is created (funcs) & parameters   |
/// |          | init_dep & nullptr at the beginning of the vector.  | are inserted.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of the init::Resolver class. Call| rt is created and the returned value from  |
/// |          | initialize_ara_apis with funcs.                     | initialize_ara_apis is storred in it.      |
/// |          | Store the result in rt.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the error value and error SupportData in rt.  | The error value is kInvalidArgument and    |
/// |          |                                                     | SupportData is equal to                    |
/// |          |                                                     | kInitDependencyResolutionError.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check whether "test_init_dep" is present in the     | "test_init_dep" is present in the feature  |
/// |          | feature vector.                                     | vector.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitDep_InitDependencyResolutionErrorCase) {
    Vector<init::DeInitFunc> funcs;
    funcs.emplace(funcs.begin(), init_dep, nullptr);

    init::Resolver resolver;
    auto rt = resolver.initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(CoreInitErrc::kInitDependencyResolutionError));

    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_dep"), resolver.features_.end());
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Initialization Framework returns the correct result value to the caller, on completing both the initialization & de-initialization function invocations.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::deinitialize_ara_apis`
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitDone_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc. Insert         | A vector is created (funcs) & parameters   |
/// |          | parameters init_done & deinit_good at the beginning | are inserted.                              |
/// |          | of the vector.                                      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of init::Resolver() (resolver).  | An instance of init::Resolver() is created |
/// |          | Using the instance of the init::Resolver class. Call| rt is created and the returned value from  |
/// |          | initialize_ara_apis with funcs & features as params.| initialize_ara_apis is stored in it.       |
/// |          | Store the result in rt.                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check whether the feature vector contains           | "test_init_done" is present in the feature |
/// |          | "test_init_done".                                   | vector.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Using the instance of the init::Resolver class. Call| rt is created and the returned value from  |
/// |          | deinitialize_ara_apis.Store the result in rt_deinit.| deinitialize_ara_apis is storred in it.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check whether rt_deinit has value.                  | rt_deinit has some value in it.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InvokeInitDone_Success) {
    Vector<init::DeInitFunc> funcs;
    funcs.emplace(funcs.begin(), init_done, deinit_good);
    auto resolver = init::Resolver();

    auto rt_init = resolver.initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rt_init.HasValue(), true);
    EXPECT_NE(std::find(resolver.features_.begin(), resolver.features_.end(), "test_init_done"), resolver.features_.end());

    auto rt_deinit = resolver.deinitialize_ara_apis();
    EXPECT_EQ(rt_deinit.HasValue(), true);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Initialization Framework Aborts when an application tries to load a shared object multiple times.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// :cpp:func:`ara::core::init::Resolver::deinitialize_ara_apis`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_SignalForDuplicateInitDone_CallsAbort)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface, Fault Injection & Boundary value based test.
/// The boundary value being tested here is that each shared object can only be loaded once.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc. Insert         | A vector is created (funcs) & the same     |
/// |          | parameters init_done & deinit_good at the beginning | InitDeinitFunc pair is inserted twice.     |
/// |          | of the vector and again at the end.                 |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of init::Resolver() (resolver).  | An instance of init::Resolver() is created |
/// |          | Using the instance of the init::Resolver class, call| The program Aborts when trying to load a   |
/// |          | initialize_ara_apis with funcs.                     | shared object a second time.               |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the count of "test_init_done".                | The count is not equal to 1.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Call deinitialize_ara_apis                          | The program successfully deinitializes     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_SignalForDuplicateInitDone_CallsAbort) {
    signal(SIGABRT, &abort_handler);
    Vector<init::DeInitFunc> funcs;
    auto it = funcs.emplace(funcs.begin(), init_done, deinit_good);

    funcs.emplace(it, init_done, deinit_good);
    auto resolver = init::Resolver();

    EXPECT_EXIT({resolver.initialize_ara_apis(std::move(funcs));}, testing::KilledBySignal(SIGABRT), "Explicit Abort Operation: \\[core-types\\]\\[Initialization-Framework\\]\\[FATAL\\] Duplicate 'test_init_done' shared object was added to the features-vector, aborting!");
    EXPECT_NE(std::count(resolver.features_.begin(), resolver.features_.end(), "test_init_done"), 1);
    auto rt_deinit = resolver.deinitialize_ara_apis();
    EXPECT_EQ(rt_deinit.HasValue(), true);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Deinitialization API returns an error when a deinitialization function returns an error
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// .. doxygenfunction:: deinitialize_ara_apis()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_InvokeDeInitError_ExitsWithBrokenPromise)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a vector of init::DeInitFunc.Insert parameter| A vector is created (funcs) & parameters   |
/// |          | init_done & deinit_bad at the beginning of the      | are inserted. An instance of init::Resolver|
/// |          | vector. Create an instance of init::Resolver().     | is created (resolver).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call initialize_ara_apis with funcs                 | Initialization is successful               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Call deinitialize_ara_apis and store the Result in  | rt Contains an Error                       |
/// |          | rt                                                  | The Error value is equal to broken_promise.|
/// |          |                                                     | Error's SupportData is equal to 3.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_InvokeDeInitError_ExitsWithBrokenPromise) {
    Vector<init::DeInitFunc> funcs;
    funcs.emplace(funcs.begin(), init_done, deinit_bad);
    auto resolver = init::Resolver();

    resolver.initialize_ara_apis(std::move(funcs));
    auto rt = resolver.deinitialize_ara_apis();

    EXPECT_EQ(rt.HasValue(), false);
    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::future_errc::broken_promise));
    EXPECT_EQ(rt.Error().SupportData(), 3);
}

static String g_order{""};

void a(Vector<String>* features, Result<InitializationStatus>* result) {
    g_order += "a";
    features->push_back("a");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

void b(Vector<String>* features, Result<InitializationStatus>* result) {
    g_order += "b";
    features->push_back("b");
    *result = Result<InitializationStatus>{InitializationStatus::DONE};
}

void c(Vector<String>* features, Result<InitializationStatus>* result) {
    Vector<String> needed{"a"};

    if (init_ready(features, needed)) {
        g_order += "c";
        features->push_back("c");
        *result = Result<InitializationStatus>{InitializationStatus::DONE};
    } else {
        *result = Result<InitializationStatus>{InitializationStatus::DEP_NEEDED};
    }
}

void d(Vector<String>* features, Result<InitializationStatus>* result) {
    Vector<String> needed{"a", "b"};

    if (init_ready(features, needed)) {
        g_order += "d";
        features->push_back("d");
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

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that DeInitFunc objects can be compared using the != operator.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::operator!=`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_CompareDeInitFuncObj_Success)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface & Equivalence class based test.
/// The equivalence class used here is that of two different DeInitFunc objects.
///
/// Complex case:
///
/// .. uml::
///
///   (*) --> "init_a"
///   (*) --> "init_b"
///   "init_a" --> "init_c"
///   "init_a" --> "init_d"
///   "init_b" --> "init_d"
///
/// Possible orders: abcd, abdc, bacd, badc
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an object of init::DeInitFunc::InitFn & also | Objects of InitFn and DeinitFn are created |
/// |          | for init::DeInitFunc::DeinitFn. Assign value of a   | (init_fn & deinit_fn). Values of a & ax are|
/// |          | to init_fn and ax to deinit_fn.                     | assigned to the created objects.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an object of init::DeInitFunc & pass init_fn | An object of init::DeInitFunc is created   |
/// |          | and deinit_fn to it.                                | (obj_a) and init_fn & deinit_fn is passed. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Reassign the object of init::DeInitFunc::InitFn &   | init_fn & deinit_fn are reassigned to b &  |
/// |          | for init::DeInitFunc::DeinitFn to b & bx.           | bx.                                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an object of init::DeInitFunc & pass the     | An object of init::DeInitFunc is created   |
/// |          | reassigned init_fn and deinit_fn to it.             | (obj_b) and init_fn & deinit_fn is passed. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if both the objects (obj_a & obj_b) are equal.| Both the objects are not equal.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_CompareDeInitFuncObj_Success) {
    init::DeInitFunc::InitFn init_fn;
    init::DeInitFunc::DeinitFn deinit_fn;

    init_fn = a;
    deinit_fn = ax;
    init::DeInitFunc obj_a(init_fn,deinit_fn);

    init_fn = b;
    deinit_fn = bx;
    init::DeInitFunc obj_b(init_fn,deinit_fn);

    EXPECT_TRUE(obj_a != obj_b);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that the Resolver class of the Initialization Framework is able to resolve the dependency chain of linked initialization functions, to match one of the possible/expected patters.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Resolver::initialize_ara_apis`
///
/// .. doxygenfunction:: deinitialize_ara_apis()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_ComplexOrdering_Success)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface & Equivalence class based test.
/// The equivalence class used here is that of a valid dependency chain of linked initialization functions.
/// This is a test-case that validates the Initialization Framework behaviour in a complex dependency-chain.
///
/// "Start" --> "init_a" or "init_b" --> "init_d" or "init_c".
///
/// The possible orders are: abcd, abdc, bacd, badc
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an vector of init::DeInitFunc::InitFn with   | The vector is successfully created         |
/// |          | the pairs (a, ax), (b, bx), (c, cx), (d, dx).       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call resolver's initialize_ara_apis with funcs      | resolver's initialize_ara_apis is called   |
/// |          | and store the return value in rti                   | successfully and doesn't abort             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check for the value of "g_order". Then reinitialize | "g_order" is equal to one of the strings - |
/// |          | the "g_order" to null or empty string.              | "abcd", "abdc", "bacd" or "badc".          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Call resolver's deinitialize_ara_apis & store the   | resolver's deinitialize_ara_apis is called |
/// |          | return value in rt.                                 | & the returned value is stored in rt.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check for the value of "g_order".                   | "g_order" is equal to one of the strings - |
/// |          |                                                     | "dcba", "cdba", "dcab" or "cdab".          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_ComplexOrdering_Success) {
    Vector<init::DeInitFunc> funcs;
    auto it = funcs.emplace(funcs.begin(), a, ax);
    it = funcs.emplace(it, b, bx);
    it = funcs.emplace(it, c, cx);
    funcs.emplace(it, d, dx);
    auto resolver = init::Resolver();

    auto rti = resolver.initialize_ara_apis(std::move(funcs));

    EXPECT_EQ(rti.HasValue(), true);
    EXPECT_TRUE(g_order == "abcd" || g_order == "abdc" || g_order == "bacd" || g_order == "badc");

    g_order = "";
    auto rt = resolver.deinitialize_ara_apis();
    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_TRUE(g_order == "dcba" || g_order == "cdba" || g_order == "dcab" || g_order == "cdab");
}

// ============================================== init::Scanner ==============================================

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that dl_callback() leads to abnormal process termination if a nullptr is passed
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Scanner::dl_callback`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_dl_callback_Abort)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is a Interface & Fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | The dl_phdr_info argument is a nullptr              |  The program aborts                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | The data argument is a nullptr                      |  The program aborts                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_dl_callback_Abort) {
    { // 1
        ara::core::internal::DlPhdrInfo * info = nullptr;
        std::unique_ptr<init::Scanner> sc{new init::Scanner{"not","relevant"}};
        EXPECT_DEATH(init::Scanner::dl_callback(info, 0U, sc.get()), ".*info is nullptr");
    }
    { // 2 
        std::unique_ptr<ara::core::internal::DlPhdrInfo> info{new ara::core::internal::DlPhdrInfo{}};
        init::Scanner * sc = nullptr;
        EXPECT_DEATH(init::Scanner::dl_callback(info.get(), 0U, sc), ".*data is nullptr");
    }
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Scanner lookup() function does nothing if it cannot find the (de-)init functions.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Scanner::lookup`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_ScannerEmpty_Success)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface, Fault Injection & Equivalence based test. The equivalence class used here is that of invalid strings passed to the scanner.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an object of ara::core::init::Scanner &      | Object of init::Scanner is created and     |
/// |          | it with strings that don't match any shared object. | initialized with string literals.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use ara::core::init::Scanner::lookup() method with  | rt variable is created and lookup data is  |
/// |          | sc and store the result in rt.                      | storred in it.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the rt has some value in it. Also check for| rt has a value. The size of sc ``funcs_``  |
/// |          | ``sc.funcs_.size()``.                               | is equal to 0 which indicates that no      |
/// |          |                                                     | shared libraries were found.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_ScannerEmpty_Success) {
    init::Scanner sc{"huhu_123", "haha_123"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_EQ(sc.funcs_.size(), 0);
}

/// @page InitDeinitUnitComponentBinaryTestsCasesTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Scanner lookup() function is able to find the (de-)init functions in the loaded shared objects.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Scanner::lookup`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_ScannerMallocFree_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of init::Scanner with the strings| init::Scanner's instance (sc) is created & |
/// |          | "test_malloc" and "test_free".                      | initialized.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call lookup from the sc and store the value in rt.  | The lookup is called and the returned value|
/// |          |                                                     | is stored in rt.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the rt has any value. Also check for the   | The functions were found in a shared object|
/// |          | sc's ``funcs_`` size.                               | and ``funcs_`` size is equal to 1.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check the value _init & _deinit from sc ``funcs_``  | The value of _init & _deinit is equal to   |
/// |          | begin.                                              | test_malloc & test_free, respectively.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_ScannerMallocFree_Success) {
    init::Scanner sc{"test_malloc", "test_free"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), true);
    EXPECT_EQ(sc.funcs_.size(), 1);

    // Sanity check
    EXPECT_NE(reinterpret_cast<void*>(test_malloc), reinterpret_cast<void*>(test_free));

    EXPECT_EQ(reinterpret_cast<void*>(sc.funcs_.begin()->_init), reinterpret_cast<void*>(test_malloc));
    EXPECT_EQ(reinterpret_cast<void*>(sc.funcs_.begin()->_deinit), reinterpret_cast<void*>(test_free));
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Scanner lookup() function returns an Error if only one of the (de-)init functions can be found.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Scanner::lookup`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_ScannerOnlyInit_InvalidArgument)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface & fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an object of ara::core::init::Scanner        | Object of init::Scanner is created (sc) and|
/// |          | with a string for an existing init function and a   | initialized with string literals ("dlopen &|
/// |          | non-existing deinit function.                       | ThisSymbolShouldNotExist94949").           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Use ara::core::init::Scanner::lookup() method with  | rt variable is created and lookup data is  |
/// |          | sc and store the result in rt.                      | storred in it.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the Result returned by lookup().              | rt contains an Error. The Error value      |
/// |          |                                                     | is equal to kInvalidArgument & the Support |
/// |          |                                                     | data is equal to kInitDeinitNotFound.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_ScannerOnlyInit_InvalidArgument) {
    init::Scanner sc{"dlopen", "ThisSymbolShouldNotExist94949"};

    auto rt = sc.lookup();

    EXPECT_EQ(rt.HasValue(), false);
    EXPECT_EQ(rt.Error().Value(), static_cast<::ErrorDomain::CodeType>(::CoreErrc::kInvalidArgument));
    EXPECT_EQ(rt.Error().SupportData(),
              static_cast<::ErrorDomain::SupportDataType>(::CoreInitErrc::kInitDeinitNotFound));
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that initialization fails if the Scanner contains an invalid function name.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::init::Manager::initialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_FailedInit_InvalidArgumentCase)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface & fault Injection based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of init::Manager and store it in | im variable is created and Manager's instnc|
/// |          | a variable im.                                      | is storred in it.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an object of ara::core::init::Scanner        | Object of init::Scanner is created (sc) and|
/// |          | with a valid init function name and an invalid      | initialized with string literals ("dlopen &|
/// |          | deinit function name                                | ThisSymbolShouldNotExist94949"). Insert a  |
/// |          |                                                     | function symbol not present in the linked  |
/// |          |                                                     | shared library.                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Call the Initialize method with sc to initialize.   | Manager is initialized with sc.            |
/// |          | Check if im's getInitResult has some value in it.   | im's getInitResult contains an Error.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_FailedInit_InvalidArgumentCase) {
    init::Manager::setInstance(new TestManager());

    auto im = init::Manager::instance();
    init::Scanner sc{"dlopen", "ThisSymbolShouldNotExist94949"};

    im->initialize(sc);
    EXPECT_EQ(im->getInitResult().HasValue(), false);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Manager class does not Initialize if scanning for the (de-)init functions returned an error.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Initialize`
///
/// :cpp:func:`ara::core::Deinitialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_FailedDeinit_InvalidArgumentCase)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface, Fault Injection and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222558`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of init::Manager and set the     | A variable is created and Manager's        |
/// |          | Result of deinit_rt_ to an error.                   | instance is updated with CoreErrc value.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call ara::core::Initialize() & Deinitialize(). Store| r1 & r2 are created and value is stored in |
/// |          | the return value in r1 & r2 respectively.           | it. r1 & r2 both contain Errors.           |
/// |          | Check if the r1 & r2 has value in it.               |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_FailedDeinit_InvalidArgumentCase) {
    init::Manager::setInstance(new TestManager());
    init::Manager::instance()->deinit_rt_ = Result<void>::FromError(::CoreErrc::kInvalidArgument);

    auto r1 = Initialize();
    EXPECT_EQ(r1.HasValue(), false);

    auto r2 = Deinitialize();
    EXPECT_EQ(r2.HasValue(), false);
}

/// @page InitDeinitUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that Deinitialization returns an Error if the deinit function returns an Error.
///
/// *Methods under Test:*
///
/// :cpp:func:`ara::core::Initialize`
///
/// :cpp:func:`ara::core::Deinitialize`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_initdeinit_ut::TEST_F(InitDeinit_UT, InitDeInitClass_FailedResolverDeinit_InvalidArgumentCase)
///   :project: ara-core
///
/// *Test Strategy:*
///
/// This is an Interface, fault Injection, Equivalence class and Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222558`.
/// The equivalence class used here is that of de-initialization functions returning an error.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of init::Manager and call        | The instance is successfully initialized   |
/// |          | Initialize.                                         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set the instance's deinit function to one that      | im's getDeInitResult contains a value after|
/// |          | returns an Error and check the DeInitR              | the Initialize call.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Call Deinitialize and check whether im's            | im's getDeInitResult contains an Error     |
/// |          | getDeInitResult contains a value after the          | after the deinitialize call.               |
/// |          | Deinitialize call.                                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(InitDeinit_UT, InitDeInitClass_FailedResolverDeinit_InvalidArgumentCase) {
    init::Manager::setInstance(new TestManager());
    auto im = init::Manager::instance();

    Initialize();
    im->resolver_.deinit_funcs_ = {
        [](ara::core::Result<void>* res) { *res = Result<void>::FromError(::CoreErrc::kInvalidArgument); }};
    EXPECT_EQ(im->getDeInitResult().HasValue(), true);

    Deinitialize();
    EXPECT_EQ(im->getDeInitResult().HasValue(), false);
}

}  // namespace core_initdeinit_ut
