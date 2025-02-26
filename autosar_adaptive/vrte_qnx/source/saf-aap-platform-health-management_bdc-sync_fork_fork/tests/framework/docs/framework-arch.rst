.. _arch-binary-test-framework:

#################################
Binary Test Framework
#################################

.. uml:: framework-arch.puml
         :caption: Binary Test Framework Overview

The test framework setup consists of three different blocks:

   * Python Interface

     - The tests are written in python and make use of python classes for defining test input data
     - TedComPhmPlugin allows to define checkpoint flows and forwards those definitions to TED
     - TedExmPlugin allows to define process events and also forwards those definitions to TED
     - TedFacade is a wrapper around both the TedComPhmPlugin and the TedExmPlugin and allows to define event flows containing both checkpoint reports and process events

   * Tester Daemon (TED)
   
     - The TED is deployed to the target and started as a process
     - The process takes commands from the host machine via a socket connection
     - The commands are human readable strings like `fd cp 1 2`
     - There are some general commands implemented within TED (e.g. load/unload a plugin), but most commands are implemented by plugins
     - Currently there are two plugins: One for checkpoint reporting and one for Exm communication

   * PHM

     - The rb-phmd and the phmlib are the binaries under test
     - The phmlib is used by the phmtest TED Plugin for checkpoint reporting while the process-state-client library from exm is replaced by a mock library
     - The process-state-client mock library takes test input from the TED exm plugin

Tester Daemon (TED)
===================

The tester daemon consists of:

* TCP/IP socket communication to receive commands
* Plugin Interface to forward commands received from the socket to a plugin
* Generic commands to load/unload a plugin
* A central queue that can be used by multiple plugins to execute actions synchronously in a defined order

**Command Queue**

.. uml:: class-ted-command-queue.puml
       :caption: TED Command Queue API

Historically, plugins in TED have been completely independent. Mode dependency test cases created a need to synchronize actions that are implemented in two different plugins.
The command queue was created as a way to execute a sequence of events synchronously, even though the events are implemented in different plugins.
A command queue is a combination of a thread and a queue that is shared across TED plugins.
Different plugins can implement their own commands by implementing the *ICommand* interface.
These commands can be pushed to the command queue and once started, all commands are executed in their insertion order.
This allows to define test scenarios where a checkpoint is reported directly after a kRunning event even though two different plugins are involved.
To ease the use of the command queue in pytest, a plugin-independent python abstraction is introduced, the TedFacade.
This facade allows to define a single flow of events which may contain events that are implemented across multiple TED plugins. 

Exm Plugin
===========

The Exm Plugin behaves as a Execution Manager in binary tests and allows to define the test data for process-state-client library.
The process-state-client library provides two APIs towards PHM, the ProcessStateClient API and ProcessDataBase API.
The test data is provided by the Python infrastructure via TED commands which are forwarded to the Exm Plugin.
Multiple shared memories are created to allow data exchange between the TED plugin and the mocked process-state-client library:

* One shared memory for implementing the data exchange of PosixProcesses (ProcessStateClient)
* Two shared memories for maintaining a data structure for controlling failure injection, one for ProcessStateClient, one for ProcessDataBaseClient

Notice that exm plugin needs to create the shared memories before phmd starts.

The plugin library provides the following commands:

- **pp <asrPath> <stateid> <fgstatePath>** To publish a process change. The paths are resolved to exm ids within the mocked process-state-client library
- **pe <errorSourceId> <errorCodeId>** To trigger an error for ProcessStateClient or ProcessDataBaseClient interface

**Exm Mapping information**

The ProcessDataBaseClient provides an API to retrieve a mapping between AUTOSAR Paths and ids assigned by Exm.
While the AUTOSAR Paths are used in the PHM configuration, the process events received from ExM refer to ids instead.
A mapping needs to be provided in the process-state-client library implementation.

Instead of manually defining a mapping and making this available via e.g. shared memory, the mapping table is build on the fly. 
The pytest interface allows to define process events using AUTOSAR paths and those paths are mapped to automatically assigned 
ids within the process-state-client library implementation. A mapping table is maintained where an id is generated whenever a
new AUTOSAR path is encountered. Future requests for the same AUTOSAR paths will be answered with the same Exm Id from the mapping table.

.. uml:: exm_plugin_detailed.puml 
     :caption: Data flow from TED ExM plugin to phmd


The Exm Plugin provides failure injection capabilities to return errors / invalid values to Phm via the following APIs:

* ProcessStateClient::Init()
* ProcessStateClient::GetNextChangedPosixProcess()
* ProcessDataBaseClient::Init()
* ProcessDataBaseClient::GetFunctionGroupStateIdsByNames()
* ProcessDataBaseClient::GetProcessIdsByNames()
* ProcessDataBaseClient::GetIdByProcess()

The failure injection shall be set before phmd process is started, since most of above methods are called during the phmd startup process.

.. uml:: exm_plugin_failure_injection.puml
     :caption: Data flow from TED ExM plugin to phmd


Phmtest Plugin 
==============

The PHM (Platform Health Management) test plugin is a shared library, which can be dynamically loaded by the tester daemon to enhance the daemon's functionality. The functionality which is provided is to mimic a customer application which makes use of the AUTOSAR PHM API and which behavior can be controlled by the user during the runtime. Therefore, the user has to send commands to the tester daemon.
For more information about the tester daemon, refer to the repository saf-tester-daemon.

The plugin library provides the following commands:

* **1** connects to the PHM daemon.
* **2** disconnects from PHM daemon.
* **3 \<status\>** services the health channels with status \<status\>. \<status\> can be "ok" for OK or "nok" for not OK.
* **4** shows PHM specific configurations.
* **tc** creates a thread. If successful, the ID of the thread is returned.
* **tt \<threadId\>** terminates the thread with ID \<threadId\>.
* **ti \<threadId\>** gets the status of the thread with ID \<threadId\>.
* **fd cp \<partFlowId\> \<checkPointId\>** adds a checkpoint with ID \<checkPointId\> to the partial flow simulation with ID \<partFlowId\>. \<checkPointId\> must be in range from 0 to 2^32-1.
* **fd cpr \<partFlowId\> \<checkPointId-Start\> \<checkPointId-End\>** adds multiple check points to the partial flow simulation with ID \<partFlowId\>. The checkpoints are given as a range of IDs from \<checkPointId-Start\> to \<checkPointId-End\>. \<checkPointId-Start\> and \<checkPointId-End\> must be in range from 0 to 2<sup>32</sup>-1.
* **fd dly \<partFlowId\> \<delay\> \<isDelaydefault\>** adds a delay of \<delay\> ms into the partial flow simulation with ID \<partFlowId\>. If \<isDelaydefault\> is true ("1"/"T"/"t") then the default delay between two checkpoints is defined. \<delay\> must be in the range from 0 to 65535. The default delay after loading this plugin library is 0 ms.
* **fd act \<flowId\> \<partFlowId\> \<duration\>** adds an activation of the partial flow simulation with ID \<partFlowId\> for the duration of \<duration\> ms to the flow simulation with ID \<flowId\>.\<duration\> must be in range from 0 to 65535. If \<duration\> is 0 the command has no effect. Note: Duration setting is not yet supported!
* **fd res \<flowId\> \<type\> \<id\>** adds a reset of the activation or loop given by activation/loop ID \<id\> of the flow simulation with ID \<flowId\>. If \<type\> is 0 an activation is addressed and if \<type\> is 1 a loop is addressed. A value \>1 is treated as invalid.
* **fd pau \<flowId\> \<duration\>** adds a pause of \<duration\> ms into the flow simulation with ID \<flowId\>.\<duration\> must be in range from 0 to 65535. If \<duration\> is 0 the command has no effect.
* **fd loo \<flowId\> \<number\> \<labelId\>** adds a loop into the flow simulation with ID \<flowId\>. The loop is done \<number\> of times beginning at label with ID \<labelId\>. \<labelId\> must be in range from 0 to 255. \<number\> must be in range from 0 to 65535.
* **fd mrk \<flowId\>** adds a label/mark into the flow simulation with ID \<flowId\>. The ID of the created label is returned to the caller. The number of labels is limited to 256 per flow simulation.
* **fc f \<flowId\>** clears the flow simulation with ID \<flowId\>.
* **fc p \<partFlowId\>** clears the partial flow simulation with ID \<partFlowId\>.
* **fi f <flowId\> \<pretty\>** shows information of the flow simulation with the ID \<flowId\>. If \<pretty\> is true ("1"/"T"/"t") then the output is formatted in a pretty way.
* **fi p \<partFlowId\> \<pretty\>** shows information of the partial flow simulation with ID \<partFlowId\>. If \<pretty\> is true ("1"/"T"/"t") then the output is formatted in a pretty way.
* **fs \<threadId\> \<flowId\> \<instanceId\>** starts the program flow simulation with ID \<flowId\> at thread with ID \<threadId\>. The Supervised Entity with ID \<instanceId\> does the connection to the PHM daemon. Possible values of \<instanceId\>:

  - 0: Supervised Entity 0, prototype 0
  - 1: Supervised Entity 0, prototype 1
  - 2: Supervised Entity 1, prototype 0
  - 3: Supervised Entity 1, prototype 1

* **fe \<threadId\>** stops the running program flow simulation which is assigned to the thread with ID \<threadId\>.
* **fl \<threadId\>** leaves the currently active step of the running program flow simulation which is assigned to the thread with ID \<threadId\>.
* **tst \<threadId\> \<data\>** performs a simple thread test. The test is performed on the thread with ID \<threadId\>. The input data for the test algorithm is given by \<data\>.
* **fdq dly \<delay\>** Adds a delay in ms to the central command queue.
* **fdq cp \<checkpointid\>** Adds a checkpoint report for the given checkpointid as a command to the central command queue.
* **fdq busywait \<timeInms\>** Adds a busy wait in ms to the central command queue.

**Example**

To load the PHM test plugin and to provoke a PHM deadline supervision event due to reporting the start check point (ID = 11) twice without violating the min. (50 ms) and max. deadline limit (70 ms) you have to do something like:

* `1 librb_phmtest.so phmt` (see description of tester daemon)
* `phmt` (see description of tester daemon)
* `phmt.fd cp 0 11`
* `phmt.fd dly 0 50 F` (add 50 ms delay to avoid violation of min. limit)
* `phmt.fd cp 0 11`
* `phmt.1`
* `phmt.fd act 0 0 100`
* `phmt.tc` -> returns the assigned thread ID, named \<tid\> in the following
* `phmt.fs <tid> 0 0`



Scenarios
=========

****************************************************************
1. Send checkpoints to PHM with phmtest plugin (legacy solution)
****************************************************************

Historically, phmtest was the only plugin so there was no need for synchronization across different plugins.
Therefore, checkpoints are reported directly by the plugin without any usage of a command queue or a plugin abstraction.

.. uml:: scenario1_phmtest_checkpoint.puml
         :caption: Scenario 1: Checkpoint reporting (legacy)

*******************************************************
2. Using ted facade to use multiple plugins in parallel
*******************************************************
New tests will use the TedFacade as interface to define plugin independent event flows, where individual events are forwarded to their respective plugin.
The events are synchronized using the TED Command queue.

.. uml:: scenario2_ted_facade.puml
         :caption: Scenario 2: Combined usage of multiple plugins via TED facade


Classes
=======

****************
Python Interface
****************

**TedExmPlugin**

.. automodule:: ted_exm_plugin
    :members:
    :undoc-members:
    :show-inheritance:

**TedComPhmPlugin**

.. automodule:: ted_com_phm_plugin
    :members:
    :undoc-members:
    :show-inheritance:

**TedFacade**

.. automodule:: ted_facade
    :members:
    :undoc-members:
    :show-inheritance:

**TedCom**

.. automodule:: ted_com
    :members:
    :undoc-members:
    :show-inheritance:

**************
TED ExM plugin
**************

**PosixProcessCmd**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1PosixProcessCmd__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::PosixProcessCmd
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

.. doxygenenum:: bosch::vrte::saf::phm::ProcessErrorSource
   :project: Platform_Health_Management

**ProcessErrorInjectionCmd**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1ProcessErrorInjectionCmd__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::ProcessErrorInjectionCmd
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

**ProcessStateServer**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1ProcessStateServer__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::ProcessStateServer
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

**ProcessDatabaseServer**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1ProcessDatabaseServer__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::ProcessDatabaseServer
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


**CExmPlugin**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1CExmPlugin__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::CExmPlugin
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

******************
TED phmtest plugin
******************

**CheckpointCmd**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1CheckpointCmd__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::CheckpointCmd
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

**BusyWaitCmd**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1BusyWaitCmd__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::BusyWaitCmd
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


**CFlowPartSimulation**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1CFlowPartSimulation__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::CFlowPartSimulation
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


**CFlowSimulation**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1CFlowSimulation__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::CFlowSimulation
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


**CPhmPlugin**

.. image:: ../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1phm_1_1CPhmPlugin__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::phm::CPhmPlugin
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management
