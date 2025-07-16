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

/// @brief Verifies that the memory needs of Future/Promise can be satisfied with "C++ Named Requirements: Allocator" 
///        compliant custom memory allocators, and validates their interactions to prove no heap allocations occur.
///
/// @defgroup Future_Promise_Component_Binary_Test Future/Promise Component & Binary Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Future_Promise_CT.test_future_promise
///     :id: TS_CT_TS_BT_FUTURE_PROMISE
///     :status: accepted
///     :satisfied_by: CT_BT_TESTFILE_FUTURE_PROMISE, CT_BT_TESTFILE_FUTURE_PROMISE_MEMREQ
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_223312, SWS_AUTOSAR_CORETYPES_EXT_223322, SWS_AUTOSAR_CORETYPES_EXT_223332, SWS_AUTOSAR_CORETYPES_EXT_223342,
///             SWS_CORE_00331, SWS_CORE_06231, SB_CORETYPES, SC_ARA_CORE_CONCURRENCY, PUB_CORE_FUTURE_INTERFACE, PUB_CORE_PROMISE_INTERFACE
///     :tags: test_req_based, test_interface, test_equi_class, test_resource, no_test_fault_inj, no_test_boundary
///
///     **Test Goal:**
///
///         It is verified that -
///
///         - ``ara::core::Future`` and ``ara::core::Promise`` instances can be used together with custom memory allocators
///           satisfying the C++ Named Allocator requirements.
///
///         - The functionality offered by ``ara::core::Future`` and ``ara::core::Promise`` will use the provided allocator
///           instance to satisfy their memory/storage needs, upon construction and at runtime.
///
///         - No heap allocations occur from usage of either type with a custom memory allocator instance.
///
///         - Custom APIs provided for the calculation of memory size needs for any ``ara::core::Future`` or ``ara::core::Promise``
///           instance, when used together with a dedicated ``safe_memory_resource``, behave according to test expectations.
///
///     **Test Design:**
///
///         - Execution of continuations/callables via the overloaded Future then() APIs will not cause heap allocations,
///           when used together with a ``ara::core::pmr::polymorphic_allocator`` custom memory allocator instance.
///
///         - Calls to operator new and delete (C++14) will be monitored to ensure that all memory requests are directed to
///           the allocator. In case of heap allocations, the test application will terminate using the ``ban_heap`` library.
///
///     **Test Environment/Preparation:**
///
///         The following 2 types of tests are implemented -
///
///         - Standalone tests compiled as a separate test-binary, with its individual FAILURE/SUCCESS definitions
///         - GoogleTest Framework is used to setup, execute and evaluate the test expectations
///
///         This offers the flexibility of treating this test both as a Binary as well as Component Test. Since CORE does
///         is a standalone SW module and has no other dependencies, the ComponentTest image is set up using the base
///         BSP image for the respective target platform (QNX, Linux & their variants).
///
///         The test binaries & the core-types + ban_heap + GoogleTest libraries are copied onto the image, after which
///         the test image is booted and the tests executed remotely using the ``pytatoo`` test execution framework. The
///         generated test result xml files and the test execution log files are copied back to the host machine, and
///         rendered into the HTML documentation as proof of test execution & validation.
///
///     **Test Strategy:**
///
///         This is an Interface-based, Requirements, Equivalence Class and Resource Usage Evaluation test.
///
///         - Boundary Value tests, together with Fault Injection tests for the Future/Promise types and their APIs are
///           implemented on a UT level - since the scope of testing here is dedicated to the usage of these types with
///           a custom memory allocator instance and their dynamic behavior/interactions together.
///
///     **Test Steps/Cases:**
///
///     .. doxygengroup:: Future_Promise_CT_Test_Cases
///        :project: ara-core
///
/// @endverbatim


/// @addtogroup Future_Promise_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that an allocator following the C++ named Allocator requirements can be used together with the
///         ``ara::core::Future`` and ``ara::core::Promise`` types via the then() APIs and constructor respectively.
///
///         .. uml:: diagrams/future_promise_uses_stl_allocator.puml
///
///     *Test Design:*
///
///         Every API of ``ara::core::Promise``and ``ara::core::Future`` types that accept an allocator is called using
///         ``std::allocator``. The Program terminates with ``EXIT_FAILURE`` on failure and ``EXIT_SUCCESS`` on success.
///
///     *Test Strategy:*
///
///         This is an Interface-based and Requirements-based test.
///
/// @endverbatim

#include <cstdlib>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/core_error_domain.h>
#include <iostream>

int main() {

    // Future<T!=void>
    {   
        using T = int;
        using Alloc = std::allocator<T>;

        {   // callable returns T
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ return f.get()+1;});
            p.set_value(1);
            if(ret.get() != 2) {
                return EXIT_FAILURE;
            }
        }

        {   // callable returns Result
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ return f.GetResult();});
            p.SetError(ara::core::CoreErrc{});
            if(ret.GetResult().HasValue() == true) {
                return EXIT_FAILURE;
            }
        }

        {   // callable returns void
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ (void)f.get(); return;});
            p.set_value(1);
            if(!ret.valid()) {
                return EXIT_FAILURE;
            }
        }

        {  // callable returns Future<T>
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            ara::core::Promise<int> pl;
            auto ret = f.then(Alloc{}, [&pl](ara::core::Future<T> f){ 
                auto fl = pl.get_future();
                pl.set_value(f.get());
                return fl;
            });
            p.set_value(1);
            if(ret.get() !=  1) {
                return EXIT_FAILURE;
            }
        }

        {  // callable returns Future<void>
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            ara::core::Promise<void> pl;
            auto ret = f.then(Alloc{}, [&pl](ara::core::Future<T> f) {
                auto fl = pl.get_future();
                f.get();
                pl.set_value();
                return fl;
            });
            p.set_value(1);
            if (!ret.valid()) {
                return EXIT_FAILURE;
            }
        }
    }

    // Future<T=void>
    {   
        using T = void;
        using Alloc = std::allocator<T>;

        {   // callable returns T
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ f.get(); return 2;});
            p.set_value();
            if(ret.get() != 2) {
                return EXIT_FAILURE;
            }
        }

        {   // callable returns Result
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ return f.GetResult();});
            p.SetError(ara::core::CoreErrc{});
            if(ret.GetResult().HasValue() == true) {
                return EXIT_FAILURE;
            }
        }

        {   // callable returns void
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            auto ret = f.then(Alloc{}, [](ara::core::Future<T> f){ (void)f.get(); return;});
            p.set_value();
            if(!ret.valid()) {
                return EXIT_FAILURE;
            }
        }

        {  // callable returns Future<T>
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            ara::core::Promise<int> pl;
            auto ret = f.then(Alloc{}, [&pl](ara::core::Future<T> f) {
                auto fl = pl.get_future();
                pl.set_value(1);
                f.get();
                return fl;
            });
            p.set_value();
            if (ret.get() != 1) {
                return EXIT_FAILURE;
            }
        }

        {  // callable returns Future<void>
            ara::core::Promise<T> p(std::allocator_arg, Alloc{});
            auto f = p.get_future();
            ara::core::Promise<void> pl;
            auto ret = f.then(Alloc{}, [&pl](ara::core::Future<T> f){ 
                auto fl = pl.get_future();
                f.get();
                pl.set_value();
                return fl;
            });
            p.set_value();
            if(!ret.valid()) {
                return EXIT_FAILURE;
            }
        }
    }
    
    return EXIT_SUCCESS;
}
