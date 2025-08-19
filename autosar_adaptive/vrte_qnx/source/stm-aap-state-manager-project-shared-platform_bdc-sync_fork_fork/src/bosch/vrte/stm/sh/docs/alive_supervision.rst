.. _alive_supervision_concept:

=================
Alive Supervision
=================

.. role:: cpp(code)
  :language: cpp

------------
Introduction
------------

The Alive-Supervision periodially checks if the STM is operable in the sense that all messages (external or internal) are properly forwarded and evaluated by the designated receiver and none of the STM concurrent execution contexts is stuck in a deadlock.

It's in the scope of the Alive-Supervision to check ...

    * if the STMs permanent subsystems (e.g. FGM, OSM, CM) are able to receive and evaluate messages
    * if the loaded IF (interface) plugins are able to receive and evaluate messages
    * if the loaded FSM (finite state machine) plugins are able to receive and evaluate messages (**not supported** - see below :ref:`note<note_1-reference-label>`)
    * if the STM can communicate with external function clusters via their public interface (**not supported** - see below :ref:`note<note_1-reference-label>`)
    * if any of the STMs concurrent execution contexts (threads) is stuck in a deadlock (**not supported** - see below :ref:`note<note_1-reference-label>`)

    ... while above kind of checks are able to detect **reactivity constraints** and **information flow constraints**

It's **NOT** in the scope of the Alive-Supervision to check ...

    * if the STM performs its operations logically correct - **behavioral constraints**
    * if the STM performs its operations in the correct order - **chronological constraints**
    * if the STM performs its operations within the expected duration - **timing constraints**

.. _note_1-reference-label:
.. note::
   Not supported supervisons.

   - **Communication with external FCs via their public interface**

     The public interfaces of the used FCs are very diverse. We first need to get an overview of all public interfaces to other FCs which the STM uses (which will take some time).
     Then we need to design a **generic** mechanism for all the different public interfaces to the other FCs via which the Alive-Supervision can determine if the communication with the FCs work as expected (which will again take some time).

   - **Event communication with loaded FSM plugins**

     The way the loaded FSM plugins get their STM events delivered is very diverse and in the responsibility of the respective STM subsystem (e.g. OSM, FSM, ..).
     Currently the FSM plugins have no direct connection to the EH which would allow them to react to the reception of an Alive-Token by replying with an Alive-Token-Response via the EH.
     Instead the STM subsystems forward the STM events to their loaded FSM plugin (the STM subsystem itself needs to check if the related FSM plugin is loaded) and the FSM plugin replies with FSM events via proprietary callbacks.
     The STM subsystem then passes the STM events from the FSM plugin back to the EH to forward them to the designated receiver.
     This diverse and proprietary implementation of STM event communication between a STM subsystem and its related FSM plugin makes it difficult to route the Alive-Token-Response back to the designated receiver (which is the Alive-Supervision).
     Therefore we skip the Alive-Supervision of FSM plugins for the moment.

   - **Detect deadlocks of concurrent execution contexts (threads)**

     Many of the STMs concurrent execution contexts (threads) are implemented on the basis of the STMs :cpp:`CEventLoop` class and can be supervised by the standard Alive-Supervision algorithm (see :ref:`Alive Supervision Algorithm<alive_supervision_algorithm-reference-label>`).

     But there are also many other threads which run in the context of the STM executable (rb-stm) which belong to code of libraries from other FCs (e.g. EXM, DIA, COM) (see :ref:`STM thread list<stm_thread_list-reference-label>`).

     The reactivity of those **foreign** threads can't be supervised by the Alive-Supervision as there is no common interface and the interaction with these threads is not standardized.

--------------------------
Core supervision mechanism
--------------------------

The core mechanism of the Alive-Supervision is based on the exchange of :ref:`Alive-Tokens<alive_token_exchange-reference-label>` with the supervised entities.

The Alive-Supervision applies to the **asynchronous Alive-Token distribution** as described in this :ref:`design decision<alive_toke_distribution_design_decision-reference-label>`.

The Alive-Supervision periodically checks the proper exchange of the Alive-Tokens with all supervised entities based on the rate of the :ref:`heartbeat-period<heartbeat-period-timer-reference-label>` timer.

-------------------------------
Alive Supervision configuration
-------------------------------

The Alive-Supervision consists of these configurable items.

.. _heartbeat-period-timer-reference-label:

.. list-table:: Configuration items
   :widths: auto
   :header-rows: 1

   * - Name
     - Used by function cluster
     - ARXML tag from the MachineManifest
     - Flatcfg node
     - Configmanager member variable
     - Unit of measurement
     - Default value
   * - alive-reference-cylce
     - STM, PHM
     - <ALIVE-REFERENCE-CYCLE>
     - AliveSupervision.aliveReferenceCycle
     - m_aliveReferenceCycle
     - milliseconds
     - 500
   * - expected-alive-indications
     - PHM
     - <EXPECTED-ALIVE-INDICATIONS>
     - 
     - 
     - 
     - 2
   * - failed-reference-cycle-tolerance
     - PHM
     - <FAILED-REFERENCE-CYCLES-TOLERANCE>
     - 
     - 
     - 
     - 2
   * - max-margin
     - PHM
     - <MAX-MARGIN>
     - 
     - 
     - 
     - 0
   * - min-margin
     - PHM
     - <MIN-MARGIN>
     - 
     - 
     - 
     - 1

With this configuration the STM ...

  - must report 1 or 2 "alive" checkpoints to the PHM each 500 ms (see :ref:`Heartbeat reporting<heartbeat_reporting-reference-label>`)
  - is allowed to miss to report an "alive" checkpoint over 2 cylces (up to 1499 ms) before the PHM detects a failure

The value of the configurable item **alive-reference-cylce** is used as the **heartbeat-period** by which the Alive-Supervision exchanges the Alive-Tokens with the supervised entities. (see :ref:`Alive Supervision Algorithm<alive_supervision_algorithm-reference-label>`)

-----------------------------------
STM event communication and threads
-----------------------------------

The STM is designed in such a way that all of its components communicate via STM events while most (but not all) of the components handle the events asynchronously by processing them in a separate thread context.

The EH operates as communication bridge between all other STM components while each component is derived from an event receiver class and registers at the EH (except the EH itself) to be able to participate in the event communication.

The STM distinguishes between two types of components which are the permanent **subsystems** and the loadable **plugins**.

Regarding the event communication the STM handles the permanent subsystems and loadable plugins differently. The following table shows the differences how subsystems and plugins are integrated into the event communication.

.. list-table:: Component types and event communication 
   :widths: auto
   :header-rows: 1

   * - Component type
     - EH registration method
     - EH de-registration method
     - Event receiver class
     - Event receiver callback
     - Thread based evaluation class
   * - **subsystem** (permanent)
     - registerClient()
     - <none>
     - CIEventAcceptor
     - acceptEvent()
     - CEventLoop (**optional**)
   * - **plugin** (loadable)
     - intRegisterAtEventHandler()
     - intRemoveClientAtEventHandler()
     - eh::CIExternalInterface
     - acceptEventFromEh()
     - CEventLoop (**optional**)

See the :ref:`class diagram<supervision_handler_class_diagram-reference-label>` of the Alive-Supervision which shows the relation between the subsystems/plugins and the EH.

As stated in the above table the usage of the thread based evaluation class :cpp:`CIEventLoop` is **optional** for a STM component (no matter if it's a subystem or a plugin). When an STM component doesn't run an event evaluation thread then all received events are evaluated **synchronously** which means they are processed in the context of the caller.

.. _alive_token_exchange-reference-label:

--------------------------------------------
Alive-Token exchange with the STM components
--------------------------------------------

The Alive-Supervision uses the :cpp:`CIEventAcceptor` interface (see :ref:`class diagram<supervision_handler_class_diagram-reference-label>`) of the EH to exchange the **Alive-Tokens** with all STM components which are registered at the EH and thereby supervise their reactivity.

Regarding the reply of the components with an **Alive-Token-Response** it depends on the implementation of the component at which depth of nesting the sending of the response is coded.

A component which **doesn't run** a thread based event evaluation in form of a :cpp:`CEventLoop` must send the **Alive-Token-Response** in the call chain of the :cpp:`acceptEvent()` respectivley the :cpp:`acceptEventFromEh()` method.

A component which **does run** a thread based event evaluation in form of a :cpp:`CEventLoop` must send the **Alive-Token-Response** in the call chain of the eventloop-callback (often called :cpp:`handleEvent()`) which is passed in the constructor of the CEventLoop.

------------------
Alive-Token events
------------------

The Alive-Tokens which are used by the Alive-Supervision to periodically check the communication flow and reactivity of the STM components are shown in the following table.

.. list-table:: Alive-Token events
   :widths: auto
   :header-rows: 1

   * - Purpose
     - Event supplier
     - Event sender
     - Event receiver
     - Event name
     - Event parameter
   * - **Alive token hand over**
     - Alive Supervision (SH)
     - Alive Supervision (SH)
     - Registered STM component (ALL)
     - EV_SH_ALIVE_TOKEN
     - 
   * - **Alive token hand back**
     - Alive Supervision (SH)
     - Registered STM component (ALL)
     - Alive Supervision (SH)
     - EV_SH_ALIVE_TOKEN_RESPONSE
     - <component_name>

------------------------------------------------------------
Inform the Alive-Supervision about the supervised components
------------------------------------------------------------

To bring the Alive-Supervision into the position to exchange Alive-Tokens with the STM components and thereby supervise their communication flow and reactivity the Alive-Supervision needs to know which STM components are registered at the EH and are reachable via STM events to supervise them.

The STM components which register at the EH can freely decide if they want to get supervised by the Alive-Supervision via the registration parameter **f_isSupervised**.

To have unique name for each component which can be used as parameter for the EV_SH_ALIVE_TOKEN_RESPONSE event the supervised STM components must pass the parameter **f_name** when they register at the EH.

The following table shows the parameters the :cpp:`CIEventHandler` interface offers to support the Alive-Supervision.

.. list-table:: Alive-Supervision specific parameters of the EH registration
   :widths: auto
   :header-rows: 1

   * - Method
     - Alive-Supervision specific parameter 1
     - Purpose
     - Alive-Supervision specific parameter 2
     - Purpose
   * - **registerClient()**
     - const std::string& f_name
     - Unique name of the client
     - bool f_isSupervised
     - Flag if client is considered for Alive-Supervision
   * - **intRegisterAtEventHandler()**
     - const std::string& f_name
     - Unique name of the client
     - bool f_isSupervised
     - Flag if client is considered for Alive-Supervision
   * - **intRemoveClientAtEventHandler()**
     - const std::string& f_name
     - Unique name of the client
     - bool f_isSupervised
     - Flag if client is considered for Alive-Supervision

Also see the :ref:`class diagram<supervision_handler_class_diagram-reference-label>` with the above mentioned Alive-Supervision specific parameters of the :cpp:`CIEventHandler` marked in red.

The :cpp:`CIEventHandler` uses the value of **f_name** to inform the Alive-Supervision about newly registered or deregistered components via the below STM events.

.. list-table:: Event handler registration events
   :widths: auto
   :header-rows: 1

   * - Purpose
     - Event supplier
     - Event sender
     - Event receiver
     - Event name
     - Event parameter
   * - **Client registration**
     - Event Handler (EH)
     - Event Handler (EH)
     - Alive Supervision (SH)
     - EV_EH_CLIENT_REGISTERED
     - <component_name>
   * - **Client deregistration**
     - Event Handler (EH)
     - Event Handler (EH)
     - Alive Supervision (SH)
     - EV_EH_CLIENT_DEREGISTERED
     - <component_name>

.. _heartbeat_reporting-reference-label:

-------------------------------------
Alive supervision heartbeat reporting
-------------------------------------

The Alive-Supervision can report each successful heartbeat to a health management system to indicate that the STM as a whole is **alive** and operable.

The interface of the health management system to report a heartbeat is project specific.

Currently the Alive-Supervision supports the heartbeat reporting via the following interfaces.

.. list-table:: Alive-Supervision heartbeat reporting
   :widths: auto
   :header-rows: 1

   * - Health management system
     - Interface class
     - Method call
     - Checkpoint (enumeration)
     - Checkpoint (numerical)
   * - **PHM**
     - SupervisedEntity
     - ReportCheckpoint
     - alive
     - 3

.. _alive_supervision_algorithm-reference-label:

---------------------------
Alive supervision algorithm
---------------------------

The following activity diagram shows the algorithm of the Alive-Supervision.

The rate at which the STM components are supervised is based on the duration of the :ref:`heartbeat-period<heartbeat-period-timer-reference-label>` timer.

Main activities of the Alive-Supervision algorithm :

    - Maintain a **supervised components** list on the basis of the components which are registered at the EH and have set the flag to get supervised.
    - Send an Alive-Token to each of the supervised components and maintain an **unconfirmed components** list on the basis of the components which replied with an Alive-Token-Response.
    - At the expiration of the heartbeat period timer compare the content of the above lists to determine if all supervised components are alive.
    - Report the result of the above check to the health management system and start the next alive supervision cycle.

.. uml:: alive_supervision_activity_diagram.puml

---------------------------------
Alive token supervision sequences
---------------------------------

The blue marked participants in the following sequence diagrams represent a set of exemplary STM components which communicate via STM events (there can be 1..n of those participants).

There are sequence diagrams for the following use cases :

   - Standard alive token exchange

.. uml:: alive_supervision_sequence_diagram.puml

.. _stm_thread_list-reference-label:

-----------------------------------------------------------
List of threads which are running in the context of the STM
-----------------------------------------------------------

The below table shows the threads which are running in the context which belongs to the **rb-stm** executable.

In this example the **rb-stm** was running in a QNX environment while the thread names were gathered via this command :

  - pidin -F"%10a%10b%10n%15J%50h" -p rb-stm

    - a = process ID
    - b = thread ID
    - n = process long name
    - J = thread state
    - h = thread name

All threads which have a **yes** in row "Supervised" are covered by the current implementation of the Alive-Supervision.

All threads which have a **no** in row "Supervised" are **not** covered by the current implementation of the Alive-Supervision which gives room for further improvements.

Date and version of recording : **June 2022 / stm-project-daemon v2.0.1**

.. list-table:: List of rb-stm threads
   :widths: auto
   :header-rows: 1

   * - Thread name
     - Thread created by code from function cluster
     - STM thread type
     - Supervised
   * - 1
     - STM-PROJECT
     - MAIN
     - no
   * - /RbCosThread
     - LOG
     - 
     - no
   * - /RbLogControl
     - LOG
     - 
     - no
   * - KeepAlive
     - ?
     - 
     - no
   * - SDNotifierThread
     - ?
     - 
     - no
   * - /EHexternalif_Events
     - STM-PROJECT
     - SUBSYSTEM
     - **yes**
   * - /EH_Events
     - STM-GENERIC
     - SUBSYSTEM
     - **yes**
   * - /SEH_EcuResetRequest_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 9
     - ?
     - 
     - no
   * - 10
     - ?
     - 
     - no
   * - /IF_TriggerOut_OsmState_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 12
     - ?
     - 
     - no
   * - 13
     - ?
     - 
     - no
   * - 14
     - ?
     -
     - no
   * - /IF_ComponentStateRequestSkeleton_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 16
     - ?
     - 
     - no
   * - 17
     - ?
     - 
     - no
   * - /PHM_Reporter_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 19
     - ?
     - 
     - no
   * - 20
     - ?
     - 
     - no
   * - 21
     - ?
     - 
     - no
   * - 22
     - ?
     - 
     - no
   * - 23
     - ?
     - 
     - no
   * - 24
     - ?
     - 
     - no
   * - /IF_DiagnosticMonitor_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 26
     - ?
     - 
     - no
   * - /IF_EcuResetRequest_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 28
     - ?
     - 
     - no
   * - /TriggerInOut_Timer_DefaultFG
     - STM-PROJECT
     - TIMER
     - no
   * - /IF_DefaultFG_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - 31
     - ?
     - 
     - no
   * - /TriggerInOut_Timer_MachineFG
     - STM-PROJECT
     - TIMER
     - no
   * - /IF_MachineFG_Events
     - STM-PROJECT
     - IF-PLUGIN
     - **yes**
   * - /CM_Events
     - STM-GENERIC
     - SUBSYSTEM
     - **yes**
   * - /FGM_Events
     - STM-GENERIC
     - SUBSYSTEM
     - **yes**
   * - /SM_Events
     - STM-GENERIC
     - SUBSYSTEM
     - **yes**
   * - EM_TimerOutServer
     - EXM
     - 
     - no
   * - /OSM_Events
     - STM-GENERIC
     - SUBSYSTEM
     - **yes**
   * - EM_FgClient
     - EXM
     - 
     - no
