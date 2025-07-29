##########################
Process State Notifier
##########################

.. sw_comp::  Process State Notifier
   :id:  SC_EXM_PSN
   :status: accepted

.. uml:: ./diagrams/ClassDiagram-process_state_notifier.puml   

This Software component is responsible for preparing all relevant information needed by PHM in the scope for Alive supervision.
Mappings between Modelled Processes and FunctionGroupStates with each AUTOSAR Paths shall be prepared.
Notifications after each Process-State change from posix processes shall be prepared.
The data is shared via pIPC mechanim to PHM, where PHM uses the :need:`SC_EXM_PSC` APIs for reading it.

For detailed information about this API please refere to: 

**Concept**: `Process State Client concept <../../../../docs/architecture/concepts/exm_phm_api/exm_phm_api_concept.html>`_

**Detailed Design**: :cpp:class:`exm::psn::IProcessStateNotifier` :cpp:class:`exm::pdbp::IProcessDataBaseProvider`

****************
Design Decisions
****************

.. des_dec:: ProccessDataBase Notifier
    :id: DD_EXM_PRODB_NOTIFIER
    :status: draft
    :relates_to: SC_EXM_PSN

    - The Execution Management (EXM) assigns internal IDs to the Modelled Processes and FunctionGroupStates found while parsing the project configuration.
    - Platform Health Management (PHM) needs to trace changes in posix process states. This information is known by the EXM.
    - In order that PHM can also work with the same IDs as EXM, EXM needs to share the IDs mapped to the AUTOSAR elements to PHM.
    - The only common information for both EXM and PHM is the AUTOSAR ARXML modells, where each Modelled Process and each FunctionGroupState has a unique AUTOSAR Path
        - the AUTOSAR Path is the concatenation of all short-names from the root ARPackage until the Modelled Process or FunctionGroupState short-name.
    - Therefore a database is created by EXM and shared via IPC to PHM, containing 
        - the AUTOSAR Path of each Modelled Process mapped to its internal ID, 
        - as well as each FunctionGroupState mapped to its internal ID. 
    - This ProccessDataBase is created by :cpp:class:`exm::pdbp::IProcessDataBaseProvider` and shared to PHM via :cpp:class:`exm::psc::IProcessDataBaseClient`
        - at machine startup and during an update session right after EXM parsed and gathered the project configuration.
    - As for the first implementation, no notification-mechanism to PHM will be present. 
        - After the PHM daemon is started (or update session is ongoing), it assumes, that the ProccessDataBase is ready to be parsed.


.. des_dec:: Posix process state changes shared as notifier
    :id: DD_EXM_PROCCESS_STATE_CHANGE_NOTIFIER
    :status: draft
    :relates_to: SC_EXM_PSN

    - Whenever the EXM traces a state changed of any of its child posix process, the process state change has to be stored with the relevant information to the PHM.
        - process ID, current process state (e.g. running, terminating, terminated, etc.), FunctionGroupState in which the posix process is active, etc.
    - This kind of information is stored as a struct, and shared to the PHM via an IPC mechanism and the :cpp:class:`exm::psn::IProcessStateNotifier`. 


.. des_dec:: ProcessStateNotifier IPC mechanism
    :id: DD_EXM_PROCCESS_STATE_NOTIFIER_IPC
    :status: draft
    :relates_to: SC_EXM_PSN

    - The current accepted IPC mechanism within the XAAP scope is the pIPC.
    - Therefore the communication between EXM and PHM shall be done using the pIPC mechanism.

.. des_dec:: Take shortest path possible
    :id: DD_EXM_SHORTEST_PATH
    :status: draft
    :relates_to: SC_EXM_PSN

    Since the alive supervision of processes done by PHM shall be at real time, the gathering of the process state change, 
    and storage into share memory must be done as fast as possible. 
    
    Therefore this Software component has to interact with those software components which handles the required information.

    A possible implementation is that each software component already fills up the :cpp:struct:`exm::psc::PosixProcess` 
    with the current information.

    example:

    .. uml:: ../../../../docs/architecture/diagrams/component_diagrams/exm_phm_api/posixProcess_handling.puml

See as well :need:`DD_EXM_AVOID_DYNAMIC_STORAGE_POSIX_STATE_CHANGE`

**********************
Satisfies Requirements
**********************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_PSN" in satisfied_by
    :style: table
    :columns: id;content

*********
Tested by
*********
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_PSN" in tests
    :style: table
    :columns: id;status

   