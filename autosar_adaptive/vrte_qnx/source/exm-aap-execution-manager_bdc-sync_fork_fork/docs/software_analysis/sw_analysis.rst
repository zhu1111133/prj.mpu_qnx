########################################
Software Analysis
########################################

********
Goals 
********

The main goal of the analysis is to create a picture of the current Execution Management (EXM) software. It is intended to be a snapshot of the current EXM software.
The analysis should help to find out which design and implementation elements are responsible for the poor maintainability of the EXM software. 

It is also intended to help identify areas in the software that need refactoring or redesign.  

This analysis aims to show the following:: 

    * A description of the functionalities of the ExM as defined in the AUTOSAR standard 

    * A simplified mapping between the AUTOSAR standard and implemented software classes: which AUTOSAR functionalities of the ExM are implemented in which software modules and classes 

    * A brief description of the function of main classes 

    * Finally, sequence diagrams should be created for the essential software paths.

************
Orientation
************

This analysis uses the naming convention dictated by software architecture best practices to divide the software.
The following concepts are used to describe the structure of software:
    - **Software Unit** is smallest building block. It might be a class or a function or a set of classes and functions.
    - **Software Component** is a larger unit that encapsulates one or more software units. It provides a higher level of abstraction than software units.
    - **Functional Unit** is a group of components that work together to perform a specific set of functionalities.

The following software components were identified during the analysis:

    - ApplicationLauncher and ApplicationWorker: These two units together form one software component
    - ConfigLoader 
    - ExecutionClient
    - ExecutionManagerFull and ExecutionManagerBase: These two units together form one software component
    - FunctionGroupClient 
    - FunctionGroupController
    - FunctionGroupManager
    - LoaderInterface
    - ManifestFrontEnd
    - ProcessDriver: Consists of two software units: ProcessDriverBase and ProcessDriverQNX OR ProcessDriverBase and ProcessDriverLinux
    - ProcessStateClient
    - ProcessStateNotifier
    - StateClient
    - ThreadClient

However, this analysis considers the EXM software from a higher level of abstraction. 
Therefore, the focus is on Functional Units, and Software Components are therefore not considered individually.

***************************************************
Bridging the AUTOSAR Standard to the EXM Software 
***************************************************


**The following figure shows a rough overview of the AUTOSAR functionality defined in the standard. 
This functionality is mapped in a simplified form to 6 Execution Management Functional Units.**

.. figure:: ./images/1_overview.png

*Execution Management Functional Units acc. to AUTOSAR*


Remarks:
    Functional units 1 and 6 are not covered in this document. 
    In the current Execution Management software, no special operating system configurations are made during system initialization, 
    so that module "Platform Initialization"can be ignored here. 
    
    The functional unit “Other Functionalities” is not really an independent unit. It mainly contains the supporting software units used across all other functional units. 
    A detailed consideration would go beyond the scope of this analysis, which deals with the main functionalities of Execution Management (EXM)
    at a higher level of abstraction.

Starting point of the analysis:
    As a starting point, a diagram "Instantiate the ExecutionManagerFull object” was created.
    This diagram shows, even in a slightly simplified form, the complexity of the EXM. 
    It shows what happens when the constructor of the ExecutionManagerFull class is called. 
    Creating an object of the ExecutionManagerFull class is one of the very first operations in the ExM software flow.
    It can be seen from this diagram that before the ExecutionManagerFull constructor is actually called,
    at least 29 other constructors are called, which belong to different superclasses. 

    The numbers in the first diagram indicate the order of instantiation.
    The first diagram ignores the name scope for readability. 
    The second also shows the name scope, better illustrating the dependencies between modules and sometimes arbitrary use of name scope in the software.

.. uml:: diagrams/EM_ExmMgrFull_NoNamespace_Class.puml
    :scale: 45 %

*Class Diagram: Instantiate of an ExecutionManagerFull object. Simplified, W/o the name scope*

.. uml:: diagrams/EM_ExmMgrFull_WithNamespace_Class.puml
    :scale: 40%

*Class Diagram: Instantiate of an ExecutionManagerFull object. Simplified, With the name scope*

**The diagram below shows the system startup at a higher level of abstraction. It illustrates the threads that are created during the startup.**

.. uml:: diagrams/EM_System_Starting_Sequence.puml
    :scale: 50%

*Sequence Diagram: System Start and Threads, Simplified*


*******************************************************************
Mapping of “Maintenance of Configuration Data” on software classes
*******************************************************************

The functional unit “Maintenance of Configuration Data” deals with static information about configurations of processes, applications, 
function groups and function group states. It creates software mapping of the machine manifest and execution manifests. 
Configuration data received from EcuCfg is used to configure ManifestFrontEnd and the ProcessDatabase. 
Lists of configurations, executable files, defined function groups and function group states are maintained in this module.

This functional unit manages both the initial loading of configuration data and the runtime updates of the configuration data.

**The complexity of the ManifestFrontEnd class and its dependencies on other software modules are simplified in the following figure.**

.. uml:: diagrams/EM_Manifest_front_end_simplified.puml
    :scale: 45 %

*Class Diagram: Manifest Front End, Simplified*

**The following figure illustrates major classes involved in the maintenance of the configuration data:**

.. figure:: images/2_configuration.png

*Execution Management: Major classes involved in Maintenance of Configuration Data*

Remarks:

    - The current implementation of the class Instance keeps i.a. the current function group state for the application. 
      This seems to be an unusual design. Normally it should not be necessary for an object to store information about its context at a higher level. 
      The function group state is stored in the class FuncGroup. The container class FuncGroupContainer keeps all FuncGroup instances in an array 
      which is managed in the FunGroupManager class. 
      The dynamic information about the function group state should be irrelevant for an application instance. 
      So, this design decision is not easy to understand.

**The following diagram illustrates interactions between UCM, EXM and PHM during loading a configuration as part of the system startup or update session.**

.. uml:: diagrams/EM_Ucm_Interaction_Sequence.puml
    :scale: 50%

*Sequence Diagram: Interaction between UCM, EXM and PHM, Simplified*


**************************************************************
Mapping of “Process Execution Management” on software classes 
**************************************************************

This functional unit is responsible for monitoring and reporting the process execution state: initialization/execution/termination. 
These are execution states from the perspective of a running process and not from the perspective of Execution Manager.
Each running process waits for a state change requests, handles that request and sends a response message to Execution Manager.

All process instances are stored in a database. The class Database contains an array of InstancePriv class objects. 
InstancePriv objects provide a public interface via the staticData data member of type Instance. Each object of the Instance class has a data member of 
the StateMachine class. In this way, all objects of the instance class are handled in a state machine. 

**The following class diagram shows the simplified structure of the ProcessDriver module as well as the dependencies on other software modules.**

.. uml:: diagrams/EM_Prd_base_simplified.puml
    :scale: 35%

.. uml:: diagrams/EM_Prd_base_linux.puml
    :scale: 45%

*Class Diagram: ProcessDrive (Linux version), Simplified*

**The following figure illustrates major classes involved in the process execution:**

.. figure:: images/3_processstart_1.png

.. figure:: images/3_processstart_2.png

*Execution Management: Major classes involved in Process Execution Management*

**The sequence diagram below shows in a simplified form how a process is started.**

.. uml:: diagrams/EM_Process_Starting_Sequence.puml
    :scale: 50%

*Sequence Diagram:  Process Start, Simplified*

**The next sequence diagram shows in a simplified form how a process is terminated.**

.. uml:: diagrams/EM_Process_Stopping_Sequence.puml
    :scale: 60%

*Sequence Diagram: Process Termination, Simplified*

**The following sequence diagram illustrates in a simplified form the program flow for starting an application instance as part of a Function Group State Transition.**

For better readability, only the good case path is included.

    After determining a list of processes that need to be started during the state transition, 
    the FuncGroup::ExecuteAction() function is called for each process in the list. 
    This sequence diagram starts here.

.. uml:: diagrams/EM_FG_app_inst_start_Sequence.puml
    :scale: 45%

*Sequence Diagram: Starting an Application Instance, Simplified*

*****************************************************************
Mapping of “Function Group State Monitoring” on software classes
*****************************************************************

This functional unit is responsible for the maintenance of Function Groups and Function Group States.
It processes the GetState and SetState requests from State Management and handles the state transitions of function groups.

.. uml:: diagrams/EM_func_group_client_simplified.puml
    :scale: 40%

*Class Diagram: Function Group State handling: Function Group Client (client side), Simplified*

.. uml:: diagrams/EM_func_group_ctr_simplified.puml
    :scale: 40%

*Class Diagram: Function Group State handling: Function Group Controller (server side), Simplified*

.. uml:: diagrams/EM_func_group_mgr_simplified.puml
    :scale: 40%

*Class Diagram: Function Group State handling: Function Group Manager (server side), Simplified*

**The following figure illustrates major classes involved in the State Monitoring:**

.. figure:: images/4_state_mgt.png

*Execution Management: Major classes involved in Function Group State Monitoring*

**The following sequence diagram illustrates in a simplified form the program flow for the Function Group State Transition starting with a SetState request.**

For better readability, only the good case path is included.

    Before the request arrives, the necessary services are initialized and a thread for the request handler is created. The second thread for the response handler
    is created when the first request arrives.
    A request to set the state of the specified function group is issued from the State Management to the FuncGroupClient class within the Execution Manager.
    There, a SetStateRequest message is created and sent to the request pipe. This pipe is then polled in a separate request handler thread.

    For each message read from a specific pipe in the request handler thread, an appropriate message handler is called depending on the message type (this
    diagram shows a SetState message). The state transition is then processed in the respective handler. 

    The SetState handler first compares the processes that ran in the old function group state with the processes that should run in the new state, thus generating a list of processes that need to be terminated
    during the transition. The handler then compares the processes that should run in the new state with the processes that were running in the old state,
    creating a second list of processes that need to be started during the transition. The corresponding stop and start actions are then carried out for all entries
    in both lists.

    The result of the state transition is not immediately sent to the sender. Instead, a message of type FuncGroupStateChanged is created and sent to itself via
    an internal pipe. This internal pipe is polled along with all external pipes in the same request handler thread. After that, if an internal message is received
    during polling in the request handler thread, a StateResponse message is created and sent to the caller of the original SetState request with the result of the
    request.

.. uml:: diagrams/EM_FG_state_transition_Sequence.puml
    :scale: 45%

*Sequence Diagram: Function Group State Transition, Simplified*

**The following sequence diagram illustrates in more detail how the function FuncGroup::ProcessStateTransition() works:**

    During the function group state transition, a list of elements of the class AppInstanceActionPair is created. This is the appInstanceExpectedActionPairList.
    This structure consists of appInstId, action and the actionTransmitted flag. To create this list, a list of application instance IDs for the old function group
    state is compared with the list of application instance IDs for the new function group state. Depending on the result of this comparison, an application
    instance ID can be inserted into the appInstanceExpectedActionPairList with a START or STOP action flag. This happens in the
    FuncGroup::BuildAppInstIdAction() function. After this list is prepared, FuncGroup::ProcessStateTransition() is called. The following sequence diagram goes
    into more detail about the process flow around the ProcessStateTransition function.

.. uml:: diagrams/EM_FG_processStateTransition_Sequence.puml
    :scale: 40%

*Sequence Diagram: Function ProcessStateTransition(), Simplified*

Remarks:

    **The following possible error scenario has been identified in relation to the Function Group State Transition:**
        - A SetState request comes
        - During the processing of FuncGroup::InitiateStateTransitionTo() -> BuildAppInstIdActions() the appInstanceExpectedActionPairList list is populated with application instances (processes) that need to be stopped during the state transition and application instances that need to be started.
        - In the next processing step, the function ProcessStateTransition() is called, and from there ExecuteAction() is called for all elements of the appInstanceExpectedActionPairList.
        - The ExecuteAction() returns an error. Because of that, the loop is broken and the ProcessStateTransition() function is exited. There is no guarantee that a callback will occur for this request.
        - Nothing more happens, and the situation is as follows: appInstanceExpectedActionPairList has some entries, all with appInstId set to VALID, none with isTransmitted set to true noOfRemainingActionPairs is zero. The currentState control variable is set to ERROR.
        - A next SetState request comes
        - Since currentState is ERROR, oldState is set to OFF and all entries in appInstanceExpectedActionPairList are marked as INVALID.

        This means that a state transition from an ERROR state to a new state (recovery scenario) is treated in the software in the same way as a state
        transition from the state OFF to a new state. However, it is assumed that no processes are running in the OFF state. Therefore, the
        FuncGroupDefinition::GetListOfAppInstanceIDs() method, which is called for the oldState control variable from the
        FuncGroup::BuildAppInstIdActions(), returns the length of the list as zero in this case. Therefore, during the transition, the software creates a
        correct list of processes to start, but the list of processes to terminate is empty. So, no processes are stopped during the transition.
        Instead, the right strategy would be to stop all processes that belong to all defined states of the Function Group (since we don't know the old state)
        before starting new processes.


*************************************************************
Mapping of “State synchronization” on software classes
*************************************************************

This functional unit is responsible for the exchange of data and information between Execution Manager and Platform Health Management 
in scope of processes supervision.
It handles the Client-Server Communication over pIPC between Execution Manager and Platform Health Management. 

.. uml:: diagrams/EM_process_state_client_simplified.puml
    :scale: 45%

.. uml:: diagrams/EM_process_state_notifier_simplified.puml
    :scale: 45%

*Class Diagram: Process State Client and Process State Notifier, Simplified*

**The following figure illustrates major classes involved in the state synchronization:**

.. figure:: images/5_state_sync.png

*Execution Management: Major classes involved in State Synchronization*

Remarks:
    • There are two header files in the repository that declare almost identical classes: ProcessStateNotifier.hpp for the ProcessStateNotifier class, 
      and IProcessStateNotifier.hpp for the IProcessStateNotifier class. 
      IProcessStateNotifier is a pure virtual class, but there is no class derived from it. Also ProcessStateNotifier is not derived from it:
      There is no relationship between the ProcessStateNotifier and IProcessStateNotifier. 
      Nevertheless IProcessStateNotifier.hpp is included in ProcessStateNotifier.hpp. The reason for this is not clear.


**************
Conclusion
**************

    In modern software development it is widely agreed that good code must adapt easily to changes. Judging by this principle, 
    the EXM code is not good because any changes are very difficult.
    The code is overengineered, difficult to understand and to maintenance, there are hardly any reusable parts, 
    there is excessively coupling between different parts of the code and it is difficult to assess what side effects 
    a change can cause. 
    In short: The software design is not good because the software is very difficult to change.
    
    This can be recognized, among other things, by:
        - Inheritance is used extensively in code. There are deep inheritance hierarchies, 
          frequent use of multiple inheritance, or inheritance chains with many levels.
          As an example: the class ManifestFrontEnd is derived from 12 other classes. 
          All of these classes are interface classes, so that the software remains AUTOSAR and MISRA compliant. But it's not a sign of good design.
          Inheritance causes dependencies and dependencies make code changes difficult. 
          Whenever possible, alternatives should be used instead, e.g. interfaces or delegation.

        - The control flow of the code appears very complicated, which affects readability and understanding. 
          The code shows signs of high cyclomatic complexity, indicated by winding logic paths.
          It is observed that long logic paths, numerous nested classes and extensive use of polymorphism are widespread.
          These factors contribute to code that is difficult to maintain and understand, which in turn affects software quality.

        - The design relies heavily on complex conditional logic, indicating a lack of abstraction.

        - The code uses deeply nested conditional statements (see diagrams). This is also an indication that refactoring is needed to improve code clarity.

        - There are often nested loops in the code (see diagrams). The nested loop considerations are: readability, code maintenance, high algorithmic complexity,
          performance impact. Excessive nesting is often considered a code smell.

        - The code is not self-explaining. At the same time, the quality level of the comments is not sufficient. 
          Comments should provide more information about why something is being done, rather than what it is being done. 
          Clear, concise and self-explaining code should reduce the need for 'what' comments.
          There are many comments in the code that have no information value. 
          For example, the comment “Improve return value handling” actually has no informational value. But it appears 55 times in the code.

        - The existing naming convention is used inconsistently across the code. This caused confusion and reduced code readability.
          The following example illustrates what negative effects can arise from careless variable names:
          The AppInstanceController class has a class member named appInstanceLauncher. For that member the StartAppInst function is called. 
          Since the class ApplicationLauncher has a class function StartAppInst, one would assume that this class would be called on an object named appInstanceLauncher. 
          In reality, the StartAppInst class function of the IAppInstanceWorker class is called because the appInstanceLauncher object is of type IAppInstanceWorker, 
          not of type AppInstanceLauncher, and this class also has a member function named StartAppInst. 
          This means that the name of the object suggests a different function than the one actually used.

*********************
Diagrams
*********************

.. toctree::
    :maxdepth: 1

    diagrams/diagrams.rst