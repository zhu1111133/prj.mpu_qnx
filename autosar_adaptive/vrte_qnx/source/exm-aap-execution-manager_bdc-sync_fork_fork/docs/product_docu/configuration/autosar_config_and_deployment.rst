.. _`exm-autosar-config`:

***********************
Resource Groups
***********************

.. warning:: As of July 2024, resource groups are not yet implemented in ExM.

Resource groups are part of the AUTOSAR concept of resource management. Resource groups defined in the current standard deal with only two attributes: cpu usage and memory usage. 

Within xAAP, the creation and configuration of resource groups is done in the Execution Manifests and Machine Manifest.

Execution Management supports the configuration of run-time budgets for Adaptive Application instances.

At run-time the OS ensures that the Application Instance, i.e. processes, mapped to the resource group have at least the minimum CPU budget. Likewise, the OS ensures that the processes in the group use no more than the maximum CPU time. Maximum values can be configured in the Execution and Machine Manifest.

Resource Group 0 is the OS System group – and is the group used by default for otherwise unallocated Application instances. Initially the System group has 100% of the available CPU time. Each "minimum" budget that is allocated to a new resource group subtracts from the time reserved for the System group.

.. note:: Unassigned Application Instances are implicitly part of the OS default System resource group and this in the same group as Execution Management itself.

Designing budgets therefore requires a balance between guaranteeing that enough time is available (the "minimum") and ensuring that CPU time is not wasted if a group does not consume minimum budget.


*****************************
Schedule and priority policy
*****************************

The ExM is partially statically configured in the ExMConfig.so shared library which is loaded by ExM Daemon at its start. 
Scheduling policy and priority of the ExM Daemon are part of this static configuration. 

- The scheduling policy and priority of the ExM process itself can be defined in the ExMConfig library. 
  Once configured, these settings are used as default values ​​for child processes of exmd.

- For the child processes, dedicated scheduling policy and priority can be defined in the ARXML.


For more information about ExMConfig library see:
  :ref:`exm-daemon-config`.

**Setting scheduling policies and priorities can have a big impact on overall system behavior, so change these parameters with care!**


.. _`core_affinity_configuration`:

**************
CoreAffinity
**************

The CoreAffinity configuration in the xAAP platform behaves as follows:

+------------------------------+--------------------------------+--------------------------------------------------------+
| Process configuration        | QNX                            | Linux                                                  |
+==============================+================================+========================================================+
| No CoreAffinity configured   | All cores set in the process cpu mask                                                   |
+------------------------------+--------------------------------+--------------------------------------------------------+
| CoreAffinity configured      | Process cpu mask based on ProcessToMachineMapping.shallRunOn (see :need:`SWS_EM_02104`) |
+------------------------------+--------------------------------+--------------------------------------------------------+
| Inherit parent cores-mapping | The exm daemon does not inherit its cpu-mask to its children-processes                  |
+------------------------------+--------------------------------+--------------------------------------------------------+

Please consider the incomplete functionality depicted here: :ref:`Incomplete functionalities<incomplete_functionalities>`, ticket ID #20435.

.. _`config_uid_gid_sgid`:

******************************
Configure UID, GID and SGID
******************************

.. note::
  Please refer to the xAAP Security Manual for more details about mandatory file permissions, uMask,
  and integration hints needed for the execution management, as well as its interactions with the other
  platform daemons and applications.

  - Link to the developer_manual_ section.
  - Link to the integration_manual_ section.

.. _developer_manual: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-SystemArchitecture/security_manual/latest/docs/developer_manual/EXM.html
.. _integration_manual: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-SystemArchitecture/security_manual/latest/docs/integration_manual/EXM.html


- UID and GID are access control parameters, and UID and GID can be set for each process.
- When a UID and GID are set for a process, the process gains user and group access rights corresponding to the set UID and GID.
- Note that these two values are mandatory, otherwise the process will not be started by the EXM daemon (see :need:`SWS_EM_EXT_184465` and :need:`SWS_EM_EXT_216708`)

- To set UID and GID for a process, ARXML must be used.
- As an example, if UID and GID are set to 1000, ARXML should have the following configuration.

.. code-block:: xml

    <PROCESS>
      <SHORT-NAME>process_A</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="VRTE">
            <SD GID="uid">1000</SD>
            <SD GID="gid">1000</SD>
          </SDG>
        </SDGS>
      </ADMIN-DATA>

..

Additionally it is possible to add one or more supplementary groups to a process. This is an optional configuration which shall be done in ARXML as well.
Here an example:

.. code-block:: xml

    <PROCESS>
      <SHORT-NAME>process_A</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="VRTE">
            <SD GID="uid">1000</SD>
            <SD GID="gid">1000</SD>
            ...
            <SD GID="sgid">2000</SD>
            <SD GID="sgid">3000</SD>
          </SDG>
        </SDGS>
      </ADMIN-DATA>

..

The following diagram shall show an example for the expected behaviour between created resources from different processes.

.. uml:: ../diagrams/uid_gid_sgid_configuration.puml


.. _`config_max_polling_time`:

******************************
Configure MAX_POLLING_TIME
******************************

- MAX_POLLING_TIME is the maximum polling time for periodic processing used by the Execution Management.
- The MAX_POLLING_TIME value shall define the largest allowed interval to wait before sending an alive supervision Checkpoint.
- The value set for MAX_POLLING_TIME must be changed according to the AliveSupervision setting.
- If MAX_POLLING_TIME is not configured, the Execution Management will adopt a default value of 0.4 second.
- As an example, if MAX_POLLING_TIME is set to 0.5 second, ARXML should have the following configuration.
- Check the PHM documentation for the settings on the PHM side.

.. code-block:: xml

    <PROCESS>
      <SHORT-NAME>name of the Execution Management process</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="xAAP">
            <SD GID="MAX_POLLING_TIME">0.5</SD>
          </SDG>
        </SDGS>
      </ADMIN-DATA>
      <FUNCTION-CLUSTER-AFFILIATION>EXECUTION_MANAGEMENT</FUNCTION-CLUSTER-AFFILIATION>

..

.. _`deploy-project-specific-config`:

*******************************************************
Deploying project specific configuration in the target
*******************************************************

xAAP Execution Management supports one mechanism for generation of the processed Execution Manifests files for use on the Target ECU: data-based configuration. The latter supports updates of the Adaptive Platform instance without rebuilding Execution Management through updates of the configuration data.

The Execution Management daemon ( exmd ) loads the configuration at runtime via FlatBuffers.

The processed configuration is contained within binary file(s). One binary file per configured Software Cluster.

.. note::

    Execution Management only starts registered Adaptive Applications. Failure to create and register an Instance object for each application instance will result in the application not being started.


*****************************
ThreadClient Configuration
*****************************

ThreadClient provides a simplified interface and makes thread creation and configuration easier.

The usage of the ThreadClient needs 2 parts: ARXML configuration and cpp implementation in the specific Application.


ThreadClient has the ability to create threads by specifying thread attributes.

The attributes that can be set in the ExecutionManifest for a specific startup configuration of a process is a follows.

+-------------+---------+------------------------------------------------------------------------------------------------------+
| attributes  | Format  | Description                                                                                          |
+=============+=========+======================================================================================================+
| namePrefix  | string  | Prefix for thread name.                                                                              |
+-------------+---------+------------------------------------------------------------------------------------------------------+
| runmask     | number  | | Mask of cores used by the thread.                                                                  |
|             |         | | e.g. runmask:3=use 1,2cores                                                                        |
+-------------+---------+------------------------------------------------------------------------------------------------------+
| policy      | string  | Thread scheduling policy. Only the values "SCHED_FIFO", "SCHED_RR", and "SCHED_OTHER" can be set.    |
+-------------+---------+------------------------------------------------------------------------------------------------------+
| priority    | number  | Thread scheduling priority. The priority that can be set may vary by policy and platform.            |
+-------------+---------+------------------------------------------------------------------------------------------------------+
| stacksize   | number  | Thread stack byte size. The maximum value varies depending on the execution environment.             |
+-------------+---------+------------------------------------------------------------------------------------------------------+


This thread attribute can be specified by environment variables.

Environment variables are written in json format and specified in ExM Manifest.

.. code-block:: xml

    <STARTUP-CONFIG>
      <SHORT-NAME>Process_A_StartupConfigSet_process_A_StartupConfig</SHORT-NAME>
        <ENVIRONMENT-VARIABLES>
          <TAG-WITH-OPTIONAL-VALUE>
            <KEY>EXM_PROC_THREAD_ATTRIBUTE_AllAttrSet</KEY>
            <VALUE>{"namePrefix":"SetA","runmask":2,"priority":1,"stacksize":524288,"policy":"SCHED_FIFO"}</VALUE>
          </TAG-WITH-OPTIONAL-VALUE>
        </ENVIRONMENT-VARIABLES>
      </STARTUP-CONFIG>

..

Environment variables that specify attributes are written in the format "EXM_PROC_THREAD_ATTRIBUTE_XXXX".

The environemental variables are parsed by the EXM daemon, but the ThreadClient constructor is to be used in any AUTOSAR Application using the ThreadClient APIs.

By specifying "XXXX" as the first argument of the thread class constructor, it can be matched with the attribute specified by the environment variable.

The constructor arguments for thread client have the following specifications.

+-------------------+--------------+-------------------------------------------------------------------------------------------+
| Parameters (in)   | Type         | Description                                                                               |
+===================+==============+===========================================================================================+
| threadAttrRef     | const char*  | Environment variables that specify thread attributes.                                     |
+-------------------+--------------+-------------------------------------------------------------------------------------------+
| threadNameSuffix  | const char*  | | It is combined with the attribute "namePrefix" to become the thread name.               |
|                   |              | | e.g. SetA/QTThread                                                                      |
+-------------------+--------------+-------------------------------------------------------------------------------------------+
| fnc               | Function&&   | Functions executed in threads.                                                            |
+-------------------+--------------+-------------------------------------------------------------------------------------------+
| args              | Args&&       | Arguments passed to a function executed in a thread.                                      |
+-------------------+--------------+-------------------------------------------------------------------------------------------+

An example of thread generation is shown below.

.. code:: C++

    // create thread_A
    ::bosch::vrte::exm::Thread thread_A("AllAttrSet", "QTThread", &threadMainFunction, Attr);

..


For details on ThreadClient, see the link below.

:need:`SC_EXM_THCLT`


.. note::

    Attributes have the following restrictions.

    If violated, thread generation may fail or unintended behavior may occur.

    - Max length of thread name varies depending on the execution environment.
      It is 16 bytes on Linux and 100 bytes on QNX.
    - Max length of environment variable is 100 bytes including "EXM_PROC_THREAD_ATTRIBUTE_".
    - The stack size is increased by PTHREAD_STACK_MIN in the ThreadClient library.