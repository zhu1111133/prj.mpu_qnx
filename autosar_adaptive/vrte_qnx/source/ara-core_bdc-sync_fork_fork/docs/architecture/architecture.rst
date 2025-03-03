#####################
Software Architecture
#####################

.. needflow:: Architectural Overview
    :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
    :link_types: includes
    :show_link_names:
    :scale: 60%
    :config: lefttoright


********
Binaries
********

libcore-types.so
================

.. sw_bin:: libcore-types.so
    :id: SB_CORE-TYPES-LIB
    :status: accepted
    :safety_level: ASIL-B
    :bin_type: dynamic_lib
    :includes: SC_ARA_CORE_MEMORY_ALLOCATION,
               SC_ARA_CORE_ERROR_HANDLING,
               SC_ARA_CORE_INIT_FRAMEWORK,
               PUB_CORE_ABORT_INTERFACE,
               PUB_CORE_INITDEINIT_INTERFACE,
               PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE,
               PUB_CORE_EXTENSION_MUTEX_INTERFACE

    Description:
    ~~~~~~~~~~~~

    | :need:`SB_CORE-TYPES-LIB` dynamic library provides the Initialize/De-initialize Framework for ARA Applications, the Abort
      Handler Framework for handling non-recoverable errors & the Dynamic Memory Management/Memory Allocator implementations.

    Composition:
    ~~~~~~~~~~~~

    .. needflow::
        :filter: ('SB_CORE-TYPES-LIB' in id) or ('SB_CORE-TYPES-LIB' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    .. needflow::
        :filter: (('SB_CORE-TYPES-LIB' in id) or ('SB_CORE-TYPES-LIB' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    - None

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    | The dynamic model of the interfaces offered by this library, encompassing the Initialize/De-initialize and
      Abort Handler frameworks, and the Dynamic Memory Management/Memory Allocator, can be readily accessed
      through the following links provided below.

        * :ref:`Initialization/De-initialization <inideinit-framework-dynamic-behavior>`
        * :ref:`Error Handler <error-handler-framework-dynamic-behavior>`
        * :ref:`Memory Allocation <memory-allocation-dynamic-behavior>`


core-types interface lib
========================

.. sw_bin:: core-types interface lib
    :id: SB_CORETYPES
    :status: accepted
    :safety_level: ASIL-B
    :bin_type: header_only
    :includes: SB_CORE-TYPES-LIB,
               SC_ARA_CORE_ARATYPES,
               SC_ARA_CORE_CONCURRENCY,
               SC_ARA_CORE_CONTAINERS,
               SC_ARA_CORE_ERROR_HANDLING,
               SC_ARA_CORE_RETURN_VALUE,
               SC_ARA_CORE_STATICVIEW,
               SC_ARA_CORE_UTILITY,
               PUB_CORE_ERRORCODE_INTERFACE,
               PUB_CORE_ERRORDOMAIN_INTERFACE,
               PUB_CORE_EXCEPTION_INTERFACE,
               PUB_CORE_CORERRORDOMAIN_INTERFACE,
               PUB_CORE_FUTURERRORDOMAIN_INTERFACE,
               PUB_CORE_FUTURE_INTERFACE,
               PUB_CORE_ARRAY_INTERFACE,
               PUB_CORE_INSTANCESPECIFIER_INTERFACE,
               PUB_CORE_MAP_INTERFACE,
               PUB_CORE_OPTIONAL_INTERFACE,
               PUB_CORE_PROMISE_INTERFACE,
               PUB_CORE_RESULT_INTERFACE,
               PUB_CORE_SPAN_INTERFACE,
               PUB_CORE_STEADYCLOCK_INTERFACE,
               PUB_CORE_STRING_INTERFACE,
               PUB_CORE_STRINGVIEW_INTERFACE,
               PUB_CORE_VARIANT_INTERFACE,
               PUB_CORE_VECTOR_INTERFACE,
               PUB_CORE_UTILITY_INTERFACE

    Description:
    ~~~~~~~~~~~~

    | The core-types interface library provides all the Adaptive AUTOSAR supported data-types to users via the respective
      header files they are implemented in.

    Composition:
    ~~~~~~~~~~~~

    .. needflow::
        :filter: ('SB_CORETYPES' in id) or ('SB_CORETYPES' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 70%
        :config: lefttoright

    Provided Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    .. needflow::
        :filter: (('SB_CORETYPES' in id) or ('SB_CORETYPES' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 70%
        :config: lefttoright

    Required Interfaces:
    ~~~~~~~~~~~~~~~~~~~~

    .. needflow::
        :filter: ('SB_CORETYPES' in requires_back) and (type == "sw_bin" or type == "pub_if")
        :link_types: requires
        :show_link_names:
        :scale: 70%
        :config: lefttoright

    Dynamic Behavior:
    ~~~~~~~~~~~~~~~~~

    | Since the behavior of data-types offered by this interface library closely mirrors that of the C++
      standard library, there is no necessity to replicate or model their dynamic behavior.
      For example, ``ara::core::Future`` and ``ara::core::Promise`` are closely modeled on ``std::future``
      and ``std::promise``.

    | For the remaining data-types within the core-types interface library, the comprehensive dynamic behavior
      models are located in the following links.

    * :ref:`Return-Value Handling <return-value-handling-type-dynamic-behavior>`
    * :ref:`Concurrency <concurrency-type-dynamic-behavior>`
    * :ref:`Containers <containers-type-dynamic-behavior>`
    * :ref:`Static-View <static-view-type-dynamic-behavior>`
    * :ref:`ARA Types <ara-type-dynamic-behavior>`
    * :ref:`Utility <utility-dynamic-behavior>`


*******************
Software Components
*******************

.. toctree::
   :maxdepth: 1

   sw-components.rst


*****************
Public Interfaces
*****************

.. toctree::
   :maxdepth: 1

   public-interfaces.rst


****************
Design Decisions
****************

.. toctree::
   :maxdepth: 1

   design-decisions.rst
