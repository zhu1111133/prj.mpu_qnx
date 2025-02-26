.. _application_launcher_arch:

##########################
Application Launcher
##########################

.. sw_comp:: Application Launcher
   :id: SC_EXM_APL
   :status: accepted

Manages Application instances: 

   - Start/Stops of executable instances via the ApplicationInstance interface
   - Startup dependency of executable instances
   - State maintenance of the executable instances: it reports the status of an application via the ApplicationInstance interface: 
     RUNNING/TERMINATING/TERMINATED
   - Reports the changed process state to Platform Health Management via shared memory using the ProcessStateNotifier class

**Application Launcher forms one software component together with Application Worker**

References:
   - :ref:`Application Worker<application_worker_arch>`

.. uml:: diagrams/sw_comp_app_launcher.puml

**Provided Interface:**
    * :cpp:class:`exm::IAppInstanceLauncher`
    * :cpp:class:`exm::apl::IAppInstPropertiesAccessor` implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`
    * :cpp:class:`exm::IAppInstanceLauncherNotificator` implementation in: :ref:`Application Worker<application_worker_arch>`
    * :cpp:class:`exm::apl::IExecutor` implementation in: :ref:`ProcessDriverBase<process_driver_base>`
    * :cpp:class:`exm::apl::IOperation`
    * :cpp:class:`exm::apl::IProcess` implementation in: :ref:`ProcessDriverBase<process_driver_base>`

**Detailed Design**: 
    * :cpp:class:`exm::apl::ApplicationLauncher`
    * :cpp:class:`exm::psn::ProcessStateNotifier`
    * :cpp:class:`exm::apl::ApplicationInstance`
    * :cpp:class:`exm::utils::AppContainer`

**The diagram below shows in a simplified form how a process is started.**

.. uml:: ../../../../docs/software_analysis/diagrams/EM_Process_Starting_Sequence.puml
    :scale: 50%


**The next diagram shows in a simplified form how a process is terminated.**

.. uml:: ../../../../docs/software_analysis/diagrams/EM_Process_Stopping_Sequence.puml
    :scale: 60%

**The following sequence diagram illustrates in a simplified form the program flow for starting an application instance as part of a Function Group State Transition.**
For better readability, only the good case path is included.
    After determining a list of processes that need to be started during the state transition, 
    the FuncGroup::ExecuteAction() function is called for each process in the list. 
    This sequence diagram starts here.

.. uml:: ../../../../docs/software_analysis/diagrams/EM_FG_app_inst_start_Sequence.puml
    :scale: 45%

**State Transition diagram for process**

.. uml:: diagrams/ClassStateTransitionDiagram-app_launcher.puml

**State Transition table for process**

   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   |                                     | **Idle**             | **Starting**         | **Initializing**     | **Running**          | **Terminating**      | **Terminated**       |
   +=====================================+======================+======================+======================+======================+======================+======================+
   || A1:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Selected as start process          || Starting            || N.P.                || N.P.                || N.P.                || N.P.                || Starting            |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || B1:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Success to spawn()                 ||                     ||                     ||                     ||                     ||                     ||                     |
   || (In case of Reporting Process)     || N.P.                || Initializing        || N.P.                || N.P.                || N.P.                || N.P.                |   
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || B2:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Success to spawn()                 ||                     ||                     ||                     ||                     ||                     ||                     |
   || (In case of NON Reporting Process) || N.P.                || Running             || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || B3:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Faile to spawn()                   || N.P.                || Idle (1)            || N.P.                || N.P.                || N.P.                || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || C1:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Recive kRunning                    || N.P.                || N.P.                || Running             || No action           || No action           || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || C2:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Timeout detection (Retry)          || N.P.                || N.P.                || No action (3)       || N.P.                || N.P.                || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || C3:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Timeout detection (Expierd)        || N.P.                || N.P.                || Terminated (1)      || N.P.                || N.P.                || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || D:                                 ||                     ||                     ||                     ||                     ||                     ||                     |
   || Selected as stop process           || No action           || Terminated          || Terminating         || Terminating         || No action (4)       || No action           |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || E1:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Detect termination                 || N.P.                || N.P.                || Terminated (2)      || Terminated (2)      || Terminated          || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+
   || E2:                                ||                     ||                     ||                     ||                     ||                     ||                     |
   || Timeout detection (Kill)           || N.P.                || N.P.                || N.P.                || N.P.                || Terminated (1)      || N.P.                |
   +-------------------------------------+----------------------+----------------------+----------------------+----------------------+----------------------+----------------------+

   | Running and Terminated are stable state. State transition always manage to reach to one of them based on request process phase. 
   | The following are numbered (in parentheses) annotations.

   | 1. These terminations are error case.
   | 2. This termination is treated as an error in case of NON Self Terminate Process.
   | 3. "No action" from the perspective of state transition, but spawn retry processing is performed.
   | 4. "No action" from the perspective of state transition, but sends sigterm.

**State Transition diagram for IOperation Type**

.. uml:: diagrams/ClassStateTransitionDiagram-IOperationType.puml

**State Transition table for IOperation Type**

   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   |                                     | **No Operation**     | **Starting**                      | **Check Unexpected Termination**     | **Stopping**         |
   +=====================================+======================+===================================+======================================+======================+
   || A1:                                ||                     ||                                  ||                                     ||                     |
   || Process Start Request              || Starting            || N.P.                             || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || A2:                                ||                     ||                                  ||                                     ||                     |
   || Process Stop Request               || No Operation        || N.P.                             || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B1:                                ||                     ||                                  ||                                     ||                     |
   || Process Running Transition         || N.P.                || Check Unexpected Termination     || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B2:                                ||                     ||                                  ||                                     ||                     |
   || Process Stop Request               || N.P.                || Stopping                         || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B3:                                ||                     ||                                  ||                                     ||                     |
   || Process Restart                    ||                     ||                                  ||                                     ||                     |
   || (kRunning timeout)                 || N.P.                || No Operation                     || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B4:                                ||                     ||                                  ||                                     ||                     |
   || kRunning Timeout                   || N.P.                || No Operation                     || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B5:                                ||                     ||                                  ||                                     ||                     |
   || Process Spawn Failed               || N.P.                || No Operation                     || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B6:                                ||                     ||                                  ||                                     ||                     |
   || Process Termination Detection      || N.P.                || No Operation                     || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || B7:                                ||                     ||                                  ||                                     ||                     |
   || Process Start Request              || N.P.                || No Action                        || N.P.                                || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || C1:                                ||                     ||                                  ||                                     ||                     |
   || Process Stop Request               || N.P.                || N.P.                             || Stopping                            || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || C2:                                ||                     ||                                  ||                                     ||                     |
   || Process Termination Detection      ||                     ||                                  ||                                     ||                     |
   || (Oneshot)                          || N.P.                || N.P.                             || No Operation                        || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || C3:                                ||                     ||                                  ||                                     ||                     |
   || Process Termination Detection      || N.P.                || N.P.                             || No Operation                        || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || C4:                                ||                     ||                                  ||                                     ||                     |
   || Process Start Request              || N.P.                || N.P.                             || No Action                           || N.P.                |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || D1:                                ||                     ||                                  ||                                     ||                     |
   || Process Termination Detection      || N.P.                || N.P.                             || N.P.                                || No Operation        |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || D2:                                ||                     ||                                  ||                                     ||                     |
   || Process Termination Timeout        || N.P.                || N.P.                             || N.P.                                || No Operation        |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || D3:                                ||                     ||                                  ||                                     ||                     |
   || Process Start Request              || N.P.                || N.P.                             || N.P.                                || No Action           |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+
   || D4:                                ||                     ||                                  ||                                     ||                     |
   || Process Stop Request               || N.P.                || N.P.                             || N.P.                                || No Action           |
   +-------------------------------------+----------------------+-----------------------------------+--------------------------------------+----------------------+





***************************
Design Decisions
***************************
.. des_dec:: ApplicationInstanceLauncher
   :id: DD_APPLICATION_INSTANCE_LAUNCHER
   :status: accepted
   :relates_to: SC_EXM_APL

   A component start/stop can be requested via the ``IAppInstanceLauncher`` interface:
   
   - When the start/stop is completed (i.e. running/idle application state are reached), the requester gets notified via the ``IAppInstanceLauncherNotificator`` class.
   - If a start/stop request fails, then the requester will be notified via the ``IAppInstanceLauncherNotificator`` class.
   - If a start /stop request is made on an application that is currently processed, then the first request gets cancelled (notification via ``IAppInstanceLauncherNotificator``) and the last request will be applied ("last request wins" strategy).
   - The operating system interface is abstracted by the ``IExecutor`` and ``IProcess`` interfaces.
   
***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_APL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_APL" in tests
    :style: table
    :columns: id;status