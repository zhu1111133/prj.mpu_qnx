.. raw:: html

    <style> .red    {color:#CC4B3D; font-weight:bold;} </style>
    <style> .green  {color:#209157; font-weight:bold;} </style>
    <style> .blue   {color:#175D96; font-weight:bold;} </style>
    <style> .purple {color:#A84AC7; font-weight:bold;} </style>

.. role:: red
.. role:: green
.. role:: blue
.. role:: purple

.. _test-reference-label:

****
Test
****

The test strategy of xAAP defines three different test scopes which are called :green:`Unit Tests`, :blue:`Component Tests` and :purple:`Binary Tests`.

**Unit Tests**
    Tests of individual classes or functions, fully isolated from other dependent libraries or classes.

**Component Tests**
    Tests the interactions of multiple classes which belong to the same software component.

    Dependencies to other libraries or classes should be isolated.

**Binary Tests**
    Tests of deliverable binaries, e.g. a shared libraries or executables.

Please see the the `Test Strategy <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/process-work-instructions/4.0.0/docs/strategy/test_strategy.html>`_ from the **Process-Work-Instructions** for a detailed description how UTs, CTs and BTs are interpreted and handled in VRTE.

.. _qemu_based_test_environment-reference-label:

----------------------------------
Create QEMU based test environment
----------------------------------

The STM executes the UTs, CTs and BTs under a QEMU based virtualized environment.

These QEMU environments must be created prior to the execution of the tests and they are created along with the build of the UTs, CTs and BTs.

Please see these links of the build targets for QNX and Linux where you can also find the action points **"create QEMU test environment"**.

   - :ref:`Build targets for QNX<build_targets_qnx-reference-label>`
   - :ref:`Build targets for Linux<build_targets_linux-reference-label>`

The creation of the QEMU based test environments is a complex process which relies on various items (e.g. scripts, folders, files, packages) which are specified for the individual STM repositories.

Please see the following table which lists the most important items which are involved in the creation of the QEMU based test environments.

.. list-table:: Items which are involved in the creation of the QEMU based test environment
   :widths: auto
   :header-rows: 1

   * - Scope
     - Item
     - stm-aap-state-manager-project-shared-platform
   * - :green:`Unit Tests`
     - Folder
     - tests/VRTE_UT
   * - :green:`Unit Tests`
     - Conan recipe file
     - conanfile.py
   * - :green:`Unit Tests`
     - Test environment setup script
     - ut_setup.py
   * - :green:`Unit Tests`
     - Created Conan package
     - stm-project-daemon-ut
   * - :blue:`Component Tests`
     - Folder
     - tests/VRTE_CT
   * - :blue:`Component Tests`
     - Conan recipe file
     - conanfile.py
   * - :blue:`Component Tests`
     - Test environment setup script
     - ct_setup.py
   * - :blue:`Component Tests`
     - Created Conan package
     - stm-project-daemon-ct
   * - :purple:`Binary Tests`
     - Folder
     - tests/VRTE_BT
   * - :purple:`Binary Tests`
     - Conan recipe file
     - conanfile.py
   * - :purple:`Binary Tests`
     - Test environment setup script
     - bt_setup.py
   * - :purple:`Binary Tests`
     - Created Conan package
     - stm-project-daemon-bt

-----------------------------------
Test specification and verification
-----------------------------------

The UTs, CTs and BTs differ in the way of how the tests are **specified** and how the results of the tests are **verified**.

The below table shows the strategies and tools which are used for the test specification and verification depending on the scope of the test.

.. list-table:: Strategies and tools used for test specification and verification
   :widths: auto
   :header-rows: 1

   * - 
     - :green:`Unit Tests`
     - :blue:`Component Tests`
     - :purple:`Binary Tests`
   * - **Test specification**
     - Google Test + Google Mock
     - Google Test + Google Mock
     - Pytatoo
   * - **Test verification**
     - Google Test
     - Google Test
     - DLT Traces
   * - **Example implementation**
     - `Function Group Manager <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/VRTE_UT/functiongroupmanager_UT/functiongroupmanager_UT.cpp>`_
     - `Function Group Manager <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/VRTE_CT/fgm_CT/fgm_CT.cpp>`_
     - `Request function group state changes <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/VRTE_BT/VRTE_STM_RequestFunctionGroupStateChanges_BT_PRP/STM_RequestFunctionGroupStateChanges_BT_PRP.py>`_

Regarding the test specification for the binary tests where we use Pytatoo, please find the syntax of the Pytatoo API under the following links.

   - `Official Pytatoo documentation <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/test-automation-tooling/latest/index.html>`_
   - `STM Pytatoo extensions <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/VRTE_BT/scripts/utils.py>`_

-------------------------
Create BT's configuration
-------------------------

^^^^^^^^^^^^^^^^^^
Inputs and Outputs
^^^^^^^^^^^^^^^^^^

BT's configurations will be located under :file:`<PROJECT-ROOT-PATH>/tests/VRTE_BT/config/` with following folder structure:

.. code-block:: text

  ├── base_config
  │   ├── dia-aap-diagnostic-manager
  │   ├── ExecutionManifest
  │   ├── MachineManifest
  │   ├── MachineStates.arxml
  │   ├── Persistency
  │   ├── prpClass1_SWCluster.arxml
  │   └── saf-aap-platform-health-management
  ├── patches
  │   ├── cfg001_linux.json
  │   ├── cfg001_qnx.json
  │   ├── cfg002_linux.json
  │   ├── cfg002_qnx.json
  │   ├── cfg003_linux.json
  │   ├── cfg003_qnx.json
  │   ├── cfg004_linux.json
  │   └── cfg004_qnx.json
  ├── _gen
  │   ├── cfg001
  │   ├── cfg002
  │   ├── cfg003
  │   └── cfg004

- `base_config`: Contains `*.ARXML` files, which is base configuration to generate other various configurations on demand.

- `patches`: Delta patches are defined in JSON format which includes instructions to create configuration sets from :green:`base_config` via provided scripts.

- `_gen`: Generated configuration sets. This directory will be created locally and will not be committed.

^^^^^
Tools
^^^^^

Scripts support to generate BT's configurations will be located under :file:`<PROJECT-ROOT-PATH>/tests/VRTE_BT/scripts/`:

.. code-block:: text

  ├── arxml_updater.py
  ├── gen_config.py
  └── config_def.py

- :file:`arxml_updater.py`: List of functions to update ARXML files from :green:`base_config` directory.

- :file:`gen_config.py`: Parse delta patches in :green:`patches` directory and generate configuration sets using :file:`arxml_updater.py`.

- :file:`config_def.py`: Define data structure for State machine configuration.

^^^^^^
Usages
^^^^^^

""""""""""""""""""""
Update Delta patches
""""""""""""""""""""

Maintainance of :green:`base_config` directory is only needed when synchronizing from central configuration-generator repository, otherwise just keep as it is.
During development, if it is required to remove/modify/add configuration sets, modify existing delta patches (JSON) or create new ones in :green:`patches` directory should be performed.

Delta patches can be named arbitrarily, but to be convenient, it should be name of configuration and additional suffixes in case there are many variants in the same configuration.

Delta patch's content will look like as following:

.. code-block:: json

  {
    "id": "cfg001",
    "variant": "qnx",
    "description": "This configuration set is used by default for all BT test cases in case there is no override by specific test case or test class.",
    "steps" : [ 
        {
            "function": "append_process_config_root_path",
            "args": "cfg001"
        }
    ]
  }

- `id`: Identification of the configuration.

- `variant`: In case config supports varieties of variants. For example: qnx or linux.

- `description`: A short description about purpose of the configuration. This information is only visualized for developers and will be not used to generate configuration data.

- `steps`: List of instructions/functions to update ARXML files and create new configuration from :green:`base_config`

  - `function`: Functions are defined from :file:`arxml_updater.py` to update ARXML files.

  - `args`: Respective arguments which inputted for given function.

:green:`args` which declared in Delta patches, almostly are plain String. However, to be convenient for some complicated situations, they are declared in JSON format.

Currently, following functions with be associated with JSON format :green:`args`:

- Function :blue:`create_executable_arxml`:

.. code-block:: json

  "args":
  {
    "executable": "rb_stm_dummy_barfg_app",
    "exe_path": "/opt/vrte/share/dummy-fg-app/bin/rb-stm-dummy-fg-app",
    "processes": ["rb_stm_dummy_barfg_app1", "rb_stm_dummy_barfg_app2"]
  }

- Function :blue:`add_fg`:

.. code-block:: json

  "args": 
  {
      "shortname": "FooFG",
      "init_mode": "Off",
      "states": [
          "Off",
          "On",
          "Calibrate",
          "Verify"
      ]
  }

- Function :blue:`add_stm_module_instantiation`:

.. code-block:: json

  "args":
  {
    "machine": "FlexibleSafety",
    "StmModuleInstantiation": {
        "shortname" : "StmModuleInstantiation_PrpClass1",
        "shutdownPreventionTimeout" : "1",
        "afterRunTimer" : "1",
        "fgmResponseTimeoutDuration" : "1",
        "cmResponseTimeoutDuration" : "1",
        "ecuresetResponseTimeoutDuration" : "1",
        "updateRequestBaseResponseTimeout" : "1",
        "prepareshutdownToShutdownTimeoutDuration" : "1",
        "eventLoopTimeout" : "1",
        "rejectUpdateFGList" : "dummy",
        "startupTimeout" : "dummy",
        "safeMemoryInMB" : "1",
        "stateMachineDefinitions" : [
            {
                "shortname" : "dummy",
                "provided_someip_service_instance_ref" : "dummy",
                "functionality_type" : "dummy",
                "initialmode" : "dummy",
                "finalmode" : "dummy",
                "prepare_update" : "dummy",
                "prepare_rollback" : "dummy",
                "verify_update" : "dummy",
                "after_update" : "dummy",
                "restart_state" : "dummy",
                "continue_update" : "dummy",
                "lookup_table" : {
                    "shortname": "dummy",
                    "transitions": [
                        {
                            "shortname" : "dummy",
                            "trigger" : "dummy",
                            "current_state" : "dummy",
                            "next_state" : "dummy",
                            "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1"
                        },
                        {
                            "shortname" : "dummy",
                            "trigger" : "dummy",
                            "current_state" : "dummy",
                            "next_state" : "dummy",
                            "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1"
                        }
                    ],
                    "error_handlers": [
                        {
                            "shortname" : "dummy",
                            "trigger" : "dummy",
                            "next_state" : "dummy",
                            "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1"
                        },
                        {
                            "shortname" : "dummy",
                            "trigger" : "dummy",
                            "next_state" : "dummy",
                            "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1"
                        }
                    ]
                },
                "states" : [
                    "dummy",
                    "dummy",
                    "dummy",
                    "dummy"
                ]
            }
        ],
        "actionItemLists" : [
            {
                "shortname" : "dummy",
                "affected_state" : "dummy",
                "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1",
                "action_items" : [
                    "dummy",
                    "dummy",
                    "dummy"
                ]
            },
            {
                "shortname" : "dummy",
                "affected_state" : "dummy",
                "notification_ref" : "/RB/VRTE/Machines/FlexibleSafety/dummy/dummy1",
                "action_items" :  [
                    "dummy",
                    "dummy",
                    "dummy"
                ]
            }
        ],
        "stateMachineNotifications" : [
            {
                "shortname" : "dummy1",
                "statemachine_ref" : "",
                "pp_to_statemachine_service_ref" : ""
            },
            {
                "shortname" : "dummy4",
                "statemachine_ref" : "",
                "pp_to_statemachine_service_ref" : ""
            }
        ]
    }
  }

"""""""""""""""""""""""""""
Generate configuration sets
"""""""""""""""""""""""""""

A quick approach to generate configuration is to execute the script :file:`gen_config.py` directly in case we want to check the output ARXML files of generated configuration set locally.

.. code-block:: shell

  python3 tests/VRTE_BT/scripts/gen_config.py

In another hand, the configuration sets will be generated automatically during BT setup procedure.

"""""""""""""""""""""""""""""""""
Generate flatbuffer configuration
"""""""""""""""""""""""""""""""""

Flatbuffer configuration will be generated automatically during BT setup procedure.

All flatcfg **BIN** files from configuration sets will be deployed to test image at once.

"""""""""""""""""""""""""""""""""""""""""""""""""""""
Mapping test classes/test cases to configuration sets
"""""""""""""""""""""""""""""""""""""""""""""""""""""

In order to execute test class or test case with a specific configuration, pytest markers can be added as following:

  .. code-block:: python

    @pytest.mark.glob(configset = 'config_set_name')
    class test_class:
      @pytest.mark.glob(configset = 'config_set_name')
      def testcase():
  
For example:

  .. code-block:: python

    @pytest.mark.glob(configset = 'cfg001')
    class TestSuit001:
      @pytest.mark.glob(configset = 'cfg002')
      def test_something():

**Notes:**

If there is no marker is defined, the default configuration set will be used.

Test framework will validate configuration set before running each of test case. If configuration set is invalid, testcase will be skipped with corresponding reason.

The marker of test case will have higher priority than the marker of test class.

--------------------------------
Run all UTs, CTs and BTs at once
--------------------------------

To run **all** UTs, CTs or BTs **at once** the *Makefile* of the STM repositories offers test specific **build targets** which can be invoked via this pattern.

   .. code::

      > make <build target>

The following table shows the UT, CT and BT specific build targets to run **all** tests for each of the scopes under the QEMU based virtualized environment.

.. list-table:: Build targets to run the tests under the QEMU based test environment for :red:`QNX` and :red:`Linux`
   :widths: auto
   :header-rows: 1

   * - Scope
     - Action
     - stm-aap-state-manager-project-shared-platform
   * - :green:`Unit tests`
     - execute on QNX
     - qnx-ut-run
   * - :green:`Unit tests`
     - execute on Linux
     - linux-ut-run
   * - :blue:`Component tests`
     - execute on QNX
     - qnx-ct-run
   * - :blue:`Component tests`
     - execute on Linux
     - linux-ct-run
   * - :purple:`Binary tests`
     - execute on QNX
     - qnx-bt-run
   * - :purple:`Binary tests`
     - execute on Linux
     - linux-bt-run

-------------------------------
Run individual UTs, CTs and BTs
-------------------------------

For each test scope there is a Python script via which individual UTs, CTs or BTs can be executed.

Please find the following table which shows the **folder** which contain the image of the QEMU based test environment as well as the Python **script** which is used to run the individual test.

.. list-table:: Python scripts to run individual UTs, CTs or BTs
   :widths: auto
   :header-rows: 1

   * - Scope
     - Item
     - stm-aap-state-manager-project-shared-platform
   * - :green:`Unit Tests`
     - QEMU image folder
     - _build/qnx_ut/_ut
   * - :green:`Unit Tests`
     - Script
     - ./ut_run.py
   * - :blue:`Component Tests`
     - QEMU image folder
     - _build/qnx_ct/_ct
   * - :blue:`Component Tests`
     - Script
     - ./ct_run.py
   * - :purple:`Binary Tests`
     - QEMU image folder
     - _build/qnx_bt/_bt
   * - :purple:`Binary Tests`
     - Script
     - ~/venv/bin/pytest
   * - :purple:`Binary Tests`
     - Tests folder
     - ./tests/VRTE_BT

Please find an example for each of the test scopes how to execute an individual test.

**UNIT TEST**

   .. code::

      > source ~/venv/bin/activate
      > cd _build/qnx_ut/_ut
      > python ./ut_run.py --tests <name-of-the-unit-test>

**COMPONENT TEST**

   .. code::

      > source ~/venv/bin/activate
      > cd _ct
      > python ./ct_run.py --tests <name-of-the-component-test>

**BINARY TEST**

   .. code::

      > source ~/venv/bin/activate
      > cd <repository root>
      > pytest --log-cli-level=INFO ./tests/VRTE_BT/<binary-test-folder>/<binary-test-name>.py --subdir _build/qnx_bt/_bt

-------------------------------------------------
Create HTML based coverage report of executed UTs
-------------------------------------------------

    To create an HTML based coverage report as result of an executed unit test you can run the following commands.

   .. code::

      > source ~/venv/bin/activate
      > cd _ut
      > python _ut/ut_run.py --tests <name-of-the-unit-test>
      > python _ut/ut_run.py --gen_ctc_report True

The above command will create the coverage report in the following folder.

  - _ut/_quality/CoverageReport/index.html

The coverage report can be viewed in a browser by double-clicking the created **index.html** file.

-------------------------------------------------
Create logs of heap allocations in BT runs
-------------------------------------------------

To find all heap allocations that are done at runtime, there is a tool that logs all heap accesses.
This tool has to parts. One on host and one on target side.

**On target**

.. warning::
    The library "libheaptrace.so" is only for use in development environment, it is NOT part of
    the delivery and will not be supported by STM Team !

Overview:

    .. uml:: libheap_trace.puml

    - Application can be something like the "rb-stm" binary
    - "allocation" means currently one of: "new", "new[]", "malloc", "realloc", "calloc"
    - "deallocation" is in the current implementation only "free"
    - RuntimeLib is "glibc" or "libstdc++"
    - Logfile is given as command line argument (see below)

The "libheap_trace.so" binary is a small library, which can added before starting executable on target.
This is done with the following syntax:

    .. code::

        > LD_PRELOAD=<path_to_lib>/libheap_trace.so <executable>

The default is to log the output to "stderr". To write it to a file, set environmemt variable "HEAP_TRACE":

    .. code::

        > HEAP_TRACE=<path_to_logfile> LD_PRELOAD=<path_to_lib>/libheap_trace.so <executable>
If "<path_to_logfile>" exists, then it will be expanded to "<path_to_logfile>.x" with "x" being going from "0" to "9".
If all of these files exists, output will be put to "stderr" as fallback.

Another default is that the tools logs memory accesses at startup. If the traces should be
disabled until they are explicitly enabled in the executable, set environmemt variable "HEAP_TRACE_ENABLED_LATER"
to any value, for example to "1":

    .. code::

        > HEAP_TRACE_ENABLED_LATER=1 HEAP_TRACE=<path_to_logfile> LD_PRELOAD=<path_to_lib>/libheap_trace.so <executable>

.. note::
    At the moment, the number of written traces is limited to 5000, because of filesystem problems which let
    "rb-exmd" crash.

**On host**


The target tool produces output only with the necessary information. For example, line like that:

    .. code::

        addr:0x47955eba9a file=/opt/vrte/stm-project/bin/./rb-stm (base=0x47955c4000):offset=0x27a9a
                   ^                                   ^                                    ^
        address of PC           path to library or executable       offset in the executable
 
There is a tool that converts the line above into a more readable form, if the debug information
is available, like this:

    .. code::

        init_ara_core at /home/szu2hi/VRTE/stm-aap-state-manager-project-shared-platform/src/main.cpp:375 (rb-stm+0x27a9a)

conversion is only done if the executable or library contains debug information.

To get the target log file converted, you call "heap_convert.py":

    .. code ::

        > heap_convert.py [-d] <logfile> [path_to_build_directory]

for example:
    .. code ::

        > heap_convert.py -d trace.log ~/VRTE/stm-aap-state-manager-project-shared-platform/_build/qnx

The build directory is needed to get:
    - the list of libraries that are involved
    - the list of executables that are involved
    - the path to the used compiler

The optional parameter "-d" is to debug only the information above, but not perform trace filtering.

The output is written to "stdout" and can be redirected via normal shell mechanism.

**integration into the pipeline**


add into the "rb-stm_executionManifest.arxml" of the BT the following entries
in the section "rb_stm_StartupConfigSet_rb_stm_StartupConfig"

    .. code ::

       </TAG-WITH-OPTIONAL-VALUE>
         <KEY>HEAP_TRACE_ENABLED_LATER</KEY>
         <VALUE>1</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>HEAP_TRACE</KEY>
         <VALUE>/tmp/heap.log</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>LD_PRELOAD</KEY>
         <VALUE>/opt/vrte/stm-project/lib/libheap_trace.so</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>

to enable the evaluation of the callstacks.


In "__fetch_remote_logs" of "binary_test.py" add command to fetch logs:

    .. code ::

    scp.download(Path('/tmp/'), Path(f'{self.logs_base_dir}'), 'heap\.log*', skip_last_folder=True)

TODO : call "heap_convert.py"

----

Click :ref:`here<deploy-reference-label>` to continue with the next chapter **Deploy**.
