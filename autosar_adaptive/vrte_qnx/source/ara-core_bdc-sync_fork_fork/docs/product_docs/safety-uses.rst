.. _iso26262_considerations:

##############################
ISO26262 Safety Considerations
##############################

******************
CORE Safety Rating
******************

- The CORE function-cluster is rated **ASIL-B** according to the xAAP Safety Concept.
- This implies that the following modeled SW binaries are developed against the platform process for ISO26262 ASIL-B
  compliance, in addition to guaranteeing **Freedom-From-Interference (FFI)** requirements:

  - :need:`SB_CORE-TYPES-LIB` (shared library)
  - :need:`SB_CORETYPES` (header-only)


*************
Safety Manual
*************

- The overall xAAP product Safety Manual describes the generic and function-cluster specific safety requirements.
- The CORE function-cluster has the following dedicated Technical-Safety Requirements defined:

  - ``STK_SAF_CORE_TYPES``
  - ``STK_SAF_CORE_ERR_TYPS``
  - ``STK_SAF_CORE_Initialization``
  - ``STK_SAF_CORE_SAFE_ALLOCATOR``


******************
Assumptions of Use
******************

The following Assumptions-of-Use from the Safety Manual are in scope for the CORE function-cluster:

- ``AOU_SW_API_SELECTION``

  - **Users shall ensure** that the non-throwing version of an API is used in safety-relevant contexts, where applicable.
  - If an API can throw exceptions, this is documented as part of its Detailed Design.
  - Users of the CORE function-cluster are strongly encouraged to refer to the Detailed Design documentation for each API
    to understand its behavior, before using it - especially in safety-relevant contexts.


****************************
Safety Verification Strategy
****************************

Freedom From Interference
=========================

Freedom-From-Interference (FFI) is a key requirement for the CORE function-cluster. The following verification strategies
are in place to ensure FFI:

- The CORE function-cluster is developed according to the xAAP platform process for ISO26262 ASIL-B compliance.

  - Testing on all levels (Unit/Component/Qualification) follows the ISO26262 requirements for Testing strategies and
    uses Regression testing with fully automated tests
  - The test-specification and test-results are well documented and traceable to the respective requirements

- To prevent unwanted heap memory allocations:

  - Most of the offered data-types allocate their memory on the stack
  - **In the case of exceptions** (type-aliases to ``std::_`` types or container types like ``ara::core::String``): CORE
    offers a Realtime Embedded Safe Allocator so that users can preallocate the required amount of heap memory before
    entering the safety-relevant runtime phase of execution (after reporting ``kRunning`` to EXM)
  - A custom ``BanHeap`` shared library that terminates the test process upon calls to any of the heap-manager functions
    has been implemented (Treated as a Tool, Tool Classification completed)
    
    - A set of "Lean Binary Tests" have also been developed which link against the ``BanHeap`` library
    - This helps in immediately identifying any unexpected heap allocations from the CORE data-type interfaces

- To identify and prevent any blocking calls, memory leaks and/or deadlocks:

  - All production binaries + tests of CORE are compiled and executed with the following sanitizers enabled on Linux:

    - Address sanitizer
    - Leak sanitizer
    - Undefined behavior (UB) sanitizer
    - Thread sanitizer
  
  - Any identified issues have been fixed to ensure that the CORE function-cluster is free from interference.
