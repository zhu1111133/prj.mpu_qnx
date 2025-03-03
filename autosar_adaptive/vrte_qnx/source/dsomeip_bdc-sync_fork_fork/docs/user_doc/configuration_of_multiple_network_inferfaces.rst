******************************************
Multiple Network Interfaces Configuration
******************************************

Notes about configuration of multiple network interfaces with Adaptive Studio.

Limitation
==========

Currently we support 1 service instance to 1 network interface. 

Mapping ARXML to JSON
=====================

`SomeipServiceInstanceToMachineMapping` (through its inherited `ServiceInstanceToMachineMapping`) associates `SomeipServiceInstances` (`Provided` or `Required`) with an `EthernetCommunicationConnector`.
The `EthernetCommunicationConnector` references via `unicastNetworkEndpoint` a `NetworkEndpoint` contained in an `EthernetPhysicalChannel`.
(At most) a single `NetworkEndpoint` in the same `EthernetPhysicalChannel` is referenced by a `SomeipServiceDiscovery` element (in the role `multicastSdIpAddress`) per [constr_5045] of TPS_Manifest.
In addition to pointing to a `NetworkEndpoint` in the role `multicastSdIpAddress`, the `SomeipServiceDiscovery` element also contains a `someipServiceDiscoveryPort`.

This is enough to relate the `SomeipServiceInstance` to the `SomeipServiceDiscovery` (many thanks!).
See also "Figure 5.1 Machine Design" of TPS_Manifest:

.. figure:: img/MachineDesign.png

and "Figure 5.6 SOME/IP Service Discovery Configuration" (which details the curvy black link marked `multicastSdIpAddress` we added to 5.1):

.. figure:: img/SDConfiguration.png

To summarize, when visiting a SomeipServiceInstanceToMachineMapping we check its referenced EthernetCommunicationConnector. The EthernetCommunicationConnector will reference at most one NetworkEndpoint in the role unicastNetworkEndpoint. The referenced NetworkEndpoint is a child of an EthernetPhysicalChannel. Inside this parent EthernetPhysicalChannel there is at most one NetworkEndpoint that is referenced in the role multicastSdIpAddress by a SomeipServiceDiscovery element.

* the address in the `unicastNetworkEndpoint` `NetworkEndpoint` element referenced by the `EthernetCommunicationConnector` referenced by the `SomeipServiceInstanceToMachineMapping` together with
* the address in this `multicastSdIpAddress` `NetworkEndpoint` and
* the `someipServiceDiscoveryPort` inside the referencing `SomeipServiceDiscovery` element
can be used to generate the service discovery information in the JSON corresponding to each Provided or Required SomeipServiceInstance

Configuration
=============

In order to confire for example 2 network interfaces we should do the following:

Create 2 'Inteface Deployments' from Instance Manifest Editor, for a 'Service Interface' defined in in hadl file:

.. figure:: img/Instance_manifest_Deployments.png

Add 2 Clients for the client 'MachineDesign' and then 2 Services for the server 'MachineDesign', each pointing to one of the deplyments created above:

.. figure:: img/Instance_manifest_MA2_requiredServiceInstance.png

Using AR Explorer tab we should be able to perform next operations.

Create 2 'EthernetPhysicalChannel' for each Machine, each with 2 'NetworkEndpoint', one used as 'unicast' and the other as 'multicast':

.. figure:: img/ARExplorer_EthernetPhysicalChannel_MA2.png

For each 'MachineDesign' we create 2 'EthernetCommunicationConnector', each pointing to one of the 'unicast' NetworkEndpoint, and we set the desired UDP/TCP port number:

.. figure:: img/ARExplorer_MachineDesign_MA2_EthComConn.png

Again for each 'MachineDesign' we create 2 'SomeipServiceDiscovery', each pointing to one of the 'multicast' NetworkEndpoint and, very importantly, this 'multicast' and the previous 'unicast' belong to the same 'EthernetPhysicalChannel', THIS BEING THE CONNECTION NEEDED TO GENERATE SD INFORMATION:

.. figure:: img/ARExplorer_MachineDesign_MA2_SomeipSD.png

To link instance to network we need to add 2 'SomeipServiceInstanceToMachineMapping' for BOTH client and server in which an 'EthernetCommunicationConnector' is mapped to a 'SomeipServiceInstance' ('Required' or 'Provided', depending if its the client or the server):

.. figure:: img/ARExplorer_ServiceInstanceMapping_fusion.png

Generated JSON
==============

The generated JSON file should have, for the client machine, 2 'required_services' in the 'service_discovery_manager' object, each with a 'service_discovery' array containing one object with SD configuration:

.. figure:: img/JSON_MA2.png

Similar, for the server machine JSON, 2 'services', each with a 'service_discovery' array containing one object with SD configuration: 

.. figure:: img/JSON_MA1.png