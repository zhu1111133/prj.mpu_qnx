Extensions to CoreTypes
=======================

Generic Requirements
--------------------

Memory management
^^^^^^^^^^^^^^^^^

According to ISO 26262-6:8.4.4, dynamic objects or variables are not allowed for a software unit.
The standard STL allocator can cause memory fragmentation and also the default usage of new and delete does not have deterministic execution time.
This is a problem for embedded C++ applications where compliance with AUTOSAR rule A18-5-5 is expected.
To improve memory management, custom allocator implementation is proposed.

One of the problems with regards to fragmentation is that objects of varying sizes are being allocated and freed.
If you allow for objects of wildly varying sizes to be allocated from the same memory pool, the fragmentation problem becomes much worse.
Heap memory allocation may happen during process startup.
With normal memory management - at least for debug builds - problems like writing over the bounds of a memory area can be detected.
This should also be considered for the custom allocator debug feature implementation.

Compatibility
^^^^^^^^^^^^^

Usage of standard library functionality
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Type compatibility checks
^^^^^^^^^^^^^^^^^^^^^^^^^

Data Type Specific Requirements
-------------------------------

Array
^^^^^

Byte
^^^^

AbortHandler
^^^^^^^^^^^^

CoreErrorDomain
^^^^^^^^^^^^^^^

ErrorCode
^^^^^^^^^

ErrorDomain
^^^^^^^^^^^

Exception
^^^^^^^^^

Future
^^^^^^

FutureErrorDomain
^^^^^^^^^^^^^^^^^

FutureException
^^^^^^^^^^^^^^^

Generic helper functions
^^^^^^^^^^^^^^^^^^^^^^^^

InstanceSpecifier
^^^^^^^^^^^^^^^^^

Map
^^^

NonMemberContainerAccess
^^^^^^^^^^^^^^^^^^^^^^^^

Optional
^^^^^^^^

Promise
^^^^^^^

Result
^^^^^^

Span
^^^^

String
^^^^^^

StringView
^^^^^^^^^^

Variant
^^^^^^^

Vector
^^^^^^

Framework Functionality
-----------------------

Initialization and Deinitialization
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The (De)Initialize API are all functions of the AUTOSAR Core Types specification that manage the initialization or deinitialization of the Adaptive Runtime Environment.

.. sw_req:: When the (De)Initialize API is called concurrently from multiple execution contexts of a process, all calls shall either be successful or fail (not both).
   :id: SWS_AUTOSAR_CORETYPES_EXT_222462
   :dng_id: 222462
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   When the (De)Initialize API is called concurrently from multiple execution contexts of a process, all calls shall either be successful or fail (not both).

   .. verify:: Call multiple times, once for good, once for bad case, check that the returned Result contains the same content for all calls.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222462

      Call multiple times, once for good, once for bad case, check that the returned Result contains the same content for all calls.


.. sw_req:: The Initialize() API shall have the same result if called multiple times, if the loaded shared objects are the same and the Deinitialize() API has not been called.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222384
   :dng_id: 222384
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The Initialize() API shall have the same result if called multiple times, if the loaded shared objects are the same and the Deinitialize() API has not been called.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222384
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222384

      Call multiple times, once for good, once for bad case, check that the returned Result contains the same content for all calls.


.. sw_req:: On successful deinitialization, the Deinitialize() API shall reset all internal state of ara::core, so that Initialize() can be called again.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222589
   :dng_id: 222589
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   On successful deinitialization, the Deinitialize() API shall reset all internal state of ara::core, so that Initialize() can be called again.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222589
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222589

      Reset all the states, so that Initialize API can be called again.


.. sw_req:: On first call to the Initialize API, the Adaptive Runtime shall be initialized.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222559
   :dng_id: 222559
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   On first call to the Initialize API, the Adaptive Runtime shall be initialized.

   .. verify:: Check that custom Init functions are called on first call to the API.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222559

      Check that custom Init functions are called on first call to the API.

.. sw_req:: The (De)Initialize API shall not execute an (de)initialization function again after it has executed successfully.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222736
   :dng_id: 222736
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The (De)Initialize API shall not execute an (de)initialization function again after it has executed successfully.

   .. verify:: Check that initialize/deinitialize calls the custom init functions under all conditions or return value of the custom init functions only once.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222736

      Check that initialize/deinitialize calls the custom init functions under all conditions or return value of the custom init functions only once.


.. sw_req:: On call to the Initialization API, the ara::core functionality shall execute declared initialization functions.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222464
   :dng_id: 222464
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   On call to the Initialization API, the ara::core functionality shall execute declared initialization functions.

   .. verify:: Check that a custom declared init function is called when ara::core::Initialize is called.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222464

      Check that a custom declared init function is called when ara::core::Initialize is called.


.. sw_req:: The ara::core functionality shall allow to declare one initialization function for each loadable shared object of a process (library) by means of exposing a predefined symbol in the shared object.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222648
   :dng_id: 222648
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The ara::core functionality shall allow to declare one initialization function for each loadable shared object of a process (library) by means of exposing a predefined symbol in the shared object.

   .. verify:: Check that if the right symbol for a function is exposed in a shared object, this function is called.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222648

      Check that if the right symbol for a function is exposed in a shared object, this function is called.


Each initialization function must hence reside in a separate shared object.

.. sw_req:: The initialize functionality shall be limited to a single function signature for all declared initialization/deinitialization functions.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222465
   :dng_id: 222465
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework



   +---+------------------------------------------------------------------------------------------------------------------------------------------+
   |   | The initialize functionality shall be limited to a single function signature for all declared initialization/deinitialization functions. |
   +---+------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Check that the same API signature can be used across different shared objects.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222465

      Check that the same API signature can be used across different shared objects.


.. sw_req:: The Deinitialize() API shall only execute deinitialization functions, whose initialization function was executed successfully.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222590
   :dng_id: 222590
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The Deinitialize() API shall only execute deinitialization functions, whose initialization function was executed successfully.

   .. verify:: Check that if you load a shared object after ara::core::Initialize has already been called, then the custom deinit function of that shared object is not called when Deinitialize() is called.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222590

      Check that if you load a shared object after ara::core::Initialize has already been called, then the custom deinit function of that shared object is not called when Deinitialize() is called.


.. sw_req:: If an error occurs in a (de)initialization function, then this error shall be returned by the (De)Initialization API.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222558
   :dng_id: 222558
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   If an error occurs in a (de)initialization function, then this error shall be returned by the (De)Initialization API.

   .. verify:: Check that the errors from a custom init function are propagated out in the ara::core:Initialize Result object.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222558

      Check that the errors from a custom init function are propagated out in the ara::core:Initialize Result object.


.. sw_req:: The (De)Initialize() API shall not execute any more (de)initialization functions after one deinitialization function has returned an error.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222567
   :dng_id: 222567
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The (De)Initialize() API shall not execute any more (de)initialization functions afterone deinitialization function has returned an error.

   .. verify:: Check that in sequential call to the custom deinit functions, if one functions fails, then the other custom deinit functions are not called anymore.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222567

      Check that in sequential call to the custom deinit functions, if one functions fails, then the other custom deinit functions are not called anymore.


.. sw_req:: The (de)initialize functionality shall support that individual initialization functions can signal that their demands for (de)initialization of other (de)initialization functions are not fulfilled.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222662
   :dng_id: 222662
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The (de)initialize functionality shall support that individual initialization functions can signal that their demands for (de)initialization of other (de)initialization functions are not fulfilled.

   .. verify:: Check that such signal exists and that a logic is in place that tries to load the dependent init functions then before calling again to the function that had the need.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222662

       Check that such signal exists and that a logic is in place that tries to load the dependent init functions then before calling again to the function that had the need.


.. sw_req:: The (de)initialize functionality shall support that individual initialization functions can signal their final failure of (de)initialization.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222564
   :dng_id: 222564
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The (de)initialize functionality shall support that individual initialization functions can signal their final failure of (de)initialization.

   .. verify:: Check that such signal exists and that initialization is interrupted with an error message in the Result.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222564

      Check that such signal exists and that initialization is interrupted with an error message in the Result.


.. sw_req:: The (de)initialize functionality shall iteratively attempt to call (de)initialization functions until all (de)initialization functions have succeeded or at least one function has finally failed.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222663
   :dng_id: 222663
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The (de)initialize functionality shall iteratively attempt to call (de)initialization functions until all (de)initialization functions have succeeded or at least one function has finally failed.

   .. verify:: Check that functions are called again if they have signaled unfulfilled requirements.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222663

      Check that functions are called again if they have signaled unfulfilled requirements.


.. sw_req:: The Initialize() API shall abort with an error, if all remaining initialization functions have consecutively signaled, that they need dependencies.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222565
   :dng_id: 222565
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   The Initialize() API shall abort with an error, if all remaining initialization functions have consecutively signaled, that  they need dependencies.

   .. verify:: Create a circular dependency between two custom init functions and check that the ara::core::Initialize returns with an Error.
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222565

      Create a circular dependency between two custom init functions and check that the ara::core::Initialize returns with an Error.


This is to avoid an infinite loop.


Abnormal process termination
""""""""""""""""""""""""""""

.. sw_req:: Deviation to SWS_CORE_00050
   :id: SWS_AUTOSAR_CORETYPES_EXT_222658
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_InitializationFramework

   `SWS_CORE_00050` is rejected because 'noexcept' cannot be a part of an alias as per C++14 language standards. 
   To be compatible to C++14 the **Symbol**  AbortHandler, is provieded as specified below.

   .. code-block::

      using AbortHandler = void (*)();

   .. verify:: check existence by reference.


Allocator
^^^^^^^^^

The allocator shall prevent faults caused by a fragmented heap, avoid mismatched allocation/deallocation and
offer consistent allocation/deallocation execution times.

.. sw_req:: Allocator shall be able to provide continuous blocks of uninitialised memory from an existing pool
   :id: SWS_AUTOSAR_CORETYPES_EXT_222570
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check that object created can access memory and store data

.. sw_req:: Core types shall provide an interface to define memory requirements
   :id: SWS_AUTOSAR_CORETYPES_EXT_222571
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Verify the particular memory size can be requested

.. sw_req:: Core types shall provide an interface for memory to be acquired from the OS
   :id: SWS_AUTOSAR_CORETYPES_EXT_222572
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: covered by code review

.. sw_req:: The form of the delete expression shall match the form of the new expression used to allocate the memory
   :id: SWS_AUTOSAR_CORETYPES_EXT_222573
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   If scalar (non-array) form of the new is used then array delete expression would not be used

   .. verify:: check that error is thrown when different forms are used

.. sw_req:: To ensure the worst-case execution time, memory management allocate functions shall be executed without context switch or system calls
   :id: SWS_AUTOSAR_CORETYPES_EXT_222574
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check by code review

.. sw_req:: If the allocator cannot provide requisite memory to the application, it shall be treated as a Violation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222575
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check that a Violation is raised by the caller, if size of memory requested is larger than the remaining free continuous pool memory

.. sw_req:: Debug features for memory management operations shall be provided
   :id: SWS_AUTOSAR_CORETYPES_EXT_222576
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check that memory usage can be tracked and writing over bounds of allocated memory can be flagged


New Allocator
^^^^^^^^^^^^^

The new allocator shall perform memory management functions and can change the memory resource at runtime while keeping the type of the allocator.

.. sw_req:: Allocator shall provide deterministic behavior resulting with the existence of worst-case execution time
   :id: SWS_AUTOSAR_CORETYPES_EXT_222577
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check the deterministic behavior of the allocator

.. sw_req:: The New Allocator shall be able to provide the sufficient memory to a process,to avoid running out of memory.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222578
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Verify with a test case that the Allocator does not throw bad_alloc exception

.. sw_req:: The New Allocator should avoid mismatched allocations or deallocations of memory
   :id: SWS_AUTOSAR_CORETYPES_EXT_222579
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check proper allocation and deallocation of the memory

.. sw_req:: The Allocator should give strict control over the object or function by providing a valid Ownership
   :id: SWS_AUTOSAR_CORETYPES_EXT_222580
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check the correct instance of the class is called/modified

.. sw_req:: The New Allocator shall abort with a fatal Error, if process is running out of memory.
   :id: SWS_AUTOSAR_CORETYPES_EXT_222581
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :implemented_by: AZB_3645

   .. verify:: Check for bad_alloc of memory and set relevant flags
