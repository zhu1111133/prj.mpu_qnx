###############################################
Product Documentation
###############################################

*************
Introduction
*************

Network Management (NM) is a Functional Cluster within the Adaptive Platform architecture.

Network Management is intended to work independent of the communication stack used.
Its main purpose is to coordinate the transition between normal operation and bus-sleep mode of the underlying networks (physical and partial networks).

.. uml:: /docs/user_docs/product-doc/nm_introduction_nocom.pu
.. uml:: /docs/user_docs/product-doc/nm_introduction_fullcom.pu 
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

NM algorithm
""""""""""""
The AUTOSAR Adaptive NM algorithm is based on periodic NM packets, which are
received by all nodes in the cluster via multicast.
Reception of NM packets indicates that sending nodes want to keep the NM-cluster awake.

.. uml:: /docs/user_docs/product-doc/nm_algorithm_fullcom.pu
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

If any node is ready to go to sleep mode, it stops sending NM packets, but as long as NM packets from other nodes are received, it postpones transition to sleep mode.
Finally, if a dedicated timer elapses because no NM packets are received anymore, every node initiates transition to the sleep mode.

.. uml:: /docs/user_docs/product-doc/nm_algorithm_nocom.pu
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

************
Interaction
************

Network Management and State Management communicates with service interface provided by Network Management.

The service interfaces are not intended to be used by applications.
Instead, application can indirectly control Network Status by way of Function Groups implemented in State Management.

.. uml:: /docs/user_docs/product-doc/nm_interaction.pu

*******************************
Features / Main Functionalities
*******************************

VRTE Network Management offers functionality for

- Controlling channel bus status according to internal request.
- Notifying State Management of each current and requested network status.
- Sending UdpNm message to activate network state of ECUs connecting Ethernet bus.
- Receiving UdpNm message as external request to activate own network state.

********
API List
********

There is no public API. Applications can control network state by Function Group control interface of State Management.

*****************************
Configuration and Integration
*****************************

Configuration files Network Management
""""""""""""""""""""""""""""""""""""""
The executable binary ``rb-nm`` loads two configuration files converted from AUTOSAR arxml.

- ``nm_<machine name>__flatcfg.bin`` : flatcfg config file for NM general behavior configuration
- ``log_rb_nm__SWCL_flatcfg.bin`` : flatcfg config file for NM logging behavior configuration

The flatcfg config file sets the network configuration and settings for the ``rb-nm`` binary to execute, and sets various other values required by the ``rb-nm``.
The flatcfg config file in VRTE configuring the NM behavior is called ``nm__<machine name>_flatcfg.bin``.
The location of the ``nm_<machine name>__flatcfg.bin`` is determined by the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.
If ``ECUCFG_ENV_VAR_ROOTFOLDER`` =/opt/vrte/rb-nm/etc/flat-cfg then the flatcfg file should be located on the filesystem at ``/opt/vrte/rb-nm/etc/flat-cfg/nm__<machine name>_flatcfg.bin``.
The flatcfg config file configuring logging for ``rb-nm`` is called ``log_rb_nm__SWCL_flatcfg.bin`` and also resides in the directory specified by ``ECUCFG_ENV_VAR_ROOTFOLDER``.
The flatcfg config files are not human readable. In order to generate the flatcfg .bin files, besides ``vrte_fs`` or VRTE Studio also ``flatc`` must be used.
``vrte_fs <arxmls> flatbuffers -fc nm -o <gen-dir> --dslfile <path to NM.ecucfgdsl>/NM.ecucfgdsl`` will generate ``nm_flatcfg.fbs`` and ``nm__<machine name>_flatcfg.json``.
The output of the ``vrte_fs`` can be used by ``flatc`` to generate the flatcfg bin files. The following command can be used to generate the .bin files:
``flatc -o <gen-dir> -b -c --vrte-extension nm_flatcfg.fbs nm__<machine name>_flatcfg.json``.

.. note::
   | If even one of the following tags does not exist, the file ``nm_flatcfg.fbs`` and ``nm__<machine name>_flatcfg.json`` will not be generated.
   | <MACHINE>,<MACHINE-DESIGN>,<NM-INSTANTIATION>,<UDP-NM-CLUSTER>,<UDP-NM-NODE>

NM Configuration List(ARXML Tags)
"""""""""""""""""""""""""""""""""

.. list-table::

    * - ARXML Tag
      - Overview
      - Note
    * - <MACHINE>
      - | [Mandatory] Defines settings for Machine.
        | The Machine shortName is used for the output bin file name.
      - \-
    * - <PNC-PREPARE-SLEEP-TIMER>
      - Not available.
      - \*1
    * - <PN-RESET-TIMER>
      - Not available.
      - \*1
    * - <SD GID="NM-CONFIG">
      - [Mandatory] Contains following three SD/SDX tags for mapping service instance id and network handle.
      - \*2
    * - | <SD GID=
        | "SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
      - [Mandatory]Maps the following "InstanceID" and "NM-NETWORK-HANDLE".
      - \*2
    * - <SD GID="InstanceID">
      - | [Mandatory] Service instance id for network handle mapped with
        | <SD GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">.
      - \*2
    * - <SDX-REF DEST="NM-NETWORK-HANDLE">
      - | [Mandatory] Reference to network handle for service instance id mapped with
        | <SD GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">.
      - \*2
    * - <IPV-4-ADDRESS>
      - [Mandatory] Source IP address when transmitting NM messages.
      - \-
    * - <NM-PNC-PARTICIPATION>
      - Defines whether this NmCluster contributes to the partial network mechanism.
      - \*1
    * - <IPV-4-MULTICAST-IP-ADDRESS>
      - [Mandatory] Destination broadcast address for transmitting NM messages.
      - \-
    * - <UDP-PORT>
      - [Mandatory] Source port and destination port for transmitting NM messages
      - Set to this item to 0-65535.
    * - <NM-CBV-POSITION>
      - CBV(Control Bit Vector)'s byte position in NM messages.
      - \*3
    * - <NM-MSG-CYCLE-TIME>
      - Period of transmitting NM-message.
      - | If not set, set to 1.0.
        | \*4,\*5,\*6
    * - <NM-NETWORK-TIMEOUT>
      - Delay time that transition to Prepare Bus Sleep Mode from Network Mode after network released.
      - | If not set, set to 2.0.
        | \*4,\*5
    * - <NM-NID-POSITION>
      - Node ID's byte position in NM messages.
      - \*3
    * - <NM-REPEAT-MESSAGE-TIME>
      - | Delay time that transition from Repeat Message State to other state in Network Mode.
        | This is the time that wait for transition to Network Mode of other nm node.
      - | If not set, set to 1.0.
        | \*4,\*6
    * - <NM-USER-DATA-LENGTH>
      - Not available.
      - \*1
    * - <NM-USER-DATA-OFFSET>
      - Not available.
      - \*1
    * - <NM-WAIT-BUS-SLEEP-TIME>
      - Delay time that transition to Bus Sleep Mode from Prepare Bus Sleep Mode.
      - | If not set, set to 1.0.
        | \*4
    * - <NM-IMMEDIATE-NM-CYCLE-TIME>
      - | Defines the immediate NmPdu cycle time in seconds which is used for nmImmediateNmTransmissions
        | NmPdu transmissions.
      - | If not set, set to 0.0.
        | \*4
    * - <NM-IMMEDIATE-NM-TRANSMISSIONS>
      - | Defines the number of immediate NmPdus which shall be transmitted.
        | If the value is zero no immediate NmPdus are transmitted.
      - If not set, set to 0.
    * - <NM-NODE-ID>
      - [Mandatory] Node identifier of local NmNode. Shall be unique in the NmCluster.
      - Set to this item to 1-255.
    * - <ALL-NM-MESSAGES-KEEP-AWAKE>
      - | If no relevant Partial Network is requested in the received NM Message and this item is TRUE.
        | the Message shall not be filtered out from further Rx Indication handling.
      - | Set to this item to FALSE.
        | If not set, set to FALSE.
    * - <NM-MSG-CYCLE-OFFSET>
      - Not available.
      - \*1
    * - <NM-PN-HANDLE-MULTIPLE-NETWORK-REQUESTS>
      - | Specifies if NM performs an additional transition from Network Mode to
        | Repeat Message State (TRUE) or not (FALSE).
      - | Set to this item to TRUE or FALSE.
        | If not set, set to FALSE.
    * - <PNC-VECTOR-LENGTH>
      - Not available.
      - \*1
    * - <PNC-VECTOR-OFFSET>
      - Not available.
      - \*1
    * - <PNC-MAPPINGS>
      - Not available.
      - Set this item to empty.

| \*1 Set this item to 0.0 or 0 or FALSE because it relates to unsupported features. If not set, set to 0.0 or 0 or FALSE.
| \*2 Details are explained in :ref:`ServiceInstanceID_setting_label`.
| \*3 Set 0/1/2147483647 to <NM-CBV-POSITION> and <NM-NID-POSITION> to change the storage position of the CBV and NID contained in the NM message.
|     If 0/1 is set, CBV/NID is set to 0/1 byte. If 2147483647 is set, CBV/NID is not contained in nm messages.
|     When setting 0/1, set a different value for CBV and NID.
|     If not set, set CBV/NID to 0/1.
| \*4 Set in seconds. Valid up to 2 decimal places.
| \*5 <NM-NETWORK-TIMEOUT> shall be n * <NM-MSG-CYCLE-TIME> with n > 1.
| \*6 <NM-REPEAT-MESSAGE-TIME> shall be n * <NM-MSG-CYCLE-TIME>.

.. _ServiceInstanceID_setting_label:

ServiceInstanceID setting
"""""""""""""""""""""""""

| ServiceInstanceID can be set in association with <NM-NETWORK-HANDLE> with Short Name "NetworkHandle_Vlan" by describing
| <SD GID="NM-CONFIG">, <SD GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">, <SD GID="InstanceID"> and <SDX-REF DEST="NM-NETWORK-HANDLE"> as shown below.
| In the example below, the ServiceInstanceID of <NM-NETWORK-HANDLE> with Short Name "NetworkHandle_Vlan" is "1". These are set using VRTE Studio.

.. code-block:: xml

    <NM-INSTANTIATION>
      <SHORT-NAME>NmInstantiation_Vlan</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="NM-CONFIG">
            <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
              <SD GID="InstanceID">1</SD>
              <SDX-REF DEST="NM-NETWORK-HANDLE">/RB/VRTE/ma1_pkg/Machines/ma1/NmInstantiation_Vlan/NetworkHandle_Vlan</SDX-REF>
            </SDG>
          </SDG>
        </SDGS>
      </ADMIN-DATA>
      <NETWORK-HANDLES>
        <NM-NETWORK-HANDLE>
          <SHORT-NAME>NetworkHandle_Vlan</SHORT-NAME>
          <VLAN-REFS>
            <VLAN-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/RB/VRTE/ma1_pkg/MachineDesigns/Machine_MD1/Machine_MD1_ECC1</VLAN-REF>
          </VLAN-REFS>
        </NM-NETWORK-HANDLE>
      </NETWORK-HANDLES>
    </NM-INSTANTIATION>

*****************
Known Limitations
*****************

The known limitations of the VRTE NM implementation are summarized in the ``Known Limitations`` section
see :doc:`known_limitations`


******
HowTos
******

*Optional:
Description of the use cases, hints, best practices for the FC, i.e.
what the user has to do to configure and deploy the FC, for the typical
needs/expectations he can have. Make a sub-chapter for each how to.*


*************
Miscellaneous
*************

Not available yet.

*********
Glossary
*********

*Optional:
Add an alphabetically sorted list of component specific terms and abbreviations.
Use the sphinx ``.. glossary::`` directive for this purpose.*
