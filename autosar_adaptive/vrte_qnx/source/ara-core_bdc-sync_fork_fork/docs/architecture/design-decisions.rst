################
Design Decisions
################


Grouping of data-types
======================

.. des_dec:: Grouping of data-types into Software Components
   :id: DD_SW_TYPES
   :status: accepted
   :relates_to: SC_ARA_CORE_ARATYPES, SC_ARA_CORE_CONCURRENCY, SC_ARA_CORE_CONTAINERS, SC_ARA_CORE_ERROR_HANDLING, SC_ARA_CORE_RETURN_VALUE,
                SC_ARA_CORE_STATICVIEW, SC_ARA_CORE_UTILITY, PUB_CORE_FUTURE_INTERFACE

   Available Options
   =================

   **Option 1:** Model each data-type as a separate component

   Pros
   ----

   - Clear separation between each data-type, when grouped into individual components

   Cons
   ----

     - No clear reasoning to do so

     - No value add from having 1:1 mapping between data-type and modeled component

   **Option 2:** Model all data-types as a single component

   Pros
   ----
   
     - Ease of modelling and maintenance

   Cons
   ----

     - Loss of relevant information about the nature of individual types when bundled into 1 single component

   **Option 3:** Logically group data-types based on their offered functionality as a component

     - **Chosen option** for the purposes of Maintainability and Modifiability

   Rationale
   =========

   - Since the data-types provided as part of :need:`SB_CORETYPES` do not interact with one another in the same way that
     traditional Software Components do - it was decided create logical groups of the data-types as components, following
     a similar approach as done by the `ISO CPP Standard <https://en.cppreference.com/w/cpp>`_.

   - In addition to the data-types that provide a safe version of similar functionality to their respective ``std::_``
     types, we have 1 Adaptive AUTOSAR specific type modelled as a separate component (:need:`SC_ARA_CORE_ARATYPES`)


Initialization/De-initialization Framework
==========================================

.. des_dec:: Usage of pre-defined function symbols in Initialization/De-initialization Framework
   :id: DD_SW_INITDEINIT
   :status: accepted
   :relates_to: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   :need:`SB_CORE-TYPES-LIB` implements the Initialization/De-initialization Framework using pre-defined symbols reserved
   for the initialization/de-initialization functions.

   Constraints/Requirements
   ========================

   - Providing a generic framework that can be used by all platform service providers
   - Not introducing dependencies from core-types onto other services
   - Preventing the use of a configuration mechanism inside core-types, to keep it a standalone module
   - Handling and resolving of dependencies between services with regards to initialization order
   - Detection of circular dependencies between services

   Available Options
   =================

   **Option 1:** Allow users to define a regular function and manually register it as a callback via public APIs

   Pros
   ----

     - Simpler interface prototype, would allow for C++ style of function handling

   Cons
   ----

     - C++ ABI uses name-mangling which prevents unique identification of a pre-defined function

     - Mechanism does not allow for the (de-)initialization of interdependencies inside a single user-process context

   **Option 2:** Usage of pre-defined function symbols

     - **Chosen option** for the purposes of Interoperability, Maintainability and Reliability

   Rationale
   =========

   - The only viable solution is to adopt the approach of having pre-defined function symbols, that each platform service
     library implements and Initialization/De-initialization framework provides a hook through which this callback function
     can be invoked generically through the public API.

   - The to-be-implemented function symbols use a C-style interface whose the return type is ``void``. This is due to the
     limitations of handling C++ types in a C-style interface - parameters are passed as plain pointers to C++ types.


AbortHandler Framework
======================

.. des_dec:: Implementation of AbortHandler Framework
   :id: DD_SW_ABORT
   :status: accepted
   :relates_to: SC_ARA_CORE_ERROR_HANDLING, PUB_CORE_ABORT_INTERFACE

   Available Options
   =================

   - There are no alternative implementations feasible apart from the one provided as part of :need:`SB_CORE-TYPES-LIB`.

   - The current implementation prioritizes Interoperability and Safety, relying on the underlying C++ language library
     to abstract away platform-specific handling of ``SIGABRT``.

   Rationale
   =========

   - From the specification, it is clear that the AbortHandler framework is meant to be a thin wrapper around calls to
     ``std::abort``, that also provides the means to users for registering a custom handler function.

   - Due to the platform decision of using the ``cpp14`` standard, the ``SetAbortHandler()`` API return-value is a type-alias
     to a ``void`` null function pointer (documented as part of :need:`SWS_AUTOSAR_CORETYPES_EXT_222658`)


Memory Allocation
=================

.. des_dec:: Dynamic Memory Allocation Strategy
   :id: DD_SW_DMA
   :status: accepted
   :relates_to: SC_ARA_CORE_CONCURRENCY, SC_ARA_CORE_CONTAINERS, SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE, PUB_CORE_FUTURE_INTERFACE

   This architectural decision is importing `Explanation of Adaptive Platform Software Architectural Decisions`_ chapter 5.1 Dynamic memory allocation
   and the related AUTOSAR rule ``A18-5-5`` defined in `Guidelines for the use of the C++14 language in critical and safety-related systems`_.
   To summarize, the choice of a real-time memory allocator is deferred by AUTOSAR to the platform vendor.

   Available Options
   =================

   Based on the research in `A comparison of memory allocators for real-time applications`_ the real-time allocator of the xAAP platform is defined
   to be the dynamic storage algorithm Two-Level Segregated Fit (TLSF) memory allocator. In the aforementioned paper, the following allocators were compared:

      * First-fit/Best-fit
      * Binary-buddy
      * DLmalloc
      * Half-fit
      * TLSF
    
   Rationale
   =========

   A real-time memory allocator has to fulfill the following requirements: 

   - The worst-case (de)allocation time has to be bounded
   - Memory fragmentation should be minimized. 
   - Average response time should be comparatively fast

   Experiments were performed by Masmano et al. which showed that TLSF offers the
   best compromise regarding these three properties: Its average response time is comparable to DLmalloc and Binary-buddy (other widely used real-time allocators), 
   while it outperformed both regarding worst-case execution time and memory fragmentation. 
   
   Disadvantages of TLSF are 
   
   - A relatively large memory overhead compared to other allocators 
   - A more complex implementation
   
   The benefit of TLSF fulfilling the main requirements is considered an acceptable trade-off to its limitations, and was hence appropriately chosen as the memory management algorithm.

   TLSF is designed to fulfill:

      | ``A18-5-5-a`` deterministic behavior resulting with the existence of worst-case execution time
      | ``A18-5-5-b`` avoiding memory fragmentation
      | ``A18-5-5-e`` no dependence on non-deterministic calls to kernel

   To fulfill:

      | ``A18-5-5-c`` avoid running out of memory

   a mechanism to pre-allocate memory is provided.

   To fulfill:

      | ``A18-5-5-d`` avoiding mismatched allocations or de-allocations

   dedicated allocation and de-allocation functions are provided.

   The ara::core implementation differs in some aspects from the reference implementation described in e.g. `TLSF a New Dynamic Memory Allocator for Real-Time Systems`_.
    
   .. list-table:: Differences between the reference implementation and ``ara::core``
       :header-rows: 1

       * - 
         - Reference implementation
         - ara::core
       * - Assumed architecture
         - 32-bit
         - 64-bit
       * - Block sizes
         - Multiples of 4
         - Multiples of 16
       * - Smallest allocatable block size
         - 16 bytes
         - 32 bytes
       * - Storage location of pointer to preceding physical block
         - In block header
         - At the end of the preceding block
       * - Sign that a block is the last physical block
         - A certain bit in the size field is set to 1
         - Size of block is 0
       * - Meaning of two least significant bits of block size
         - Block is free or not, block is last block
         - Block is free or not, preceding physical block is free or not
       * - Mechanism to ensure memory integrity
         - None
         - Tag at the start of the block header

Exception Handling
==================

.. des_dec:: Exception handling strategy
   :id: DD_SW_EXH
   :status: draft

   When an exception is thrown, heap memory will be allocated to store the exception object. More importantly, exceptions
   thrown by the standard library will allocate memory twice: Once for the exception object, and once for the error message string.
   Since the aim of Adaptive AUTOSAR is to provide a modern programming environment, we cannot get rid of the standard library.

   Available Options
   =================

   1. To eliminate memory allocation for the exception object, it is possible to overwrite the ``__cxa_allocate_exception`` and ``__cxa_free_exception``
      functions used by the `Itanium ABI <https://itanium-cxx-abi.github.io/cxx-abi/abi-eh.html#cxx-throw>`_. 
      A static exception pool can be created, and these functions can then be used to allocate/deallocate
      exceptions in this static pool. This solution is portable between all platforms using the Itanium ABI.
   
   2. To eliminate memory allocation for the error message string of the standard exceptions, there are two possibilities:

      a. The standard library throws exceptions by calling functions like e.g. ``void __throw_out_of_range(const char *buf)``.
         When using `the GCC libstdc++ <https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/src/c%2B%2B11/functexcept.cc>`_, 
         these can be re-defined to throw custom exception types that statically allocate the error message.

      b. When using the LLVM ``libc++``, these functions cannot be re-defined directly, since `they are defined in a header <https://github.com/llvm-mirror/libcxx/blob/master/include/stdexcept>`_. 
         To eliminate memory allocation here, it is necessary to override the constructors of the exception types and the internal string types used by these.

   Rationale
   =========

   - Option 1 can be implemented without any significant drawbacks. The Itanium ABI is used by both GCC and LLVM, so there is no issue here regarding portability.
     This also allows safe usage of user-defined exception types, provided they don't allocate additional memory (e.g. by using strings). This solution alone
     does not completely get rid of memory allocation for exceptions thrown by the standard library.

   - Option 2a has the drawback that it only works with ``libstdc++``. This poses a challenge since on QNX, ``libc++`` is the safety-certified 
     standard library implementation. It would, however, be otherwise the preferred solution, since it does not require directly working 
     with internal types which are not intended for direct usage.

   - Option 2b is a portable solution to avoid dynamic string allocation. However, it requires manipulating internal std::_ namespace defined 
     types not intended for direct usage. These might change significantly in future releases, possibly breaking the implementation in subtle ways.

   - A header-only implementation is not possible for any of these options, since all of them involve re-definition of functions that need to be 
     included in each translation unit. The final implementation would need to be part of the ara-core shared object.

   Our conclusion is that support for exception handling without dynamic memory allocation, when working with the constraints imposed by the C++ 
   standard library implementations, cannot be achieved in a safe, portable and deterministic manner.


Priority Inversion 
==================

.. des_dec:: Prevention of Priority Inversion
   :id: DD_SW_PREV_PRIO_INVER
   :status: accepted
   :relates_to: SC_ARA_CORE_CONCURRENCY, PUB_CORE_EXTENSION_MUTEX_INTERFACE

   Priority inversion is an error that occurs when a high-priority task is indirectly preempted by a low-priority task. 

   Available Options
   =================

   1. Lock-free implementation of current algorithms using atomics
   2. Mutual exclusion primitive, a mutex, which allows its current owner to inherit the highest priority amongst all waiting threads

   Rationale
   =========

   1. The correctness of lock-free implementations is notoriously difficult to prove and is generally regarded as an
      optimization measure. Usage of atomics introduces more complexity, especially in multi-threaded scenarios.

   2. A mutex that inherits the priority of threads with a higher priority is therefore **preferred** due to its 
      relatively simple implementation, its ease-of-use for our consumers and its low validation effort.


.. target-notes::

.. _`A comparison of memory allocators for real-time applications`: https://dl.acm.org/doi/pdf/10.1145/1167999.1168012
.. _`Explanation of Adaptive Platform Software Architectural Decisions`: https://svn.autosar.org/wsvn/repos/work/26_Standards/02_Releases/30_AP/R21-11/General/AUTOSAR_EXP_SWArchitecturalDecisions.pdf
.. _`Guidelines for the use of the C++14 language in critical and safety-related systems`: https://svn.autosar.org/wsvn/repos/work/26_Standards/02_Releases/30_AP/R21-11/General/AUTOSAR_RS_CPP14Guidelines.pdf
.. _`TLSF a New Dynamic Memory Allocator for Real-Time Systems`: http://www.gii.upv.es/tlsf/files/papers/ecrts04_tlsf.pdf
