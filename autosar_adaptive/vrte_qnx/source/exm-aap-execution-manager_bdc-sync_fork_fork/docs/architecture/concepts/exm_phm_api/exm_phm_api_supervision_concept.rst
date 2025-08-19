.. _`process_state_client_concept`:

###################################################################
Process State Client API as support for Process Supervision by PHM
###################################################################

**********
Background
**********

Based on AUTOSAR 21-11:
- *Execution Management (EXM) might provide supporting process information to Platform Health Management (PHM). The exact form of the information is platform dependent and therefore not standardized by AUTOSAR. However it is expected to include information about process startup/termination and/or Function Group State change.*
- *Moreover in safety related systems the system designer has to use Non-reporting Process functionality with care. Such processes will probably not provide safety critical functionality and will not be monitored by PHM but still they might influence other safety related processes and therefore can introduce a safety risk.*

The current concept shall define the EXM-PHM API, needed by PHM for Function Group state specific Supervision of Processes (which contains one or multiple Supervised Entities). Only AUTOSAR conform Reporting Processes are relevant for this API.

At the time of this documentation (07.2022) this API is been defined between the xAAP EXM and PHM teams. AUTOSAR discussions are being followed as well in order to keep the development as close as possible to the current AUTOSAR ideas and trend.

A detailed documentation about the PHM Mode Dependency concept can be read here_

.. _here: https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Safety/phm-recovery-lib/docs/concept/mode-dependency/mode-dependency.html#mode-dependency

.. note:: The link to PHM documentation is as for now pointing to the development main branch.

************
Requirements
************

Functional Requirements
=======================

.. needtable::
    :filter: type == "sw_req" and "processstateclient" in tags
    :style: table
    :columns: id;content


Non-Functional Requirements
===========================
- API concurrent users is 1: phm daemon retrieving the data being offered EXM.
- The time between receiving the kRunning from a Reporting Process and the forwarding of the notification to PHM shall not exceed 1 PHM-daemon cycle (jitter).
- The time between sending the SIGTERM to a Reporting Process and the forwarding of the notification to PHM shall not exceed 1 PHM-daemon cycle (jitter).
- The time between the terminated Reporting-Self-Terminated Process and the forwarding of the notification to PHM shall not exceed 1 PHM-daemon cycle (jitter).
- Each notification to PHM from EXM is safety relevant and therefore no notification shall get lost.
- :need:`SWS_EM_EXT_239951` defines the maximum number of processes to be supported (MAX_PROCESS).
- A maximum of 2*(MAX_PROCESS+2+2+2) process-notifications shall be stored and kept until the PHM daemon can retrieve/consume them.
- The most critical part (memory storage) is at startup or after an update session, since besides the notifications of start/termination of Processes the list of IDs shall be informed.
- The average size of each start-stop-process-notification shall match the size of the :cpp:struct:`xaap::exm::psc::PosixProcess`.
- The maximum size of the IDs-list-notification shall consider the maximum number of configured process-IDs and the maximum number of configured FunctionGroupState-IDs.
- Maximum number of FunctionGroups is 40 (MAX_FUNC_GROUP), and maximum FunctionGroupStates per FunctionGroup is 20 (MAX_FUNC_GROUP_STATE).
- The socket has a maximum payload limit of 48 bytes and a max queue size of MAX_PROCESS.

.. note::
    Please note that these maximum values MAX_PROCESS, MAX_FUNC_GROUP, MAX_FUNC_GROUP_STATE are the absolute maximum values
    that the exm daemon shall support. This does not mean, that these values have to be hard-coded and used in all projects.

    If a specific project configures e.g. 25 processes and 10 FunctionGroupStates the memory sizes shall be calculated for
    those maximum values by the EXM daemon at startup, when the EXM daemon prepares the shared memories via the pipc library.

    Only in the scope of an update session, a re-calculation and recreation of the shared memories could be needed, based on the new
    maximum number of configured processes and FunctionGroupStates. This last part is still under research and discussions with the
    Safety experts in the scope of avoidance of memory allocation during runtime (status from 26.10.2023).

********************
Overall Architecture
********************

Logical view
============

.. note:: Goal: The purpose of the new EXM-PHM API is to pass to the PHM the information about the *Process State* (started, running, terminating, etc.) of an AUTOSAR Adaptive Application. This information is known by the EXM.

In order to achieve the above goal, the following considerations and technical background has to be known.

- After EXM loads the EXM configuration (flatbuffers file(s)), EXM assigns unique IDs to each found FunctionGroupState and Process.
- During the EXM lifecycle those IDs are never changed and are used for any internal business logic in EXM.
- Whenever EXM spawns a Process (considering only AUTOSAR Adaptive Applications), the Process will inform its "running" state to EXM.
    -  **EXM knows that a Process will be spawned. So that it can inform to PHM about the INITIALIZING process state**
    -  **EXM knowns that the Process is now running and that the Alive Supervision by PHM could be started.**
- Whenever EXM needs to terminate a Process, EXM will send SIGTERM to it.
    - Weather the Process starts a graceful termination or not, the *Process State* is seen by the EXM as "terminating".
    -  **EXM knowns that the Process will stop and that the Supervisions by PHM could be stopped.**

    .. note:: This is because after the SIGTERM is sent, either the Process terminates itself or the Process will be killed by EXM after the shutdown timeout is reached.

- Since the EXM works only with the internally assigned IDs, in order to speed up the notification to PHM, it is important that PHM knowns also those IDs and their mapped ShortNames in advance.

    .. note:: The notifications can be done at ID level and not based on Strings.

    -  **Therefore EXM has to inform PHM about the EXM internal IDs to ShortNames mapping (FunctionGroupState and Process) in advance.**

.. uml:: ../../diagrams/component_diagrams/exm_phm_api/logical_view.puml

Messaging/API view
==================
- The communication between any AUTOSAR Adaptive Application (AAAP) and the EXM, where AAAP is spawned by the EXM is done via the *AUTOSAR ExecutionClient* API.
- The ExecutionClient API is implemented as Inter-Process-Communication (IPC).
    - For more information please refer to the *Inter process communication inside Execution Manager* from the EXM *User Documentation*.
- The communication between the EXM and PHM is done via the new *ProcessStateClient API*, which also uses an IPC mechanism. This API is it not standardized by AUTOSAR.

.. uml:: ../../diagrams/component_diagrams/exm_phm_api/messaging_view.puml

EXM Software Components interaction
***********************************
- The API is mainly implemented within the Software components "Process State Client" ( :need:`SC_EXM_PSC`) and "Process State Notifier" ( :need:`SC_EXM_PSN`).
    - the :need:`SC_EXM_PSN` is the main implementation at EXM side responsible to trace all process state changes as well as to collect the ProcessDataBase.
    - the :need:`SC_EXM_PSC` contains the API needed by PHM to know how to parse/read the data stored by :need:`SC_EXM_PSN`
- Via the following Software components, the different IDs are retrieve:
    - posix Process State ID: defined in Software Component "Application Launcher" ( :need:`SC_EXM_APL`)
        - example: RUNNING, TERMINATING, etc.
    - Modelled Process ID: defined in Software Component "Utils" ( :need:`SC_EXM_UTILS`)
    - FunctionGroupState ID: defined in Software Component "Utils" ( :need:`SC_EXM_UTILS`)

.. uml:: ../../diagrams/component_diagrams/exm_phm_api/component_view.puml

EXM-PHM sharing concept
***********************
- The general concept for sharing information between EXM and PHM is via pIPC.
    - EXM stores/writes the information into shared memory.
    - PHM retrieves/reads the information from the shared memory.

.. note::
    - PHM uses the EXM ProcessStateClient API in order to retrieve the information.
    - EXM has to implement the methods from the API, since EXM knowns exactly how the data was stored in shared memory.

.. uml:: ../../diagrams/component_diagrams/exm_phm_api/ipc_general_approach.puml

The sharing of the data is done via pIPC mechanism. This means, that :need:`SC_EXM_PSN` in combination with :need:`SC_EXM_PSC` shall work well
synchronized, in order to write and read data in the shared memory in such a way that the data does not get lost, following a FIFO strategy, and
detecting overflows if occur.

EXM preparation and sharing of ProcessDataBase
----------------------------------------------
- At Adaptive machine startup, the EXM parses the project configuration and assigns internal IDs for elements like Modelled Processes and FunctionGroupStates.
- In order that these elements are identifiable by PHM, EXM and PHM have to have a common way of identify uniquely each AUTOSAR element.
    - this is done using the AUTOSAR Path. Which is the concatenation of short-names from the root ARPackage until the element.
- EXM prepares then the mappings for Modelled Processes and FunctionGroupStates with their IDs.
- Those mappings are shared via pIPC mechanism to the PHM. Write APIs via :cpp:class:`exm::pdbp::IProcessDataBaseProvider`.
- PHM uses the :cpp:class:`exm::psc::IProcessDataBaseClient` API for reading.

.. uml:: ../../diagrams/activity_diagrams/exm_phm_api/process_database_sharing.puml

EXM preparing the posix process structure
-----------------------------------------
- the creation of the PosixProcess probably shall follow the next diagram,
    - where the structure is populated step by step by several Software Components.
        - some SW Components know about the functionGroupState and ProcessId current request
        - others know about the process state changes
        - finally the :cpp:class:`exm::psc::IProcessStateClient` knows if the PosixProcess was already read by PHM or not.

.. uml:: ../../diagrams/component_diagrams/exm_phm_api/posixProcess_handling.puml


EXM sharing posix process state
-------------------------------
- EXM traces continuously the lifecycle of the Modelled Processes from the current project configuration.
- Whenever the Modelled Process is spawned, a posix process starts existing.
- Some of the Process-State changes from the posix process have to be monitored by PHM.
- Therefore EXM stores a "notification" to PHM for each posix process state change.
- PHM reads via the :cpp:class:`exm::psc::IProcessStateClient` API the stored posix process information.
- PHM reads the changed PosixProcesses within a polling routine. See more :need:`DD_EXM_MAX_POSIXPROCESS_TO_BE_READ`.

.. uml:: ../../diagrams/activity_diagrams/exm_phm_api/posix_process_sharing.puml

** Diagram showing ProcessState changes and their needed notifications **

.. uml:: ../../diagrams/sequence-diagrams/process_lifecycle/process_state.puml


EXM handling overflow flag
--------------------------
- It may happen, that EXM writes more posix-process-changes as PHM can read them.
- If this situation escalates, at some point, there would not be enough shared memory, and an overflow would happen.
    - Means:
        - posix-process-changes cannot be stored by EXM any more, or
        - following a FIFO approach, the oldest not yet read posix-process-change is removed in order to make place to the latest changes.
    - In both scenarios, the removed or not stored posix-process-changes are completely lost.
- PHM can verify always if an overflow occurred and if so, PHM will need to take actions on that.
    - those actions are out of scope of this API.
- The :cpp:class:`exm::psc::IProcessStateNotifier` set the overflow flag; and the  :cpp:class:`exm::psc::IProcessStateClient` resets it.


ProcessStateClient API detailed design
======================================

.. toctree::
    :maxdepth: 1

    ../../../../deliverables/src/process_state_client/docs/detailed-design.rst
    ../../../../deliverables/src/process_state_notifier/docs/detailed-design.rst


Outcome package information
===========================
- The creation of this new API will result into a new binary and build package.