.. _process_state_client:

##########################
Process State Client
##########################

.. sw_comp::  Process State Client
   :id:  SC_EXM_PSC
   :status: accepted

This Software Component handles the Client-Server Communication over pIPC between Execution Manager and Platform Health Management.
It provides APIs used by PHM, which acts as a client, in order to read/retrieve the data shared by EXM in the scope Supervision of Processes.

The data to read contains

- IDs assigned by EXM for FunctionGroupStates and Modelled Processes present in the current project configuration, as well as their AUTOSAR Paths.
- posix process notifiations whenever they change their process state.

The sharing of the data is done via pIPC mechanism. This means, that this software component in combination with :need:`SC_EXM_PSN` shall work well
synchronized, in order to write and read data in the shared memory in such a way that the data does not get lost, following a FIFO strategy, and
detecting overflows if occur.

**Concept**:
    * :ref:`Process State Client concept<process_state_client_concept>`

.. uml:: ./diagrams/sw_comp_psclient.puml

**Provided Interface:**
    * :cpp:class:`exm::psc::IProcessDataBaseClient`
    * :cpp:class:`exm::psc::IProcessStateClient`

**Detailed Design:**
    * :cpp:struct:`exm::psc::ProcessStateClient`
    * :cpp:struct:`exm::psc::ProcessDataBaseClient`

****************
Design Decisions
****************

.. des_dec:: ProccessDataBase Client
    :id: DD_EXM_PRODB_CLIENT
    :status: accepted
    :relates_to: SC_EXM_PSC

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

    - To avoid heap allocations after kRunning, exm-processstate-client-lib uses pre-allocated memory provided by ara::core::pmr::GlobalSafeMemoryPool aliased as PscMemoryPool.

.. des_dec:: Posix process state changes shared as client
    :id: DD_EXM_PROCCESS_STATE_CHANGE_CLIENT
    :status: accepted
    :relates_to: SC_EXM_PSC

    - Whenever the EXM traces a state changed of any of its child posix process, the process state change has to be stored with the relevant information to the PHM.
        - process ID, current process state (e.g. running, terminating, terminated, etc.), FunctionGroupState in which the posix process is active, etc.
    - This kind of information is stored as a struct, and shared to the PHM via an IPC mechanism and the API :cpp:class:`exm::psc::IProcessStateClient`.

.. des_dec:: ProcessStateClient IPC mechanism
    :id: DD_EXM_PROCCESS_STATE_CLIENT_IPC
    :status: accepted
    :relates_to: SC_EXM_PSC

    - The current accepted IPC mechanism within the XAAP scope is the pIPC.
    - Therefore the communication between EXM and PHM shall be done using the pIPC mechanism.

.. des_dec:: Avoid dynamic storage
    :id: DD_EXM_AVOID_DYNAMIC_STORAGE_POSIX_STATE_CHANGE
    :status: accepted
    :relates_to: SC_EXM_PSC

    - avoid danymic storage like using containers during PHM retrieving the posix process state changes.

.. des_dec:: Maximum PosixProcess to be read by PHM
    :id: DD_EXM_MAX_POSIXPROCESS_TO_BE_READ
    :status: accepted
    :relates_to: SC_EXM_PSC

    - PHM retrieves the changes from posix processes stored by EXM in a cyclic manner (PHM polls routine).
    - Whenever PHM starts the polling and executes the first call for reading the stored posix processes,
        - EXM stores the number of all changed PosixProcess, which were stored at that moment in time in shared memory, and that PHM has not read yet.
    - This assures, that:
        - EXM knows the maximum number of PosixProcesses, that PHM will read during this polling.
        - Even if more PosixProcesses are stored by EXM during "reading", they are not relevant for the current "reading" phase.
            - They will be read by the next polling call from PHM.
        - EXM can work with flags, so that it knows exactly which PosixProcess were read by PHM and which not yet.
        - During the PHM polling call it may happen, that PHM decides to stop parsing the PosixProcesses, even if there are more to be parsed.
            - In this case, the not yet parsed PosixProcesses remain unread until the next polling call.

    see also:

        .. uml:: ../../../../docs/architecture/diagrams/activity_diagrams/exm_phm_api/posix_process_sharing.puml

.. des_dec:: Avoid enum classes in API with PHM
    :id: DD_EXM_AVOID_ENUM_CLASS_IN_API
    :status: accepted
    :relates_to: SC_EXM_PSC

    - The read activity from PHM shall be as simple as possible.
    - This means:
        - no advantage is brought by passing the `exm::AppInstId` enum class to PHM.
            - Instead a int16_t is casted. So that negative values are invalid, positive values are the Modelled Process IDs.
        - same happens to the ID from FunctionGroupStates.
            - Instead of using the enum class `exm::FuncGroupStateId` an int16_t is used.
    - Exception:
        - using the same enum class as EXM for defining the Process States is helpfull for PHM as well.
            - Therefore the enum class `exm::ApplicationInstance::State` is used.

**********************
Satisfies Requirements
**********************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_PSC" in satisfied_by
    :style: table
    :columns: id;content

*********
Tested by
*********
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_PSC" in tests
    :style: table
    :columns: id;status


