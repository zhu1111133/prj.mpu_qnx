##############
Delivery Notes
##############

*****************************
1.4.6 hotfix (AUTOSAR R21-11)
*****************************

Patch
=====

* documentation and process traceability Improvements

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.5 release (AUTOSAR R21-11)
******************************

Patch
=====

* quality improvements

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.4 release (AUTOSAR R21-11)
******************************

Patch
=====

* add missing include of abort.h in string_view.h

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.3 release (AUTOSAR R21-11)
******************************

Patch
=====

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* ara-core's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.2 release (AUTOSAR R21-11)
******************************

Patch
=====

* Infrastructure-related changes are made in this release.
* There are no updates to the LOG software in this release
* ara-core's users can skip updating to this release

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.1 release (AUTOSAR R21-11)
******************************

Patch
=====

* Update known_limitations documentation

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.4.0 release (AUTOSAR R21-11)
******************************

Minor
=====

* Calls to std::terminate are replaced with calls to Abort
* Add support for returning an Optional type to the Result class

Patch
=====

* Overall quality improvements

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.7 release (AUTOSAR R21-11)
******************************

Patch
=====

* Exceptions are documented
* Building with compiler flag -fno-exceptions is now fully supported

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.6 release (AUTOSAR R21-11)
******************************

Patch
=====

* removal of ara::core::Abort calls in variant_internal.hpp

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.5 release (AUTOSAR R21-11)
******************************

Patch
=====

* number of static code analysis warnings reduced
* removed not needed throws in ara::core::String
* fixed race condition for multiple calls to ara::core::Initialize and ara::core::Deinitialize

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

******************************
1.3.4 release (AUTOSAR R21-11)
******************************

Defect fix: incorrect promise handling in ara::core::Future::then()

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib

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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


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

Released based on: C++14, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21.10 release (AUTOSAR R19-11)
*******************************

1. A new spec-compliant version of the Future then() method has been implemented, that now returns a Future/Result type.
2. Technical Debt Reduction - Engineering Debt Step C0/C1 > 90% achieved.

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib


*******************************
R21.08 release (AUTOSAR R19-11)
*******************************

1. Technical Debt Reduction - Future, Promise, Result and FutureErrorDomain classes have been fully qualified with tests.
2. Bug in the Result ValueOrThrow() method has been fixed, and can now be used by applications.

Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib
