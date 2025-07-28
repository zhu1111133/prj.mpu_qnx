.. _xaap_exclt:

##########################
 xAAP Execution Client 
##########################

.. sw_comp::   Execution Client
    :id: SC_EXM_EXCLT
    :status: accepted

Implements the xAAP extensions to the AUTOSAR Execution Client public API.

This component refers to the global implementation in the bosch::vrte::exm::ExecutionClientExtImpl class, 
so that the customer doesn’t see the implementation in Execution Client Component (pseudo-PIMPL design pattern).

.. uml:: diagrams/sw_comp_exclt_client.puml

**Provided Interface:**
    * :cpp:class:`bosch::vrte::exm::IExecutionClientExt`

**Detailed Design**: 
    * :cpp:class:`bosch::vrte::exm::ExecutionClientExt`
    * :cpp:class:`bosch::vrte::exm::ExecutionClientExtImpl`

***************************
Design Decisions
***************************
.. des_dec:: Execution Client
   :id: DD_EXM_EXCLT
   :status: accepted
   :relates_to: SC_EXM_EXCLT

.. des_dec:: Execution Client IPC mechanism
    :id: DD_EXM_EXCLT_IPC
    :status: accepted
    :relates_to: SC_EXM_EXCLT

    - The current accepted IPC mechanism within the xAAP scope is the pIPC.
    - Therefore the communication between EXM and EXCLT shall be done using the pIPC mechanism.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_EXCLT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_EXCLT" in tests
    :style: table
    :columns: id;status
   