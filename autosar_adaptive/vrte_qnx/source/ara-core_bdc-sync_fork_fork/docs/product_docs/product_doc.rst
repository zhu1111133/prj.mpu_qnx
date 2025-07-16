#####################
Product Documentation
#####################

.. contents:: Contents
   :depth: 3


************
Introduction
************

- Adaptive Platform Core (commonly referred to as "core-types") defines common data-types and functionality that is meant to
  be used by platform FCs as well as Adaptive Applications, as part of their public interfaces and internal implementation.
- It supports source-code portability for Adaptive applications by decoupling the types from the underlying system, by taking
  advantage of ``POSIX`` APIs as well as ``C++`` language constructs.
- It also helps provide a rich and modern programming environment, by implementing back-ported modern data-types supported by
  the latest ISO cpp standards.


**************
Implementation
**************

- core-types is a standalone implementation and as such has no dependencies to other platform FCs.
- The data-types are provided as templated wrapper-class implementations around their respective ``std::_`` type (:need:`SB_CORETYPES`).
- All other constructs offered by core-types are implemented as part of the dynamic library (:need:`SB_CORE-TYPES-LIB`).


********
Features
********

Based on their scope, the following broad classification can be made regarding the features offered by core-types:

- `Initialization/De-initialization Framework`_
- `AbortHandler Framework`_
- `Data Types`_
- `Memory Allocators`_

They are described in greater detail in the following sections.

.. _product_doc_init:

Initialization/De-initialization Framework
==========================================

- The :cpp:func:`ara::core::Initialize` and :cpp:func:`ara::core::Deinitialize` APIs centrally manage the startup and shutdown functions that
  are responsible for initializing and de-initializing the global data structures and threads within the process context of an Adaptive Application.
- As a rule of thumb, prior to initialization of the ARA framework - no interaction with the ARA APIs is possible.

  - If this occurs, the middleware service offering the called API **MAY** treat this as a ``Violation`` (non-recoverable error)
  - This is, however, not mandatory and even intentionally supported in some cases. E.g: Early logging via the ``ara::log`` APIs.

- In the case of the former scenario, such non-recoverable errors are handled by usage of the :cpp:func:`ara::core::Abort` API.

.. hint::
   - It is strongly recommended to peruse the product documentation of the ARA services being used inside an application, to check
     and confirm whether the provider of the service treats the non-invocation of ``Initialize()`` & ``Deinitialize()`` as violations.
   
   - E.g: The LOG and PER services from the xAAP platform mandate the invocation of these APIs, to initialize their services, while
     DIA is more relaxed.

   - In this case, the constraint would arise from atleast 1 service requiring them to be called - meaning users wishing to consume
     either the LOG or PER service are mandated to invoke the APIs.

Function Prototype
------------------

- Shared objects that need to use (de-)initialization functionality must export the following symbols:

  - ``extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String> *features, ara::core::Result<ara::core::InitializationStatus> *result)``

    - If the callee depends on other services to be initialized prior to its own initialization, it can check the ``features`` Vector for the
      presence of the unique strings identifying those services. If a service required by the callee has not yet been initialized, the callee
      must set ``result`` to ``InitializationStatus::DEP_NEEDED``.
    - The callee should add a unique string of its own to the ``features`` Vector when initialization has completed successfully. This allows
      other services to determine the initialization status of the callee.

  - ``extern "C" void ara_core_fcdeinit(ara::core::Result<ara::core::InitializationStatus> *result)``

Function Arguments
------------------

- The parameter of type ``ara::core::Result<ara::core::InitializationStatus>*`` is used by the callee to communicate
  success or failure of the (de-)initialization.

    - If the callee depends on the initialization of a specific service to have completed before its own initialization,
      it can set the Result to indicate that a dependency is missing.
    - The framework will then retry the initialization of the service after having completed other pending initialization calls.

- The initialization function has a parameter of type ``ara::core::Vector<ara::core::String>*``. This Vector holds the
  unique names of services that have already been initialized.

    - Once initialization has completed successfully, the callee should add its own unique identifier to the list of
      initialized service names. This is entirely optional for most services.
    - It is only required when initialization dependencies between services are known or anticipated.

.. important::
   If multiple shared objects add the same service name to the ``ara::core::Vector<ara::core::String>*`` parameter, this is treated
   as a violation by the Initialization/De-initialization Framework and results in the calling process being aborted.

Initialization Error Codes
--------------------------

.. list-table::
    :widths: auto
    :header-rows: 1

    * - Error Code
      - Description
    * - ``ara::core::CoreInitErrc::kInitializationFuncError``
      - The initialization function of one of the shared objects loaded by the running process reported an error.
    * - ``ara::core::CoreInitErrc::kInitDependencyResolutionError``
      - This error is reported when a circular dependency among shared objects has been detected. This can happen when
        shared object 'A' waits for shared object 'B' to be initialized while shared object 'B' waits for shared object
        'A' to complete its initialization. As described above, shared objects may use the ``features`` Vector to
        determine the names of the already initialized services.
    * - ``ara::core::CoreInitErrc::kInitDeinitNotFound``
      - The symbol of the deinitialization function has not been found in one of the shared objects. If a shared object
        wants to make use of the Initialization/De-initialization Framework, it has to export the pre-defined symbols of
        both the initialization and the de-initialization callbacks as explained under `Function Arguments`_

.. note::
   - It is recommended to make the :cpp:func:`ara::core::Initialize` call in a place where it is guaranteed that static memory
     initialization has completed. Usually, this would be the first call inside of the ``main()`` function of an application.
   
   - Similarly, It is recommended to make the :cpp:func:`ara::core::Deinitialize` call in a place where it is guaranteed that
     destruction of statically initialized data has not started. E.g: As the final call in the ``main()`` function, before exiting.

.. hint::
   Please refer to the How-Tos section for :ref:`Usage Examples<howto_init_framework>`.


AbortHandler Framework
======================

Types of unsuccessful operations
--------------------------------

During the execution of a process using ARA APIs, different abnormal conditions might be detected that need to be handled and/or reported.
Based on their nature, the following types of unsuccessful operations are distinguished within the Adaptive Platform:

1. **Semantics of an Error:** An Error is the inability of an assumed-bug-free API function to fulfill its specified purpose; it is often a
   consequence of invalid and/or unexpected (i.e. possibly valid, but received in unexpected circumstances) input data. An Error is
   considered to be recoverable.

2. **Semantics of a Violation:** A Violation is the consequence of failed pre- or post-conditions of internal state of the application framework.
   They are the Adaptive Platform's analog to a failed assertion. A Violation is considered to be non-recoverable.

3. **Semantics of a Corruption:** A Corruption is the consequence of the corruption of a system resource, e.g. stack or heap overflow, or a
   hardware memory flaw (including even, for instance, a detected bit flip). A Corruption is considered to be non-recoverable.

4. **Semantics of a Failed Default Allocation:** A failed default allocation is the inability of the framework's default memory allocation
   mechanism to satisfy an allocation request.

It is expected that a ``Violation`` or ``Corruption`` might occur during development of the framework, when new features are just coming
together, but will not be experienced by a user (i.e. an application developer), unless there is something seriously wrong in the system's
environment (e.g. faulty hardware: Corruption), or basic assumptions about resource requirements are violated (Violation), or possibly the
user runs the framework in a configuration that is not supported by its vendor (Violation).

Handling of unsuccessful operations
-----------------------------------

The types of unsuccessful operations defined above are to be handled in different ways.

1. **Handling of Errors:** An Error shall be returned from the function as an instance of ``ara::core::Result`` or ``ara::core::Future``.

2. **Handling of Violations:** If a Violation is detected, then the operation shall be terminated by either:
   - throwing an exception that is **not** a subclass of ``ara::core::Exception``
   - explicitly terminating the process via a call to :cpp:func:`ara::core::Abort`

3. **Handling of Corruptions:** If a Corruption is detected, it shall result in unsuccessful process termination, in an implementation-defined
   way. It can either be abnormal or normal unsuccessful termination, depending on the implementation's ability to detect the Corruption and
   to react to it by cleaning up resources.

4. **Handling of failed default allocations:** A "failed default allocation" shall be treated the same as a Violation.

Abort APIs
----------

- They are used to terminate the current process to handle non-recoverable errors classified as ``Violations``.
- Before terminating, a log message is output to the process's standard error stream, which includes the text given as
  argument to the API. The text argument points to a null-terminated string with static storage duration.

.. note::
    The type of the text argument is a raw pointer (instead of a more "modern" type such as StringView) in order to
    increase the chances that the function call succeeds even in situations when e.g. the stack has been corrupted.

- This function will never return to its caller. The stack is not unwound: destructors of variables with automatic
  storage duration are not called.
- An application can define a custom handler by calling the function ``SetAbortHandler()``. If such an Abort Handler
  has been installed, it is called in turn when ``Abort()`` is invoked, but after the log message has been output.
- If there is no custom Abort handler, or if there is one and it returns, then the invocation of this function will
  terminate the process via a call to ``std::abort()``.
- :cpp:func:`ara::core::Abort` is thread-safe - a call to this function when another call is already in progress will
  block the calling thread.

.. hint::
   Please refer to the How-Tos section for :ref:`Usage Examples<howto_abort_framework>`.


Data Types
==========

.. important::
  Unless otherwise noted, the data types provided by ``core-types``, just like their counterparts from the C++ standard library, 
  are not thread-safe.

Error Handling
--------------

ErrorDomain
^^^^^^^^^^^

ErrorDomain constitutes a base class for error domain implementations.

**Class:**

- :cpp:class:`ara::core::ErrorDomain`

**Types:**

- :cpp:type:`ara::core::ErrorDomain::IdType`
- :cpp:type:`ara::core::ErrorDomain::CodeType`
- :cpp:type:`ara::core::ErrorDomain::SupportDataType`

.. hint::
   Please also refer to the How-Tos section on :ref:`creating Error Domains<howto_error_domains>`.


ErrorCode
^^^^^^^^^

- The error code value is an enumeration, which holds a domain-specific error.
- When stored into an ``ara::core::ErrorCode``, it is type-erased into an integral type and thus handled similarly to a C-style error code.
- It is a form of error code; however, it is a class type, loosely modeled on ``std::error_code``.

**Class:**

- :cpp:class:`ara::core::ErrorCode`


Exception
^^^^^^^^^

Exception constitutes the base type for all exception types defined by the Adaptive Platform.

**Class:**

    :cpp:class:`ara::core::Exception`


Core Error Domain
^^^^^^^^^^^^^^^^^

Core Error Domain implements the `ErrorDomain`_ class and contains the errors that can originate from within core-types itself.

**Enum:**

- :cpp:enum:`ara::core::CoreErrc`

**Classes:**

- :cpp:class:`ara::core::CoreException`
- :cpp:class:`ara::core::CoreErrorDomain`
- :cpp:class:`ara::core::CoreErrorDomain`

**Types:**

- :cpp:type:`ara::core::CoreErrorDomain::Errc`
- :cpp:type:`ara::core::CoreErrorDomain::Exception`


Containers
----------

Array
^^^^^

- The Array type represents a container which encapsulates fixed size arrays.
- Due to its nature, the Array type does not dynamically allocate memory on the heap.

**Class:**

- :cpp:type:`ara::core::Array\<T, std::size_t>`

.. warning::
   The ``ara::core::Array`` implementation does not take measures to prevent faults by e.g: sanitizing user-inputs.
   Users **must** reference the detailed design of the Array APIs before being used, which documents if special care
   needs to be taken when doing so - especially in safety-relevant contexts.


Vector
^^^^^^

- The Vector type provides a variable size array of contiguous allocated objects supporting efficient iteration and access.
- The class is a type-alias to ``std::vector``.
- To prevent dynamic memory allocation, its template parameter ``Allocator`` can explicitly be made to use a custom allocator
  that uses pre-allocated memory. When not specified, it defaults to ``std::allocator`` **that will use heap allocations.**

**Class:**

- :cpp:type:`ara::core::Vector\<T, Allocator>`


Map
^^^

- The Map type represents a relational container that contains key-value pairs with unique keys.
- The class is a type-alias to ``std::map``.
- To prevent dynamic memory allocation, its template parameter ``Allocator`` can explicitly be made to use a custom allocator
  that uses pre-allocated memory. When not specified, it defaults to ``std::allocator`` **that will use heap allocations.**

**Class:**

- :cpp:type:`ara::core::Map\<K, V, std::less\<K>, Allocator>`


Span
^^^^

- The Span type constitutes a view over a contiguous sequence of objects, the storage of which is owned by another object.
- The core-types Span implementation is based on ``std::span``.
- The class supports the usual ``std::span`` operations including iteration (begin, end, rbegin, cbegin, etc.)

**Class:**

- :cpp:type:`ara::core::Span\<T, std::size_t>`


Concurrency
-----------

Future
^^^^^^

- A Future is used to share state, e.g. a Method return value etc. between provider and subscriber applications.
- Using the Future returned from a Method, a subscriber application can retrieve the return value from the providing service
  with the Future, properly synchronizing the access as required.
- The use of Future as the proxy method return enables asynchronous methods, as the execution of subscriber and provider are decoupled.
- The subscriber can use :cpp:func:`ara::core::Future\<T, E>::get` to retrieve the actual value (this method will block until a result
  is available) or :cpp:func:`ara::core::Future\<T, E>::then` to register a callback to be invoked when the service result is known.
- The following methods can be used to wait for a value to be available:

  - :cpp:func:`ara::core::Future\<T, E>::wait`
  - :cpp:func:`ara::core::Future\<T, E>::wait_for`
  - :cpp:func:`ara::core::Future\<T, E>::wait_until`

- The API :cpp:func:`ara::core::Future\<T, E>::is_ready` is provided to query if a value/error is available in the Future object.

.. warning::
   If the APIs :cpp:func:`ara::core::Future\<T, E>::GetResult` and :cpp:func:`ara::core::Future\<void, E>::GetResult` return
   a Result object containing an error that was not explicitly set by the user, heap memory will have been allocated.

**Future Exception:**

- Exceptions thrown by the Future class are of type ``FutureException``, that is modeled on the related ``std::future_error`` class.

**Classes:**:

- :cpp:class:`ara::core::FutureException`
- :cpp:class:`ara::core::Future\<T, E>`
- :cpp:class:`ara::core::Future\<void, E>`

**Enums:**

- :cpp:enum:`ara::core::future_errc`
- :cpp:enum:`ara::core::future_status`

**Types:**

- :cpp:type:`ara::core::FutureErrorDomain::Errc`
- :cpp:type:`ara::core::FutureErrorDomain::Exception`


.. _productdoc_future_callables:

Callables
^^^^^^^^^

- A callable refers to any entity that can be invoked or called like a function. Callables include:

  - Functions
  - Function pointers
  - Function objects (also known as functors)
  - Lambda expressions
  - In some cases, classes with overloaded ``operator()``

- Function pointers, when they are the most appropriate solution for a specific problem or use-case, can be
  used. Nonetheless, modern C++ offers more powerful abstractions like lambda expressions and function objects
  (functors) that provide greater flexibility and type safety.

- Lambda expressions are generally acceptable as long as they adhere to the required syntax and guidelines
  regarding parameter lists, return types, and explicit variable capturing. Following these guidelines
  enhances code readability and maintainability while avoiding potential pitfalls.

- The use of callables together with the Future ``then()`` API is constrained by adherence to the
  `Guidelines for the use of the C++14 language in critical and safety-related systems`_.

- This means that any callable employed in this context must strictly follow the guidelines outlined in that
  document to ensure code reliability, safety, and suitability for critical applications. Failure to comply
  with these guidelines may result in unpredictable behavior and is discouraged for safety-critical systems.

.. hint::
   Please refer to the Memory Allocators section for dedicated :ref:`Usage Examples<mem_alloc_future_then>` and also note
   the dedicated :ref:`Helper Functions<mem_alloc_helper_utils>` offered to consumers of the Future/Promise type together
   with a ``safe_memory_resource``.

.. warning::
    Please be aware, that binding arguments to functions using ``std::bind`` is explicitly forbidden by the
    AUTOSAR coding guidelines (Rule ID: A18-9-1).


The *then* continuation
^^^^^^^^^^^^^^^^^^^^^^^

The following example shows how to use the :cpp:class:`ara::core::Future\<T, E>::then` API to register a callable, also
known as a continuation, which is executed as soon as the associated :cpp:class:`ara::core::Promise\<T,E>` is fulfilled.

.. literalinclude:: ../../example/async_processing/main.cpp
   :name: async_processing
   :language: cpp
   :linenos:
   :lines: 12-


**Example of Incorrect Usage:**

.. important:: 
   Since the Future type is move-only, we strongly discourage storing references to any Future object that is moved 
   into ``then()``/continuation/lambda execution. Accessing this Future instance is still possible since the shared-state 
   is only torn down when the associated Promise object goes out-of-scope/is destroyed, but illegal - it will result in 
   segmentation faults (SIGSEGV) or process terminations (SIGABRT).

.. code-block:: cpp

   ara::core::Promise<int> p;
   auto f = p.get_future();   
   auto& ref_to_f = f;  
   auto f_con = f.then([&ref_to_f](ara::core::Future<int> fl){
       // ..
       // do something with ref_to_f <- bug
       // ..
       // 
       // f.then() -> f is moved into the continuation as fl.
       //
       // The object to which ref_to_f refers still exists, but its data has been 
       // moved to fl. Accessing objects via an invalid reference can lead to a
       // segmentation fault or process aborts.
       // 
       // This is equivalent to:
       // 
       // T a();
       // T b = std::move(a);
       // a.foo() <- bug   
       auto res = fl.GetResult();
   });

   ///@attention The lifetime of the continuation object is managed by the Promise and Future classes.
   ///           The continuation remains in the shared state as long as the Promise or
   ///           Future object is alive.


Promise
^^^^^^^

- A Promise is used to reserve state, e.g. for a Method return value, that is subsequently shared between provider and
  subscriber applications using the associated Future instance.
- The provider service uses one of the following methods to update the shared state:

  - :cpp:func:`ara::core::Promise\<T, E>::SetValue`
  - :cpp:func:`ara::core::Promise\<T, E>::SetError` 

- The subscriber applications can then retrieve the value using the :cpp:func:`ara::core::Future\<T, E>::get` API on the
  related Future instance.

**Classes:**

- :cpp:class:`ara::core::Promise\<T, E>`
- :cpp:class:`ara::core::Promise\<void, E>`

**Enums:**

- :cpp:enum:`ara::core::future_errc`
- :cpp:enum:`ara::core::future_status`


.. _product_doc_mutex:

Mutex
^^^^^

- The ``std::mutex`` type provided by the C++ standard library implements the priority inheritance protocol only on QNX. This 
  means that on other platforms, usage of ``std::mutex`` could lead to a scenario in which priority inversion occurs.

- Hence, a new ``Mutex`` type is implemented within the ``ara::core::extension`` namespace that is a thin wrapper around
  the native POSIX ``pthread_mutex`` type.

- The ``extension::Mutex`` type provides the same functionality as ``std::mutex`` but with the priority inheritance protocol
  implemented by default on all supported platforms (QNX and Linux).

**Class:**

- :cpp:class:`ara::core::extension::Mutex`


Return Value Types
------------------

Result
^^^^^^

- The Result class is a template wrapping a return-value type T and an error type E.
- The template parameter E defaults to ``ara::core::ErrorCode`` and can be omitted.
- It is mostly used as the return value type from Adaptive APIs, to signal either successful completion of a function execution
  that returns a value T or an unsuccessful operation that sets the error E.
- Various helper conversions are supported e.g an implicit conversion of ``Result<T>`` to ``bool`` is equivalent to the ``HasValue()``
  method and can thus be used in conditional tests - an overloaded parenthesis operator is provided for this reason.
- No dynamic memory is allocated when an instance of Result type is created.

**Classes:**

- :cpp:class:`ara::core::Result\<T, E>`
- :cpp:class:`ara::core::Result\<void, E>`

**Types:**

- :cpp:type:`ara::core::Result::value_type`
- :cpp:type:`ara::core::Result::error_type`
- :cpp:type:`ara::core::Result\<void, E>::value_type`
- :cpp:type:`ara::core::Result\<void, E>::error_type`


Optional
^^^^^^^^

- The Optional manages values that may or may not be present, depending on the success/failure of the returning operation.
- The existence can be evaluated during both compile-time as well as runtime.
- The class provides all constructs similar to ``std::optional`` as specified by ISO/IEC 14882 2017. Exceptions to this,
  which are part of Specification of Adaptive Platform Core, are:

  - No member functions with the name ``value()`` are provided
  - No class named ``bad_optional_access`` is defined in the ``ara::core`` namespace

- The Optional type allocates memory for its type T on the stack - no dynamic memory allocation takes place.

**Class:**

- :cpp:class:`ara::core::Optional\<T>`


Variant
^^^^^^^

- The Variant class represents a type-safe union - a variant template can be instantiated with multiple types, but it
  can only hold the value of one of its members at any given instant.
- The Variant type allocates memory for the largest of its types T on the stack - no dynamic memory allocation takes place.

**Class:**

- :cpp:class:`ara::core::Variant\<Ts>`


String Types
------------

String
^^^^^^

- The String type provides a convenient abstraction around character arrays where the creating object owns the underlying storage.
- The class supports the usual ``std::string`` operations including iteration (begin, end, rbegin, etc.), query (size, length, empty etc.),
  search (find etc.) and access (front, back, data etc.)
- To prevent dynamic memory allocation, its template parameter ``Allocator`` can explicitly be made to use a custom allocator
  that uses pre-allocated memory.

.. warning::
   If an ``Allocator`` is not specified, it defaults to ``std::allocator`` **that will use heap allocations**. For usage
   of ``ara::core::String`` in safety-relevant contexts together with a custom allocator, please refer to our
   :ref:`Memory Allocator User Guide <mem_alloc_complete_example>` for guidelines & a detailed code-example.

**Classes:**

- :cpp:type:`ara::core::BasicString\<Allocator>`
- :cpp:type:`ara::core::String`


StringView
^^^^^^^^^^

- The StringView type provides a read-only view over a character string.
- As it is read-only, the storage of the underlying string is **owned by another object.**
- The class supports the usual ``std::string_view`` operations including iteration (begin, end, rbegin, etc.),
  query (size, length, empty etc.), search (find, etc.) and access (front, back, data, etc.)
- Operations that attempt modify the underlying character string are not supported. However, the StringView itself can be manipulated.

**Class:**

- :cpp:type:`ara::core::StringView`


AUTOSAR Datatypes
-----------------

.. _product_doc_instspec:

InstanceSpecifier
^^^^^^^^^^^^^^^^^

- The InstanceSpecifier type provides abstraction to represent AUTOSAR Meta-Model identifiers as objects.
- It also performs validation of the provided identifier to ensure that it is valid i.e compliant with the AUTOSAR
  guidelines.

**Class:**

- :cpp:class:`ara::core::autosar::InstanceSpecifier`
- :cpp:class:`ara::core::noncompliant::InstanceSpecifier` (**Defective implementation, will be deprecated in future!**)

- The following is a detailed code-example on the behaviors of both types and their interchangeability/coexistence during
  the migration phase as described in the :ref:`Known Limitations<known_lims_instspec>` chapter:

.. literalinclude:: ../../example/instance_specifier/main.cpp
   :name: instance-specifier-example
   :language: cpp
   :linenos:
   :lines: 13-


*****************
Memory Allocators
*****************

.. toctree::
   :maxdepth: 1

   memory_allocator.rst


********
API List
********

.. toctree::
   :maxdepth: 1

   api_list.rst


*****************************
Configuration and Integration
*****************************

- core-types is a standalone implementation and does not require any configuration per-se.
- To use the core-types functionality, please link the consumer application against **both** :need:`SB_CORE-TYPES-LIB`
  (shared library) and :need:`SB_CORETYPES` (header-only).
- For using any data-type, it is required to have a ``#include`` of the respective header file it is implemented in.

.. important::
    Since some of the data-types implemented inside header files also use the :need:`PUB_CORE_ABORT_INTERFACE` as an
    alternative to throwing exceptions, for ISO26262 compliance and in accordance with the platform safety concept -
    users of just the data-types **MUST** link against both :need:`SB_CORE-TYPES-LIB` as well as :need:`SB_CORETYPES`.


**********
User Hints
**********

StringView Type
===============

- Please ensure that the underlying data used to create a ``StringView`` instance remains valid for its entire lifetime.
  This is because a ``StringView`` does **NOT** own the memory of the underlying string used to create it.
- When not adhered to, this could lead to serious issues like invalid memory access errors - when the underlying data goes
  out of scope, but the associated ``StringView`` instance is still being referenced.
- Creating a ``StringView`` from an ``ara::core::String`` or ``std::string`` should be done with care, as any modification
  of the underlying string might invalidate the associated ``StringView`` instance.

Variant Type
============

- ``ara::core::Variant`` does not support the ``array`` type as an internal member. This can cause issues when initializing
  variants with C-style strings. E.g: ``Variant<ara::core::String, const char*> var{"abc"}``.
- In this case, depending on the compiler & optimizations enabled, there could be an error stating ``There is no constructor ..``.
  The workaround for such scenarios would be to add a ``static_cast<ara::core::String>("abc")``.

Additionally, please refer to the dedicated :doc:`/docs/delivery_notes/known_limitations` section.


.. target-notes::

.. _`Guidelines for the use of the C++14 language in critical and safety-related systems`: https://svn.autosar.org/wsvn/repos/work/26_Standards/02_Releases/30_AP/R21-11/General/AUTOSAR_RS_CPP14Guidelines.pdf
