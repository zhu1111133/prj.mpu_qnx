##############
Delivery Notes
##############

.. hint::
   Please refer to the :doc:`/docs/user_docs/migration_guide` for more information on End-User impact of major/minor version releases.


******************************
4.1.6 release (AUTOSAR R21-11)
******************************

Minor
=====

- Add safety option to conan recipe
- Modify pinned version to ranges for the GoogleTest package
- Fix rendering errors and update/cleanup information in the Requirements, Detailed Design & Safety Usage chapters

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.5 release (AUTOSAR R21-11)
******************************

Defect Fix
==========

- Deprecate ``ara::core::AbortHandlerPrototype`` function declaration in the ``abort.h`` file (AZB #73969)
- Swapping two empty ``ara::core::Array`` instances is now ``noexcept``, similar to ``std::array`` (AZB #74003)

Minor
=====

- Reduction of quality related gaps for ASIL-MVP

  - Clean-up test specifications of Array, Span, ErrorCode, ErrorDomain, CoreErrorDomain, FutureErrorDomain and Exception classes
  - Miscellaneous improvements to test-specifications of the Safe Allocator classes

- Introduce extension requirements for the ``Variant`` type and fixed tests + test-specifications
- Cleanup ``InstanceSpecifier`` example and include it in the product documentation
- Fix all rendering issues in the Sphinx documentation, resolve more doc-build warnings and fix standard-reports deviations
- Update Verification Criteria titles of AUTOSAR Requirements and cleanup deviations in traceability
- Update ISO26262 on the ASIL MVP baseline and verification measures adopted

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.4 release (AUTOSAR R21-11)
******************************

Minor
=====

- Reduction of quality related gaps for ASIL-MVP

  - Cleaned up test specifications of the Byte and String classes

- Pin swe-aap pipeline template to ``v11.1.1``

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.3 release (AUTOSAR R21-11)
******************************

Defect Fix
==========

- Workaround for ``SIGSEGV`` caused by ``std::future<T>::get()`` on QNX (AZB #69976)
- Fix creation of a temporary string variable in the 4-argument ``insert()`` API overload of ``ara::core::String`` (AZB #72543)

Minor
=====

- Reduction of Doxygen warnings from the documentation build by 40%
- Reduction of quality related gaps for ASIL-MVP with test-specification improvements

  - Cleaned up test specification of StringView, Optional, TLSF classes and Initialization Framework

- Adapt utility APIs that calculate memory requirement for continuation functions
- Add out-of-bounds checks in TLSF control algorithm
- Fix all identified issues when executing the unit/component/binary tests with sanitizers enabled

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.2 release (AUTOSAR R21-11)
******************************

Minor
=====

- Update VariantDataPackageVersion to ``~2.19.0``

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.1 release (AUTOSAR R21-11)
******************************

Defect Fix
==========

- The string to number conversion APIs in the ``ara::core::String`` class have been fixed to accept const char* arguments (AZB #69973)

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.1.0 release (AUTOSAR R21-11)
******************************

New Features
============

- The CMake package ``core-types`` now provides the import target ``ara::core``. This can be linked against to provide
  include paths and linker flags, and its usage entirely replaces the variables ``core-types_INCLUDE_DIRS`` and ``core-types_LIBRARIES``,
  as well as similarly named variables (which are still provided for backwards compatibility)

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v4.1.0 release <migration_guide_v4.1>`.

Defect Fix
==========

- A new AUTOSAR spec-compliant version of the ``InstanceSpecifier`` type has been introduced (AZB #69584)

Minor
=====

- Rework of the Extension Requirements to comply with ISO26262 guidelines
- Adapt verification status of all SW requirements to reflect the current implementation status and finalize the Safety-Case
- Rework Coverity SCA-warning justifications in case of true-positives to adhere with the latest process work instructions
- Fix all traceability issues in the standard reports

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.4 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

- The utility APIs ``get_storage_requirement_of_promise()`` and ``get_storage_requirement_of_callable()`` now return the
  correct size values on QNX.
- The Insertion ``operator<<`` for ``StringView`` type is now fixed to prevent creating of a temporary string instance.
- The Extraction ``operator>>`` for ``String`` type has been fixed to behave like its equivalent in ``std::_`` namespace.

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.3 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

- The utility API ``get_storage_requirement_of_promise()`` has been specialized for ``void`` Promise objects and been
  made ``constexpr``.

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.2 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

- *Infrastructure:* Upgrade to pytatoo ``v4.1.0`` to support testing with the new Linux Yocto Kirkstone-SDK

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
4.0.1 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

- Revert the change of the underlying data-member of ``ara::core::InstanceSpecifier`` class from ``ara::core::StringView``
  back to the old ``ara::core::String`` type.

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
4.0.0 release (AUTOSAR R21-11)
******************************

New Features
============

- Refactor of the ``Future`` and ``Promise`` types with the following changes -

  - The template ``Allocator`` parameter has now been deprecated
  - New overloads for the ``Future.then()`` API have been provided that accept an ``Allocator`` object as argument

- A new type ``ara::core::extension::Mutex`` has been introduced, which implements priority-inheritance for all
  supported platform variants

- A new class ``ara::core::pmr::thread_safe_memory_resource`` has been implemented, which offers the same features as
  the ``ara::core::pmr::safe_memory_resource`` type but can be used in multi-threaded contexts

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v4.0.0 release <migration_guide_v4.0>`.

Defect Fix
==========

- Copy/Move assignment of an uninitialized ``Result<T>`` instance no longer suffers from invalid memory access errors (AZB #66575)

- The extraction/"put-to" ``operator>>`` overload of the ``ara::core::String`` class has been fixed (AZB #67997)

- The recursive-find ``rfind()`` API of the ``ara::core::StringView`` class, which accepts a character argument, has been
  corrected (AZB #68216)

Minor
=====

* Refactor of the ``sto[x]`` and ``to_string()`` APIs of the ``ara::core::String`` class to accept custom allocators
* Qualification of all data-types for Freedom-From-Interference (FFI) with relevant lean BTs and test-spec additions
* Fixes for failing unit/component/binary tests when executed with the sanitizers from GCC enabled
* The ``ara::core::Map`` and ``ara::core::Vector`` types now have extension requirements with full process traceability
* Replace usage of ``std::cerr`` with ``fprintf`` statements to fix AUTOSAR 18-5-9 SCA rule violations in consuming packages
* Improvements to error messages printed with the ``ara::core::Abort()`` API for better end-user readability
* Correction to the TSYNC ErrorDomain ID in the relevant :ref:`User Guide <error_domain_ids>`
* Enhancements to Doxygen comments of public APIs as well as test-specification updates
* Fix all sphinx-build HTML documentation generation warnings
* *Infrastructure*: Execution of all tests has now been migrated to pytatoo ``v4.0.0``


*****************************
3.2.6 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* *Infrastructure:* Support builds for Linux Yocto Kirkstone-SDK with gcc-11

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.2.5 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* *Infrastructure:* Update to variant data package version 2.18.0 (no software change)

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.2.4 release (AUTOSAR R21-11)
******************************

Efficiency Improvements
=======================

* Fix the StringView ``find_*()`` APIs to remove heap allocations from temporary string creations
* Improvements in internal log-message strings printed to ``stderr`` for better end-user readability

Minor
=====

* Import delegated requirements of the ``Variant`` type from the COM spec and establish traceability
* Refactor the Initialization Framework for improved testability
* Improvements to test-specifications based the latest process v7.1.0
* Deprecate manual tests and add automated tests for all requirements with verification criteria requiring code/design review
* Fix all Phase3 SCA ASIL-B ruleset warnings from both Astree & Coverity tools
* Complete Verification Review for FMEA document
* *Infrastructure:* Update to pytatoo version ``3.4.x``, ara-dev version ``2.x`` and swe-aap version ``10.x``

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.2.3 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* *Infrastructure:* Update to swe-aap version 9.2.1 (no software change).

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.2.2 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* *Infrastructure:* Update to variant data package version 2.17.0 (no software change).

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.2.1 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* *Infrastructure:* Fix trigger configuration (no software change).

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
3.2.0 release (AUTOSAR R21-11)
******************************

New Features
============

* The safe memory allocator now uses ``nothrow new()`` and ``delete()`` functions to handle memory from the heap manager,
  instead of the previous ``mmap()`` / ``munmap`` system calls to the OS

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v3.2.0 release <migration_guide_v3.2>`.

Minor
=====

* Introduction of a Component Test comparing the QNX heap manager performance against the safe memory allocator
* Potential sources of exceptions from the ``ara::core::String`` type have been deprecated in favor of calling ``ara::core::Abort()``
* Rework of ``safety_level`` attribute for all SW Requirements after having performed a Safety Impact Analysis
* Updates to product documentation, focused on improved traceability for engineering artifacts
* Improvements in quality - Astree & Coverity AUTOSAR C++ coding rule SCA fixes for multiple types
* Test-specification improvements in accordance with the latest process for ISO26262 compliance

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.1.1 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* Hotfix to restore the old behavior of the Array type i.e ``ara::core::Array<T,N>`` is a POD type if ``T`` is also POD


******************************
3.1.0 release (AUTOSAR R21-11)
******************************

New Features
============

* ``tlsf.h`` has now been made an internal header, since it is not intended to be used directly by our consumers
* ``ara::core::String`` now uses ``ara::core::Abort``, to handle non-recoverable errors ("Violations")

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v3.1.0 release <migration_guide_v3.1>`.

Minor
=====

* The underlying data-member of the ``ara::core::Array`` class is now brace-initialized, hence the type no longer
  fulfills ``std::is_pod`` or ``std::is_trivial`` type-traits
* Updates to product documentation for the safe memory allocator, based on FMEA and user-feedback
* Improvements in quality - Astree & Coverity AUTOSAR C++ coding rule SCA fixes for multiple types
* Test-specification improvements in accordance with the latest process for ISO26262 compliance

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
3.0.1 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* Pin ``swe-aap`` version to 8.0.4 to overcome build infrastructure issues


******************************
3.0.0 release (AUTOSAR R21-11)
******************************

New Features
============

* ``ara::core::Set`` data-type and its respective header file ``Set.h`` have been deprecated
* The Initialization Framework callback function ``ara_core_fcinit()`` function now accepts a pointer to 
  ``ara::core::Vector`` type as argument, instead of the old ``ara::core::Set``
* The global_safe_memory_resource type has been deprecated. The polymorphic memory resource
  functionality for the global pool has been moved into the GlobalSafeMemoryPool type

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v3.0.0 release <migration_guide_v3.0>`.

Minor
=====

* Improvements in quality - Astree & Coverity AUTOSAR C++ coding rule SCA fixes for multiple types
* Test-specification updates to Future & Promise classes, in accordance with the latest process
* Improvements in requirements traceability to tests
* Updated product documentation for memory allocator, based on FMEA inputs

**Release based on:** C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
2.2.2 release (AUTOSAR R21-11)
******************************

Minor
=====

* Astree AUTOSAR C++ coding rule SCA fixes for string header
* Add UML diagrams for data-types and clean-up SW Architecture documentation
* Add design decision regarding Exception Handling


******************************
2.2.1 release (AUTOSAR R21-11)
******************************

Minor
=====

* Fix error when constructing a Result from a reference_wrapper


******************************
2.2.0 release (AUTOSAR R21-11)
******************************

New Features
============

* Implementation of tagged singleton global memory pool
* Allow default construction of Result type

Minor
=====

* Cleanup of SW Architecture documentation and requirements
* Improved product documentation
* Further SCA warning fixes for Astree Phase3 ruleset
* Cleanup of tests and test documentation
* Harmonization of compiler options


******************************
2.1.1 release (AUTOSAR R21-11)
******************************

Minor
=====

* Cleanup of SW Architecture documentation
* Addition of test-specifications according to the latest process
* Further SCA warning fixes for Astree Phase3 ruleset
* Improve product documentation to include safe memory allocator examples
* Fix linker error when including safe_memory_resource.h in multiple source files


******************************
2.1.0 release (AUTOSAR R21-11)
******************************

New Features
============

* Implementation of ``polymorphic_allocator`` functionality
* Implementation of ``safe_memory_resource`` type
* Modify ``ara::core::Future`` and ``ara::core::Promise`` to be Allocator-aware
* Enable hashing for ``ara::core::Optional``

Minor
=====

* Update documentation and requirements

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


******************************
2.0.6 release (AUTOSAR R21-11)
******************************

Minor
=====

* Clean-up CTs and BTs, fix traceability issues in standard reports
* Migration to pytatoo v3.1.2


******************************
2.0.5 release (AUTOSAR R21-11)
******************************

Minor
=====

* Change in the schedule for sw-build + tests on the pipeline 
* Update version of pipeline template reference 


******************************
2.0.4 release (AUTOSAR R21-11)
******************************

Minor
=====

* Added explicit test-specifications for CTs & BTs, to existing UTs
* Reworked SW Architecture and Design Decisions to reflect the current implementation
* Improvements to sphinx-needs element references across chapters


******************************
2.0.3 release (AUTOSAR R21-11)
******************************

Minor
=====

* Fix move operations in Result class


******************************
2.0.2 release (AUTOSAR R21-11)
******************************

Minor
=====

* Fixed issue destructing nonexistent error in Result class


******************************
2.0.1 release (AUTOSAR R21-11)
******************************

Minor
=====

* Fixed issue in conversion construction of ara::core::Optional from non-const to const types


******************************
2.0.0 release (AUTOSAR R21-11)
******************************

New Features
============

* ``ara::core::Optional`` class implements ISO/IEC 14882 2017's ``std::optional`` requirements. Deviations to ISO/IEC 14882 2017
  are part of Specification of AdaptivePlatformCore document.
* Redesign of ``ara::core::Result`` - a type-safe union is now used as the underlying storage

End User Impact
---------------

Please refer to the :ref:`Migration Guide for the v2.0.0 release <migration_guide_v2.0>`.

Minor
=====

* Overall quality improvements

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*****************************
1.4.6 hotfix (AUTOSAR R21-11)
*****************************

Minor
=====

* documentation and process traceability Improvements

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.5 release (AUTOSAR R21-11)
******************************

Minor
=====

* quality improvements

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.4 release (AUTOSAR R21-11)
******************************

Minor
=====

* add missing include of abort.h in string_view.h

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.3 release (AUTOSAR R21-11)
******************************

Minor
=====

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* ara-core's users can skip updating to this release

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.2 release (AUTOSAR R21-11)
******************************

Minor
=====

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* ara-core's users can skip updating to this release

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.1 release (AUTOSAR R21-11)
******************************

Minor
=====

* Update known_limitations documentation

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.0 release (AUTOSAR R21-11)
******************************

Minor
=====

* Calls to std::terminate are replaced with calls to Abort
* Add support for returning an Optional type to the Result class

Minor
=====

* Overall quality improvements

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.7 release (AUTOSAR R21-11)
******************************

Minor
=====

* Exceptions are documented
* Building with compiler flag -fno-exceptions is now fully supported

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.6 release (AUTOSAR R21-11)
******************************

Minor
=====

* removal of ara::core::Abort calls in variant_internal.hpp

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.5 release (AUTOSAR R21-11)
******************************

Minor
=====

* number of static code analysis warnings reduced
* removed not needed throws in ara::core::String
* fixed race condition for multiple calls to ara::core::Initialize and ara::core::Deinitialize

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.4 release (AUTOSAR R21-11)
******************************

Defect fix: incorrect promise handling in ara::core::Future::then()

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

*******************************
R22.11 release (AUTOSAR R21-11)
*******************************

New Features
============
* Closed gaps in InstanceSpecifier, Promise, Span, and Variant classes - complete AR21-11 functionality provided for these types

Minor
=====
* Provide stack-based implementation for Optional class
* Future class then() API calls Abort() when accessed with an invalid future

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22-08 release (AUTOSAR R21-11)
*******************************

New Features
============
* API Migration to R21-11 Autosar Adaptive Standard (Only changed requirements in scope)

Minor
=====
* Requirements Update to R21-11 completed
* ASPICE SWE5 and SWE6 traceability to tests achieved
* Reduced warnings in generation of sphinx static HTML documentation

Efficiency Improvements
=======================
* Future class then() API no longer blocks, when the continuation funtion returns an unset future


*******************************
R22.06 release (AUTOSAR R20-11)
*******************************

1. No functional changes

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22.04 release (AUTOSAR R20-11)
*******************************

New Features
============
1. Implementation of the AbortHandler framework, for clients to deal with Violation error-scenarios.
2. Overview on Autosar ErrorDomains and usage guide for clients as part of Product Documentation.

Defect Fix
==========
1. AZB-21376: Old R18-10 backward compatible type-alias for Vector class has been deprecated.

Minor
=====
1. Technical Debt Reduction - Improvement of tested Requirements ratio with the Initialize/Deinitialize BT.
2. [PoC] Proposal of initial stakeholder requirements for Safe Allocator implementation.
3. GoogleTest version used in the repo has been updated to v1.11.

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R22.01 release (AUTOSAR R20-11)
*******************************

New Features
============
1. The AdaptiveCore R20-11 standard implementation was rolled out on the platform mainline for all FCs.
2. The core::SteadyClock class was introduced, the Array class has changed from an std::array type-alias to a custom wrapper implementation.
3. Bind() support for the void specialization of the Result class is now supported.

Minor
=====
1. Technical Debt Reduction - Requirements Status and Traceability Updation was completed.

**Release based on**: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21.10 release (AUTOSAR R19-11)
*******************************

1. A new spec-compliant version of the Future then() method has been implemented, that now returns a Future/Result type.
2. Technical Debt Reduction - Engineering Debt Step C0/C1 > 90% achieved.

**Release based on**: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21.08 release (AUTOSAR R19-11)
*******************************

1. Technical Debt Reduction - Future, Promise, Result and FutureErrorDomain classes have been fully qualified with tests.
2. Bug in the Result ValueOrThrow() method has been fixed, and can now be used by applications.

**Release based on**: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
