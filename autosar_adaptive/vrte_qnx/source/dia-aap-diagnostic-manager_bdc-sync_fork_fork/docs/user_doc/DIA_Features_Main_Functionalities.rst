..
   (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

Features / Main Functionalities
-------------------------------

The organization and responsibilities of Adaptive Platform Diagnostic
Management has many analogies with the Diagnostic Stack in the
Classic Platform. Conceptually, the Diagnostic architecture splits into
three sub-components; Diagnostic Communication Manager, Diagnostic Event
Manager and Transport Protocol (DoIP).

Diagnostic Event Manager (DEM)
   – implements the handling of Diagnostic Events (application errors or
   other interesting reports by an application to Diagnostic Management
   for later storage and retrieval), the binding of Diagnostic Trouble
   Codes (DTCs) to Diagnostic Events and the updating of the DTC status.

   Diagnostic :ref:`Events<ARMetaClass_DiagnosticEvent>` are system-wide unique – an :ref:`Event<ARMetaClass_DiagnosticEvent>` can only be reported by a
   single application. In the Adaptive Platform, an application gains
   access to an :ref:`Event<ARMetaClass_DiagnosticEvent>` through a port prototype categorized by **DiagnosticMonitorInterface**.

   Diagnostic Management only considers a :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` that has a
   Diagnostic Trouble Code (DTC) mapping. In the Adaptive Platform
   implementation, DTCs and their associated environmental information
   (called a *Freeze Frame*) are stored in a file on the filesystem
   using the Persistency Functional Cluster (this differs from the
   Classic Platform where event memory is reserved in non-volatile
   storage). When the Freeze Frame content is collected, the
   Adaptive Platform Diagnostic Manager triggers a read of the
   associated Diagnostic Identifiers (DIDs) through the DCM Interface
   and writes it to the related file.

   The Diagnostic Management supports :ref:`Aging<Aging>` for DTCs, when element
   :ref:`DiagnosticTroubleCodeProps.aging<DiagnosticTroubleCodeProps.aging>` exists
   and references a :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>` configuration.
   AgingCounter for related DTCs is only processed when the referred
   :ref:`AgingCycle<DiagnosticAging.agingCycle>` is qualified as passed or
   non-failed dependent on the configured parameter
   :ref:`AgingRequiresTestedCycle<DiagnosticMemoryDestination.agingRequiresTestedCycle>`.
   If the :ref:`AgingThreshold<DiagnosticAging.threshold>` is reached, then DTC-related data,
   DTC's snaphost records and extended data records are cleared from event memory and some status bits are reset.

   The Diagnostic Management can report current value of aging counter in
   the extended data record element if there is a configuration that maps
   this internal data element to extended data record. Then this information
   can be requested by UDS service 0x19 - subfunction 0x06 reportDTCExtendedDataRecordByDTCNumber.
   However, this internal data element is not stored in the extended data record
   in event memory storage on filesystem.

   The Diagnostic Management provides an occurrence counter for each event memory entry,
   which is defined as the number of repetitions of that error. Its value is updated
   according to the DEXT parameter :ref:`DiagnosticCommonProps.occurrenceCounterProcessing<DiagnosticCommonProps.occurrenceCounterProcessing>`
   and can be reported in the extended data record elements if there is a configuration that
   maps this internal data element to extended data record. Then this information
   can be requested by UDS service 0x19 - subfunction 0x06 reportDTCExtendedDataRecordByDTCNumber.

   The Diagnostic Management can report current value of fault detection counter
   in the extended data record element if there is a configuration that maps
   this internal data element to extended data record. Then this information
   can be requested by UDS service 0x19 - subfunction 0x06 reportDTCExtendedDataRecordByDTCNumber.
   However, this internal data element is not stored in the extended data record
   in event memory storage on filesystem.

   Diagnostic Management supports the immediate storage on first occurrence to non-volatile memory for DTCs,
   when element :ref:`DiagnosticTroubleCodeProps.immediateNvDataStorage<DiagnosticTroubleCodeProps.immediateNvDataStorage>`
   exists and is set to true. Following the storage at first occurrence, any further changes in the
   event related data of the according DTC will be stored during shutdown.

Diagnostic Communication Manager (DCM)
   – responsible for the UDS (and, in the Classic Platform, SAE J1979)
   communication paths and execution of Diagnostic services. The DCM
   forwards Diagnostic requests coming from an external diagnostic scan
   tool and is further responsible for assembly of response messages
   (DTC, status information,etc ) which will be transferred to the vehicle
   internal tester or an external diagnostics tool.

   Diagnostic Management supports UDS Diagnostic Sessions
   (Figure :ref:`uds_session_handling <uds_session_handling>`). A Diagnostic tester
   (whether an external tester or onboard test system) issues Diagnostic
   requests for processing by Diagnostic Management within the context
   of a specific Diagnostic Session.

Transport Protocol (DoIP)
   – The Adaptive Platform Diagnostic Management supports the
   communication protocol “Diagnostics-over-IP” (DoIP) and any suitable
   Diagnostics UDS client can be used with xAAP Diagnostic Management. In the
   Classic Platform the Transport Protocol was handled separately from
   DEM and DCM.

The following DEM C++ API Interfaces available on xAAP:

-  ``ara::diag::OperationCycle`` – Contains methods to restart an operation cycle.
   Applications can register a notifier call back that gets called when an operation cycle is changed

-  ``ara::diag::DTCInformation`` – Notification about the change in the status of a
   DTC. Application can subscribe to the offered service. Once
   subscribed to the service, Diagnostic Manager will provide/notify the
   event via function

-  ``ara::diag::Monitor`` – Contains either the last unqualified test
   result of the diagnostic monitor or commands to control the
   debouncing or to force a pre-storage.

-  ``ara::diag::Event`` – Contains the current status of the event. Once
   subscribed to the service, the user Application can get
   ``EventStatus`` via function.

-  ``ara::diag::Condition`` - Contains methods to set or get the state of the conditions
   mapped to an event.

The following DCM C++ API Interfaces available on xAAP :

-  EcuReset (SID 0x11).

-  Routine Control (SID 0x31).

-  DataIdentifier (SID 0x22, 0x2E).

-  SecurityAccess (SID 0x27).

-  Download Process Request Download (SID 0x34).

-  Transfer Data (SID 0x36).

-  Transfer Exit (SID 0x37).

-  Diagnostic Conversation – Provides current status of the *diagnostic
   conversation* ( e.g active session / security level) between the
   Diagnostic Tester (the client) and the Diagnostic Manager (the
   server). An example diagnostic conversation is provided as part of xAAP.

xAAP Diagnostic Management is completely dynamically configured. xAAP uses EcuCfg flatbuffers files deployed to the Target ECU to configure
Diagnostic Extract information (see :ref:`sect:diag_dext`) – i.e. the diagnostic information that may
change as software on the ECU is updated – and the main
TCP/DoIP settings. Configuration is covered in more detail below in :ref:`sect:diag_configuration`.

.. _sect:diag_uds:

Unified Diagnostic Services
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Fundamental to AUTOSAR Diagnostic Management is the reception and
processing of ISO 14229-1:2013[1] Unified Diagnostic
Services (UDS) requests from the network layer.

.. figure:: images/diag_session.png
   :name: diag_session
   :align: center
   :class: with-shadow

On receiving a UDS request, Diagnostics extracts the transport layer independent UDS information and then attempts to process the request by associating the request to an existing UDS session and checking if the diagnostic request is allowed within current session and security settings, has the correct parameters (length, Service Identifier (SID), sub-function, Condition, ). If the checks fail then the request is rejected however if the check passes then Diagnostics is responsible for either generating a response internally or passing the request to an external application for processing.

.. rst-class:: clear-both

Unified Diagnostic Services (UDS) are not specific to AUTOSAR but as a
diagnostic communication protocol designed for use in the ECU
environment within the automotive electronics the protocol has been
standardized within . UDS communication consists of a request from a UDS
client and a response from Diagnostics, a client starts the UDS service
with a request to the ECU and after processing the latter sends back a
positive or negative response (or no response if responses are
suppressed).

UDS defines many services that can be used to access information within
an ECU, to control diagnostic functions within an ECU, and to establish
and control diagnostic sessions
(Figure :ref:`uds_session_handling <uds_session_handling>`) . DiagnosticSessionControl service is used to
transition between the default session and specific sessions such as
*programming*.

.. figure:: images/uds_session_handling.png
   :alt: UDS Session Management
   :align: center
   :name: uds_session_handling

   UDS Session Management

.. _sect:diag_uds_handling:

UDS Handling
~~~~~~~~~~~~
For a UDS Request handling xAAP includes a single service interface between the DM process
and the Diagnostic library in the Adaptive Application, All DIDs, Routine ids, and security
levels are routed through the one Proxy/Skeleton and thus resource consumption is greatly reduced
from the previous ara::com approach used prior to AUTOSAR AP19-03.

A consequence of using a single service interface is that Diagnostics needs to be able to determine
 the correct application for an UDS request. In xAAP, this information is retrieved from the configuration;
 namely the DEXT and Application Manifest (which includes Process Design and InstanceSpecifier).
 The DID will be mapped with the diagnostic mapping (**DiagnosticDataPortMapping**) to the
 application side (Application Manifest). The **ProcessDesign** defines the relevant Adaptive Application
 and thus which interface to use (select correct Proxy/Skeleton). The **InstanceSpecifier** is passed in the
 **ServiceHandler** which goes to the ara::diag library for the selected process and thus identifies the specific
 port interface.

.. _sect:diag_configuration:

Diagnostic Interfaces
~~~~~~~~~~~~~~~~~~~~~

Prior to AUTOSAR AP19-03, Diagnostics used ara::com based service-oriented
communication whereby the Adaptive Application communicated directly
with the Diagnostic Manager Service Interface. The ara::com approach required a
Service Interface for each Routine ID, each DID, each security level,
and for each Service Interface a Proxy/Skeleton pair needed to be
generated. This process was considered too inflexible and too onerous
from a tooling perspective and hence starting with AP19-03, the
Diagnostic Management Functional Cluster changed from being part of the
Adaptive Services to being part of the Adaptive Foundation and the
configuration style changed from the ara::com service-orientated communication
using Service Interfaces to an approach using C++ APIs and AUTOSAR
port-prototypes categorized by ara::diag **Diagnostic Interface**\ s.

xAAP Diagnostic Management provides only C++ ara::diag interfaces. A **DiagnosticMapping**
in the Diagnostic Extract (DEXT) has to be provided, in particular with respect to
``RID``, ``DID``, and ``SecaLevel``.

.. _sect:diag_dtcs:

Diagnostic Trouble Codes
~~~~~~~~~~~~~~~~~~~~~~~~

A Diagnostic Trouble Code (DTC) defines a unique identifier mapped to a
:ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` using an **DiagnosticEventToTroubleCodeUdsMapping** ARXML element.
The DTC is used by Diagnostic Management to uniquely identify data within the event memory database.

Each DTC is a 3-byte value. A DTC is subject to multiple interpretations
and RTE-VRTE supports iso14229_1. Different interpretations
affect only the reports from Diagnostics and do not otherwise influence
functionality.

Multiple DTCs can be combined using a **DiagnosticTroubleCodeGroup** to permit Diagnostics to address
all of the DTCs in the group in one operation. A DTC group is identified
by using a dedicated DTC value out of the range of valid DTCs. For
convenience, Diagnostics provides the DTC group ``GroupOfAllDTCs`` (assigned to the DTC
group identifier ``0xFFFFFF`` ) that contains always all configured DTCs.

.. _sect:diag_dext:

AUTOSAR Diagnostic Extract
~~~~~~~~~~~~~~~~~~~~~~~~~~

Diagnostics uses the AUTOSAR Diagnostic Extract Template (DEXT) for
configuration. DEXT is a standardized AUTOSAR exchange format that can
be used and communicated in a manner similar to the System Description.

The DEXT defines all aspects of Diagnostic communication (UDS services,
session configuration, security level configuration,..) and diagnostic
event management (Diagnostic Trouble Codes (DTCs), Diagnostic Events,
Operation Cycles,..). DEXT also supports the merging of information from
multiple sources enabling diagnostic configuration to be built up from
the most appropriate source whether that is the application developer,
integrator or OEM.
