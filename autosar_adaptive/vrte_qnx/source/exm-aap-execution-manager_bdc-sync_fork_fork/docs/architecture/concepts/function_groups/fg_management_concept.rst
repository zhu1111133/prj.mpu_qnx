#################################################################
Machine / Function Group State Management
#################################################################

**************
Introduction
**************

The purpose of this document is to give an overview of the Function Group State Management functionality and its design.

**************
Overview
**************

Machine / Function Group State Management provides a mechanism to define the operational state of an Adaptive Platform and applications.

**General Design Assumption**
    1. **Unique IDs**: Every Function Group, Function Group State and Application Instance shall have a unique identifier during its lifetime  
    2. **Threading**: The FGM shall be threadless and therefore be reentrant at API level that it could be called by various actors.


*****************
Top Level Design
*****************

The following picture gives an overview of the top level design of the ExM.  

.. figure:: ./images/fgm_top_level_design.png

    FGM Top Level Design [OUTDATE -> will be updated soon].

Function Group Manager - FGM
---------------------------------
Contains the business logic responsible for managing the machine / function group states and handles the requests coming from the state manager.  

Function Group Controller - FGC
-------------------------------------
Responsible for the communication to the state manager and the translation from user readable strings representing function groups and function group states into unique ids. Forwards the requests to the FGM and gets notified about changes via a callback.  

Manifest Front End - MFE
-------------------------------------
Front end for accessing the manifest contents (static data). 

Application Launcher - APL
--------------------------------------
Starts or stops application instances on request of the FGM. Status changes are forwarded back to the FGM via a callback.


###################################################
Dependency resolution between software components
###################################################

The execution manager resolves the startup/shutdown dependencies between software components (aka executable instances). These dependencies are represented as a "dependency tree". If the executable instance A depends on executable instance B and C, that means that when A is required to start, B and C must be running first. The dependency tree can have an arbitrary depth.

**********************
Types of dependencies
**********************

Let's assume that executable instance A depends on executable instance B:
    * The `exm::utils::DependencyType::RUNNING` dependency type means that when A is required to start, B will be started first. A is executed after B had reached the INITALIZING->RUNNING transition. This requires a dedicated thread waiting for the "running" report notification coming from each executable instance.
    * The `exm::utils::DependencyType::TERMINATED` dependency type means that when A is required to start, B will be started first. A is executed after B had reached the TERMINATING->TERMINATED transition. If B is in the TERMINATED/IDLE state with the "terminated" flag set, then the TERMINATED dependency is considered as resolved.

***********************************
Going through the dependency tree
***********************************

The dependency tree is described in the top down direction. When an executable instance is started, all instances it depends on will be naturally reached by recursion, as each instance (leaf) points to the other instances it needs. It is also needed to go through the tree in the other direction, when a resolver instance wants to notify the instance it depends on that it is e.g. ready or terminated.

As we can assume that the tree cannot be traversed in a bottom-up manner before it was traversed in a top-down manner, we can follow this strategy:  

When the `InstanceLifeLine` goes through the dependencies of an instance, it notifies them that they are resolver of this particular instance. Obviously, one resolver (or resolving instance) can resolve the dependency of several instances at a time. This down-to-top dependency is cleared as soon as the dependant instance doesn't run anymore. In this way it is possible to know how many and which dependencies are resolved by a particular instance at a given point in time.  

To achieve that, each `InstanceLifeLine` holds a resolution array of size `mfe::MAX_INSTANCES`. Each element contains the type of the resolution this particular instance resolves. Each time an instance dependent on this particular instance:
    * starts, it will be added into the array
    * terminates, it will be cleared from the array

######################
Startup and Shutdown
######################

***************************
Instance startup strategy  
***************************

    - When a start request is received for an executable instance, the LaunchCoordinator tries to change the state of the instance to STARTING. If this fails, that means that the instance is in a wrong state (e.g. already running) --> the start request can be ignored.
    - The LaunchCoordinator triggers a dedicated thread for this instance.

    - In the current instance's thread (`exm::scl::InstanceLifeLine`):  
        - all resolving instances are notified that the current instance needs them.
        - all resolving instances are started (if not already).
        - wait for all resolving thread's notification to be sent (blocking call).
        - When all notifications arrived, the executable can be executed (see: `exm::scl::Executor`).
        - If this was successful, then transit to state INITIALIZING. Notify dependent instances having a SIMPLE dependency.
        - Wait for the reception of a report from the application that it is running (means fully initialized). Go to RUNNING state and notify dependent instances having a READY dependency.
        - If ExM receives a STOP command before reaching INITIALIZING state, a cancellation flag is set. ExM would internally then call `exm::scl::Executor::terminate()` after the INITIALIZING state is reached. 

***************************
Instance shutdown strategy 
***************************

    - Wait for the end of the started instance (i.e. process) `exm::scl::Executor::WaitForTerminaton()` (blocking call). 
    - When A STOP request has been received for a particular executable instance issue SIGTERM signal  
    - When the process ends, go to the IDLE state.
    - If needed report errors (e.g. process ends because segmentation fault). 
    - Notify the dependent instances of the TERMINATED transition
    - clear the dependencies of this particular instance.
    - Tell the dependent executable to shutdown
    - Set the state back to IDLE

**********
Timeouts
**********

Executable instance start timeout:
    * starting point of the timeout is just after the successful fork() call.
    * target point of the timeout is when the RUNNING state is reached.

Executable instance stop timeout:
    * starting point of the timeout is just before SIGTERM has been sent.
    * target point of the timeout is when the IDLE state is reached.
