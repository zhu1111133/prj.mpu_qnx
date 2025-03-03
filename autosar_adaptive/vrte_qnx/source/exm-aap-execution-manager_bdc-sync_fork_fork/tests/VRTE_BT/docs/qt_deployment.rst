.. _`deployment_files_for_qts`:

Deployment of executables, manifests and libraries
---------------------------------------------------

.. note::

    - based on the project, use the respective Adaptive tools

.. note::
    - Note that some of the following paths are absolute paths!
    - These QTs are design to work with the XAAP test-framework.

.. warning::
    - Only the most relevant files needed by the Execution Manager are depicted in this chapter.
    - All the files needed for running the PyTatoo test framework are not mentioned here.

Deployment of common libraries and headers
===========================================

- The xAAP libraries and headers needed by the Execution Management daemon have to be present before running the daemon and therefore before executing any binary test.
- The location within the xAAP test framework is <prefix>/lib and <prefix>/include, where <prefix> is as for the current release /opt/vrte.
- The common libraries and headers are
    - those produced by the dependent modules from the Execution Manager, e.g. core-types, log-framework, Flatbuffers, etc.
    - those from the Execution Management repository: ExecClient, StateClient, ProcessStateClient

.. note:: The ExecClient, StateClient, ProcessStateClient API implementations are compiled once and there is no need to deploy them in each directory test.

.. note:: The LD_LIBRARY_PATH when starting the Execution Manager daemon shall point to the location of those libraries!!

Example of some libraries and include directories:

.. line-block::

    /opt/vrte/
    ├── lib/
        ├── librb-ara-exec-state-client.so
        ├── librb-state-client.so
        ├── librb-ara-exec.so
        ├── libxaap-processstate-client.so
        ├── libcore-types.so
        ├── libflatcfg.so
        ├── librb-dlt.so
        ├── librb-aralog-if.so
        ...
    ├── include/
        ├── ara/core/*.h
        ├── flatcfg/*.h
        ├── ara/exec/*.h
        ├── ara/log/*.h
        ...


Deployment of daemons executables for the binary tests - common location
=========================================================================

- Each BT and QT needs to run the exact same daemon (from the executable point of view).
    - Therefore there is no need to deploy them several times in the Qemu target.

.. note:: The two daemons needed as for the current release r23-06 are the exm daemon and the dlt daemon

.. note:: The only part which changes from QT to QT is the configuration, but not the executable

- The location of the daemons in the xAAP project is as for the current release (prefix: /opt/vrte ):

.. line-block::

    /opt/vrte/
    ├── exm-aap-execution-manager/bin/rb-exmd
    ├── dev-aap-dlt/bin/rb-dltd

.. warning::
    In order to reduce unnecessary dependencies, the stm daemon, phm daemon and ucm daemon are not used.
    Instead processes are created mocking the needed APIs.


QT/BT specific files and directory structure
=============================================

- Each BT/QT needs:
    - Flatbuffers configuration for the EXM daemon and DLT daemon
    - Flatbuffers configuration related to LOG for all processes (including EXM daemon and DLT daemon)
    - Executables for the processes, which lifecycle is handled by the exm daemon.
    - STM daemon mock, for requesting FunctionGroup state transitions and retrieving errors (StateClient API).
    - (optional) some BTs/QTs will need a PHM daemon mock, using the ProcessStateClient API.
    - (optional) some BTs/QTs will need the UCM daemon mock, using the UcmTrigger API.
    - Reference to the ExMConfig.so library, where some customized configuration can be added based on the necessities of the BT/QT.

===================================
Directory structure for each QT/BT
===================================

- {QT_ID} is the name of each QT/BT. Eg. 070020_ExM_execution_states_QT, 070032_ExM_termination_timeout_QT, etc.

Example for QT 000000_dummy_example, 2 processes, 1 stm_daemon_mock, 1 SwCluster (SWCL_ExM_QT) and one adaptive machine (qt_am_machine).

.. line-block::

    /opt/vrte/
    └── tests/VRTE_BT/
        └── 000000_dummy_example/
            ├── apps/
                ├── process_A/
                    ├── bin/
                        └── process_A_000000
                    └── etc/ecu-cfg/ar-21-11/
                        └── log_process_a__SWCL_ExM_QT_flatcfg.bin
                ├── process_B/
                    ├── bin/
                        └── process_B_000000
                    └── etc/ecu-cfg/ar-21-11/
                        └── log_process_b__SWCL_ExM_QT_flatcfg.bin
                └── stm_daemon_mock/
                    ├── bin/
                        └── stm_daemon_mock_000000
                    └── etc/ecu-cfg/ar-21-11/
                        └── log_stm_daemon_mock__SWCL_ExM_QT_flatcfg.bin
            └── daemons/
                ├── dlt/
                    └── etc/ecu-cfg/ar-21-11/
                        ├── dltd__qt_am_machine_flatcfg.bin
                        └── log_dltd__SWCL_ExM_QT_flatcfg.bin
                └── exm/
                    └── etc/ecu-cfg/ar-21-11/
                        ├── exm__SWCL_ExM_QT_flatcfg.bin
                        ├── log_rb_exmd__SWCL_ExM_QT_flatcfg.bin
                        └── phm_rb_exmd__SWCL_ExM_QT_flatcfg.bin

.. _`link_exmconfig_with_qt`:

====================================================
Linking to needed libExMConfig.so library per BT/QT
====================================================

- Since the libExMConfig.so library is part of a specific project configuration, it cannot be treated as a common library like e.g. ExecClient API.
- The libExMConfig.so library allows to configured a specific project (QT/BT) with:
    - specific schedule policies and priorities for the exm daemon itself
    - customized behaviour for errors using the ErrorHooks
    - usage of the QNX Security Policy (only compatible for QNX targets)
- On the other hand, the same libExMConfig.so library can be used by more than one BT/QT.

.. note:: E.g. all QTs related to AUTOSAR SWSs are using the same libExMConfig.so library.

**Rules**

- Each new ExMConfig configuration has to be configured separately in the EXM repository.
- Each new ExMConfig has to be deployed in the Qemu target in a unique place.
- Before starting the EXM daemon, the LD_LIBRARY_PATH shall be expanded pointing to the location of the libExMConfig.so, which is needed for the specific BT/QT to be run.

.. warning::
    Deploying more than one libExMConfig.so library in the same target directory, or adding the paths of more than one libExMConfig.so in the 
    same LD_LIBRARY_PATH will stop the startup phase of the EXM daemon!

**Directory structure in the EXM repository**

.. note:: Each ExMConfig configuration has to be done in a separated directory under tests/VRTE_BT/ExMConfigs.

.. note::
    - Different ExMConfig configurations will are needed in order to test the extended EXM requirements, e.g.:
        - schedule policy and priority for exm daemon
        - QNX security policy

Example of directory structure having different ExMConfig configurations.

- Fictive examples for:
   - creating an ExMConfig to make EXM daemon running with the RoundRobin schedule policy.
   - creating an ExMConfig to make EXM daemon running with the FIFO schedule policy.
   - creating an ExMConfig to make EXM daemon using a specific QNX security policy.

.. line-block::

    exm-aap-execution-manager/
    └── tests/
        └── VRTE_BT/
            └── ExMConfigs/
                ├── default_config/        <-- Used as for now in all QTs testing AUTOSAR SWS requirements
                    ├── src
                        ├── ErrorHook.cpp
                        ├── ExMConfig.cpp
                        └── ExMConfig.hpp
                    └── CMakeLists.txt
                ├── round_robin_sched/     <-- Fictive example
                    ├── src
                        ├── ErrorHook.cpp
                        ├── ExMConfig.cpp  <-- implementing RoundRobin schedule and priority in ExMConfig::get_em_sched()
                        └── ExMConfig.hpp
                    └── CMakeLists.txt
                ├── fifo_sched/            <-- Fictive example
                    ├── src
                        ├── ErrorHook.cpp
                        ├── ExMConfig.cpp  <-- implementing FIFO schedule and priority in ExMConfig::get_em_sched()
                        └── ExMConfig.hpp
                    └── CMakeLists.txt
                └── qnx_security_policy/   <-- Fictive example
                    ├── src
                        ├── ErrorHook.cpp
                        ├── ExMConfig.cpp  <-- implementing QNX Security Policy in ExMConfig::getISecurityPolicy()
                        ├── ...            <-- in case more files are needed
                        └── ExMConfig.hpp
                    └── CMakeLists.txt


**Directory structure in the target**

Example of a directory structure having different libExMConfig.so libraries in the target.

- Fictive examples for:
   - creating an ExMConfig to make EXM daemon running with the RoundRobin schedule policy.
   - creating an ExMConfig to make EXM daemon running with the FIFO schedule policy.
   - creating an ExMConfig to make EXM daemon using a specific QNX security policy.

.. line-block::

    /opt/vrte/
    └── exm-aap-execution-manager/
        └── lib/
            ├── default_config/
                └── libExMConfig.so  <-- Used as for now in all QTs testing AUTOSAR SWS requirements
            ├── round_robin_sched/
                └── libExMConfig.so  <-- Fictive example
            ├── fifo_sched/
                └── libExMConfig.so  <-- Fictive example
            └── qnx_security_policy/
                └── libExMConfig.so  <-- Fictive example

=============================================
Referencing a specific ExMConfig within a QT
=============================================

Since several QTs can make use of the same *ExMConfig* library, they need to reference it, in order to expand the LD_LIBRARY_PATH with
the location of the needed *ExMConfig* library.

**Rules:**

1. If the QT is using the default *ExMConfig* library (e.g. all QTs from AUTOSAR requirements), there is nothing to do!
2. If a customized *ExMConfig* is needed, then a mapping *QT-name with ExMConfig-name* has to be provided in the file `tests/VRTE_BT/pytest_with_fixtures/BT/test_EXM_QTs_fixtures.py`

**Example for customized *ExMConfig* development in the EXM repository**

.. line-block::

    exm-aap-execution-manager/
    └── tests/
        └── VRTE_BT/
            └── ExMConfigs/
                ├── qnx_security_policy/  <-- customized ExMConfig
                    ├── src
                        ├── ErrorHook.cpp
                        ├── ExMConfig.cpp
                        └── ExMConfig.hpp
                    └── CMakeLists.txt

**Mandatory deployment location of the ExMConfig from previous example**

.. line-block::

    /opt/vrte/
    └── exm-aap-execution-manager/
        └── lib/
            └── qnx_security_policy/
                └── libExMConfig.so  <-- deployed customized ExMConfig in target

**QT referencing the customized ExMConfig library**

file: `tests/VRTE_BT/pytest_with_fixtures/BT/test_EXM_QTs_fixtures.py`

.. code::

    customized_ExMConfigs = {
                            '000000_dummy_qnx_example' : 'qnx_security_policy',
                            }

..

**Result**

- before running the QT 000000_dummy_qnx_example the LD_LIBRARY_PATH will point to the ExMConfig library.
    - `export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy`

.. note:: Please see also the :ref:`Interaction between exm daemon, QTs and ExMConfig libs<libexmconfig_strategy>`

.. warning::
    if no configuration is referenced for a QT the default ExMConfig is used.


Mandatory Environmental Variables
========================================

**PROCESSIDENTIFIER**

- This is an optional EnvVar that can be set in the ExecutionManifest, for any process, including the EXM daemon. 
- If this EnvVar doesn't match the Shortname of the Process, then the Shortname is used.
- The exm daemon will pass that EnvVar to the spawned process.

.. code-block:: xml

    <PROCESS>
            <SHORT-NAME>PROCESSIDENTIFIER</SHORT-NAME>

.. warning:: Only for the exm daemon, this variable has to be exported before starting the daemon

.. code::

    export PROCESSIDENTIFIER=rb_exmd

..

**LD_LIBRARY_PATH**

- As mentioned above, the LD_LIBRARY_PATH has to contain the path to all common libraries.
- The LD_LIBRARY_PATH shall be defined in the ExecutionManifest from each process as Environmental Variable (exception EXM daemon).
- The exm daemon will pass that EnvVar to the spawned process.

.. warning:: The LD_LIBRARY_PATH for the exm daemon has to contain the path to the specific libExMConfig.so needed for the QT/BT about to run!

.. code::

    export LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/default_config

..

**ECUCFG_ENV_VAR_ROOTFOLDER**

- For any process, including the EXM daemon, this EnvVar has to point to the exact location where the process configuration is deployed (Flatbuffer files)
- The ECUCFG_ENV_VAR_ROOTFOLDER shall be defined in the ExecutionManifest from each process as Environmental Variable (exception EXM daemon).
- The exm daemon will pass that EnvVar to the spawned process.

.. warning:: For the exm daemon, this variable has to be exported before starting the daemon.

.. code::

    ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/<QT name>/daemons/exm/etc/ecu-cfg/ar-21-11/

..

.. note::
    In case the DLT daemon is started manually and not via the exm daemon. Before starting the dlt daemon,
    the configuration location has to be given.

.. code::

    ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/tests/VRTE_BT/<QT name>/daemons/dlt/etc/ecu-cfg/ar-21-11/

..

Deployment overview from relevant files
========================================

**exm daemon - QTs - FlatBuffers relationships**

.. uml:: diagrams/deployed_exm_config.puml

.. _`libexmconfig_strategy`:

**exm daemon - QTs - libExMConfig.so relationships**

.. uml:: diagrams/libexmconfig_strategy.puml

**DLT/AraLog - QTs - FlatBuffers relationships**

.. uml:: diagrams/deployed_log_and_dlt_config.puml
