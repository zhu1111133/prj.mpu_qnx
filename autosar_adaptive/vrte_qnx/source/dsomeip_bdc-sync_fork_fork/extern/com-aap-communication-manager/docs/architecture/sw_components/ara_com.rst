#######
ara_com
#######


.. sw_comp:: ara_com
   :id: SC_COM_ARA_COM
   :status: accepted

   The ara_com component is the user-facing API of COM. It contains class interfaces for event, method and field handling.
   Implementation-wise, the classes are template interface classes, which provide an implementation of the API.

   Due to the fact that the AUTOSAR standard requires **classes** as APIs (and not references or pointers), it is necessary to wrap the interfaces and their implementations in wrapper classes using the pimpl idiom.

   They are not instantiated directly by end users.
   Instances are created as parts of :need:`SC_COM_GEN_SERVICE_IF`.

   Detailed Design: :doc:`../../detailed_design/ara_com/detailed_design`.

****************
Design Decisions
****************

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_ARA_COM" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_ARA_COM" in tests
   :style: table
   :columns: id;status
