###################
Software Components
###################

.. important::
   All the data-types provided by core-types are in the form of templated classes, present in header files.
   They are modeled by :need:`SB_CORETYPES` and need to be included by users into the respective translation-unit.

Initialization/De-initialization Framework
==========================================

.. sw_comp:: Initialization/De-initialization Framework
    :id: SC_ARA_CORE_INIT_FRAMEWORK
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_INIT_FRAMEWORK` is responsible for providing a mechanism that triggers the initialization
      and de-initialization of data structures and threads for all Adaptive platform services within a user application.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :cpp:func:`ara::core::Initialize`
    * :cpp:func:`ara::core::Deinitialize`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:func:`ara::core::Initialize`
    * :cpp:func:`ara::core::Deinitialize`

    .. _inideinit-framework-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    | This is a static view:

        .. uml::
            :align: center

            component CoreTypes
            component AdaptiveProcess
            interface InitDeinit
            AdaptiveProcess . InitDeinit : uses
            InitDeinit - CoreTypes

    | This is a dynamic view for the ``Initialize()`` and ``Deinitialize()`` APIs:

        .. uml::
            :align: center

            participant "Adaptive Process" as A
            participant "CoreTypes" as C
            collections "Functional Cluster" as FC

            activate A
            A -> C ++ : Initialize()
            C -> C : Enumerate shared objects in Adaptive Process, exporting\n""ara_core_fcinit" and ""ara_core_fcdeinit"" functions
            loop for each shared object
            C -> FC ++ : ara_core_fcinit()
            FC -> FC ++-- : initialization
            C <-- FC
            end
            C --> A: OK

            ... ...

            A -> C : Deinitialize()
            loop for each shared object
            C -> FC : ara_core_fcdeinit()
            FC -> FC ++-- : deinitialization
            FC --> C --
            end
            C --> A -- : OK
            deactivate A

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_INIT_FRAMEWORK" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Error Handling
==============

.. sw_comp:: Error Handling Types
    :id: SC_ARA_CORE_ERROR_HANDLING
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_ERROR_HANDLING` is a logical grouping of all data-types and class implementations that offer
      error handling functionality. They are -

    * **AbortHandler Framework:** Provides a mechanism for users to handle non-recoverable errors (``Violations``)
    * **ErrorDomain:** Encapsulation of an error domain.
    * **ErrorCode:** Encapsulation of an error code.
    * **Exception:** Base type for all AUTOSAR exceptions.
    * **CoreException:** Exception type thrown for CORE errors.
    * **CoreErrorDomain:** An error domain for errors originating from the CORE Functional Cluster.
    * **FutureException:** Exception type thrown by Future and Promise classes.
    * **FutureErrorDomain:** Error domain for errors originating from classes Future and Promise.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :cpp:func:`ara::core::Abort`
    * :cpp:func:`ara::core::SetAbortHandler`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::ErrorDomain`
    * :cpp:class:`ara::core::ErrorCode`
    * :cpp:class:`ara::core::Exception`
    * :cpp:class:`ara::core::CoreException`
    * :cpp:class:`ara::core::CoreErrorDomain`
    * :cpp:class:`ara::core::FutureException`
    * :cpp:class:`ara::core::FutureErrorDomain`

    .. _error-handler-framework-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    | This is a static view of the **AbortHandler Framework**:

        .. uml::
            :align: center

            component CoreTypes
            component AdaptiveProcess
            interface Abort
            AdaptiveProcess . Abort : uses
            Abort - CoreTypes

    | This is a dynamic view of the ``SetAbortHandler()`` and ``Abort()`` APIs:

        .. uml::
            :align: center

            opt
                AdaptiveProcess -> CoreTypes: SetAbortHandler()
                CoreTypes -> CoreTypes: Store abort handler
                CoreTypes -> AdaptiveProcess: return old abort handler
            end
            ...
            AdaptiveProcess -> AdaptiveProcess: Unrecoverable error encountered
            AdaptiveProcess -> CoreTypes: Abort()
            CoreTypes -> stderr: Print passed-in error message
            CoreTypes <- stderr:
            opt
            CoreTypes -> CoreTypes: Call installed abort handler
            end
            CoreTypes -> std: abort()

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_ERROR_HANDLING" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Return-Value Handling
=====================

.. sw_comp:: Return-Value Handling Types
    :id: SC_ARA_CORE_RETURN_VALUE
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_RETURN_VALUE` is a collection of data-types that are well suited to be used as return value
      types from functions. They are -

    * **Result:** This class is a type that contains either a value or an error.
    * **Optional:** Represents a type that may or may not contain a value i.e an *optionally* contained value.
    * **Variant:** This class represents a type-safe union implementation.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :need:`PUB_CORE_OPTIONAL_INTERFACE`
    * :need:`PUB_CORE_RESULT_INTERFACE`
    * :need:`PUB_CORE_VARIANT_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::Result`
    * :cpp:class:`ara::core::Optional`
    * :cpp:class:`ara::core::Variant`

    .. _return-value-handling-type-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    | The following diagrams illustrate the static component structure for the ``Result``,
      ``Optional`` and ``Variant`` data-types that are part of ara-core.

    .. uml::
        :align: center

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Result" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    .. uml::
        :align: center

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Optional" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    .. uml::
        :align: center

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Variant" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    Sequence Diagrams:
    ^^^^^^^^^^^^^^^^^^

    | The following sequence diagram depicts the interaction between an Adaptive Application and
      ara-core ``Result`` data-type.

    .. uml:: diagrams/return-value-handling/sequence_result_type.puml
        :align: center

    | The following sequence diagram depicts the interaction between an Adaptive Application and
      ara-core ``Optional`` data-type.
      The ``Optional`` type contains either a valid instance of type ``T`` or nothing. The
      contained object may be initialized after the optional object has been initialized, and
      may be destroyed before the optional object has been destroyed.

    .. uml:: diagrams/return-value-handling/sequence_optional_type.puml
        :align: center
    
    | The following sequence diagram depicts the interaction between an Adaptive Application and
      ara-core ``Variant`` data-type.
      The ``Variant`` type holds either a value of one of types given in the template parameter
      pack or it is uninitialized.

    .. uml:: diagrams/return-value-handling/sequence_variant_type.puml
        :align: center

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_RETURN_VALUE" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Concurrency
===========

.. sw_comp:: Concurrency Types
    :id: SC_ARA_CORE_CONCURRENCY
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_CONCURRENCY` logically groups the data-types generally used in asynchronous operations. They are -

    * **Future:** Analogous implementation to ``std::future``, used to collect results from asynchronous task executions.
    * **Promise:** core-types specific implementation of the related ``std::promise`` class.
    * **Mutex:** core-types specific implementation of the related ``std::mutex`` class.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :need:`PUB_CORE_FUTURE_INTERFACE`
    * :need:`PUB_CORE_PROMISE_INTERFACE`
    * :need:`PUB_CORE_EXTENSION_MUTEX_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::Future`
    * :cpp:class:`ara::core::Promise`
    * :cpp:class:`ara::core::extension::Mutex`

    .. _concurrency-type-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    Use-Case Diagram:
    ^^^^^^^^^^^^^^^^^

    :cpp:class:`ara::core::Future`
    :cpp:class:`ara::core::Promise`

    .. uml:: diagrams/future-promise/uc_future_promise.puml
        :align: center

    :cpp:class:`ara::core::extension::Mutex`

    .. _puml_seq_lock_unlock_success:

    .. uml:: diagrams/mutex/seq_lock_unlock_success.puml
        :align: center
        :caption: lock unlock success

    Activity Diagram:
    ^^^^^^^^^^^^^^^^^

    .. uml:: diagrams/future-promise/activity_future-then.puml
        :align: center

    Sequence Diagrams:
    ^^^^^^^^^^^^^^^^^^

    :cpp:class:`ara::core::Future` and :cpp:class:`ara::core::Promise` -

    .. uml:: diagrams/future-promise/seq_future_blocking_get_result.puml
        :align: center

    .. uml:: diagrams/future-promise/seq_future_is_ready_polling.puml
        :align: center

    .. uml:: diagrams/future-promise/seq_future_then.puml
        :align: center

    :cpp:class:`ara::core::extension::Mutex` -

    .. _puml_seq_try_lock:

    .. uml:: diagrams/mutex/seq_try_lock.puml
        :align: center
        :caption: try lock

    .. _puml_seq_operation_not_permitted:

    .. uml:: diagrams/mutex/seq_operation_not_permitted.puml
        :align: center
        :caption: operation not permitted

    .. _puml_seq_deadlock:

    .. uml:: diagrams/mutex/seq_deadlock.puml
        :align: center
        :caption: deadlock

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_CONCURRENCY" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Containers
==========

.. sw_comp:: Container Types
    :id: SC_ARA_CORE_CONTAINERS
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_CONTAINERS` is a collection of all the data-types that act as containers i.e they satisfy the C++
      named requirements for the Container type. They are -

    * **Array:** Encapsulation of fixed size arrays, modeled on ``std::array``.
    * **Vector:** A dynamic container of contiguous memory that can grow in size, a type-alias to ``std::vector``.
    * **Map:** An associative container that holds key-value pairs with unique keys, a type-alias to ``std::map``.
    * **String:** Represents a sequence of characters, modeled on ``std::string``.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    - :need:`PUB_CORE_ARRAY_INTERFACE`
    - :need:`PUB_CORE_VECTOR_INTERFACE`
    - :need:`PUB_CORE_MAP_INTERFACE`
    - :need:`PUB_CORE_STRING_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:type:`ara::core::Array`
    * :cpp:type:`ara::core::Vector`
    * :cpp:type:`ara::core::Map`
    * :cpp:class:`ara::core::internal::basic_string`
    * :cpp:type:`ara::core::BasicString`
    * :cpp:type:`ara::core::String`

    .. _containers-type-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "Array" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "Vector" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "Map" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "String" as ifc
        comp -right- ifc

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_CONTAINERS" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Static View
===========

.. sw_comp:: Static-View Types
    :id: SC_ARA_CORE_STATICVIEW
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_STATICVIEW` is a collection of data-types that do not own the memory for (but) merely provide
      a read-only view of their underlying type. They are -

    * **StringView:** A read-only view over a contiguous sequence of characters, the storage of which is owned by another object.
    * **Span:** This class represents a view over a contiguous sequence of objects.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :need:`PUB_CORE_STRINGVIEW_INTERFACE`
    * :need:`PUB_CORE_SPAN_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:type:`ara::core::StringView`
    * :cpp:class:`ara::core::internal::basic_string_view`
    * :cpp:type:`ara::core::Span\<T, std::size_t>`

    .. _static-view-type-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "StringView" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Span" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_STATICVIEW" in satisfied_by
        :style: table
        :columns: id;title;tests_back


AUTOSAR Adaptive Types
======================

.. sw_comp:: AUTOSAR Adaptive Types
    :id: SC_ARA_CORE_ARATYPES
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_ARATYPES` models data-types that do not have their foundation in C++, but are explicitly defined
      by the AUTOSAR consortium as part of the Adaptive Specification. They are -

    * **InstanceSpecifier:** The Instance Specifier type provides a wrapper around an AUTOSAR shortname-path representation.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :need:`PUB_CORE_INSTANCESPECIFIER_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::InstanceSpecifier`

    .. _ara-type-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "InstanceSpecifier" as ifc
        comp -right- ifc

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_ARATYPES" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Utility
=======

.. sw_comp:: Utility Types
    :id: SC_ARA_CORE_UTILITY
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | :need:`SC_ARA_CORE_UTILITY` is a collection of programming constructs (types and methods) whose functionality
      supplements the use of other primary data-types offered by core-types. They are -

    * **SteadyClock:** Represents a steady monotonic clock that is compatible with ``std::chrono``, having nanosecond resolution.
    * **Byte:** A non-integral binary type that is used as an alternative to ``std::byte``.
    * **Utilities:** The generic helper classes, structures and functions across classes, defined in ``utility.h`` file.

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :need:`PUB_CORE_STEADYCLOCK_INTERFACE`
    * :need:`PUB_CORE_UTILITY_INTERFACE`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::SteadyClock`
    * :cpp:class:`ara::core::internal::Byte`
    * :cpp:type:`ara::core::Byte`

    .. _utility-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "SteadyClock" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "Utilities" as ifc
        comp -right- ifc

    .. uml::
        :align: center

        component "ara-core" as comp
        interface "Byte" as ifc
        comp -right- ifc

    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_UTILITY" in satisfied_by
        :style: table
        :columns: id;title;tests_back


Real-time Memory Allocator
==========================

.. sw_comp:: Real-time Memory Allocator
    :id: SC_ARA_CORE_MEMORY_ALLOCATION
    :status: accepted

    Description:
    ~~~~~~~~~~~~

    | This component models the combination of all classes that collectively represent & support real-time memory allocators:

    * **pmr::polymorphic_allocator:** Is an allocator that supports runtime polymorphism based on ``ara::core::pmr::memory_resource`` it is constructed with.
    * **pmr::memory_resource:** Is the abstract base class for custom memory resources.
    * **pmr::new_delete_memory_resource:** Uses the ``(nothrow)`` global ``::operator new`` and ``::operator delete`` for memory allocation and de-allocation.
    * **pmr::safe_memory_resource:** Is a memory_resource that uses the TLSF algorithm for allocation and de-allocation.
    * **pmr::thread_safe_memory_resource:** Is a thread-safe wrapper around the `safe_memory_resource`.

    | Enables memory allocation and management through runtime polymorphism for allocator-aware C++ types.
      See `C++ named requirements Allocator`_  and `C++ named requirements AllocatorAwareContainer`_.

    * **tlsf::create_from_memory_pool:** Creates a new TLSF control structure and initializes requested memory to be usable by ``tlsf::malloc`` / ``tlsf::free``
    * **tlsf::malloc:** Allocates memory using the given TLSF control structure
    * **tlsf::free:** Frees memory using the given TLSF control structure
    * **pmr::create_default_memory_resource:** Creates the process global default memory resource.
    * **pmr::destroy_default_memory_resource:** Destroys the default memory resource.
    * **pmr::get_default_resource:** Gets the default memory resource pointer.
    * **pmr::get_new_delete_resource:** Returns a pointer to a ``memory_resource`` that uses the global operators ``new`` and ``delete``.

    | It is important to distinguish between the types that:

    * Provide an abstract interface, which allows users to implement/inject their own custom ``memory_resource``
      (:cpp:class:`ara::core::pmr::memory_resource` and :cpp:class:`ara::core::pmr::polymorphic_allocator` respectively)
    * Actual realized implementations of a ``memory_resource`` (:cpp:class:`ara::core::pmr::internal::new_delete_memory_resource`,
      :cpp:class:`ara::core::pmr::safe_memory_resource` and :cpp:class:`ara::core::pmr::thread_safe_memory_resource`)

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * :cpp:func:`ara::core::tlsf::create_from_memory_pool`
    * :cpp:func:`ara::core::tlsf::free`
    * :cpp:func:`ara::core::tlsf::malloc`
    * :cpp:func:`ara::core::pmr::create_default_memory_resource`
    * :cpp:func:`ara::core::pmr::destroy_default_memory_resource`
    * :cpp:func:`ara::core::pmr::get_default_resource`
    * :cpp:func:`ara::core::pmr::get_new_delete_resource`

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    * None

    Detailed Design:
    ~~~~~~~~~~~~~~~~

    * :cpp:class:`ara::core::pmr::internal::new_delete_memory_resource`
    * :cpp:class:`ara::core::pmr::memory_resource`
    * :cpp:class:`ara::core::pmr::polymorphic_allocator`
    * :cpp:class:`ara::core::pmr::safe_memory_resource`
    * :cpp:class:`ara::core::pmr::thread_safe_memory_resource`

    .. _memory-allocation-dynamic-behavior:

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    Use-Case Diagrams:
    ^^^^^^^^^^^^^^^^^^

    .. uml:: diagrams/memory-allocation/safe_memory_resource.puml
        :align: center

    .. uml:: diagrams/memory-allocation/polymorphic_allocator.puml
        :align: center

    Activity Diagram:
    ^^^^^^^^^^^^^^^^^

    .. uml:: diagrams/memory-allocation/activity_new-delete-resource.puml
        :align: center

    .. uml:: diagrams/memory-allocation/activity_safe-resource.puml
        :align: center

    Sequence Diagrams:
    ^^^^^^^^^^^^^^^^^^

    .. uml:: diagrams/memory-allocation/tlsf.puml
        :align: center

    .. uml:: diagrams/memory-allocation/default_memory_resource.puml
        :align: center

    .. uml:: diagrams/memory-allocation/pmr_containers.puml
        :align: center

    The TLSF algorithm
    ~~~~~~~~~~~~~~~~~~

    The TLSF algorithm manages a contiguous piece of memory, keeps track of the free areas,
    hands out memory blocks upon request and collects them when they are no longer needed.

    The core element of the TLSF algorithm is the ``Block``. A block is an area of memory plus some
    bookkeeping overhead.

    .. image:: diagrams/tlsf/blocks.drawio.svg

    When a Block is unused, this overhead includes:
    
        - A tag to check that the block is intact
        - A field containing the size of the free area
        - Pointers to the previous and next free element in the linked list containing free blocks
        - After the memory area a pointer to the beginning of the block
        
    When a block is in use, none of the 3 pointers are needed anymore (only free blocks are tracked in a linked list), 
    so the overhead is smaller.

    Initially, the whole memory pool is one large free block. Then, as memory is allocated, chunks of this large block
    are split off and handed out to the user. When a block is freed, it is merged with its neighbors if they are also free,
    which keeps fragmentation low.

    To ensure constant time allocation and deallocation, TLSF uses a two-level index structure:
    
        - The first index level splits the range of block sizes into powers of two (e.g. index 0 contains blocks of 16-31 bytes, 
          index 1 contains blocks of size 32-63 bytes and so on)
        - The second level splits these ranges into sub-ranges of identical sizes (e.g. index 0,0 contains blocks of 16-19 bytes, 
          index 0,1 contains blocks of 20-23 bytes and so on)
        
    All free memory blocks within a given range of sizes are then part of a linked list, the heads of which are stored in a matrix:

    .. image:: diagrams/tlsf/sli_matrix.drawio.svg

    When a number of bytes is requested, the algorithm can find a suitably sized block by employing bitmaps. 
    Below are the bitmaps corresponding to the previous image:

    .. image:: diagrams/tlsf/indices.drawio.svg
    
    The first level index is a bitmap where each bit corresponds to a power of two. If the bit is set, there are free blocks in that range. 
    The second level index is a list of bitmaps, one for each range of block sizes. Using constant-time bitwise operations, the lowest first 
    level and second level index which are guaranteed to contain a large enough free block are found. The algorithm then takes the first free 
    block from the linked list, splits it if the given block is larger than needed and returns the memory to the user.

    If a block was split off, it will be added to the appropriate linked list and the bookkeeping bitmaps will be updated if necessary.
    Similarly, when a block is returned to the memory pool, it will be merged with its neighbors if they are free and the bitmaps will be updated.


    Satisfies Requirements/Tested By
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. needtable::
        :filter: type == "sw_req" and "SC_ARA_CORE_MEMORY_ALLOCATION" in satisfied_by
        :style: table
        :columns: id;title;tests_back

.. target-notes::

.. _`C++ named requirements Allocator`: https://en.cppreference.com/w/cpp/named_req/Allocator
.. _`C++ named requirements AllocatorAwareContainer`: https://en.cppreference.com/w/cpp/named_req/AllocatorAwareContainer
