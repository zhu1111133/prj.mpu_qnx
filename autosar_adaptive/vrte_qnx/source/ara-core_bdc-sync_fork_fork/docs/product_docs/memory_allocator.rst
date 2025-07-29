.. _product_doc_allocators:

#################
Memory Allocators
#################

.. contents:: Contents

**********
Disclaimer
**********

Everything described in this section is intended as a mechanism for pre-allocating heap memory and is **not** intended 
as a replacement for the general heap manager. Unless otherwise specified by the user, the heap memory is requested by 
the heap manager in order to use the mechanisms provided by the heap manager to check heap consistency and heap usage 
tracking.

.. important::
   For programs with hard realtime requirements, memory must be pre-allocated before entering state ``kRunning``.
   The basic idea is that it must be possible to map configuration parameters or similar to the dynamic memory requirements of a 
   process. Only misuse leads to abnormal program termination. If the program has not been allocating sufficient memory before entering the 
   real-time phase, this is considered misuse. The user must ensure that below functionality is not misused. See 
   `Allocate heap before kRunning AOU_SW_009`_ and chapter `6.18.5 Dynamic memory management` in 
   `Guidelines for the use of the C++14 language in critical and safety-related systems`_.

.. important:: 
   Memory budgeting and monitoring, e.g. to limit the maximum system memory consumption, can be configured via the execution management (see SWS_EM_02107).
   This mechanism is used to avoid OOM scenarios due to memory overcommitment on Linux based system.

************
Introduction
************

- Dynamic memory allocation during initialization phase is acceptable, but must be avoided at runtime for deterministic
  execution in safety use-cases.
- In order to still offer a rich programming environment, a safe memory allocator is implemented which can fulfill memory
  requests without requesting memory from the OS.
- This safe memory allocator can be plugged into allocator-aware classes via the polymorphic allocator functionality.

.. image:: diagrams/safe_mem_resource.drawio.svg


******************************
When to use the Safe Allocator
******************************

- The first and foremost question is - When should one use the Safe Memory Allocator?
- As part of the Software Safety Analysis mandated by ISO26262 (e.g FMEA), one of the most important considerations for
  any safety-relevant ASIL module is the prevention of heap memory allocation during process runtime.
- Please note that the Safe Memory Allocator is **ONE** of many tools/strategies available to developers towards achieving
  this objective in their software implementation.
- While it is difficult to define exact scenarios from a generic perspective, we have devised a set of guidelines that would
  help subject matter experts/developers identify use-cases that require the usage of the Safe Memory Allocator.

.. note::
   In the Adaptive AUTOSAR world, the initialization time is defined until the process reports ``kRunning`` state to
   Execution Management. Once complete, the runtime phase begins - all dynamic memory allocations henceforth must be
   avoided, to guarantee deterministic behavior.

Guidelines
==========

- All objects that need to be in scope throughout the lifetime of the process (or) are required to only exist once from
  a global context must be created before ``kRunning``.

  - This can be achieved through class members and/or global static objects, where feasible by design.

- Replace types that allocate heap memory with static memory types

  - If the size of data/container is known in advance - prefer using Arrays instead of Vectors
  - If the underlying string does not require manipulation - please use StringViews instead of Strings

Once all such approaches relying on stack memory (or) heap memory in initialization phase have been exhausted, then
consider using the Safe Memory Allocator (especially with dynamic types/containers):

- For use-cases where objects of the **same type** are continuously created and destroyed:

  - Examples include log-message objects, COM return objects etc.
  - **Suggestion:** Pre-allocate memory from the heap manager based on the maximum number of objects, and pass it to the
    safe memory allocator to be managed.
  - The implementation provides certain `Helper Utilities`_ for calculating the maximum size required for certain
    container types

- For all other scenarios that do not fall into a defined use-case bucket:

  - Profile the worst-case memory consumption of the module, to identify the suitable size for a memory pool.
  - Pre-allocate a memory buffer of the identified size, and create a `Global Memory Pool`_ to manage it.

.. hint:: 
   For library developers, the worst-case memory consumption calculation can also be based on the function cluster specific configuration 
   parameters. This frees the system integrator from having to determine the size of the memory pool by trial and error. The correct place 
   to initialize a `Global Memory Pool`_  is during the initialization of the ARA framework. This is explained in detail under `Use-Cases`_.

Comparison between Safe Memory Allocator & QNX Heap Manager
===========================================================

The Safe Memory Allocator has been compared to the QNX heap manager in terms of memory efficiency and allocation speed. 
The main takeaways from those tests are that:

    1. Allocation/deallocation times are bounded when using the safe allocator, but not for the QNX heap manager
    2. External fragmentation is approximately the same for both allocators
    3. Internal fragmentation (Memory efficiency) is in most scenarios better when using the Safe Memory Allocator

.. toctree::
   :maxdepth: 1

   allocator_perf_measurements.rst


****************************
Polymorphic Memory Resources
****************************

Polymorphic memory resource functionality was introduced in C++17. It enables runtime polymorphism for the allocator
and allows users to easily implement their own allocation mechanisms. The ``std::polymorphic_allocator`` class
from C++17 is backported in the :cpp:class:`ara::core::pmr::polymorphic_allocator` class.
This allows users to write their own polymorphic memory resources by inheriting from the :cpp:class:`ara::core::pmr::memory_resource` class.

.. image:: diagrams/polymorphic_allocator.drawio.svg

.. important::
   For programs with multiple threads, **the user must ensure** that the default resource is thread-safe.

The "default" ``memory_resource`` is the :cpp:class:`ara::core::pmr::internal::new_delete_memory_resource`. The ``allocate`` and ``deallocate`` functions
of this resource call the ``nothrow`` versions of the operators ``new`` and ``delete``, respectively. This ``nothrow`` property is important
in the context of safety critical applications since failure to allocate/deallocate does not result in program termination (which is unacceptable
in this context), but instead leads to the function returning a ``nullptr``. Hence it is necessary to check whether the returned pointer is valid.
A pointer to the ``new_delete_memory_resource`` can be obtained by calling the function ``ara::core::pmr::get_new_delete_resource()``.

.. important::
   A default constructed `polymorphic_allocator` will fall back on the default memory resource for handling memory (de-)allocations. If a default memory
   resource has not explicitly been set via `create_default_memory_resource`, the ``new_delete_memory_resource`` type handles these requests. This
   type delegates to the runtime's heap manager.

When implementing a custom ``memory_resource``, it is only necessary to implement three functions, e.g.:

.. code-block:: cpp
   :name: create-memory-resource
   :linenos:

      #include <ara/core/pmr/memory_resource.h>
      #include <iostream>
      #include <cstdint>
      #include <ara/core/vector.h>

      class noisy_resource : public ara::core::pmr::memory_resource {
        void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override {
          std::cout << "+ Allocating " << bytes << " bytes @ ";
          void* p = ara::core::pmr::get_new_delete_resource()->allocate(bytes, alignment);
          std::cout << p << '\n';
          return p;
        }

        void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override {
          std::cout << "- Deallocating " << bytes << " bytes @ " << p << '\n';
          return ara::core::pmr::get_new_delete_resource()->deallocate(p, bytes, alignment);
        }

        bool do_is_equal(const ara::core::pmr::memory_resource& other) const noexcept override {
          return ara::core::pmr::get_new_delete_resource()->is_equal(other);
        }
      };

This resource can then be used as the default resource for all ``polymorphic_allocator`` instances:

.. code-block:: cpp
   :name: use-default-resource
   :linenos:

      template <typename T>
      using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

      // Create a default instantiated noisy_resource that will be used as the default memory_resource
      ara::core::pmr::create_default_memory_resource<noisy_resource>()

      {
        PmrVector<std::int32_t> vec1{ {1, 2, 3, 4} };
        for (int i = 0; i < 16; i++) {
          vec1.push_back(i);
          std::cout << "size: " << vec1.size() << '\n';
        }
      }

      // Always call destroy_default_memory_resource afterwards
      // Make sure that all memory has been deallocated before destroying the resource
      ara::core::pmr::destroy_default_memory_resource();

Which outputs:

.. code-block:: text

    + Allocating 16 bytes @ 0x198d2c0
    + Allocating 32 bytes @ 0x198d2e0
    - Deallocating 16 bytes @ 0x198d2c0
    size: 5
    size: 6
    size: 7
    size: 8
    + Allocating 64 bytes @ 0x198d310
    - Deallocating 32 bytes @ 0x198d2e0
    size: 9

.. important::
   Passing a ``nullptr`` to a ``polymorphic_allocator`` leads to the program aborting.

Alternatively, it is possible to specify for each container individually which allocator to use:

.. code-block:: cpp
   :name: use-individual-resource
   :linenos:

      noisy_resource mem;
      ara::core::pmr::polymorphic_allocator<std::int32_t> alloc(&mem);

      PmrVector<std::int32_t> my_vec(alloc);
      PmrVector<std::int32_t> my_vec2({1,2,3,4}, alloc);

.. important::
   It is crucial to consider the lifespan of objects related to memory management, as described in this chapter. A container type
   utilizes a ``polymorphic_allocator`` to handle allocation and deallocation requests. The ``polymorphic_allocator``, in turn, delegates
   these requests to its ``memory_resource``. Consequently, the ``memory_resource`` instance must remain valid for as long as both the
   ``polymorphic_allocator`` and container instances are in use. This consideration is particularly significant when working with the
   default memory resource, which is implicitly used when a ``polymorphic_allocator`` is created with its default constructor.

Common Pitfalls
===============

The potential issues of working with default memory resources are laid out in the following 2 diagrams.

- The first diagram highlights the risks associated with using a ``polymorphic_allocator`` with global static objects, when later explicitly
  creating a default memory resource -

.. uml:: diagrams/seq_pitfalls_global_statics.puml

- The second diagram emphasizes the importance of adhering to the single responsibility principle (SRP) when using the ``create_default_memory_resource`` API -

.. uml:: diagrams/seq_pitfalls_single_responsibility.puml

.. note::
   When using a memory resource that enforces an upper limit on the amount of memory that can be allocated from it, special care must be taken when determining the
   memory resource's capacity. Once the available memory has been exhausted - depending on the underlying implementation - allocation requests may result either in
   a ``nullptr`` being returned or in the process being aborted. E.g. The ``safe_memory_allocator`` implementation aborts when an allocation request cannot be serviced.


*********************
Safe Memory Allocator
*********************

- The :cpp:class:`ara::core::tlsf::Control` class implements the `TLSF <http://www.gii.upv.es/tlsf/files/ecrts04_tlsf.pdf>`_ algorithm.
- The TLSF algorithm was chosen because:

  - Allocation and deallocation operations are processed in constant time
  - Its allocation and deallocation times are relatively fast
  - Memory fragmentation is relatively low

- Upon initialization, this safe memory allocator will either take control over a region of memory or allocate memory itself.
- Subsequently, it will be able to process allocation and deallocation requests without requiring additional memory from the OS.
- The safe allocator can either be used as a memory_resource (the :cpp:class:`ara::core::pmr::safe_memory_resource` and :cpp:class:`ara::core::pmr::thread_safe_memory_resource`
  classes) or by directly using the allocation/deallocation methods (**not recommended**).

.. important::
  When working with multiple instances of the safe memory allocator, care has to be taken if manually allocating and deallocating memory.
  Passing a pointer to the deallocation function of the wrong instance of the memory allocator leads to the program aborting.


.. _mem_alloc_helper_utils:

Helper Utilities
================

- When working with container types, the actual required amount of memory is not obvious due to internal structures used by them that add to the storage requirements.
- To help developers in this regard, certain helper functions are additionally provided that assist in calculating the total required memory. These are -

  - :cpp:func:`ara::core::pmr::calculate_map_capacity_in_bytes()`
  - :cpp:func:`ara::core::pmr::calculate_vector_capacity_in_bytes()`
  - :cpp:func:`ara::core::pmr::get_storage_requirement_of_promise()`
  - :cpp:func:`ara::core::pmr::get_storage_requirement_of_callable()`
  - :cpp:func:`ara::core::pmr::get_size_of_promise_instance()`
  - :cpp:func:`ara::core::pmr::get_size_of_callable_instance()`

- They are present as part of the ``safe_memory_allocator.h`` file as follows -

  .. code-block:: cpp

    template <typename Type>
    std::size_t get_storage_requirement_of_promise();

    template <typename Type>
    std::size_t get_storage_requirement_of_callable();

    template <typename T>
    std::size_t ara::core::pmr::calculate_vector_capacity_in_bytes<T>(std::size_t nr_elements);

    template <typename Key, typename Value>
    std::size_t ara::core::pmr::calculate_map_capacity_in_bytes<Key, Value>(std::size_t nr_elements);

    template <typename Type>
    std::size_t ara::core::pmr::get_size_of_promise_instance();

    template <typename Type>
    std::size_t ara::core::pmr::get_size_of_callable_instance();

- These functions can be used to calculate how much memory is needed to create an instance of the following:

.. list-table::
    :widths: auto
    :header-rows: 1
  
    * - Type/Container
      - Helper Method
    * - :cpp:class:`ara::core::Promise\<T, E>`
      - :cpp:func:`ara::core::pmr::get_storage_requirement_of_promise()`
    * - :cpp:class:`ara::core::Promise\<T, E>`
      - :cpp:func:`ara::core::pmr::get_size_of_promise_instance()`
    * - :cpp:func:`ara::core::Future\<T, E>::then`
      - :cpp:func:`ara::core::pmr::get_storage_requirement_of_callable()`
    * - :cpp:func:`ara::core::Future\<T, E>::then`
      - :cpp:func:`ara::core::pmr::get_size_of_callable_instance()`
    * - :cpp:type:`ara::core::Vector\<T, Allocator>` holding ``nr_elements`` elements of type ``T``
      - :cpp:func:`ara::core::pmr::calculate_vector_capacity_in_bytes()`
    * - :cpp:type:`ara::core::Map\<K, V, std::less\<K>, Allocator>` holding ``nr_elements`` elements of type ``T``
      - :cpp:func:`ara::core::pmr::calculate_map_capacity_in_bytes()`

2 example use-cases are shown below -

Vector Container
^^^^^^^^^^^^^^^^

  .. code-block:: cpp

    using Type = ara::core::Result<int>;
    using VecType = ara::core::Vector<Type,  ara::core::pmr::polymorphic_allocator<Type>>;

    // Number of elements can be set at runtime
    // AllocateMemory is used to pre-allocate memory in this case
    std::size_t elements = 100;
    std::size_t cap = ara::core::pmr::calculate_vector_capacity_in_bytes<Type>(elements);
    ara::core::pmr::safe_memory_resource smr(cap);

    VecType vec;
    vec.reserve(elements);

Promise & Future then() callable
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

  .. code-block:: cpp

    using T = int;
    int i = 1;
    int j = 2;
    int k = 3;
    auto lmbda = [&i, &j, &k](ara::core::Future<T> f){return ara::core::Result<T>(i+j+k+f.get());};

    using MemResource = ara::core::pmr::safe_memory_resource;
    using PromiseAlloc = ara::core::pmr::polymorphic_allocator<T>;
    using LambdaAlloc = ara::core::pmr::polymorphic_allocator<decltype(lmbda)>;
  
    std::size_t promise_size = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void * promise_buffer = ::operator new(promise_size, std::nothrow);

    std::size_t lambda_size = ara::core::pmr::get_storage_requirement_of_callable<decltype(lmbda)>();
    void * lambda_buffer = ::operator new(lambda_size, std::nothrow);

    MemResource promise_mem_resource{promise_buffer, promise_size}; 
    PromiseAlloc promise_alloc(&promise_mem_resource);

    MemResource lambda_mem_resource{lambda_buffer, lambda_size}; 
    LambdaAlloc lambda_alloc(&lambda_mem_resource);
    
    // delete buffers


***************************
Safe Memory Allocator Usage
***************************

.. important::
   The safe memory resource is not thread-safe! For multi-threaded use-cases, see `Thread safe memory resource`_ and `Global Memory Pool`_.

The safe memory resource is designed to be used in conjunction with types accepting an allocator as construction argument.
Thread safety must be ensured at the level of the type - using the safe memory resource - that is used as a shared resource.  


Pre-allocated Memory
====================

It is possible to allocate memory beforehand (either dynamically or on the stack) and then pass a pointer
to this memory to the safe memory resource. This kind of initialization is most useful when using stack pre-allocated
memory for smaller allocations.

.. note::
  The pre-allocated memory MUST be aligned at :code:`alignof(std::max_align_t)`. If it is not, the program will abort.
  To ensure proper alignment, use the :code:`alignas` specifier (see example below).

.. note::
  The memory area needs to have sufficient space for certain bookkeeping structures utilized by the algorithm. 
  On a 64-bit system, the minimum required size is 64 bytes, although not all of it can be allocated for use.

.. literalinclude:: ../../example/pmr/smr-use-stack.cpp
   :name: smr-use-stack
   :language: cpp
   :linenos:
   :lines: 13-

.. important::
   The safe memory resource will not own this memory, so the user is responsible for its deallocation.


Managed Memory
==============

The safe memory resource is also able to dynamically allocate a memory region and deallocate it upon destruction.

Additionally, certain `Helper Utilities`_ are also offered to support the easy integration of the allocator with container types.

.. note::
  If the requested size is not a multiple of ``max_align``, it will be rounded up to the nearest multiple.
  To ensure proper alignment, use the :code:`alignas` specifier as shown in the examples.

**Example usage in a Vector**

.. literalinclude:: ../../example/pmr/smr-vector-example.cpp
   :name: smr-vector-example
   :language: cpp
   :linenos:
   :lines: 13-

**Example usage in a Map and a Vector**

.. literalinclude:: ../../example/pmr/smr-map-example.cpp
   :name: smr-map-example
   :language: cpp
   :linenos:
   :lines: 13-


.. _mem_alloc_thread_safe:

Thread safe memory resource
===========================

The :cpp:class:`ara::core::pmr::thread_safe_memory_resource` provides the exact same interface as the ``safe_memory_resource``, but all 
method calls are thread-safe. This is achieved by using a mutex to protect the internal state of the memory resource.
Since an :cpp:class:`ara::core::extension::Mutex` is used, no priority inversion can occur.

The ``thread_safe_memory_resource`` should be used in multi-threaded contexts where multiple threads might access the same memory resource,
for example when working with ``ara::core::Future`` objects.

.. note::
  Even when using the ``thread_safe_memory_resource`` to allocate memory for any of the STL or ara::core container types, the APIs provided
  by those containers are not thread-safe. It is the responsibility of the user to ensure that the containers are accessed in a thread-safe manner.

Usage of the thread-safe memory resource is similar to the safe memory resource:

.. literalinclude:: ../../example/pmr/tsmr-vector-example.cpp
   :name: tsmr-vector-example
   :language: cpp
   :linenos:
   :lines: 13-
   :emphasize-lines: 18,19


Use the TLSF control structure directly
=======================================

A lower level way of using the safe memory allocator is manually allocating and deallocating memory by handling ``void*``
pointers, as shown below.

.. literalinclude:: ../../example/pmr/tlsf-example.cpp
   :name: tlsf-example
   :language: cpp
   :linenos:
   :lines: 13-

This may be useful in certain niche scenarios, which we leave to the discretion of our users.


.. _mem_alloc_future_then:

Custom allocators with Future then() API
========================================

- Calling ``then()`` on a Future will create a new Promise/Future pair.
- In order to allocate the new Promise/Future pair and continuation using a custom allocator, the ``then()`` function has
  to be called with an allocator as the first argument.
- This ensures that using continuations will not lead to heap allocations.
- When using 1 ``memory_resource`` for each Future/Promise pair, core-types offers certain `Helper Utilities`_ that
  calculates the total amount of memory required for the Promise/callable executed via ``then()`` API.

.. warning::
  If no allocator is passed to ``then()``, **heap memory will be allocated via usage of the** ``new_delete_memory_resource``.

.. attention::
  Users of COM need to ensure that the allocator used by the Promise contains enough memory to 
  consider the parallel execution over multiple threads.

  - With skeletons constructed using ``kEvent``, there is no way for users to control the number of calls.
    The allocator memory may overflow, unless specifically cared for by the user.

  - With ``kPolling`` mode, this is not a concern.

**Example for using Future then() API with continuations returning PODs:**

.. literalinclude:: ../../example/pmr/smr-then-pod.cpp
   :name: smr-then-pod
   :language: cpp
   :linenos:
   :lines: 13-

**Example for using Future then() API with continuations returning containers:**

- Some care has to be taken when returning container objects from continuations.
- For a container to use a custom allocator, it has to be passed as an argument upon construction.
- This means the allocator has to be in scope inside the continuation, for example by capturing it by reference in a
  lambda expression.

This is depicted in the example below:

.. literalinclude:: ../../example/pmr/smr-then-container.cpp
   :name: smr-then-container
   :language: cpp
   :linenos:
   :lines: 13-


Custom Allocator Usage with STL containers and algorithms
=========================================================

- Only a select few of the STL containers from the ``std::_`` namespace have a direct equivalent in core-types.
- However, any STL container that accepts a custom ``Allocator`` parameter can be used together with the safe memory allocator.
- While none of the STL algorithms have a direct equivalent in CORE, their allocation behavior depends on the containers they
  are used with.
- This means that the STL algorithms can be used without memory allocation as long as they are used with containers that
  have been constructed using the safe memory allocator.

The following example demonstrates how to use the safe memory allocator together with the ``std::set`` STL container and
``std::set_union`` algorithm, to prevent heap allocations:

.. literalinclude:: ../../example/set_custom_allocator/main.cpp
   :name: set_custom_allocator
   :language: cpp
   :linenos:
   :lines: 13-


Custom Allocator usage with String and its conversion functions
===============================================================

- When :cpp:type:`ara::core::String` is used with a custom allocator to avoid dynamic allocation, the conversion functions from and to
  ``String`` values can still be used.
- The functions ``ara::core::stoi``, ``ara::core::stol``, ``ara::core::stoll``, ``ara::core::stoul``, ``ara::core::stoull``,
  ``ara::core::stof``, ``ara::core::stod``, and ``ara::core::stold`` all accept Strings using custom allocators.
- The function ``ara::core::to_string`` can be passed an instance of a custom allocator to avoid dynamic allocation,
  i.e. when converting to a ``BasicString<Alloc>``, an instance of ``Alloc`` can be passed.

.. note::
    When converting to a ``String`` type without passing an allocator instance, a default constructed allocator will be used.
    If the allocator type is :cpp:class:`ara::core::pmr::polymorphic_allocator`, a default constructed allocator instance will
    use the default memory resource, which is the :cpp:class:`ara::core::pmr::internal::new_delete_memory_resource`. **This leads to heap 
    memory allocation.**

.. literalinclude:: ../../example/string/main.cpp
   :name: string
   :language: cpp
   :linenos:
   :lines: 53-74


Memory Allocator and Threads
============================

- It is not possible to use the safe memory allocator when creating thread objects, because the ``std::thread`` implementation
  is neither templated nor provides a constructor that accepts an Allocator argument.
- Additionally, the constructor of the ``std::thread`` class may throw exceptions (e.g of type ``std::system_error``), which
  interrupts normal execution and is not recommended in safety-relevant applications.
- Hence, for the xAAP stack, it is recommended to create all needed thread objects during the initialization phase, so that
  the required memory from the heap manager is already allocated before the process reports ``kRunning`` to EXM.
- Tasks/Functions running on thread instances that can potentially throw must instead report errors back to the caller by
  using the ``ara::core::Promise`` type.


******************
Global Memory Pool
******************

There may be situations in which a global memory pool is desirable, but it is still required to control which containers may allocate from it.
For this purpose, the :cpp:class:`ara::core::pmr::GlobalSafeMemoryPool` type is introduced, which is a singleton handling the allocation.

.. note::
  The ``GlobalSafeMemoryPool`` implementation is thread-safe and can be used in a multi-threaded context.

This type is templated in order to distinguish between e.g. the memory pools for different function clusters, but this would also enable
clusters to instantiate different memory pools for e.g. different threads.

Before allocating memory, the ``initialize()`` function has to be called in order to allocate the necessary memory for the pool.
Before program shutdown, the ``deinitialize()`` function should be called to free the allocated memory again.

.. important::
  The program will abort if ``initialize()`` is called multiple times with different memory pool sizes.

To make use of the global memory pool, the API ``ara::core::pmr::GlobalSafeMemoryPool<TagType>::get().get_memory_resource()`` is available.
It provides a convenient wrapper for accessing the ``polymorphic_allocator`` by returning a pointer to a memory resource.
Here's an example of how to use it -

.. literalinclude:: ../../example/pmr/smr-global-pool.cpp
   :name: smr-global-pool
   :language: cpp
   :linenos:
   :lines: 13-


******************************************
How to integrate the Safe Memory Allocator
******************************************

There is no single best way to integrate the safe memory allocator into a module. It depends e.g. on the exact software architecture
and interdependencies with other functional clusters. Consequently, which approach to use has to be decided by each team individually.
There are three possible approaches to consider:

1. **Creating one or more small memory pools as needed**

   - Create pools as needed during the initialization phase. These are then passed as arguments to allocator aware containers as needed.
   - There might be some benefit in being able to use specific memory pools for different allocation sizes.
   - In most cases, however, the benefit is negligible, since memory fragmentation is generally low when using the safe memory allocator.
   - A downside of this approach is that dynamic memory is allocated if the correct `polymorphic_allocator` is not passed to the containers upon construction.

2. **Using a safe memory resource as the default memory resource**

   - The default `memory_resource` is created during the initialization phase and destructed during de-initialization.
   - Any allocator-aware container using the `polymorphic_allocator`` will automatically use this `memory_resource` unless specified otherwise.
   - This approach is rather straightforward and probably a good choice for relatively self-contained programs.
   - However, it must be considered that any dependencies might also use `polymorphic_allocators`. These might also rely on the default memory resource,
     which could unexpectedly increase the amount of memory needed.

3. **Using a tagged singleton memory pool**

   - A unique tag-type is defined and then used to retrieve references to a unique singleton memory pool.
   - After this pool has been initialized during startup, instances of a wrapping `memory_resource` can be created anywhere.
   - Memory requested from these will then be handed out by the global memory pool.
   - While this approach again requires explicitly passing the allocator to the containers, it allows function clusters to use one or multiple global pools
     while making sure that no unexpected allocations from other places will occur.
   - By design, the ``GlobalSafeMemoryPool`` is **thread-safe and must be preferred in a multi-threaded context**.


**************
Recommendation
**************

Use-Cases
=========

Based on the previous chapter, approach 3 i.e a tagged global singleton memory pool is the most highly-recommended approach.

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Use-Case
     - Recommendation
   * - Library developers
     - Setup the tagged singleton global mempool inside the ``ara_core_fcinit()`` callback function by using the core-types
       `Initialization Framework <product_doc_init>`_, to allocate enough memory for all objects created and used at runtime
       by the library (this helps abstract away the responsibility from application developers). For more detail, please
       refer to the :ref:`Usage Examples<howto_init_framework>`.
   * - Application developers
     - Call ``ara::core::Initialize`` to trigger the setup of library memory pools for the respective ARA platform services used,
       and create a memory pool for self-usage before reporting ``kRunning`` status to the Execution Manager (EXM) daemon.


.. _mem_alloc_complete_example:

Comprehensive Example
=====================

Below is a comprehensive example that combines all the points/best-practices from the previous chapters -

.. literalinclude:: ../../example/pmr/pool-allocator-type.cpp
   :name: pool-allocator-type
   :language: cpp
   :linenos:
   :lines: 13-


************************
Error Handling/Debugging
************************

.. note::
   The default error-handling mechanism in the safe memory allocator is to call :cpp:func:`ara::core::Abort` when non-recoverable
   error scenarios are encountered. This is in line with the AdaptivePlatformCore requirement :need:`SWS_CORE_00023`. For more
   detailed information on each error and the expected message before program termination, please refer to `Troubleshooting`_.

* It is difficult to accurately calculate the required size of the memory pool. The TLSF algorithm
  divides the memory pool into a variable number of "blocks", each of which has a header containing information
  necessary for bookkeeping purposes. Allocation/Deallocation operations change the number of existing
  blocks. In most realistic use-cases, there will be some trial and error involved when finding a suitable
  size for the memory pool.

* Following the `standard implementation <https://en.cppreference.com/w/cpp/memory/polymorphic_allocator/select_on_container_copy_construction>`_,
  ``polymorphic_allocator`` instances are not propagated upon container copy construction. This means that when copy constructing a container (e.g.
  by assignment), this new instance will use the default memory resource. Please check the respective container implementation for details regarding
  which allocator will be used for operations which could lead to memory allocation.

* :cpp:class:`ara::core::pmr::safe_memory_resource` and :cpp:class:`ara::core::pmr::GlobalSafeMemoryPool` provide some debugging functionality to check the current state of memory:

  * :cpp:func:`ara::core::pmr::safe_memory_resource::unused_memory`

    * Returns the number of unused bytes. Note that this is not necessarily contiguous memory, and due to bookkeeping requirements not all of it will be available for allocation

  * :cpp:func:`ara::core::pmr::safe_memory_resource::memory_in_use`

    * Returns the number of occupied bytes. This includes memory needed for bookkeeping overhead.

  * :cpp:func:`ara::core::pmr::safe_memory_resource::probe_allocation`

    * Test whether a large enough, contiguous memory block exists for this number of bytes. If this function returns true, a subsequent allocation of this number of bytes is guaranteed to be successful.

  * :cpp:func:`ara::core::pmr::safe_memory_resource::check_integrity`

    * Checks whether the boundary tags of all memory blocks are intact. If this returns false, a write-over-bounds event has occurred.

  * :cpp:func:`ara::core::pmr::map_node_size`

    * Calculates the size of a map node for an ``ara::core::Map<Key, Type>``

  * :cpp:func:`ara::core::pmr::calculate_map_capacity_in_bytes`

    * Calculates memory needed to create an ``ara::core::Map<Key, Type>`` to store ``elements`` number of entries of the given types.

  * :cpp:func:`ara::core::pmr::calculate_vector_capacity_in_bytes`

    * Same as the above, but for a ``ara::core::Vector<Type>`` of length ``elements``.

Troubleshooting
===============

  * Abort: ``[core-types][pmr::polymorphic_allocator<T>][FATAL] construct() - nullptr passed``

    * The pointer passed to the ``construct`` function of the ``polymorphic_allocator`` is a ``nullptr``.

  * Abort: ``[core-types][pmr::polymorphic_allocator<T>][FATAL] destroy() - nullptr passed``

    * The pointer passed to the ``destroy`` function of the ``polymorphic_allocator`` is a ``nullptr``.

  * Abort: ``[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - Passed pointer to memory is improperly aligned``

    * The pointer to the memory region passed to the memory resource has to be aligned at ``max_align`` (usually 16 bytes)

    .. hint::
       ``max_align`` is 8 bytes on 32-bit systems or when compiling with Visual C++. For all other 64-bit systems, it should be 16 bytes.

  * Abort: ``[core-types][pmr::safe_memory_resource<T>][FATAL] Constructor - Memory size is too large``

    * The memory size passed to the ``safe_memory_resource`` constructor was very close to ``SIZE_MAX``.

  * Abort: ``[core-types][pmr::GlobalSafeMemoryPool<T>][FATAL] initialize() - MemoryPool has already been initialized with a different capacity``

    * :cpp:func:`ara::core::pmr::GlobalSafeMemoryPool::initialize` should only be called once for every ``GlobalSafeMemoryPool`` instance.

    .. hint::
       Multiple calls will only succeed if the capacity is the same as the one used in the very first call.

  * Abort: ``[core-types][pmr::TLSF][FATAL] create_from_memory_pool() - Requires a large enough memory pool to hold the control structure and memory blocks``

    * When using ``create_from_memory_pool()``, some space at the beginning of the memory region is required to store the TLSF control structure.

    .. hint::
       Use ``sizeof(ara::core::tlsf::Control)`` to find the required memory overhead.

  * Abort: ``[core-types][internal::TLSF::Control][FATAL] initialize_memory() - passed memory region is improperly aligned``

    * The pointer to the memory region passed to the memory resource has to be aligned at ``max_align`` (usually 16 bytes)

  * Abort: ``[core-types][internal::TLSF::Control][FATAL] initialize_memory() - requested block size should be a multiple of alignment``

    * To ensure proper alignment of all memory blocks, the size of the memory pool has to be a multiple of ``max_align`` (usually 16 bytes).

  * Abort: ``[core-types][internal::TLSF::Control][FATAL] initialize_memory() - The memory area must have sufficient capacity to hold the required control structures``

    * Some memory in the allocated area is needed to set up bookkeeping structures, the memory area should be large enough to accomodate those.

  * Abort: ``[core-types][pmr::TLSF][FATAL] malloc() - Requested size is too large``

    * The requested size is very close to ``SIZE_MAX``.

  * Abort: ``[core-types][pmr::TLSF][FATAL] malloc() - The request exceeds memory managed by the control structure``

    * The requested memory exceeds the total amount of managed memory by the control structure. Increase size of the pre-allocated memory.

  * Abort: ``[core-types][pmr::TLSF][FATAL] malloc() - No large enough memory block available to satisfy request``

    * Either the memory pool of the safe memory resource is not large enough to handle all memory requests (increase pre-allocated memory)
      or the order of memory allocations/deallocations has led to very large fragmentation (unlikely).

  * Abort: ``[core-types][pmr::TLSF][FATAL] malloc() - Memory corruption detected``

    * The boundary tag at the beginning of the memory block is not intact. A write-over-bounds has occurred when working on a different memory block.

  * Abort: ``[core-types][pmr::TLSF][FATAL] free() - Memory corruption detected``

    * The boundary tag at the beginning of the memory block is not intact. A write-over-bounds has occurred when working on a different memory block.

  * Abort: ``[core-types][pmr::TLSF][FATAL] free() - Pointer to be freed is not managed by this memory pool``

    * The :cpp:func:`ara::core::tlsf::free` function was called with a pointer which is not managed by this instance of the safe memory allocator.

  .. hint::
     This can happen when the :cpp:func:`ara::core::pmr::safe_memory_resource::deallocate` function is called on a ``safe_memory_resource`` instance
     with a pointer that is managed by a different instance. 

.. _tlsf_internal_constants:

*******************************
Internal constants used by TLSF
*******************************

  .. list-table:: TLSF constants
     :header-rows: 1

     * - Constant
       - Description
       - Value
     * - ``MAX_FLI``
       - Maximum first level index
       - 32
     * - ``MAX_SLI``
       - Maximum second level index
       - 32
     * - ``FREE_BLOCK_HEADER_SIZE``
       - Size of the header of a free block
       - 40
     * - ``USED_BLOCK_HEADER_SIZE``
       - Size of the header of a used block
       - 16
     * - ``SMALLEST_BLOCK_SIZE``
       - Smallest possible size of a block
       - 32
     * - ``SMALL_BLOCK_SIZE``
       - Size below which bookkeeping is handled differently
       - 512
     * - ``TAG_HEXWORD``
       - Hexadecimal word used as an integrity tag for the beginning of a block
       - ``0xAAAAAA7E55E11A7E``

.. _`Allocate heap before kRunning AOU_SW_009`: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-SystemArchitecture/safety_manual/latest/docs/requirements/Safety_Manual/Safety_Manual.html#AOU_SW_009
.. _`Guidelines for the use of the C++14 language in critical and safety-related systems`: https://svn.autosar.org/wsvn/repos/work/26_Standards/02_Releases/30_AP/R21-11/General/AUTOSAR_RS_CPP14Guidelines.pdf
