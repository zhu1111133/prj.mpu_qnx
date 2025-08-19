###############################
Features / Main functionalities
###############################

***************************
Implemented features
***************************

The Execution Management Functional Cluster is responsible for controlling the start-up and shutdown of Adaptive Applications in the scope of Function Group state transitions and for managing their run-time execution. To this end Execution Management is responsible for:
    * **Adaptive Application Control** – how to start application instances, i.e. process creation and configuration, as well as trace their complete lifecycle, from initializing them -at code and resource level- until stopping them and releasing resources. This is done via well defined Process-States and Execution-States internally mapped by Execution Management to each process.
    * **Function Group State Management** – when to start/stop application instances, i.e. responding to function group state change requests.
    * **Resource management** – configuring and, where appropriate, policing resource constraints on CPU and memory.
    * **Load and reload configuration** - Load the project specific configuration during startup and also at run-time in scope of an update session.
    * **Error reaction** - detect any unexpected behavior from its spawned processes during and after state transitions. Log and/or report the errors to State Management. In the same manner, report errors and transit to error-state if missconfiguration is detected.
    * **Monitoring of EXM daemon by PHM daemon** – execution management adds checkpoints to the periodic process and notifies the Platform Health Management daemon of the checkpoint via SupervisedEntity each time the point is passed.
    * **Process State for PHM** – the Execution Management notifies Platform Health Management of the process status, and Platform Health Management starts and stops process monitoring.

==================================
Adaptive Application Control
==================================

An Adaptive Application fulfils one or more user requirements, but each application is not itself simply a single entity. Rather it is a Software Package consisting of executable code, program data and meta-information. The meta-information tells Execution Management how and when to control application execution.

Generically, the meta-information uses by Execution Management is contained in manifests defined in ARXML. The Adaptive AUTOSAR methodology does not envisage the use of ARXML on the Machine itself but rather the generic ARXML manifest is processed into an implementation specific form for use by Execution Management. For xAAP the processed form comprises data-based configuration collected from the Machine and Execution manifests.

Within the Adaptive Platform, Execution Management is responsible for control of all Adaptive Application instances whether they are platform-level applications provided by the AUTOSAR platform provider, i.e. part of xAAP itself, or user-level applications that comprise the functional behaviour of systems.

An instance of an Adaptive Application is represented by a Modelled Process in the ARXML configuration which, in turn, is represented by an Instance object in the Execution Management deployment.
Each instance can be assigned to be active in different function group states, have different startup parameters, different process control timeouts, etc. The running instance in the OS is a posix process.

==================================
Function Group State Management
==================================

Execution Management also provides control of function group states within the Adaptive Machine. The request of any state transition besides the /FunctionGroups/MachineFG/Startup can be done only via the StateClient API between State Management and Execution Management.

For example the Update and Configuration Management Function Cluster might request a specific function group state to stop applications it is about to update. This request is done via the State Manager towards the Execution Manager.

==================================
Resource Management
==================================

Execution Management can optionally configure resource control, e.g. CPU budgets, for Adaptive Application Instances. Note that reflecting the Functional Cluster architecture, resource management is configured by Execution Management but policed at run-time by the Operating Systems – therefore Execution Management requires support from the OS for this feature to work.

==================================
Load and reload configuration
==================================

As previously mentioned, each project specific configuration is deployed into the target as processed manifests (e.g. binary files). During the start-up of the Execution Management this configuration is loaded and parsed. So that the Execution Management can retrieve any information about the existing: Software Clusters, Function Groups and States, Processes and their start up configurations.

During an update session, updating the project configuration may be part of the update campaign. In this case, the Functional Cluster Update and Configuration Management will inform Execution Management to reload the new/updated processed manifest, which have been deployed by the Update and Configuration Management during run-time. The Execution Management will then reload and update the project configuration accordingly.

==================================
Error reaction
==================================

The Execution Management implements the error reaction based on the implemented AUTOSAR specifications. Additional log messages shall help the user to detect easilier the causing problem.

It is possible to defined customized error handling. This is done inside the ErrorHook using a C++ API.

==================================
Monitoring of EXM daemon by PHM daemon
==================================

Execution management adds checkpoints to the periodic process and notifies the PHM daemon of the checkpoint via SupervisedEntity each time the point is passed.

The PHM daemon uses alive supervision, which is one of the monitoring functions of the PHM daemon, to monitor checkpoint notifications from execution management and check whether the notification interval is within an acceptable range.

***************************
Planned features
***************************

* **Parallel state transition requests support** - EXM shall support parallel FunctionGroupState transition requests coming from STM via the StateClient API.
* **Partial configuration reload** - During an update session, only the configuration for the software cluster requested by UCM is reloaded, instead of the entire configuration.
