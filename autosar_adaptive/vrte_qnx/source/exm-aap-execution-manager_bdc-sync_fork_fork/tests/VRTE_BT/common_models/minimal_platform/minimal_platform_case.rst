Minimal platform configuration
******************************

.. note::
    This configuration has a minimal configuration used by several QTs since it allows:

        - to start processes in the /FunctionGroups/MachineFG/Startup state

Modelling SWCL and FunctionGroups
---------------------------------

- SoftwareCluster SWCL_ExM_QT
    - category: PLATFORM_CORE
    - claimed FunctionGroups:
        - MachineFG
    - contained processes:
        - stm-daemon-mock (needed for requesting /FunctionGroups/MachineFG/Shutdown)
        - process_A
        - dlt (ToDo check if needed for verifying logs)
- MachineFG states:
    - Startup
    - Shutdown
    - Restart
    - Off
- Processes
    - process_A
- Mappings:
    - stm-daemon-mock
        - /FunctionGroups/MachineFG/Startup
    - process_A
        - /FunctionGroups/MachineFG/Startup
    - dlt
        - /FunctionGroups/MachineFG/Startup

.. uml:: diagrams/deployment/minimal_platform.puml

.. uml:: diagrams/state/minimal_platform.puml


Modelling Processes
-------------------

Needed in order to trigger FunctionGroup state transitions via the StateClient API.

- stm_daemon_mock
    - reporting process
    - non-self terminating process
    - FunctionCluster Affiliation : STATE_MANAGEMENT
    - enter and exit timeout : 10000 ms
    - RoundRobin, prio 1
    - uid: 0
    - gid: 0

- process_A
    - reporting process
    - non-self terminating process
    - enter and exit timeout : 10000 ms
    - RoundRobin, prio 1
    - uid: 0
    - gid: 0

- dlt
    - reporting process
    - non-self terminating process
    - enter and exit timeout : 10000 ms
    - RoundRobin, prio 1
    - uid: 0
    - gid: 0

Deployment of generated executables and manifests
-------------------------------------------------

.. toctree::
    :maxdepth: 1

    ../../docs/qt_deployment.rst
