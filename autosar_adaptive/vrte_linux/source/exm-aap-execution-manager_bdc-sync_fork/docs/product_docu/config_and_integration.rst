#############################
Configuration and integration
#############################

.. warning:: chapter under construction

*************
Purpose
*************
The purpose of this document is to provide a brief walkthrough about how to configured and deployed in a system the Execution Management artifacts.

************************
Supported platforms
************************
The following table shows all supported platforms:

+------------------------+------------------------------+
| Processor architecture | Operating System / Toolchain |
+------------------------+------------------------------+
| x86-64                 | QNX 7.1                      |
+------------------------+------------------------------+
| x86-64                 | Yocto                        |
+------------------------+------------------------------+
| ARM                    | QNX 7.1                      |
+------------------------+------------------------------+
| ARM                    | Yocto                        |
+------------------------+------------------------------+

***************************
ExM Configuration
***************************

The one way of configuring the Machine Manifest and Execution Manifests in the XAAP Execution Manager is via ARXML configuration.

In XAAP the Processes are supposed to be configured via ARXML (Execution Manifest and Machine Manifest). At the same time the Execution Manager is supposed to be the only process spawning other processes.

.. note::
    To solve this hen-egg problem the Execution Manager daemon is started at startup or in the console. After that the ExM automatically starts all processes configured in the MachineFG function group Startup state.

The configuration can be done in XAAP Adaptive Studio.

Configuration information for all processes is stored in the processed manifests which is read-in via Google FlatBuffers providing the ExM with information on how processes are configured.

ExM daemon
************

XAAP Execution Management is implemented as a daemon process, exmd.

The exmd daemon process configuration is divided between a shared library, (called libExMConfig.so) and data-based configuration.

Execution Management’s data-based configuration allows for dynamic update of process execution configuration through deployment of data files to a Target ECU, also possible during update-sessions.

.. warning::
    Processes can be defined within both the libExMConfig.so shared library and data-based ECUCFG configuration. If the same process (identified by name) is defined in both then the configuration in the data-based ECUCFG configuration is ignored. This must be avoided by doing the configuration only at ARXML level.

The following two sections explains them in detail.

ExM AUTOSAR project configuration
**********************************

.. toctree::
   :maxdepth: 1

   ./configuration/autosar_config_and_deployment.rst


ExM static configuration
*****************************

.. toctree::
   :maxdepth: 1

   ./configuration/exm_daemon_config.rst

***************************
ExM artifacts deployment
***************************

This section is meant mainly for Integrators, who configure and deploy ExM into a target system.

Each Adaptive Platform instance, i.e. each Target ECU, includes a separate Execution Management instance. The XAAP Execution Management instance must be configured using Processed Manifests that enable Execution Management to determine when and how to start application Processes on the Target ECU.

ExM deliverables are the following artifacts:

- exmd

   - This is the main daemon of ExM. This shall be started very early in the system. Any further processes shall be launched via exmd. The daemon needs to be started with a mandatory startup timeout parameter. This is the maximum time (with margin) in ms necessary for all startup processes to launch, e.g. exmd -t 5000. I.e. all reporting processes configured for MachineFG::Startup must report the state RUNNING within this interval, otherwise ExM will abort startup.

- libExMConfig.so:

   - customized Error handling needs to be configured inside the ErrorHook. Execution Management schedule polic and priority as well as the QNX scheduling policy can be configured here as well. It is the responsibility of the integrator to do the configuration as per project needs and generate this shared library. DEPRECATED: The configuration for the processes assigned to the Function Group "MachineFG" of ExM shall be done only via ARXML and no more via this library.

- librb-ara-exec.so:

   - This is a shared library which is used by ARA applications to report their internal execution states to ExM.

- librb-state-client.so:

   - This is a shared library used by State Management module to change function group state. In the XAAP platform, also the XAAP Platform Health Management uses this API to be informed about changes from safety relevant FunctionGroups.

- Public headers

   - All public headers needed for configuration and interfaces

.. note::
   Note that the ExmConfig static configuration is not provided by the ExM build. It shall be provided by the integrator.

   See how to deploy this library :ref:`here<how-to-build-libExMConfig>`

Deploy location on target
**************************

The default locations for the ExM artifacts are as follows:

- exmd : opt/vrte/exm-aap-execution-manager/bin/rb-exmd
- librb-ara-exec.so : opt/vrte/lib
- librb-state-client.so : opt/vrte/lib
- libExmConfig.so library : opt/vrte/lib
- public headers : opt/vrte/include/ara/exec/

.. note::
   - this locations can be adjusted based on project specific needs.
   - the modified locations have to be done in synch with the rest of the XAAP modules.


****************************
Running the ExM daemon
****************************

.. toctree::
   :maxdepth: 1

   ./configuration/running_exm.rst

****************************************
Project configuration complete example
****************************************

.. toctree::
   :maxdepth: 1

   ./configuration/project_configuration_example.rst

*******************************
Configuration validation rules
*******************************

.. toctree::
   :maxdepth: 1

   ./configuration/config_validation_rules.rst

***************************
EXM limit values
***************************

.. toctree::
   :maxdepth: 1

   ./configuration/exm_limit_values.rst
