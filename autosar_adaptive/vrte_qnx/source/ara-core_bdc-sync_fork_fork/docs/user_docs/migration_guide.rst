###############
Migration Guide
###############

.. _migration_guide_v4.1:

*****************
core-types v4.1.0
*****************

New Features
============

CMake Exported Target
---------------------

- A new CMake target ``ara::core`` is available, which directly replaces all the ``CORE_TYPES``, ``CORE-TYPES``, and
  ``core-types`` CMake variables. The variables still exist but should not be used, and most will be removed in a future
  major update.

- CMake options have been changed. This will not affect anyone building using Conan with ``conanfile.py``, however
  anyone building manually will want to take a look at ``cmake/OptionVariables.cmake``.

- Library binaries now follow Linux conventions of using symlinks and version information in the name. The following
  binaries now exist (``->`` denotes a relative symlink), with the versioning following SemVer:
  - ``libcore-types.so -> libcore-types.so.X``
  - ``libcore-types.so.X -> libcore-types.so.X.Y.Z``
  - ``libcore-types.so.X.Y.Z``

- CMake package versioning now follows SemVer. Previously a version was compatible as long as it wasn't less than what
  was requested. This is separate to Conan package versioning, and does not affect anyone using solely Conan to find
  dependencies.

Defect Fix
==========

InstanceSpecifier Type
----------------------

- core-types now offers a new :cpp:class:`ara::core::autosar::InstanceSpecifier` type, which implements the ``InstanceSpecifier``
  interfaces **BUT** does not own the memory of the metamodel identifier string used to create it.
- This behavior is now AUTOSAR-compliant as defined in :need:`SWS_CORE_08021`.
- It is **strongly recommended** that all middleware function-clusters and Adaptive Applications switch to the new type,
  for AUTOSAR-compliance and implementation correctness in safety-relevant contexts.
- To validate one's implementation, please replace all occurrences of ``ara::core::InstanceSpecifier`` with ``ara::core::autosar::InstanceSpecifier``:
  
  - If there are no compilation or runtime problems with this change, the migration to the new type can be finalized immediately.
  - If problems such as failed runtime tests or aborts occur, this indicates that ``ara::core::autosar::InstanceSpecifier``
    instances are being used after the underlying strings used to create them are no longer in scope - please identify and
    fix such error-scenarios.

- The current ``InstanceSpecifier`` type i.e :cpp:class:`ara::core::noncompliant::InstanceSpecifier` **will be deprecated** in future and
  replaced by :cpp:class:`ara::core::autosar::InstanceSpecifier`, please refer to the :ref:`Known Limitations<known_lims_instspec>`.

.. hint::
   For a detailed code-example on the behaviors of both types and their interchangeability/coexistence, please refer to
   the :ref:`Product Documentation<product_doc_instspec>`.


.. _migration_guide_v4.0:

*****************
core-types v4.0.0
*****************

Breaking Changes
================

Future/Promise
--------------

- The :cpp:class:`ara::core::Future\<T, E>` and :cpp:class:`ara::core::Promise\<T, E>` types have now been refactored and
  no longer have the ``Alloc`` allocator template parameter.
- Previously, calling the ``then()`` method on a :cpp:class:`ara::core::Future\<T, E>` instance would use the allocator
  of that instance to allocate memory for the continuation processing.

  - This implementation has now been overhauled - with the new implementation, the allocator to be used **must** be passed
    as the first argument to the ``then()`` API in safety-relevant contexts
  - If no allocator is specified, the :cpp:class:`ara::core::pmr::internal::new_delete_memory_resource` will be used, thereby **leading
    to heap memory allocation**

  .. hint::
    This change was brought in to facilitate the sharing of :cpp:class:`ara::core::Future\<T, E>` objects across API and system borders, 
    and ensure compatibility. If the user of such a Future instance attaches a continuation upon receiving it, it is not the responsibility
    of the original creator/sender to ensure that enough memory is available for the continuation. Instead, the user is now tasked with providing 
    an allocator instance with enough underlying memory for the continuation to use.

- For a more detailed overview and examples, please refer to our :ref:`User Guide <mem_alloc_future_then>`.

New Features
============

Thread Safe Memory Resource
---------------------------

- This new class offers the same APIs as the old :cpp:class:`ara::core::pmr::safe_memory_resource` type, with the added
  benefit of its API being thread-safe with the usage of our :cpp:class:`ara::core::extension::Mutex` type.

- For a more detailed overview and code-example, please refer to our :ref:`Memory Allocator Guide <mem_alloc_thread_safe>`.

Mutex
-----

- core-types now offers a new :cpp:class:`ara::core::extension::Mutex` type, which has the benefit of implementing
  priority-inheritance for all supported platforms - this is not guaranteed by ``std::mutex``.

- Please refer to the :ref:`Product Documentation <product_doc_mutex>` for a more detailed overview.

Defect Fixes
============

- Copy/Move assignment of an uninitialized ``Result<T>`` instance no longer suffers from invalid memory access errors
  when ``T`` is default-constructible

  - The issue still occurs for ``T`` types that are non-default-constructible AND non-trivially-destructible,
    please see :ref:`Known Limitations<known_lims_result>`

- The implementation of the extraction/"put-to" ``operator>>`` overload of the ``ara::core::String`` class has been
  corrected to behave like its equivalent for ``std::string`` and also to prevent the creation of a temporary string
  object, which would have resulted in unnecessary heap allocations

- The implementation of the recursive-find ``rfind()`` API of the ``ara::core::StringView`` class, which accepts a character
  argument, has been corrected to return the correct index of the first occurrence - when searching from the right of the
  StringView instance i.e ``npos``


.. _migration_guide_v3.2:

*****************
core-types v3.2.0
*****************

New Features
============

Safe Memory Allocator
---------------------

- The safe memory allocator now uses ``nothrow new()`` / ``delete()`` functions to request/release memory from the heap manager,
  instead of the previous ``mmap()`` / ``munmap`` system calls to the OS.
- Although the additional type-safety offered by ``new/delete`` functions is not beneficial in this scenario (since pointers to raw 
  memory are being managed), they are preferred over ``malloc/free`` due to the restrictions imposed by the AUTOSAR Coding Rules.

.. hint::
   This change was brought in for the benefit of our users, as it is now much easier to measure memory consumption
   by the safe allocator with the help of heap profiling tools. For performance reasons, the maximum permissible
   memory for any process can still be configured via EXM in AUTOSAR Adaptive or by using ``setrlimit()`` in POSIX.


.. _migration_guide_v3.1:

*****************
core-types v3.1.0
*****************

New Features
============

String Type
-----------

- ``ara::core::String`` now uses ``ara::core::Abort``, to handle non-recoverable errors (classified as "Violations", 
  please refer to :need:`SWS_CORE_00021` for more details)
- In case users face compilation issues due to this change , please link against the core-types shared library using the
  exported CMake variable ``${core-types_LIBRARIES}``.

  - This is available to the CMake build system upon invocation of ``find_package(core-types REQUIRED)``.


.. _migration_guide_v3.0:

*****************
core-types v3.0.0
*****************

Breaking Changes
================

Set Type
--------

- The ``ara::core::Set`` data-type and ``Set.h`` header file are completely deprecated

  - The type is not specified by AUTOSAR
  - This also helps alleviate any open safety risks from an ASIL perspective

Initialization Framework
------------------------

- The :ref:`Initialization Framework <product_doc_init>` callback function ``ara_core_fcinit()`` function now accepts a
  pointer to an :cpp:type:`ara::core::Vector\<T,Allocator>` type as an argument, instead of the old ``ara::core::Set``

Safe Memory Allocator
---------------------

- The ``global_safe_memory_resource`` type has been deprecated. The polymorphic memory resource functionality for the
  global pool has been moved into the :cpp:class:`ara::core::pmr::GlobalSafeMemoryPool` type.


.. _migration_guide_v2.0:

*****************
core-types v2.0.0
*****************

Breaking Changes
================

Result Type
-----------

- ABI change

  - The internal implementation of the Result class has been migrated from :cpp:class:`ara::core::Variant\<Ts>` to a custom safe union
  - Type of `ara::core::Result<int, ara::core::ErrorCode>::mData` has been changed from ``ara::core::Variant<int, ara::core::ErrorCode>``
    to ``ara::core::internal::ResultStorage<int, ara::core::ErrorCode>``

- Triviality property change

  - :cpp:class:`ara::core::Result\<T, E>` is now trivially destructible, if T is also trivially destructible

Optional Type
-------------

- Move semantics

  - Moving an :cpp:class:`ara::core::Optional\<T>` instance is now possible

- Construction behavior similar to ``std::optional``

  - :cpp:class:`ara::core::Optional\<T>` now behaves exactly as [std::optional](https://en.cppreference.com/w/cpp/utility/optional/optional)
    during object construction

- ErrorCode handling

  - ``optional_error.h`` has been deprecated, with the implication being that :cpp:class:`ara::core::Optional\<T>` is exception-free
  - The implication is the invocation of :cpp:func:`ara::core::Abort` in case of an error from the user, which terminates the program

.. hint::
   Please check that the ``ara::core::Optional<T>`` contains a value **before** de-referencing it, using the overloaded
   parenthesis or arrow operator
