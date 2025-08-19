.. _mode-dependency-concept:

###############
Mode dependency
###############

****
Goal
****

The PHM Mode dependency concept is detailing how the Supervision Mode (depending on Function Group State(s)) is
synchronized with the checkpoint reporting of a Supervised Enity. The concept is based upon the AR21-11 requirements
from Adaptive Autosar.

***********
Assumptions
***********

The concept was influenced by the following assumptions.

1. No Alive Supervision during Initialization

  Definition Initialization: Time between spawn() of process and signaling kRunning to EXM.

  Initialization is a sequential task, which shall not be bend in order to fullfill an Alive Supervision.
  Only when the minimum required resources are aquired and the process cyclic execution can be started (kRunning),
  the Alive Supervision shall start.

  Logical- and Deadline Supervision are allowed to be used during Initialization. For the common cases however it is 
  expected to use the following fault detection mechanisms:
    
    - Dependent order for resource aquisition
      Construct elements from e.g. data flow perspective, only if the input is available the next processing element is
      constructed. In case of errors the initialization will be aborted and kRunning will not be reported.
    - Assure existence of critical objects
      Use of e.g. CRC mechanism on aquired resouces (objects), assure all expected start data is available based upon a 
      given configuration.

2. No PHM Supervision during Termination
  
  Definition Termination: Time between former kTerminate (end of 'running' process / end of active operation) 
  to exit (return from main()).

  - Alive Supervision: Expected to be not relevant as Termination should be (concurrent) sequential task.
  - Deadline Supervision: Already covered by the ExitTimeout check from EXM
  - Logical Supervision: No Meaningfull error reaction possible if resource deallocation fails, only kill of 
    process is possible, which is anyway done by EXM in case ExitTimeout is violated.

3. Non-Reporting Processes

  Definition Non-reporting Process: Please refer to Execution Management SWS specification 
  chapter '2 Acronyms and abbreviations'.
  
  Non-Reporting Processes are expected to be non Autosar 'compliant' Processes.
  Such a process will not make use of PHM or other Autosar functionality.
  If it does it will be converted to a Reporting Process.

4. Runtime resource starving

  It is expected that runtime resource starving (CPU runtime) is not happening during Function Group State transtion.
  Once a process reached kRunning it is guarateed from the configuration (process priority, scheduling) and the OS that 
  the necessary real time requirements for the process can be achieved, even if other processes are starting in parallel. 

Use Cases
=========

The following use cases are expected to represent the most common ones

1. Thread (Process) availability (Robustness)
   
  Thread (Process) cyclically reports a checkpoint during kRunning state, which is checked by a Alive Supervision.

2. Thread (Process) cyclical data / control flow validation (Safety)

  Depending on a event (input signal or clock) the process performs a sequence of tasks during kRunning state. 
  The number of sequence  variants is limited and can therefore be validated with a Logical Supervision. In order to 
  give a minimal gurantee of the basic control flow (not every if, else, function is to be covered).

3. Thread (Process) task time budgeting (Safety)

  Safety related systems have a defined Fault Tolerance Time (FTTI), which is depending on the Safety Goal. In order
  to assure that the FTTI is not exceeded task within a process / thread might be time budgeted, to ensure timely 
  updated data. For example during kRunning a process will report a Source Checkpoints based upon an event (input or 
  clock), performs its functional task and provides the output with a Target Checkpoint. The Deadline Supervision will 
  ensure the timely correctness. The minimum value is to be expected >5ms as the accuraccy is only 1ms.

4. Threads (Processes) cyclical data flow validation (Safety)

  Similar to UseCase 2, a sequence of actions across threads (processes) is expected each time a event (input signal
  or clock) is occuring. The logical supervision across threads (processes) can be used to assure this flow 
  (sync mechanisms required!).

  .. warning:: 

    Not supported pattern: Producer -> Consumer Pipe.

    The PHM requirements seem not to consider concurrency, a new event might come while the last one is still being
    processed on a differnt core. In the current state this will lead to Logical Supervision error.

    Example:

    Goal is that for every data package of the producer a consumer/producer chain is processing the data.

    .. uml:: timing-diagram-producer-consumer-pipe.puml

5. Threads (Processes) data / control flow time budgeting (Safety)

  Similar to UseCase 3, data of an event (input or clock) shall be processed within a given time frame, but spread
  across two threads (processes). The Deadline Supervision will ensure the timely correctness.

  .. warning::

    Not supported pattern: Producer -> Consumer.

    The Producer might put a second job (source checkpoint) into a queue, while the Consumer has not yet processed the
    outcome of the fromer queue element. Solving such a problem with a typcial concurrency pattern removes the 
    possibility to apply the PHM Deadline Supervision functionality.

    Example: 

    Goal is that for every data package of the producer a consumer is processing the data.
    Since the consumer processing is sometimes too slow to be handled by one consumer, there are two consumers on 
    different cores to assure processing of each data package.
 
    .. uml:: timing-diagram-producer-consumer.puml

********
Approach
********

The AUTOSAR_SWS_ExecutionManagement specification provides a overview on how processes are started for
Machine- or Function Group State(s). The following modified overview provides an Example when the PHM Monitor
is active for a particular process.

.. uml:: timing-diagram-mode-change.puml

The AUTOSAR_SWS_ExecutionManagement specification has different categories of processes, the important ones from PHM
perspective are listed in the table below. Additional types are put into the listed categories e.g. Companion process
will also be seen as Reporting process.

====================== ==================================== =============================================
Reporting behavior     Not self-terminating                 self-terminating
====================== ==================================== =============================================                      
Reporting process      Start: kRunning, Stop: SigTerm       Start: kRunning, Stop: Exit or Sigterm
Non-Reporting process  NO Supervision, NOT an Autosar Proc. NO Supervision, NOT an Autosar Proc.
====================== ==================================== =============================================

In detail the following timestamps of the monotonic system clocks are required to determine if reported checkpoints
need to be considered for a base Supervision (Alive/Logical/Deadline).

.. uml:: seq-diagram-exm-timestamps.puml

Using SigTerm timestamp as the stop trigger for the PHM Supervision has the flaw that processes might not terminate
quickly. A Process may still perform it's last 'cycle' or empty a request queue postponing the termination. During this 
time there is no PHM Supervison only ExitTimeout. However the ExitTimeout value might be a relatively generous time 
value in comparison to the PHM Supervision configuration.

.. uml:: timing-diagram-app-reporting.puml

.. note:: 

    Considering the following facts:
     
      - EXM and PHM interface with STM
      - EXM and PHM monitor processes

        - EXM Enter- and ExitTimeout
        - PHM running State

      - Errors in EXM and PHM both shall lead to Watchdog Error reaction
      - EXM and PHM shall be develop according to the same ASIL level
    
    We should challenge the decision why EXM and PHM need to be individual processes. Why should PHM not be a thread
    within the EXM process?

    The only drawbacks seems to be:

      - Effort for:

        - Launch existing PHM functionality as Thread within EXM-Daemon
        - Adapt PHM testing to use EXM binary

      - PHM cannot be a standalone element

        - Which is already the case with the mandatory dependencies to EXM and COM

Rationale
=========

#. With 'kRunning' a Process signals that it has the minimum required resources to control a potential safety critical task.
   'kRunning' can be reported before the Function Group State has been reached.

   This has the benefit that a safety related process does not need to care about the function group state, in order
   to start a safety critical task, which eases the design of the application.

#. On receiving SIGTERM the Process should be allowed to abort runtime expensive tasks.

#. Handover to EXM after SigTerm as no meaningfull error reaction possible from PHM and STM.

    .. uml:: timing-diagram-monitoring-split.puml

Details
=======

Synchronize FunctionGroupState, spawn, kRunning timestamp and SigTerm timestamp within PHM daemon.

.. uml:: seq-diagram-sync-start.puml

.. uml:: seq-diagram-sync-stop.puml

Interface
=========

The following data needs to be transfered from EXM to PHM:
  - Process Identifier
  - Process state e.g. spawn, kRunning
  - ModeDeclarationGroup (FuntionGroup) Identifier
  - ModeDeclaration (State) Identifier

EXM is using internally IDs for identification. For PHM it is beneficial to know the mapping of these IDs as the data
sharing between EXM and PHM can be done on ID basis, instead of longer MetaModelIdentifier (e.g. String values).
Therefore EXM will provide a mapping table in shared memory for the PHM, this mapping table requires buffers to support
application update (adding/removing) elements.

Example for potential data structure in shared memory, access to the actual EXM structure will be defined in a 
Public interface by EXM Architecture :

.. uml:: data-exm-interface.puml


**************************
Performance considerations
**************************

Performance impact for the following variants is expected to be relatively low, since existing interfaces are extended 
by a timestamp (monotonic clock). Additionally these timestamps and context information (Process, FunctionGroup state)
need to be forwarded to PHM.

  - Start kRunning, Stop SigTerm or kTerminate
  - Start ara::core::Initialize(), Stop ara::core::Deinitialize()

The performance impact for the SupervisedEntity constructor / destructor / interface is the lowest, but still requires
forwarding of context information (FunctionGroupt State) to PHM.

Since the performance impact is not expected to be dramatically different between the variants, it is not used as a
deciding factor for the concept decision.

***********************
Alternatives considered
***********************

.. list-table:: Decision Table: PHM Supervision Start
    :header-rows: 1

    * - (Weight 1-3) Criteria 
      - kRunning
      - SupervisedEntity()
      - Initialize()
      - Function Group State
    * - \(3) Safety Concern
      - **(5: 15) None**
      - \(4: 12) Require before kRunning
      - \(5: 15) None
      - \(0: 00) Proc. run without Supervision
    * - \(3) Supervision Concern
      - **(5: 15) None**
      - \(5: 15) None
      - \(1: 03) Alive while Initializing
      - \( ) Missed Logical start
    * - \(2) App Design Impact
      - **(5: 10) None**
      - \(2: 04) High
      - \(5: 10) None
      - \( ) None
    * - \(1) PHM Sync. complexity
      - **(3: 03) Medium**
      - \(5: 05) Low
      - \(3: 03) Medium
      - \( ) Medium
    * - **Sum**
      - **43**
      - 36
      - 31
      - \-
    * - **Choice reason**
      - **Low complexity in App**
      - \-
      - \-
      - (Safety concern too critical)

.. list-table:: Decision Table: PHM Supervision Stop
    :header-rows: 1

    * - (Weight 1-3) Criteria 
      - Send SIGTERM()
      - kTerminate
      - ~SupervisedEntity()
      - Deinitialize()
    * - \(3) Safety Concern
      - \(4: 12) Require short ExitTimeout
      - **(5: 15) None**
      - (4: 12) Require after kRunning
      - (5: 15) None
    * - \(3) Supervision Concern
      - \(3: 09) N.A. self terminating proc
      - **(5: 15) None**
      - (5: 15) None
      - (1: 03) Alive while Terminating
    * - \(2) App Design Impact
      - \(5: 10) None
      - **(4: 08) Low**
      - \(2: 04) High
      - \(5: 10) None
    * - \(1) PHM Sync. complexity
      - \(3: 03) Medium
      - **(3: 03) Medium**
      - \(5: 05) Low
      - \(3: 03) Medium
    * - **Sum**
      - 34
      - **41**
      - 36
      - 31
    * - **Choice reason**
      - **Low complexity in App**
      - **Preferred but N/A**
      - NOT matching to Start
      - \-

*************
Special cases
*************

#. Supervisions across processes (Logical/Deadline)

  - ALL participating processes must be kRunning to activate the Supervision.
  - If one of the participating processes gets deactivated (SigTerm) the Supervision is deactivated.
  
  Rationale: The individual processes don't need to care about synchonization mechanisms. Data provider don't need
  to align their checkpoint reporting with data consumers.

***********
Limitations
***********

SigTerm as Stop
===============

The following limitation would not exist if kTerminate can be used.

1. Self-Terminating Process

   No Alive Supervision support for self-terminating process.
   Only Deadline- and Logical Supervision is supported.
   
   Update 10.03.2022: The same decision as of to now, is followed within AUTOSAR.

2. Low ExitTimeout mandatory

   The process configuration value ExitTimeout must be lower than the Fault Tolerance Time.
   Handover from PHM to EXM monitoring shall not lead to a monitoring gap, e.g. do not perform safety related work on 
   a time consuming queue after SigTerm was received (PHM Monitoring OFF, EXM ExitTimeout widened).
   
   Update 10.03.2022: In AUTOSAR it will be discussed if ExitTimout is splitted into TerminateTimout (kTerminate) and 
   ExitTimeout (Exit) as suggested by this concept.

General
=======

1. No Alive Supervision during Initialization state of a process.

2. No PHM Supervisions during Terminating state of a process.

3. Configuration: Dependency SupervisionMode <-> ModeDeclaration <-> StartupConfig

    - constr_3628: Function Group State can only be referenced once
    - **TODO: Write down config constraints**

  .. uml:: config-limitation-supervison-mode.puml


*****************
Binary Test Setup
*****************

For testing mode dependency functionality in binary tests, we need to control the
interaction with ExM for receiving any process updates via ProcessStateClient 
interface and accessing the mapping between Exm Ids and AUTOSAR Paths via the ProcessDataBaseClient
interface.

In addition to that we need to be able to define a precise ordering of checkpoint reports and process changes
to write tests where a checkpoint is reported shortly before or after a mode change or process state change.
This ordering needs to be reflected by the timestamps of those events.
This is not possible out of the box since the checkpoint reporting and process updates are/will be implemented by different independent TED plugins.

To satisfy this requirement, TED is extended with a central queue that is shared across plugins. Different plugins
can enqueue commands into the queue and eventually start execution of those commands. A command may be the report of a checkpoint
or any process change. The queue is executed by a single thread, so that all commands are executed sequentially in their insertion order (FIFO).
The timestamps are taken upon execution of each command.

To ease the use of the command queue in pytest, a plugin-independent python abstraction is introduced, the TedFacade.
This facade allows to define a single flow of events which may contain events that are implemented across multiple TED plugins.

The test setup can be realized with the following architectural elements:

  * Tester Daemon
  
    - Introduce a new plugin that behaves as Exm (exm-plugin)
    - The plugin creates a shared memory that can be used by phmd for the process-state-client lib implementation
    - The plugin can be controlled via the socket connection to TED

  * Pytest

    - The TED exm-plugin is controlled via a socket connection that is abstracted by the TedExmPlugin class

  * Phm

    - A custom implementation of the process state client shared library is required which reads from the shared memory created by the TED exm plugin to implement the APIs used by PHM

More information can be found in :ref:`Binary Test Framework<arch-binary-test-framework>`