Generic platform configuration
******************************

.. note::
    This configuration is a common configuration used by several QTs since it allows:

        - to start/stop processes
        - to request state transitions

Modelling SWCL and FunctionGroups
---------------------------------

- SoftwareCluster SWCL_ExM_QT
    - category: PLATFORM_CORE
    - claimed FunctionGroups:
        - MachineFG
        - DefaultFG
    - contained processes:
        - stm_daemon_mock
        - process_A
        - dlt (ToDo: check if needed for logs verification)
- MachineFG states:
    - Startup
    - Shutdown
    - Restart
    - Off
- DefaultFG states:
    - Off
    - On
    - Verify
- Processes
    - stm_daemon_mock
    - process_A
- Mappings:
    - stm_daemon_mock
        - /FunctionGroups/MachineFG/Startup
    - process_A
        - /FunctionGroups/DefaultFG/On
        - /FunctionGroups/DefaultFG/Verify
    - dlt
        - /FunctionGroups/MachineFG/Startup

.. uml:: diagrams/deployment/deployment.puml

.. uml:: diagrams/state/state_machines.puml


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