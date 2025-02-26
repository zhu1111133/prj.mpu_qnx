BT_TLV_Struct
*************

Introduction
============

This software binary test is a dynamic black box test that will perform tests around TLV functionality.

Test Concept
============

The usual approach for testing within the COM BTs is to provide two applications running on two Qemu instances.
To cover all aspects of the TLV functionality, two types of approaches are used:

- **Scapy-based approach**: between Scapy and one Adaptive AUTOSAR app
  This ensures that the TLV implementation is compliant with the Adaptive AUTOSAR standard.

- **End-to-End (E2E) communication approach**: between two Adaptive AUTOSAR apps
  This verifies that backwards-compatible changes to communication interfaces (e.g., adding new members to a
  TLV-enabled struct) do not break communication.

Scapy-Based Tests
-----------------

One application is an Adaptive AUTOSAR application using the VRTE COM stack. The other one is written using
Scapy and runs without the COM stack.

.. uml:: diagrams/BT_SerializerTlv_Scapy_app_concept.plantuml

Depending on whether serialization or deserialization is being tested, either the C++ app or the Scapy app
contains the test logic. The other app is controlled by the app containing the test logic.

End-to-End (E2E) Tests
----------------------

Two applications are utilizing the Adaptive AUTOSAR framework with the VRTE COM stack.

.. uml:: diagrams/BT_SerializerTlv_E2E_apps_concept.plantuml

One application uses an initial version of a service interface, and the other one uses a modified version of
that interface. This verifies that a TLV-enhanced struct is handled correctly, even if compatible changes have
been made to the interface. For example, optional structure members could be added in a TLV-enabled struct or
members could be reordered.

A list of compatible interface changes is provided in :need:`PRS_SOMEIP_00938__COM`. Some of these changes can
be used as test conditions for TLV.

Test Design
===========

The design includes the inputs, outputs, and expected outcomes for each test scenario.

Test Conditions
---------------

The following aspects (i.e., *test conditions*) should be considered in the tests.

Structure of Serialized Data
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* Structure with no optional members
* Structure with some optional members
* Structure with all optional members
* All struct members of the same hierarchical level have an ID (Good case)
* Only some struct members of the same hierarchical level have an ID (Bad case)
* A struct member has the same ID as another member on the same hierarchical level (Bad case)
* A struct member has the same ID as another member on a different hierarchical level (Good case)
* Malformed message (e.g., top-level structs end with a tag)
* Structure with base data types as members
* Structure with complex data types (array, string, variant, struct) as members
* Nesting of TLV-enabled and standard structs, e.g.:
   * A non-TLV (standard) struct with a member of type TLV struct
   * A TLV struct with a member of type non-TLV (standard) struct

.. note::
   The following conditions are taken from the SOME/IP Protocol Specification, :need:`PRS_SOMEIP_00938__COM`.

Compatible Payload Format Changes - General
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* Add a struct member **not** to the end of the struct
   * Non-optional, provide side
   * Optional, provide side
   * Optional, require side
* Add a struct member to the end of the top-level struct
   * Non-optional, provide side
   * Optional, provide side
   * Optional, require side
* Add a struct member to the end of a sub-struct
   * Non-optional, provide side
   * Optional, provide side
   * Optional, require side
* Remove a struct member **not** from the end of the struct
   * Non-optional, require side
   * Optional, provide side
   * Optional, require side
* Remove a struct member from the end of the top-level struct
   * Non-optional, require side
   * Optional, provide side
   * Optional, require side
* Remove a struct member from the end of a sub-struct
   * Non-optional, require side
   * Optional, provide side
   * Optional, require side
* Reorder struct members
   * Non-optional, provide side
   * Non-optional, require side
   * Optional, provide side
   * Optional, require side

Compatible Payload Format Changes - Variants and Enums
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. note::
   The SOME/IP Protocol Specification uses the term *union*, which means the same as *variant*.

* Add a new union member with previously unused type selector (**Require** side only)
* Remove a union member with the highest type selector (**Provide** side only)
* Add new enumeration values (**Require** side only)
* Remove enumeration values (**Provide** side only)

Compatible Payload Format Changes - Length Fields
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* Decrease maximum length of variable size string (**Provide** side only)
* Increase maximum length of variable size string (**Require** side only)
* Change maximum length of variable size array

Compatible Payload Format Changes - Method Specific
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* Add an argument **not** to the end of the argument list of a method request
* Remove an argument **not** from the end of the argument list of a method response
* Add an argument to the end of the argument list of a method request
* Remove an argument from the end of the argument list of a method response
* Remove an argument **not** from the end of the argument list of a method request
* Add an argument **not** to the end of the argument list of a method response
* Remove an argument from the end of the argument list of a method request
* Add an argument to the end of the argument list of a method response
* Reorder arguments of methods
* Add return codes of a method (**Require** side only)
* Remove return codes of a method (**Provide** side only)

.. note::

   Other changes that are independent from TLV and therefore not covered here:

   * Change the name of a service interface, method, or event
   * Add an event to an event group (**Provide** side only)
   * Remove an event from an event group (**Require** side only)
   * Add a setter or getter to a field (**Provide** side only)
   * Remove a notifier from a field (**Provide** side only)
   * Remove a setter or getter from a field (**Require** side only)
   * Add a notifier to a field (**Require** side only)
   * Extend the service interface with a new method, event, or field (**Provide** side only)
   * Remove a method, event, or field from a service interface (**Require** side only)

Configuration Variants
^^^^^^^^^^^^^^^^^^^^^^

* ``isDynamicLengthFieldSize not configured``
* ``isDynamicLengthFieldSize = true``
* ``isDynamicLengthFieldSize = false``
* ``sizeOf***LengthField not configured``
* ``sizeOf***LengthField = 0``
* ``sizeOf***LengthField = 1``
* ``sizeOf***LengthField = 2``
* ``sizeOf***LengthField = 4``
* Byte order little endian
* Byte order big endian
* Byte order opaque

Scapy-Based Tests
-----------------

Testcases
^^^^^^^^^

.. doxygenpage:: BT_TLV_Struct
   :project: VRTE

Test Results
============

.. test-file:: BT_TLV_Struct gtest Report
    :file: _test_reports/_bt_reports/BT_TLV_Struct_[BT_TLV_Struct_gtest]_report.xml
    :id: BT_TLV_Struct_gtest_RESULT
    :auto_suites:
    :auto_cases:

.. test-file:: BT_TLV_Struct FS1 Scapy Report
    :file: _test_reports/_bt_reports/BT_TLV_Struct_FS1_scapy_report.xml
    :id: BT_TLV_Struct_FS1_scapy_RESULT
    :auto_suites:
    :auto_cases:

.. test-file:: BT_TLV_Struct FS2 Scapy Report
    :file: _test_reports/_bt_reports/BT_TLV_Struct_FS2_scapy_report.xml
    :id: BT_TLV_Struct_FS2_scapy_RESULT
    :auto_suites:
    :auto_cases:
