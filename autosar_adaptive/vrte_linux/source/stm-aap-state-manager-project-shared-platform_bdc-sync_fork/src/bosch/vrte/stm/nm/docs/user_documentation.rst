====================================
NetworkManager NM User Documentation
====================================

Introduction
------------
 NetworManager is responsible for switching Networks defined in Autosar Adaptive stack on and off 
 in dependence from Functiongroup states.


Available functionality
-----------------------

For detailed information see also :need:`SC_STM_NM` documentation.

How to Configure NetworkManagement for StateManagement interaction
------------------------------------------------------------------

.. note:: configuration based on AUTOSAR 21-11

The Interaction between State Manager and Network Manager requires:

- ARXML common models:
    - usage of the AUTOSAR defined Service Interface "NetworkState"
    - proper modelling for Network Management Handle (via NetworkManagement instantiations)
    - defining mappings between Network Management Handler and Function Group State
    - adding AdminData elements for mapping Network Managemet Handler with its defined Instance Identifier

- At State Manager level:
    - the Network Management Subcomponent has to be part of the STM compiled artifact
    - the NetworkState ara::com plugin has to be aailable and loaded by the stm daemon.

Configuration example
---------------------

Service Interface "NetworkState"
********************************

The Service Interface NetworkState shall be used as defined in AUTOSAR.

- `SWS_ANM_91000` for NetworkState
- `SWS_ANM_00093` for NetworkStateType


NM instantiation, NmNetworkHandles and their InstanceIds
********************************************************

The configuration shall follow the AUTOSAR specifications. 

The following requirements are needed for State Management.

- `TPS_MANI_03166` NmInstantiation as part of the Machine element
- `TPS_MANI_03226` NmNetworkHandle configuration
- :need:`SWS_SM_EXT_00049` NmNetworkHandle to instanceId mapping

.. warning:: 
    This configuration is enough for State Management to interact with Network Management.
    But the Network Management needs much more configuration in order to properly handle the (partial) networks and vlans.

ARXML example:

.. code-block:: xml

    <MACHINE>
        <SHORT-NAME>sample_machine</SHORT-NAME>
        <NM-INSTANTIATION>
            <SHORT-NAME>NmInstantiation_VLAN_1</SHORT-NAME>
            <ADMIN-DATA>
                <SDGS>
                    <SDG GID="NM-Config">
                        <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
                            <SD GID="InstanceID">60000</SD>
                            <SDX-REF DEST="NM-NETWORK-HANDLE">/RB/VRTE/Machines/FlexibleSafety/NM_Instantiation_PN1/NetworkHandle_Vlan_1</SDX-REF>
                        </SDG>
                    </SDG>
                </SDGS>
            </ADMIN-DATA>
            <NETWORK-HANDLES>
                <NM-NETWORK-HANDLE>
                    <SHORT-NAME>NetworkHandle_Vlan_1</SHORT-NAME>
                    <VLAN-REFS>
                        <VLAN-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">{path to VLAN_1}/VLAN_1</VLAN-REF>
                    </VLAN-REFS>
                </NM-NETWORK-HANDLE>
            </NETWORK-HANDLES>
        </NM-INSTANTIATION>
    </MACHINE>
   
..


NmHandleToFunctionGroupStateMapping elements
********************************************

- TPS_MANI_01343 NmHandleToFunctionGroupStateMapping

ARXML example:

.. code-block:: xml

    <NM-HANDLE-TO-FUNCTION-GROUP-STATE-MAPPING UUID="">
        <SHORT-NAME>NM_Handler_Vlan_1_To_DefaultFG_Calibrate</SHORT-NAME>
        <FUNCTION-GROUP-IREFS>
            <FUNCTION-GROUP-IREF>
                <CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">{path to FunctionGroup}/DefaultFG</CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF>
                <TARGET-MODE-DECLARATION-REF DEST="MODE-DECLARATION">{path to FunctionGroupStates from FunctionGroup}/Calibrate</TARGET-MODE-DECLARATION-REF>
            </FUNCTION-GROUP-IREF>
        </FUNCTION-GROUP-IREFS>
        <NM-HANDLE-REF DEST="NM-NETWORK-HANDLE">/sample_machine/NmInstantiation_VLAN_1/NetworkHandle_Vlan_1</NM-HANDLE-REF>
    </NM-HANDLE-TO-FUNCTION-GROUP-STATE-MAPPING>

..
