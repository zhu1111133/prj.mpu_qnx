Public Interfaces
=================

.. important::
   All the data-types provided by the CORE function-cluster are in the form of templated classes, present in header files.
   Each one of the data-type class methods is also a public interface, meant to be used by our consumers in a manner similar
   to their respective ``std::_`` types. Please refer to :doc:`/docs/detailed_design/detailed_design` for more details.


Initialization & De-initialization API
--------------------------------------

.. pub_if:: Initialization & De-initialization
    :id: PUB_CORE_INITDEINIT_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_INIT_FRAMEWORK

    Description
    -----------

    :need:`PUB_CORE_INITDEINIT_INTERFACE` is used to invoke the global initialization and shutdown functions that initialize
    & de-initialize respectively data structures and threads of the AUTOSAR Runtime for Adaptive Applications.

    Overview
    --------

    .. needflow:: Realization of Initialize/De-initialize interfaces
        :filter: ('PUB_CORE_INITDEINIT_INTERFACE' == id) or ('PUB_CORE_INITDEINIT_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Initialization/De-initialization Framework <dd_init_deinit>` Detailed Design.


Abort API
---------

.. pub_if:: Abort Handler
    :id: PUB_CORE_ABORT_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_ABORT_INTERFACE` is used to terminate the current process to handle non-recoverable errors classified
    as ``Violations``. Before terminating, a log message is being output to the process's standard error stream, which
    includes the text given as argument to this function. This API is thread-safe.

    Overview
    --------

    .. needflow:: Realization of Abort Handler interfaces
        :filter: ('PUB_CORE_ABORT_INTERFACE' == id) or ('PUB_CORE_ABORT_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`AbortHandler Framework <dd_abort>` Detailed Design.


Array API
---------

.. pub_if:: Array class public methods
    :id: PUB_CORE_ARRAY_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONTAINERS

    Description
    -----------

    :need:`PUB_CORE_ARRAY_INTERFACE` is an abstraction for all public APIs of the Array container class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Array class interfaces
        :filter: ('PUB_CORE_ARRAY_INTERFACE' == id) or ('PUB_CORE_ARRAY_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Array class Detailed Design <dd_array>`.


CoreErrorDomain API
-------------------

.. pub_if:: CoreErrorDomain class public methods
    :id: PUB_CORE_CORERRORDOMAIN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_CORERRORDOMAIN_INTERFACE` encompasses all public APIs of the CoreErrorDomain data-type class
    implementation that are available to users.

    Overview
    --------

    .. needflow:: Realization of Future class interfaces
        :filter: ('PUB_CORE_CORERRORDOMAIN_INTERFACE' == id) or ('PUB_CORE_CORERRORDOMAIN_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`CoreErrorDomain class Detailed Design <dd_corerrdomain>`.


ErrorCode API
-------------

.. pub_if:: ErrorCode class public methods
    :id: PUB_CORE_ERRORCODE_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_ERRORCODE_INTERFACE` is an abstraction for all public APIs of the ErrorCode class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of ErrorCode class interfaces
        :filter: ('PUB_CORE_ERRORCODE_INTERFACE' == id) or ('PUB_CORE_ERRORCODE_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`ErrorCode class Detailed Design <dd_errcode>`.


ErrorDomain API
---------------

.. pub_if:: ErrorDomain class public methods
    :id: PUB_CORE_ERRORDOMAIN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_ERRORDOMAIN_INTERFACE` is an abstraction for all public APIs of the ErrorDomain class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of ErrorDomain class interfaces
        :filter: ('PUB_CORE_ERRORDOMAIN_INTERFACE' == id) or ('PUB_CORE_ERRORDOMAIN_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`ErrorCode class Detailed Design <dd_errdomain>`.


Exception API
-------------

.. pub_if:: Exception class public methods
    :id: PUB_CORE_EXCEPTION_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_EXCEPTION_INTERFACE` is an abstraction for all public APIs of the Exception class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Exception class interfaces
        :filter: ('PUB_CORE_EXCEPTION_INTERFACE' == id) or ('PUB_CORE_EXCEPTION_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`ErrorCode class Detailed Design <dd_errexception>`.


FutureErrorDomain API
---------------------

.. pub_if:: FutureErrorDomain class public methods
    :id: PUB_CORE_FUTURERRORDOMAIN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ERROR_HANDLING

    Description
    -----------

    :need:`PUB_CORE_FUTURERRORDOMAIN_INTERFACE` is an abstraction for all public APIs of the FutureErrorDomain class
    implementation that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of FutureErrorDomain class interfaces
        :filter: ('PUB_CORE_FUTURERRORDOMAIN_INTERFACE' == id) or ('PUB_CORE_FUTURERRORDOMAIN_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`FutureErrorDomain class Detailed Design <dd_futerrdomain>`.


InstanceSpecifier API
---------------------

.. pub_if:: InstanceSpecifier class public methods
    :id: PUB_CORE_INSTANCESPECIFIER_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_ARATYPES

    Description
    -----------

    :need:`PUB_CORE_INSTANCESPECIFIER_INTERFACE` is an abstraction for all public APIs of the InstanceSpecifier class
    implementation that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of InstanceSpecifier class interfaces
        :filter: ('PUB_CORE_INSTANCESPECIFIER_INTERFACE' == id) or ('PUB_CORE_INSTANCESPECIFIER_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`InstanceSpecifier class Detailed Design <dd_instspec>`.


Optional API
------------

.. pub_if:: Optional class public methods
    :id: PUB_CORE_OPTIONAL_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_RETURN_VALUE

    Description
    -----------

    :need:`PUB_CORE_OPTIONAL_INTERFACE` is an abstraction for all public APIs of the Optional class
    implementation that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Optional class interfaces
        :filter: ('PUB_CORE_OPTIONAL_INTERFACE' == id) or ('PUB_CORE_OPTIONAL_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Optional class Detailed Design <dd_optional>`.


Future API
----------

.. pub_if:: Future class public methods
    :id: PUB_CORE_FUTURE_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONCURRENCY

    Description
    -----------

    :need:`PUB_CORE_FUTURE_INTERFACE` encompasses all public APIs of the Future data-type class implementation that are
    available to users.

    Overview
    --------

    .. needflow:: Realization of Future class interfaces
        :filter: ('PUB_CORE_FUTURE_INTERFACE' == id) or ('PUB_CORE_FUTURE_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Future class Detailed Design <dd_future>`.


Promise API
-----------

.. pub_if:: Promise class public methods
    :id: PUB_CORE_PROMISE_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONCURRENCY

    Description
    -----------

    :need:`PUB_CORE_PROMISE_INTERFACE` encompasses all public APIs of the Promise data-type class implementation that are
    available to users.

    Overview
    --------

    .. needflow:: Realization of Promise class interfaces
        :filter: ('PUB_CORE_PROMISE_INTERFACE' == id) or ('PUB_CORE_PROMISE_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Promise class Detailed Design <dd_promise>`.


Mutex API
---------

.. pub_if:: Mutex class public methods
    :id: PUB_CORE_EXTENSION_MUTEX_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONCURRENCY

    Description
    -----------

    :need:`PUB_CORE_EXTENSION_MUTEX_INTERFACE` encompasses all public APIs of the Mutex data-type class implementation that are
    available to users.

    .. needflow:: Realization of Mutex class interfaces
        :filter: ('PUB_CORE_EXTENSION_MUTEX_INTERFACE' == id) or ('PUB_CORE_EXTENSION_MUTEX_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Mutex class Detailed Design <dd_mutex>`.


Map API
-------

.. pub_if:: Map type-alias APIs
    :id: PUB_CORE_MAP_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONTAINERS

    Description
    -----------

    :need:`PUB_CORE_MAP_INTERFACE` is an abstraction for all public APIs of the Map class type-alias existing within
    the ``ara::core`` namespace - which aliases the respective ``std::map`` type from the C++ standard library.

    Overview
    --------

    .. needflow:: Realization of Map class interfaces
        :filter: ('PUB_CORE_MAP_INTERFACE' == id) or ('PUB_CORE_MAP_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Map type-alias Detailed Design <dd_map>`.


Result API
----------

.. pub_if:: Result class public methods
    :id: PUB_CORE_RESULT_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_RETURN_VALUE

    Description
    -----------

    :need:`PUB_CORE_RESULT_INTERFACE` is an abstraction for all public APIs of the Result class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Result class interfaces
        :filter: ('PUB_CORE_RESULT_INTERFACE' == id) or ('PUB_CORE_RESULT_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Result class Detailed Design <dd_result>`.


Span API
--------

.. pub_if:: Span class public methods
    :id: PUB_CORE_SPAN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_STATICVIEW

    Description
    -----------

    :need:`PUB_CORE_SPAN_INTERFACE` is an abstraction for all public APIs of the Span class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Span class interfaces
        :filter: ('PUB_CORE_SPAN_INTERFACE' == id) or ('PUB_CORE_SPAN_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Span class Detailed Design <dd_span>`.


SteadyClock API
---------------

.. pub_if:: SteadyClock class public methods
    :id: PUB_CORE_STEADYCLOCK_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_UTILITY

    Description
    -----------

    :need:`PUB_CORE_STEADYCLOCK_INTERFACE` is an abstraction for all public APIs of the SteadyClock class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of SteadyClock class interfaces
        :filter: ('PUB_CORE_STEADYCLOCK_INTERFACE' == id) or ('PUB_CORE_STEADYCLOCK_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`SteadyClock type Detailed Design <dd_steadyclock>`.


String API
----------

.. pub_if:: String class public methods
    :id: PUB_CORE_STRING_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONTAINERS

    Description
    -----------

    :need:`PUB_CORE_STRING_INTERFACE` is an abstraction for all public APIs of the String class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of String class interfaces
        :filter: ('PUB_CORE_STRING_INTERFACE' == id) or ('PUB_CORE_STRING_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`String class Detailed Design <dd_string>`.


StringView API
--------------

.. pub_if:: StringView class public methods
    :id: PUB_CORE_STRINGVIEW_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_STATICVIEW

    Description
    -----------

    :need:`PUB_CORE_STRINGVIEW_INTERFACE` is an abstraction for all public APIs of the StringView class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of StringView class interfaces
        :filter: ('PUB_CORE_STRINGVIEW_INTERFACE' == id) or ('PUB_CORE_STRINGVIEW_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`StringView class Detailed Design <dd_stringview>`.


Variant API
-----------

.. pub_if:: Variant class public methods
    :id: PUB_CORE_VARIANT_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_RETURN_VALUE

    Description
    -----------

    :need:`PUB_CORE_VARIANT_INTERFACE` is an abstraction for all public APIs of the Variant class implementation
    that are available to consumers of the data-type.

    Overview
    --------

    .. needflow:: Realization of Variant class interfaces
        :filter: ('PUB_CORE_VARIANT_INTERFACE' == id) or ('PUB_CORE_VARIANT_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Variant class Detailed Design <dd_variant>`.


Vector API
----------

.. pub_if:: Vector type-alias APIs
    :id: PUB_CORE_VECTOR_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_CONTAINERS

    Description
    -----------

    :need:`PUB_CORE_VECTOR_INTERFACE` is an abstraction for all public APIs of the Vector class type-alias existing
    within the ``ara::core`` namespace - which aliases the respective ``std::vector`` type from the C++ standard library.

    Overview
    --------

    .. needflow:: Realization of Vector class interfaces
        :filter: ('PUB_CORE_VECTOR_INTERFACE' == id) or ('PUB_CORE_VECTOR_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Vector type-alias Detailed Design <dd_vector>`.


Utility API
-----------

.. pub_if:: Utility header-file public methods
    :id: PUB_CORE_UTILITY_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_UTILITY

    Description
    -----------

    :need:`PUB_CORE_UTILITY_INTERFACE` is an abstraction for all public classes, structures and methods that are
    defined in the utility header file.

    Overview
    --------

    .. needflow:: Realization of Utility interfaces
        :filter: ('PUB_CORE_UTILITY_INTERFACE' == id) or ('PUB_CORE_UTILITY_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    Please refer to the :ref:`Utility header Detailed Design <dd_utility>`.


Memory Allocation
-----------------

.. pub_if:: Memory Allocation public APIs
    :id: PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_MEMORY_ALLOCATION

    Description
    -----------

    :need:`PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE` is an abstraction for all public classes, structures and methods
    that are collectively required to make use of the custom memory allocator solution provided by core-types.

    Overview
    --------

    .. needflow:: Realization of Memory Allocation interfaces
        :filter: ('PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE' == id) or ('PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    Classes/APIs
    ------------

    It provides users with access to instances of the following supported real-time allocator classes:

    **Detailed Design:**
        :cpp:class:`ara::core::pmr::polymorphic_allocator`,
        :cpp:class:`ara::core::pmr::memory_resource`,
        :cpp:class:`ara::core::pmr::safe_memory_resource`,
        :cpp:class:`ara::core::pmr::thread_safe_memory_resource`,
        :cpp:class:`ara::core::pmr::GlobalSafeMemoryPool`,

    It supports memory allocation and memory management through runtime polymorphism for allocator-aware C++ types:

    **Detailed Design:**
        :cpp:func:`ara::core::tlsf::free`,
        :cpp:func:`ara::core::tlsf::malloc`,
        :cpp:func:`ara::core::tlsf::create_from_memory_pool`,
        :cpp:func:`ara::core::pmr::create_default_memory_resource`,
        :cpp:func:`ara::core::pmr::destroy_default_memory_resource`,
        :cpp:func:`ara::core::pmr::get_default_resource`,
        :cpp:func:`ara::core::pmr::get_new_delete_resource`

    Please also refer to the :ref:`Dynamic Memory Management <dd_safeallocator>` Detailed Design.
