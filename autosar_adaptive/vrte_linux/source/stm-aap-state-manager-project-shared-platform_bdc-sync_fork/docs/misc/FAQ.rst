####
 FAQ
####

=================
STM configuration
=================

---------------------------------
Is the Statemanager ready to use?
---------------------------------

No. Statemanager is split into multiple parts.
 | The generic repository <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager> provides the framework to easily implement and integrate the project configuration
 | The project repository <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform> shall be used by projects to implement the project specific statemachine logic 

------------------------------------------------------------------
Is there a configuration tool to fully configure the Statemanager.
------------------------------------------------------------------

No. Up to ARA version 21-11 Statemanager is explicitly specified to exclude it from the ARXML configuration. The intention is to reduce the limitations of ARXML tooling and to maximize the freedom of the OEM's to specify statemachines.
Therefore the AdaptiveTooling cannot be used to fully configure the statemachines of the Statemanager.

------------------------------------------------------
What items are configurable via arxml Adaptive Autosar 
------------------------------------------------------
Statemanager takes some configuration from the machine manifest and the executable manifests. In our current implementation (R23-01) the following items are taken from the flatcfg-configuration:
 - Software Cluster
 - FunctionGroupNames
 - FunctionGroupStates for every of the defined FunctionGroups
 - FunctionGroupInterface availabity
 - FunctionGroupInitialState
 - RecoveryActions per FunctionGroup
 - NetworkHandleToFunctiongroupStateMapping (only kFullComm is supported)
 - NetworkHandleToInstanceID
 - several Timeoutvalues
   
   - fgmResponseTimeoutDuration               
   - prepareshutdownToShutdownTimeoutDuration 
   - afterRunTimer                            
   - ecuresetResponseTimeoutDuration          
   - cmResponseTimeoutDuration  

----------------------------------------
What parts of Statemanager are provided?
----------------------------------------

Diagram 1 shows which part of the delivery are provided as part of the the generic repository <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager> 
 | and which parts are provided as part of the project repository <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform>

.. image:: images/STM_project_vs_generic_1.PNG

Diagram 2 shows a more detailed view on the separate components.

* Interfaces are provided - if specified in ARA spec.
* All project specific interfaces and statemachines are in the responsibility of the project.

.. image:: images/STM_project_vs_generic_2.PNG

----------------------------------------------------
What parts are in the responsibility of the project?
----------------------------------------------------

The project needs to clarify the requirements for Statemanager with the customer. This include mainly - but not only - these tasks:
 - Clarify with the customer how the system shall behave
 - Clarify with Project Architects and ExM how your FunctionGroup design shall be
 - Which applications shall get started
 - How are they grouped
 - What states do these groups have
 - Define your state machines
 - Global states
 - FunctionGroupStates
 - ComponentStates
 - Define the events you need
 - From external

   - µC (car networks, DIO’s, BswM/RTE-Modes)
   - For the interaction between the STM state machines

See also 

Statemachines
-------------
**What statemachines can be used?**

The statemanager has been designed to interact with any kind of statemachine. Projects are free to choose their well known templates, or program the statemachines manually.

STM provides a simple Interface that needs to be implemented. 

* functional requirements
* accept events
* additional requirements
* provide the current state name - for tracing

 See also: :ref:`User documentation Plugin Handling<plugin-handling-user-doc-reference-label>`.
 
 Plugin - State Machine - How to implement and configure where the details are described.

What interface do statemachines have to implement?
--------------------------------------------------
..   See: ``libs/common/README.md``

Were can I find the documentation for the SMC
----------------------------------------------
The SMC is used as an example of how statemachines can easily be realized. Documentation can be found in ``STM_Overview.rst``


----------
 Questions
----------

1. Configuration
   1. [How do I group executables into FunctionGroups](#configuring-functiongroups)
2. Building
   1. [Necessary environment variable](README.md)
   2. [How to configure timeouts and component modes]
   3. How to add handling of a FunctionGroup

      1. [add interface to EventHandler]
      2. [add new statemachine to FunctionGroupManager]
      3. [check configuration of EXM]

   4. How to add statemachines for simple fields
   5. [Is it possible to use the ComponentClient interface without state management being integrated in the project?]
   6. [Limitation of CMake path length on Windows](#limitation-of-cmake-path-length-on-windows)

3. Integration

   1. [How do I ensure that STM process started successfully](#successful-startup)
   2. [The log shows "Waiting for MachineFG Startup" endlessly. What can I do?](#machinefg-in-error-state)
   3. [STM is not able to trigger a function group state change](#application-could-not-trigger-a-state-change)

-------
Answers
-------


-------------
Configuration
-------------

--------------------------
Configuring FunctionGroups
--------------------------

FunctionGroups represent an entity that provides a certain functionality.

To define different sub-functionalities, or different characteristics of the functionality different states of the FunctionGroup can be defined. These states define what executables of this FunctionGroup are running with what parameters and which are not running.

So if you are able to develop a maintainable and well-arranged state machine the grouping is OK.

If the state machine becomes too big and confusing, it's probably better to split the FunctionGroup.


------------
Integration
------------

------------------
Successful startup
------------------

During the startup STM performs the following operations:
1. Instantiate objects of all STM sub-components as well as Plugin Manager and configuration manager
2. After all the plugins, interfaces and sub-components have executed their respective initialization routines, Startup Manager waits for MachineFG state 'Startup' to be reached.
3. Once MachineFG is in state 'Startup', STM proceeds to trigger other FGs such as DefaultFG, PlatformFG to state 'On' or as configured in the Startup Manager.

This ascertains that all the core processes necessary for the Adaptive Platform are up and running. In case one or many processes are not successfully started, MachineFG transits to 'Error' State. In such a case, STM does not proceed to trigger other FGs such as DefaultFG to state 'On'. This can be seen in the logs reported by 'EXM' and 'STM'.

MachineFG in Error State
On getting a notification that MachineFG could not transit successfully to state 'Startup', STM would not proceed further with initialization. In this case, the DLT-Logs should be analyzed from 'EXM' to identify the failing processes. Only after the failing processes are repaired, can STM proceed further. In this regard, STM is tightly coupled via EXM to other Platform Processes.

Application could not trigger a state change

This might happen due to following reason:
1. External Interface is not configured for the said FG in ecucfg. Following is an example of a MODE_DECLARATION-GROUP with optional ADMIN-DATA to configure external interface.

.. code-block:: xml

   <MODE-DECLARATION-GROUP>
      <SHORT-NAME>DefaultFG</SHORT-NAME>
      <ADMIN-DATA>
         <SDGS>
            <SDG GID="RB:VRTE">
            <SDG GID="STM">
               <SDF GID="FGStateInterfaceAvailable">
                  <VALUE>1</VALUE>
               </SDF>
            </SDG>
            </SDG>
         </SDGS>
      </ADMIN-DATA>
      <INITIAL-MODE-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/DefaultFG/Off</INITIAL-MODE-REF>
      <MODE-DECLARATIONS>
         <MODE-DECLARATION>
            <SHORT-NAME>Off</SHORT-NAME>
         </MODE-DECLARATION>
         <MODE-DECLARATION>
            <SHORT-NAME>On</SHORT-NAME>
         </MODE-DECLARATION>
         <MODE-DECLARATION>
            <SHORT-NAME>Calibrate</SHORT-NAME>
         </MODE-DECLARATION>
         <MODE-DECLARATION>
            <SHORT-NAME>Verify</SHORT-NAME>
         </MODE-DECLARATION>
      </MODE-DECLARATIONS>
   </MODE-DECLARATION-GROUP>

If the Value is set to 0 the the external interface is disabled. If this section is not available or the Value is set to 1, then the interface is enabled.

2. External Interface plugin failed to load.

This could be seen in the STM Log reported as follows:

``Plugin not found or plugin type mismatch for function group external interface plugin``

This error is reported if the external interface plugin for the FG is not deployed on target or is corrupted.

``TriggerInOut Interface is not configured for <Name_of_function_group>``

This log is printed for all such FGs where the external interface is explicitly disabled in the ecucfg.

3. Application did not subscribe to the correct service instance offered by the interface.

Check the code of external interface plugin to find out the correct offered service instance id. This is normally done in ```createExternalInterfaces()``` function.

``// The argument of ara::com::InstanceIdentifier is the service instance id.std::unique_ptr<ara::sm::default_fg::skeleton::TriggerInOut_StateDefaultFGSkeleton> skelInstance{new ara::sm::default_fg::skeleton::TriggerInOut_StateDefaultFGSkeleton(ara::com::InstanceIdentifier("1"))};``

4. A request is already in process:
The TriggerInOut_State<FunctionGroup> does not allow multiple requests to be processed simultaneously. A request is deemed under processing until a final answer is sent (success or failed). 
A final is always sent within a defined timeout of 60s. This can be configured on per interface basis using the ```setResponseTimeoutDuration()``` function of ```CTriggerInOutWrapper``` class.
Until an answer is not sent, all incoming requests shall be rejected with the following log:

``"CTriggerInOutWrapper for <Function_group> Previous request already in progress"``