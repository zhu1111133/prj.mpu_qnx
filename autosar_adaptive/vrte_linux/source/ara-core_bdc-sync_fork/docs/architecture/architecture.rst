#####################
Software Architecture
#####################

.. needflow:: Package overview
    :filter: is_need and (type == "sw_comp" or type == "package" or type == "sw_bin" or type == "pub_if" or type == "des_desc")
    :link_types: includes, relates_to, realized_by
    :show_link_names:
    :scale: 80%
    :config: lefttoright

**************
Build Packages
**************

core-types-lib
==============

.. package:: core-types-lib
    :id: BP_CORE-TYPES-LIB
    :status: accepted
    :includes: SB_CORE-TYPES-LIB

    Adaptive Core Types Library package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('SB_CORE-TYPES-LIB' in id)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

********
Binaries
********

libcore-types.so
================

.. sw_bin:: libcore-types.so
    :id: SB_CORE-TYPES-LIB
    :status: accepted
    :includes: SC_ARA_CORE_InitializationFramework, SC_ARA_CORE_AbortHandler
    :bin_type: dynamic_lib
    :safety_level: QM

    ``libcore-types`` provides initialization and shutdown functionality for the AUTOSAR Adaptive Runtime for Applications.

*****************
Public Interfaces
*****************

.. pub_if:: InitializationAndShutdownInterface
    :id: PUB_CORE_INITIALIZATION_AND_SHUTDOWN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_InitializationFramework

    InitializationAndShutdownInterface provides global initialization and shutdown functions that initialize respectively
    deinitialize data structures and threads of the AUTOSAR Runtime for Adaptive Applications.
    | The component provides two functions:

    **Detailed Design**:
        :cpp:func:`ara::core::Initialize`
        :cpp:func:`ara::core::Deinitialize`

.. pub_if:: AbnormalProcessTerminationInterface
    :id: PUB_CORE_ABNORMAL_PROCESS_TERMINATION_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_AbortHandler

    | Terminate the current process abnormally.

    | Before terminating, a log message is being output to the process's standrad error stream, which includes the text
      given as argument to this function.

    | This function will never return to its caller. The stack is not unwound: destructors of variables
      with automatic storage duration are not called.

    | An application can define a custom handler by calling the function SetAbortHandler().
      If such an Abort handler has been installed, it is called in turn when Abort() is
      invoked, but after the log message has been output. If there is no custom Abort handler, or if
      there is one and it returns, then the invocation of this function will terminate the process via
      std::abort().

    | Any call of this function that is performed while another call is already in progress will block the
      calling thread.

    | The text argument is expected to point to a null-terminated string with static storage duration.

    .. note::

        The type of the text argument is a raw pointer (instead of a more "modern" type such as
        StringView) in order to increase the chances that the function call succeeds even in situations
        when e.g. the stack has been corrupted.

.. pub_if:: Future.then() API
    :id: PUB_CORE_FUTURE_THEN_INTERFACE
    :status: accepted
    :realized_by: SC_ARA_CORE_Future

    | Register a callable that gets called when the Future becomes ready.

    | When func is called, it is guaranteed that get() and GetResult() will not block.

    | func may be called in the context of this call or in the context of Promise::set_value() or
      Promise::SetError() or somewhere else.

    | The return type of then depends on the return type of func (aka continuation).

    | Let U be the return type of the continuation (i.e. a type equivalent to `std::result_
      of<std::decay<F>::type(Future<T,E>)>::type)`. If U is Future<T2,E2> for some types T2, E2,
      then the return type of then() is Future<T2,E2>. This is known as implicit Future unwrapping. If
      U is Result<T2,E2> for some types T2, E2, then the return type of then() is Future<T2,E2>.
      This is known as implicit Result unwrapping. Otherwise it is Future<U,E>.

    .. uml:: future-then.puml

****************
Design Decisions
****************

.. toctree::
    :maxdepth: 1

    arch-des-dec.rst

*******************
Software Components
*******************

.. sw_comp:: core-types Initialization Framework
    :id: SC_ARA_CORE_InitializationFramework
    :status: accepted

    | core-types is responsible for initialization and de-initialization of data structures and threads of the
    | AUTOSAR Runtime for Adaptive Applications.

    .. uml::

        component "ara-core" as comp
        interface "[De]Initialization" as ifc
        comp -right- ifc

    **Detailed Design**:

        *enumeration*
            :cpp:enum:`ara::core::InitializationStatus`
            :cpp:enum:`ara::core::CoreInitErrc`

        *global-function*
            :cpp:func:`ara::core::Initialize`
            :cpp:func:`ara::core::Deinitialize`

.. sw_comp:: ara::core Abort Handler
    :id: SC_ARA_CORE_AbortHandler
    :status: accepted

    | Abort the current operation.

    .. uml::

        component "ara-core" as comp
        interface "Abort" as ifc
        comp -right- ifc

    **Detailed Design**:

        *global-function*
            :cpp:func:`ara::core::Abort`
            :cpp:func:`ara::core::SetAbortHandler`

.. sw_comp:: ErrorDomain data type
    :id: SC_ARA_CORE_ErrorDomain
    :status: accepted

    | Encapsulation of an error domain.

    .. uml::

        component "ara-core" as comp
        interface "ErrorDomain" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::ErrorDomain`

.. sw_comp:: ErrorCode data type
    :id: SC_ARA_CORE_ErrorCode
    :status: accepted

    | Encapsulation of an error code.

    .. uml::

        component "ara-core" as comp
        interface "ErrorCode" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::ErrorCode`

.. sw_comp:: Exception data type
    :id: SC_ARA_CORE_Exception
    :status: accepted

    | Base type for all AUTOSAR exception types.

    .. uml::

        component "ara-core" as comp
        interface "Exception" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::Exception`

.. sw_comp:: Result data type
    :id: SC_ARA_CORE_Result
    :status: accepted

    | This class is a type that contains either a value or an error.

    .. uml::

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Result" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    **Detailed Design**: :cpp:class:`ara::core::Result`

.. sw_comp:: CoreException data type
    :id: SC_ARA_CORE_CoreException
    :status: accepted

    | Exception type thrown for CORE errors.

    .. uml::

        component "ara-core" as comp
        interface "CoreException" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::CoreException`

.. sw_comp:: CoreErrorDomain data type
    :id: SC_ARA_CORE_CoreErrorDomain
    :status: accepted

    | An error domain for errors originating from the CORE Functional Cluster.

    .. uml::

        component "ara-core" as comp
        interface "CoreErrorDomain" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::CoreErrorDomain`

.. sw_comp:: FutureException data type
    :id: SC_ARA_CORE_FutureException
    :status: accepted

    | Exception type thrown by Future and Promise classes.

    .. uml::

        component "ara-core" as comp
        interface "FutureException" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::FutureException`

.. sw_comp:: FutureErrorDomain data type
    :id: SC_ARA_CORE_FutureErrorDomain
    :status: accepted

    | Error domain for errors originating from classes Future and Promise.

    .. uml::

        component "ara-core" as comp
        interface "FutureErrorDomain" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::FutureErrorDomain`

.. sw_comp:: Future data type
    :id: SC_ARA_CORE_Future
    :status: accepted

    | Provides ara::core specific Future operations to collect the results of an asynchronous call.

    .. uml::

        component "ara-core" as comp
        interface "Future" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::Future`

.. sw_comp:: Promise data type
    :id: SC_ARA_CORE_Promise
    :status: accepted

    | ara::core specific variant of std::promise class.

    .. uml::

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Promise" as ifc
        interface "Future" as ifc2
        comp -right- ifc
        comp2 -left- ifc2
        ifc -> ifc2 : use

    **Detailed Design**: :cpp:class:`ara::core::Promise`

.. sw_comp:: Array data type
    :id: SC_ARA_CORE_Array
    :status: accepted

    | Encapsulation of fixed size arrays.

    .. uml::

        component "ara-core" as comp
        interface "Array" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:type:`ara::core::Array`

.. sw_comp:: Vector data type
    :id: SC_ARA_CORE_Vector
    :status: new

    | A container which can change in size.

    .. uml::

        component "ara-core" as comp
        interface "Vector" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:type:`ara::core::Vector`

.. sw_comp:: Map data type
    :id: SC_ARA_CORE_Map
    :status: new

    | A container which contains key-value pairs with unique keys.

    .. uml::

        component "ara-core" as comp
        interface "Map" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:type:`ara::core::Map`

.. sw_comp:: Optional data type
    :id: SC_ARA_CORE_Optional
    :status: accepted

    | Access to optional record elements of a Structure Implementation data type.

    .. uml::

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Optional" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    **Detailed Design**: :cpp:class:`ara::core::Optional`

.. sw_comp:: Variant data type
    :id: SC_ARA_CORE_Variant
    :status: accepted

    | A type-safe union.

    .. uml::

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Variant" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    **Detailed Design**: :cpp:class:`ara::core::Variant`

.. sw_comp:: StringView data type
    :id: SC_ARA_CORE_StringView
    :status: accepted

    | A readonly view over a contiguous sequence of characters, the storage of which is owned by another object.

    .. uml::

        component "ara-core" as comp
        interface "StringView" as ifc
        comp -right- ifc

    **Detailed Design**:
        :cpp:type:`ara::core::StringView`,
        :cpp:class:`ara::core::internal::basic_string_view`

.. sw_comp:: String data types
    :id: SC_ARA_CORE_String
    :status: accepted

    | Sequence of characters.

    .. uml::

        component "ara-core" as comp
        interface "String" as ifc
        comp -right- ifc

    **Detailed Design**:
        :cpp:class:`ara::core::internal::basic_string`,
        :cpp:type:`ara::core::BasicString`,
        :cpp:type:`ara::core::String`

.. sw_comp:: Span data type
    :id: SC_ARA_CORE_Span
    :status: accepted

    | A view over a contiguous sequence of objects, the storage of which is owned by another object.

    .. uml::

        component "ara-core" as comp
        component "ara-core" as comp2
        interface "Utilities" as ifc_ut
        interface "Span" as ifc
        comp -right- ifc
        comp2 -left- ifc_ut
        ifc -> ifc_ut : use

    **Detailed Design**: :cpp:class:`ara::core::Span`

.. sw_comp:: InstanceSpecifier data type
    :id: SC_ARA_CORE_InstanceSpecifier
    :status: accepted

    | A class representing an AUTOSAR Instance Specifier, which is basically an AUTOSAR shortname-path wrapper.

    .. uml::

        component "ara-core" as comp
        interface "InstanceSpecifier" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::InstanceSpecifier`

.. sw_comp:: SteadyClock type
    :id: SC_ARA_CORE_SteadyClock
    :status: accepted

    | Represents a steady monotonic clock that is compatible with std::chrono, having nanosecond resolution.

    .. uml::

        component "ara-core" as comp
        interface "SteadyClock" as ifc
        comp -right- ifc

    **Detailed Design**: :cpp:class:`ara::core::SteadyClock`

.. sw_comp:: Byte data type
    :id: SC_ARA_CORE_Byte
    :status: accepted

    | A non-integral binary type.

    .. uml::

        component "ara-core" as comp
        interface "Byte" as ifc
        comp -right- ifc

    **Detailed Design**:
        :cpp:class:`ara::core::internal::Byte`,
        :cpp:type:`ara::core::Byte`

.. sw_comp:: Utility helper functions
    :id: SC_ARA_CORE_Utility
    :status: accepted

    | Utility and helper functions across classes.

    .. uml::

        component "ara-core" as comp
        interface "Utilities" as ifc
        comp -right- ifc

*****************
Sequence Diagrams
*****************
