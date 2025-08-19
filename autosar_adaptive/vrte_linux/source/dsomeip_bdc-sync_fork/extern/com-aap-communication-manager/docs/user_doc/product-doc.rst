###############################################
Product Documentation Communication Management
###############################################

*************
Introduction
*************

Communication Management (COM) is a Functional Cluster within the Adaptive Platform architecture.
As a Functional Cluster, Communication Management presents a C++ API to applications
that implements service-oriented communication. A service is a functional unit offered by
an application that can be dynamically discovered by another application at run-time and
invoked.

The Communication Management C++ API is implemented within the namespace ara::com, 
and provides the service-oriented communication (provider Skeleton and client Proxy
classes), and supports service discovery to enable clients and services to be programmatically
connected.

The connection and discovery is done via a binding. This can be either via SOME/IP protocol or
via an IPC mechanism.

The Functional Cluster code is provided as a set of libraries. These libraries need
to be linked into any application that uses service-oriented communication.

The Functional Cluster consists of:

- Two libraries (libcom-communication-manager.a & libpipc.a). These libraries need to be linked into any application that uses service-oriented communication.
- Two daemons (``arapipcd`` and ``someip_domain_gateway``). These daemons need to run on the same OS-instance in order to support the functionality of the library.
  Note that ``someip_domain_gateway`` only needs to run if communication with SOME/IP binding is required.
- A set of headers to be compiled into any application that uses service-oriented communication.
- A code-generator which is part of VRTE-Studio and vrte_fs to generate code which needs to be compiled with/into any application that uses service-oriented communication. 
  This is not part of the cluster package but comes with the tooling-packages.
- A configuration-generator which is part of VRTE-Studio and vrte_fs to generate configuration artifacts. This is not part of the cluster package but comes with the tooling-packages.


A good introduction to COM in Adaptive AUTOSAR is the `AUTOSAR_EXP_ARAComAPI.pdf` available under
`https://www.autosar.org/`. The chapters 1 to 7 of this explanatory document introduce the concepts of
proxies , skeletons, services, events, methods, fields, instance identifiers and instance specifiers.
This background is needed to work through the following sections.


************
Interaction
************
 
.. uml:: arch_overview.plantuml

The diagram shows the basic parts of the AUTOSAR VRTE COM architecture.

The AUTOSAR proxy and skeleton applications communicate with each other and the daemons over ara::com interfaces, which are implemented using an IPC mechanism.

Service discovery is handled by the ``arapipcd`` daemon for IPC bindings and by the ``someip_domain_gateway`` for SOME/IP bindings.
After completing FindService via service discovery, each AUTOSAR application communicates directly with the other application.

In case of a SOME/IP binding, the gateways on the local & remote machine create a communication bridge for both applications:
The gateway on the local machine converts the data to SOME/IP packets and sends them to the gateway on the remote machine via a network stack,
which handles the distribution of the date at the receiver side.


Basic flow of data between AUTOSAR applications
""""""""""""""""""""""""""""""""""""""""""""""""

.. uml:: arch_detailed.plantuml

For instance an AUTOSAR application providing a service with an event needs to model the service and
event via VRTE Adaptive Studio. This modelling gets transformed into standard AUTOSAR arxml. Out of this
arxml VRTE tools generate C++ ara::com source code classes (Proxy and Skeleton). 

The AUTOSAR application (also C++) can use these ara::com interface classes (Proxy & Skeleton) to publish & receive data via the event in the service.

Internally, the generated ara::com binding classes transmit the data of the published event directly
to shared memory locations setup by the ARA on PIPC Daemon (arapipcd) and inform all subscribers that new event data is available.

If the service of the event was configured to use IPC (Inter process communication) only, AUTOSAR applications
that have subscribed via ara::com to this event will fetch the data directly from the shared memory locations set up by ``arapipcd``.
Methods also use shared memory locations set up by the ``arapipcd``.

In the IPC use-case service-discovery, events, methods and fields only require a running ``arapipcd``. 
This means that in case all applications only provide and use IPC services, there is no need to start the ``someip_domain_gateway``.

If the service of the event was configured to use SOME/IP as the underlying network binding,
the ``someip_domain_gateway`` acts as an additional subscriber and receives the data of the published event in these shared memory locations.
It then forwards the data of the event via the someip library (based on com-someip) over the network to all remote subscribers
of the event by using the TCP/IP stack of the OS.


*******************************
Features / Main Functionalities
*******************************

VRTE supports events, methods and fields via standard ara::com using SOME/IP and also using a VRTE-specific IPC mechanism.

- Events, methods and fields via SOME/IP (using a central gateway per OS instance)
- Events, methods and fields via IPC on the same OS instance
- End-to-end protection for events as in `AUTOSAR_SWS_CommunicationManagement.pdf`/section 7.2
- Signal2Service for events as in `AUTOSAR_TPS_ManifestSpecification.pdf`/section 11.

The IPC mechanism used in VRTE is based on the IPC library PIPC. For more information on PIPC please see the PIPC 
documentation section further below.
	

********
API List
********

.. doxygenclass:: ara::com::ComErrorDomain
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ComException
   :project: VRTE
   :members:

.. doxygenclass:: ara::com::InstanceIdentifier
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ProxyEvent
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ProxyField
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ProxyMethod
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ProxyMethodFireForget
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::ServiceNotAvailableException
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::SkeletonEvent
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::SkeletonField
   :project: VRTE
   :members:
   
.. doxygenclass:: ara::com::SkeletonMethod
   :project: VRTE
   :members:

.. doxygenclass:: ara::com::SkeletonMethodFireForget
   :project: VRTE
   :members:


*****************************
Configuration and Integration
*****************************

Configuration Files for VRTE COM
""""""""""""""""""""""""""""""""

.. uml:: tool_flow.plantuml

The AUTOSAR Adaptive service interfaces with its events, methods and fields and the used complex datatypes are modelled in VRTE Adaptive Studio in a hadl-file using the built-in editor.
The deployment of the services on SOME/IP can then be modelled in the VRTE Adaptive Studio Instance Manifest Editor. The VRTE Platform Types are provided with the VRTE Adaptive Studio.
Only the machine designs of the AUTOSAR adaptive network need to be configured beforehand via standard arxml. The arrows above are meant to depict the workflow from configuration to
the generation of configuration files for the target and finally the usage of these files by the different processes. There are two main options for configuration:
1. SOME/IP-Deployment for services which are used over the (SOME/IP) network and 2. IPC-deployment for services which are only used on the same node. Currently IPC-deployment
means that the user provides no deployment and we create IDs by hashing the names from the hadl file. Therefore green parts in the diagram can be omitted for an IPC-only configuration.
Of course local processes can also use SOME/IP-deployed services provided on the same node, this might be needed when a service should be used locally as well as remotely.

The arxml-files then can be converted into configuration files for the binary ``someip_domain_gateway`` to configure the AUTOSAR VRTE COM infrastructure on the node in question.
Also the needed code for the user-aplications is generated out of the arxml-files.

.. note::

  The generated code currently contains also the deployment configuration, so no additional configuration file is needed for the individual applications.

To have a working adaptive application it is vital to provide all arxml beneath the root folder of an Adaptive studio project
to each generator of configuration files (i.e. the Flatbuffers Configuration generator (flatcfg output), the ara::com API generator (C++ output) and the
SOME/IP Configuration generator (JSON output)). For the command-line generation (in a build pipeline for example) the vrte_fs tool can be used. 


Configuration files arapipcd
"""""""""""""""""""""""""""""""""""""""""

The binary ``arapipcd`` does not need any extra configuration files.


Configuration files someip_domain_gateway
"""""""""""""""""""""""""""""""""""""""""

The binary ``someip_domain_gateway`` obtains from the conversion of AUTOSAR arxml to configuration three files:

- 1 flatcfg config files ending in ``.bin`` (+ 1 flatcfg file for its log configuration)
- 1 json configuration file ending in ``.json``

The flatcfg config files configure the ``someip_domain_gateway`` binary in such a way that local events or method calls
with a SOME/IP binding are forwarded/received (depending whether a service is used or provided) by the ``someip_domain_gateway`` via the network as SOME/IP packets and they also
configure the logging behavior of ``someip_domain_gateway``.
The flatcfg file in VRTE configuring the COM behavior is called ``com__SWCL_1_flatcfg.bin`` or ``com_<proc name>__SWCL_1_flatcfg.bin`` (This
depends if a process was defined in arxml or not). The location of the ``com__SWCL_1_flatcfg.bin`` is determined by the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.
If ``ECUCFG_ENV_VAR_ROOTFOLDER``=``/opt/vrte/etc/config/`` then the flatcfg file should be copied on the filesystem at ``/opt/vrte/etc/config/com__SWCL_1_flatcfg.bin``.
The flatcfg file configuring logging for ``someip_domain_gateway`` is called ``log_<proc name>__SWCL_flatcfg.bin`` and also resides in the directory specified by ``ECUCFG_ENV_VAR_ROOTFOLDER``.
The flatcfg files are not human readable. In order to generate the flatcfg .bin files, besides ``vrte_fs`` or VRTE Studio also ``flatc`` must be used.
``vrte_fs <arxmls> flatbuffers -sc SWCL_1 -fc com -o <gen-dir>`` will generate ``com_flatcfg.fbs`` and ``com_flatcfg.json``.
The output of the ``vrte_fs`` can be used by ``flatc`` to generate the flatcfg bin files. The following command can be used to generate the .bin files:
``flatc -o <gen-dir> -b -c com_flatcfg.fbs com_flatcfg.json``.  The correct file name pattern of the flatcfg bin file must be ``com_<proc name>__<software cluster>_flatcfg.bin``.
If the output .bin of the ``flatc`` doesn't have the correct pattern as previous stated, then it must be renamed to that specific pattern. 
``com__SWCL_1_flatcfg.bin`` has missing ``<proc name>`` but will also work.

The json config file of the ``someip_domain_gateway`` configures the SOME/IP library. It specifies which IP-Addresses,
network ports, network protocols (UDP or TCP) are used for the deployed services.
The name of the json file is usually ending with ``_someip.json``.
The location of the file can be any directory. On startup the binary ``someip_domain_gateway`` reads the env 
variable ``DSOMEIP_CONFIGURATION`` to find the full path of the json file. For instance::

   # define ECUCFG_ENV_VAR_ROOTFOLDER
   export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/data
   # com__SWCL_1_flatcfg.bin is then under /opt/vrte/etc/data/com__SWCL_1_flatcfg.bin
   # log_<proc name>__SWCL_flatcfg.bin is then under  /opt/vrte/etc/data/log_<proc name>__SWCL_flatcfg.bin
   # and ...
   export DSOMEIP_CONFIGURATION=/opt/testapps/config/Machine_IT_UsrDoc_SomeNode_someip.json
   someip_domain_gateway

hadl Configuration in more detail
"""""""""""""""""""""""""""""""""

TODO: How many details should be added here, what is covered by the tool-team?
   
To get started look at the COM example projects in VRTE Adaptive Studio
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

TODO: This section needs rework.


*****************
Known Limitations
*****************

The known limitations of the VRTE COM implementation are summarized in the ``Known Limitations`` section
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

Frequently Asked Questions
""""""""""""""""""""""""""""""""

How do I configure a service to use IPC?
  IPC is "configured" implicitly by not configuring a SOME/IP service interface deployment for the service, there is no IPC-specific configuration required.
Can I use true zero-copy IPC?
  Not yet! IPC communication is currently always serialized and hence copied.
Are Events & Method Calls processed in the same order they are sent?
  The specification only guarantees for samples of a single Event to be received in the same order they are sent, further guarantees are not specified.
  So if a Skeleton sends sample S1E1 and then sample S2E1 of Event E1, the reception order in a related Proxy is guaranteed to be S1E1->S2E1.
  However, the following situation is a valid scenario:
  If the Skeleton sends samples S1E1 of Event E1 and then S1E2 of Event E2, then the Proxy might receive those events in the order S1E2->S1E1.
  Keep in mind that even if the reception of events were sequential, due to multi-threading an order reversal could still be perceived:
  Let the reception order of the last example in fact be S1E1->S1E2. If an Event Receive Handler is configured for both Events in a separate thread
  for each of these Events, the operating system's scheduling might lead to an order reversal of the invocation of those Event Receive Handlers.
  For Methods note that even sequential Method Calls could be processed and returned in reverse order, especially in case the method call processing mode is set to kEvent.
Can I use custom allocators for my data types, which I use in Methods or Events?
  Custom allocators are not usable for types, which are used with COM interfaces. This is also still a discussion topic in the AUTOSAR consortium.


*********
Glossary
*********

*Optional: 
Add an alphabetically sorted list of component specific terms and abbreviations.
Use the sphinx ``.. glossary::`` directive for this purpose.*
