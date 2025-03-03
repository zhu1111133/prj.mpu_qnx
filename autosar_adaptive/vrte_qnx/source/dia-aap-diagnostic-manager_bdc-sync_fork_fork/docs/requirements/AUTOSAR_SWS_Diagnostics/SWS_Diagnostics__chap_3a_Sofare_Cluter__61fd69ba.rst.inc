Software Cluster
================

The AUTOSAR adaptive platform is able to be extended with new software packages without re-flashing the entire ECU. The
individual software packages are described by `SoftwareCluster`_. To support the current approaches of diagnostic
management (like software updates), each `SoftwareCluster`_ have its own DiagnosticAddresses.

DM is intended to support an own diagnostic server instance per installed `SoftwareCluster`_. All diagnostic server
instances share a single TransportLayer instance (e.g. DoIP on TCP/IP port 13400).


.. _chap_3a_Diatic_Server__9afa6b1c:

Diagnostic Server
-----------------

_`sec_3a_DiagnosticServiceHandlingOverview`\ The `Diagnostic Communication Management`_ response handling basically
resembles the functionality of the `Dcm`_ BSW module of the AUTOSAR Classic platform. I.e. it is responsible for
processing/dispatching of diagnostic services according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_. That means:

- Receiving UDS diagnostic request messages from the network layer
- Extracting transport layer independent UDS information from it.
- Dispatching the request towards the Diagnostic Server instances depending on target address and target address type
  (physical or functional) of received UDS request message
- Correlating the diagnostic request to an existing UDS session (if already exists)
- Checking whether the diagnostic request is allowed within current session and security settings
- If diagnostic request is NOT allowed, generate negative UDS response and send it to the network layer
- If diagnostic request is allowed, depending on `DM`_'s configuration and request type,

  - either process the service internally within `Diagnostic Communication Management`_ function block of `DM`_
  - or process the service internally within `Diagnostic Event Management`_ function block of `DM`_
  - or hand it over for processing to an (external to `DM`_\ ) Adaptive Application


The figure below depicts those processing steps and functional blocks of `DM`_'s `Diagnostic Communication Management`_
part.

.. _`Architecture Diagnostic Communication Management`:

.. figure:: img/dcm_arch_overview.png
   
   Architecture Diagnostic Communication Management
   

.. _chap_3a_Diatic_Maners_extnal_depies__62ffc318:

Diagnostic Managers external dependencies
-----------------------------------------

.. _fig_3a_DmExternalDependencies:

.. figure:: img/DM_external_dependencies.png
   
   Diagnostic Managers external dependencies
   
