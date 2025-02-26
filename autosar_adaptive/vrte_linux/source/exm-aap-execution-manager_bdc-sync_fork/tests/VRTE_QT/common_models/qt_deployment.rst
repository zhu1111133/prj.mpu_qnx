Deployment of generated executables and manifests
-------------------------------------------------

.. note::

    - based on the project, use the respective Adaptive tools

.. note::
    - Note that some of the following paths are absolute paths!
    - These QTs are design to work with the XAAP test-framework.

Execution Management deployed files
===================================

- deploying EXM daemon executable
    - /opt/vrte/exm-aap-execution-manager/bin/rb-exmd
- deploying EXM configuration
    - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/exm/etc/ecu-cfg/<ARA_VERSION>
    - ARA_VERSION : {ar-20-11, ar-21-11}
- defining EXM configuration path via Environmental Variables:
    - Key:
        - ECUCFG_ENV_VAR_ROOTFOLDER  
    - Value
        - EcuCfg:
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/exm/etc/ecu-cfg/
        - Flatbuffers: 
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/exm/etc/ecu-cfg/<ARA_VERSION>/
- defining Process Identifier via Environmental Variables
    - Key:
        - PROCESSIDENTIFIER
    - Value:
        - exm


DLT deployed files
==================

- deploying DLT daemon executable
    - /opt/vrte/dev-aap-dlt/bin/rb-dltd
- deploying DLT configuration
    - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/dlt/etc/ecu-cfg/<ARA_VERSION>
    - ARA_VERSION : {ar-20-11, ar-21-11}
- defining DLT configuration path via Environmental Variables:
    - Key:
        - ECUCFG_ENV_VAR_ROOTFOLDER  
    - Value
        - EcuCfg:
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/dlt/etc/ecu-cfg/
        - Flatbuffers: 
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/daemons/dlt/etc/ecu-cfg/<ARA_VERSION>/
- defining Process Identifier via Environmental Variables
    - Key:
        - PROCESSIDENTIFIER
    - Value:
        - dlt

Process_X (also stm_daemon_mock) deployed files
===============================================

- deploying process executable
    - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/apps/<Process_X>/bin/<Process_X>
- deploying <Process_X> configuration
    - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/apps/<Process_X>/etc/ecu-cfg/<ARA_VERSION>
    - ARA_VERSION : {ar-20-11, ar-21-11}
- defining <Process_X> configuration path via Environmental Variables:
    - Key:
        - ECUCFG_ENV_VAR_ROOTFOLDER  
    - Value
        - EcuCfg:
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/apps/<Process_X>/etc/ecu-cfg/
        - Flatbuffers: 
            - /opt/vrte/tests/VRTE_QT/<CURRENT TEST>/apps/<Process_X>/etc/ecu-cfg/<ARA_VERSION>/
- defining Process Identifier via Environmental Variables
    - Key:
        - PROCESSIDENTIFIER
    - Value:
        - <Process_X>

.. note::
    The PROCESSIDENTIFIER value has to match with the ARXML Process name defined in the Execution Manifest.

    .. code-block:: xml

        <PROCESS>
              <SHORT-NAME>PROCESSIDENTIFIER</SHORT-NAME>
