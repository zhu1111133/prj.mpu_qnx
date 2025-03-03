#################
Known Limitations
#################

*************
Known Defects
*************

basic_string header from LLVM in QNX SDP 7.1 throws error
=========================================================

.. list-table::
   :widths: 5 20

   * - ID
     - 1131
   * - Status
     - Active
   * - Intended Function
     - The basic_string constructor accepting ``(size, CharT)`` can accept an Allocator object as parameter
   * - Error Description
     - A custom Allocator object cannot be injected into the affected constructor
   * - Affected Configurations
     - All
   * - Impact on System
     - String class object created using this constructor will default to ``std::allocator<CharT>``
   * - Workaround
     - Constructor can still be used, without passing a custom Allocator object as argument
   * - Fix planned for
     - An official fix from Blackberry is awaited in the form of a new SDP version available to all consumers

.. _known_lims_result:

Result Type
===========

.. list-table::
   :widths: 5 20

   * - ID
     - 63508
   * - Status
     - Active
   * - Intended Function
     - Copy/Move assignment of a ``Result<T>`` object containing a *non-default-constructible* **AND** *non-trivially-destructible*
       ``T`` type into another ``Result<T>`` instance must work without any errors
   * - Error Description
     - When a *non-default-constructible* **AND** *non-trivially-destructible* ``T`` is not value-initialized in ``Result<T>``
       i.e the Result instance is uninitialized, copy (or) move assigning it to another instance can cause either a segmentation
       fault (SIGSEGV) or program abort (SIGABRT)
   * - Affected Configurations
     - All
   * - Impact on System
     - Process termination by the OS due to the raising of ``SIGSEGV`` or ``SIGABRT``
   * - Workaround
     - **Please ensure** that any default constructed ``Result<T>`` instance holds a ``T`` that is either
       default-initialized or contains a valid value, before copy/move assignment
   * - Fix planned for
     - PI2024-V (backward-incompatible change)

.. hint::
   - The issue has been fixed for any type ``T`` that satisfies ``std::is_default_constructible<T>`` and/or ``std::is_trivially_destructible<T>`` type-traits
     as part of AZB #66575, but affects ``Result<T>`` objects created with ``T`` being *non-default-constructible* **AND** *non-trivially-destructible*.

   - The default constructor of ``Result<T>`` will be deprecated in future - please refrain from using it! It is highly
     recommended to construct the Result instance using one of the converting-constructors, or via the ``FromValue()`` /
     ``FromError()`` methods.

.. code-block:: cpp
   :name: result-known-lims
   :linenos:

      // If T is default-constructible and Result is default-constructed
      Result<T> res{T{}}

      // If T is NOT default-constructible and Result is default-constructed
      Result<T> res;  // Bug
      Result<T> res{T{args}}  // Correct


.. _known_lims_instspec:

InstanceSpecifier Type
======================

.. list-table::
   :widths: 5 20

   * - ID
     - 69584
   * - Status
     - Active
   * - Intended Function
     - The ``InstanceSpecifier`` type must be compliant with :need:`SWS_CORE_08021`
   * - Error Description
     - An ``InstanceSpecifier`` object, via a copy of the string used to create it, now owns its memory due to the
       ``ara::core::String`` type being its underlying data-member.
   * - Affected Configurations
     - All
   * - Impact on System
     - The provided type is non AUTOSAR-compliant and can cause unexpected heap allocations when used in safety-relevant
       contexts, leading to FFI violations.
   * - Workaround
     - Use :cpp:class:`ara::core::autosar::InstanceSpecifier` instead of :cpp:class:`ara::core::noncompliant::InstanceSpecifier`
   * - Fix planned for
     - Both types are now supported for backwards compatibility, the likely timeframe for deprecation of the non-compliant
       type is currently under discussion. 

Future Type
===========

.. list-table::
   :widths: 5 20

   * - ID
     - 63524
   * - Status
     - Active
   * - Intended Function
     - The enumeration values of ``ara::core::future_status`` must be compliant with :need:`SWS_CORE_00361`
   * - Error Description
     - The enum values of ``ara::core::future_status`` are defined using the Google C++ StyleGuide convention instead of the ARA specification
   * - Affected Configurations
     - All
   * - Impact on System
     - No functional impact at runtime, but xAAP stack is incompatible with other vendor platforms due to this deviation
   * - Workaround
     - Re-compile the components from other stack vendors with the xAAP core-types module to ensure binary compatibility
   * - Fix planned for
     - PI2024-V (backward-incompatible change)

.. list-table::
   :widths: 5 20

   * - ID
     - 73378
   * - Status
     - Closed
   * - Intended Function
     - It must be possible to call all methods of a Future object when ``future.h`` is included
   * - Error Description
     - When trying to attach a continuation to a Future object without including ``promise.h``, the program fails to compile 
   * - Affected Configurations
     - All
   * - Impact on System
     - No functional impact at runtime, but may lead to confusing compiler errors
   * - Workaround
     - Whenever working with Future types, include both ``future.h`` and ``promise.h``
   * - Fix planned for
     - Unplanned at the moment, will be incorporated with the next AUTOSAR Adaptive version update

StringView Type
===============

.. list-table::
   :widths: 5 20

   * - ID
     - 72229
   * - Status
     - Active
   * - Intended Function
     - The ``ara::core::StringView`` type must be compliant with :need:`SWS_CORE_02001`
   * - Error Description
     - The ``rfind`` and ``find_first_not_of`` functions return wrong results if the first argument is an empty string
   * - Affected Configurations
     - All
   * - Impact on System
     - The behavior of this type is not identical to that of ``std::string_view`` and can cause unexpected results
   * - Workaround
     - Make sure that no empty strings are passed as the first argument to the functions mentioned above
   * - Fix planned for
     - PI2024-V (backward-incompatible change)

Variant Type
============

.. list-table::
   :widths: 5 2

   * - ID
     - 72319
   * - Status
     - new
   * - Intended Functionality
     - The ``ara::core::Variant`` type must behave identical to ``std::variant``
   * - Error Description
     - ``ara::core::Variant``does **not** behave identical to ``std::variant`` (see `Detailed Error Description`_ below)
   * - Affected Configurations
     - All
   * - Impact on System
     - The behavior of the ``ara::core::Variant`` type is not identical to that of ``std::variant`` and can cause unexpected results
   * - Workaround
     - Use ``std::variant`` instead, where possible
   * - Fix planned for
     - PI2024-V (backward-incompatible change)


Detailed Error Description
--------------------------

- The ``ara::core::Variant<T_i>`` default constructor does not value-initialize ``T_0`` and participates in overload
  resolution even if ``T_0`` is not default constructible.
- All ``ara::core::Variant<T_i>`` constructors ignore the type-traits of ``T_i``
- All ``ara::core::Variant<T_i>`` assignment operators ignore the type-traits of ``T_i``
- Errors thrown by ``T_i`` are not propagated to the user correctly by the:

    * move constructor 
    * copy constructor
    * explicit converting constructor with specified alternative
    * explicit converting constructor with alternative specified by index
    * move assignment operator
    * copy assignment operator
    * converting assignment operator

  leading to an unexpected program termination.
- The ``ara::core::Variant<T_i>`` destructor ignores the type-traits of ``T_i``
- Missing helper classes:

    * ``ara::core::Monostate`` (``std::monostate``)
    * ``ara::core::VariantSize`` (``std::variant_size``)
    * ``ara::core::VariantAlternative`` (``std::variant_alternative``)
    * ``std::hash<ara::core::Variant>``

- Index-based and type-based value accessor ``ara::core::get(ara::core::Variant)`` is missing. **Note:** The core-types
  version aborts instead of throwing an exception
- Index-based non-throwing accessor ``ara::core::get_if(ara::core::Variant)`` is missing due to the not implemented
  helper class ``ara::core::VariantAlternative``
- Type-based non-throwing value accessor ``ara::core::get_if(ara::core::Variant)`` does not return ``std::add_pointer_t<T>``
  and ``std::add_pointer_t<const T>`` respectively
- ``ara::core::visit`` (``std::visit``) is missing
- ``ara::core::Variant<Types...>::swap`` is unconditionally noexcept, which may lead to an unexpected program termination
  in case an exception is thrown. **Note:** the ``noexcept`` specification is:
  ``noexcept(((std::is_nothrow_move_constructible_v<Types> && std::is_nothrow_swappable_v<Types>) && ...))``
- ``ara::core::Variant<Types...>::emplace`` functions return ``void`` instead of a reference to the new contained value
- ``ara::core::Variant<Types...>::emplace`` are wrongly defined to be noexcept
- Missing operator overloads for ``==``, ``!=``, ``<``, ``<=``, ``>`` and ``>=``


**************************
Incomplete Functionalities
**************************

ScaleLinearAndTexttable Type
============================

.. list-table::
   :widths: 5 20

   * - ID
     - 45537
   * - Status
     - Known
   * - Detailed Description
     - ScaleLinearAndTexttable is a "named-enum" type that can hold the values of an enumerator and also the values of the
       underlying type of the enumerator with which it was defined.
   * - Problem Context
     - The type is not implemented
   * - Impact
     - Currently no impact
   * - Workaround
     - None
   * - Fix planned for
     - Not planned, since type has been deprecated in the newer R23-11 AdaptivePlatformCore specification
