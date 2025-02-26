.. _SWS_StateManagement:

#################################
Specification of State Management
#################################

   ========================== =================================
   Document Title             Specification of State Management
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 908
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== =================================
   
   +---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                                             |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Updated method name in Interface towards Update And Configuration Management                                  |
   |            |         |                            | - Added new error codes in Interface towards Update And Configuration Management                                |
   |            |         |                            | - Fixed error handling in Interface towards Update And Configuration Management                                 |
   |            |         |                            | - Removed timeout supervision for update session                                                                |
   |            |         |                            | - Removed items regarding LastResetCause in Interface towards Diagnostic Management                             |
   |            |         |                            | - Added references from chapter 7 to chapter 9                                                                  |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Interface towards Update And Configuration Management updated                                                 |
   |            |         |                            | - Interface towards Diagnostic Management updated                                                               |
   |            |         |                            | - Introduced Diagnostic Reset based on Communication Groups                                                     |
   |            |         |                            | - Interface towards Platform Health Management updated                                                          |
   |            |         |                            | - Error reactions for supervised entity failures moved to State Management                                      |
   |            |         |                            | - Introduced PowerModes based on Communication Groups                                                           |
   |            |         |                            | - RequestState and ReleaseRequest interface removed                                                             |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Interface with ExecutionManagement changed to StateClient                                                     |
   |            |         |                            | - RequestState and ReleaseRequest kept deprecated                                                               |
   |            |         |                            | - Changed Document Status from Final to published                                                               |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Removed components                                                                                            |
   |            |         |                            | - RequestState and ReleaseRequest are now deprecated                                                            |
   |            |         |                            | - State Managements internal states can now be influenced by "Trigger" and are distributed by "Notifier" fields |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Initial release                                                                                               |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------+


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is
for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any
use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The
commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational
purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means,
without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for
non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.


************************************
Introduction and functional overview
************************************

This document is the software specification of the `State Management`_ functional cluster within the `Adaptive Platform
Services`_.

`State Management`_ is responsible for determination the state of any of its internal statemachines, based on
information received from other `AUTOSAR Adaptive Platform`_ `Application`_ or `Adaptive Application`_.

`State Management`_ controls state of (partial networks using provided fields (\ `NetworkHandle`_\ ) of `Network
Management`_.

`State Management`_ interacts with the `Execution Management`_ to request `Function Group`_ and the `Machine State`_ to
enter specific states that are determined by project requirements. `Function Group State`_ might additionally depend on
`Network Management`_ State.

`State Management`_ provides access to its internal state via ara::com services. A particular service implements one of
standardized service interfaces. The service interfaces have fields for getting current state (field "Notifier" (see
section  `State Management TriggerOut`_\ ) ) and requesting new state (field "Trigger" (see section  `State Management
TriggerIn`_\ )). `AUTOSAR Adaptive Platform`_ `Application`_ or `Adaptive Application`_ can use the fields for reacting
on the system state changes or for influencing the system state(when they are configured to have write permissions).

Chapter `Functional specification`_ describes how `State Management`_ concepts are realized within the `AUTOSAR
Adaptive Platform`_.


Interaction with AUTOSAR Runtime for Adaptive
=============================================

The set of programming interfaces to the `Adaptive Application`_ is called AUTOSAR Runtime for Adaptive (ARA). APIs
accessed by `State Management`_ using the interfunctional cluster API is described in Appendix  `Interfunctional
Cluster Interfaces`_ which is not part of ARA.

The Adaptive AUTOSAR Services are provided via mechanisms provided by the `Communication Management`_ functional
cluster `DOC_SWS_2d_CommunicationManagement`_ of the `Adaptive Platform Foundation`_


**************************
Acronyms and Abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to the `State Management`_ module that are not included
in the AUTOSAR glossary\ `DOC_TR_2d_Glossary`_.


.. _table_3a_Technical_20_Terms:
   
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Terms:**                                                                                       | **Description:**                                                                                                        |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`State Management`\ State Management                                                            | The element defining modes of operation for `AUTOSAR Adaptive Platform`_. It allows flexible definition of functions    |
   |                                                                                                  | which are active on the platform at any given time.                                                                     |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Execution Management`\ Execution Management `DOC_SWS_2d_ExecutionManagement`_                  | The element of the `AUTOSAR Adaptive Platform`_ responsible for the ordered startup and shutdown of the `AUTOSAR        |
   |                                                                                                  | Adaptive Platform`_ and `Adaptive Application`_.                                                                        |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Platform Health Management`\ Platform Health Management `DOC_SWS_2d_PlatformHealthManagement`_ | A `Functional Cluster`_ within the `Adaptive Platform Foundation`_                                                      |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Communication Management`\ Communication Management `DOC_SWS_2d_CommunicationManagement`_      | A `Functional Cluster`_ within the `Adaptive Platform Foundation`_                                                      |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Network Management`\ Network Management `DOC_SWS_2d_NetworkManagement`_                        | A `Functional Cluster`_ within the `Adaptive Platform Services`_. Part of `Communication Management`_.                  |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Diagnostic Management`\ Diagnostic Management `DOC_SWS_2d_Diagnostics`_                        | A `Functional Cluster`_ within the `Adaptive Platform Services`_                                                        |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Update and Configuration Management`\ Update And Configuration Management                      | A `Functional Cluster`_ within the `Adaptive Platform Services`_                                                        |
   | `DOC_SWS_2d_UpdateAndConfigurationManagement`_                                                   |                                                                                                                         |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`NetworkHandle`\ Network Handle                                                                 | Network Handles are provided by `Network Management`_. A handle represents a set of (partial) networks.                 |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`process`\ process                                                                              | A `process`_ refers to the OS concept of a running process.                                                             |
   |                                                                                                  |                                                                                                                         |
   |                                                                                                  | **Attention:** `process`_ is **not equal** to `Modelled Process`_ (see below). Hence each `Modelled Process`_ has at    |
   |                                                                                                  | some time a related (OS) process but a process may not always have a related `Modelled Process`_.                       |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Modelled Process`\ Modelled Process                                                            | A `Modelled Process`_ is an instance of an `Executable`_ to be executed on a `Machine`_ and has a 1:1 association with  |
   |                                                                                                  | the ARXML/Meta-Model element `Modelled Process`_. This document also uses the term process (without the \`\`modelled''  |
   |                                                                                                  | prefix) to refer to the OS concept of a running process.                                                                |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Function Group`\ Function Group                                                                | A `Function Group`_ is a set of coherent `Modelled Process`_ which need to be controlled consistently. Depending on the |
   |                                                                                                  | state of the `Function Group`_, `process`_ (related to the `Modelled Process`_\ ) are started or terminated. `Modelled  |
   |                                                                                                  | Process`_ can belong to more than one `Function Group State`_ (but at exactly one `Function Group`_\ ). ``"MachineFG"`` |
   |                                                                                                  | is a `Function Group`_ with a predefined name, which is mainly used to control `Machine`_ lifecycle and `process`_ of   |
   |                                                                                                  | platform level `Application`_. Other `Function Group`_ are sort of general purpose tools used (for example) to control  |
   |                                                                                                  | `process`_ of user level `Application`_.                                                                                |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Function Group State`\ Function Group State                                                    | The element of `State Management`_ that characterizes the current status of a set of (functionally coherent) user-level |
   |                                                                                                  | `Application`_. The set of `Function Group`_ and their `Function Group State`_ is machine specific and are configured   |
   |                                                                                                  | in the `Machine Manifest`_ `DOC_TPS_2d_ManifestSpecification`_.                                                         |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Machine State`\ Machine State                                                                  | The state of `Function Group`_ ``"MachineFG"``  with some predefined states (Startup/Shutdown/Restart).                 |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Execution Manifest`\ Execution Manifest                                                        | `Manifest`_ file to configure execution of an `Adaptive Application`_.                                                  |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Machine Manifest`\ Machine Manifest                                                            | `Manifest`_ file to configure a `Machine`_. The `Machine Manifest`_ holds all configuration information which cannot be |
   |                                                                                                  | assigned to a specific `Executable`_ or `process`_.                                                                     |
   +--------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+

The following technical terms used throughout this document are defined in the official `DOC_TR_2d_Glossary`_ AUTOSAR
Glossary or `DOC_TPS_2d_ManifestSpecification`_ TPS Manifest Specification -- they are repeated here for tracing
purposes.


.. _table_3a_Glossary_20_Defined_20_Technical_20_Terms:
   
   +-------------------------------------------------------------------+--------------------------------------------+
   | **Term**                                                          | **Description**                            |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Application`\ Adaptive Application                     | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Application`\ Application                                       | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`AUTOSAR Adaptive Platform`\ AUTOSAR Adaptive Platform           | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Platform Foundation`\ Adaptive Platform Foundation     | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Platform Services`\ Adaptive Platform Services         | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Manifest`\ Manifest                                             | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Executable`\ Executable                                         | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Functional Cluster`\ Functional Cluster                         | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Software Cluster`\ Software Cluster                             | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Diagnostic Address`\ Diagnostic Address                         | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Identity and Access Management`\ Identity and Access Management | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Machine`\ Machine                                               | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Service`\ Service                                               | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Service Interface`\ Service Interface                           | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+
   | _`Service Discovery`\ Service Discovery                           | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +-------------------------------------------------------------------+--------------------------------------------+


********************************
Further applicable specification
********************************


Input documents & related standards and norms
=============================================

The main documents that serve as input for the specification of the `State Management`_ are:

_`DOC_TR_2d_Glossary`: "Glossary"; Publisher: AUTOSAR

_`DOC_SWS_2d_ExecutionManagement`: "Specification of Execution Management"; Publisher: AUTOSAR

_`DOC_SWS_2d_Diagnostics`: "Specification of Diagnostics"; Publisher: AUTOSAR

_`DOC_SWS_2d_NetworkManagement`: "Specification of Network Management"; Publisher: AUTOSAR

_`DOC_RS_2d_RSStateManagement`: "Requirements of State Management"; Publisher: AUTOSAR

_`DOC_TPS_2d_ManifestSpecification`: "Specification of Manifest"; Publisher: AUTOSAR

_`DOC_SWS_2d_CommunicationManagement`: "Specification of Communication Management"; Publisher: AUTOSAR

_`DOC_SWS_2d_PlatformHealthManagement`: "Specification of Platform Health Management"; Publisher: AUTOSAR

_`DOC_SWS_2d_UpdateAndConfigurationManagement`: "Specification of Update and Configuration Management"; Publisher:
AUTOSAR


***************************
Constraints and assumptions
***************************


Known limitations
=================

This section lists known limitations of `State Management`_ and their relation to this release of the `AUTOSAR Adaptive
Platform`_ with the intent to provide an indication how `State Management`_ within the context of the `AUTOSAR Adaptive
Platform`_ will evolve in future releases.

The following functionality is mentioned within this document but is not (fully) specified in this release:

- Section `State Management and Adaptive (Platform) Applications`_ This document will show the basic principles of the
  intended functionality of `State Management`_. To enable `State Management`_ to be portable, in future versions of this
  document standardized fields and values shall be introduced.
- Section `Interaction with Diagnostic Management`_ Communication Control for Diagnostic reasons this is not yet
  discussed with `Diagnostic Management`_.


Applicability to car domains
============================

If a superior `State Management`_ instance to the one from the ECU is available in a hierarchical car context, the
`State Management`_ of the ECU shall also evaluate events generated by the superior instance of `State Management`_.
Section `State Management in a virtualized/hierarchical environment`_ will give further details.


*****************************************
Dependencies to other Functional Clusters
*****************************************


Platform dependencies
=====================


Operating System Interface
--------------------------

`State Management`_ has no direct interface to the Operating System. All OS dependencies are abstracted by the
`Execution Management`_.


Execution Manager Interface
---------------------------

`State Management`_ is dependent on `Execution Management`_ to start and stop processes - as part of defined `Function
Group`_ or `Machine State`_. `State Management`_ therefore uses the API referenced in Appendix  `Interfunctional
Cluster Interfaces`_ and defined in `DOC_SWS_2d_ExecutionManagement`_. `State Management`_ additionally uses the
StateClient functionality of `Execution Management`_ to inform `Execution Management`_ about `State Management`_
Process State.


.. _chap_3a_Plaorm_Health_Manent__f1671c21:

Platform Health Management
--------------------------

`State Management`_ is dependent on the `Platform Health Management`_ `DOC_SWS_2d_PlatformHealthManagement`_ functional
cluster. `Platform Health Management`_ supervises configured entities and informs `State Management`_ when any of these
entities fails. `State Management`_ implements the actions needed to recover from such failed supervisions in a project
specific way.


.. _chap_3a_Diatic_Manent__3a90b2f1:

Diagnostic Management
---------------------

`State Management`_ is dependent on the `Diagnostic Management`_ `DOC_SWS_2d_Diagnostics`_ functional cluster.
`Diagnostic Management`_ request different reset types for a `Diagnostic Address`_ at `State Management`_. `State
Management`_ implements the actions in a project specific way and prevents the system from shutting down during an
active diagnostics session.


Update And Configuration Management
-----------------------------------

`State Management`_ is dependent on the `Update and Configuration Management`_
`DOC_SWS_2d_UpdateAndConfigurationManagement`_ functional cluster. `Update and Configuration Management`_ coordinates
the update sequence with `State Management`_ to set a set of `Function Group`_\ (affected by the update) to dedicated
states.


.. _chap_3a_Netork_Manent__75ca8974:

Network Management
------------------

`State Management`_ is dependent on the `Network Management`_ `DOC_SWS_2d_NetworkManagement`_ functional cluster.
`Network Management`_ provides multiple NetworkHandle fields which represents a set of (partial) networks. `State
Management`_ evaluates the NetworkCurrentState field to set `Function Group`_ to the corresponding `Function Group
State`_ and set the NetworkRequestedState field in dependency of `Function Group`_ and their `Function Group State`_ .
Additionally `State Management`_ shall prevent network from shutting down during an active update or diagnostic session.


Other dependencies
==================

Currently, there are no other library dependencies.


********************
Requirements Tracing
********************

The following tables reference the requirements specified in `DOC_RS_2d_RSStateManagement`_ and links to the
fulfillment of these. Please note that if column \`\`Satisfied by'' is empty for a specific requirement this means that
this requirement is not fulfilled by this document.

   
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Requirement**  | **Description**                                                                                                          | **Satisfied by**                                                                                                   |
   +==================+==========================================================================================================================+====================================================================================================================+
   | [_`RS_AP_00114`] | C++ interface shall be compatible with C++14.                                                                            | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00115`] | Public namespaces.                                                                                                       | [:need:`SWS_SM_91004`] [:need:`SWS_SM_91007`] [:need:`SWS_SM_91008`] [:need:`SWS_SM_91009`] [:need:`SWS_SM_91015`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91017`] [:need:`SWS_SM_91020`]                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00116`] | Header file name.                                                                                                        | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00119`] | Return values / application errors.                                                                                      | [:need:`SWS_SM_91010`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91014`] [:need:`SWS_SM_91017`]                        |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00120`] | Method and Function names.                                                                                               | [:need:`SWS_SM_91017`]                                                                                             |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00121`] | Parameter names.                                                                                                         | [:need:`SWS_SM_91015`] [:need:`SWS_SM_91017`]                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00122`] | Type names.                                                                                                              | [:need:`SWS_SM_91011`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91013`] [:need:`SWS_SM_91014`] [:need:`SWS_SM_91018`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91019`]                                                                                             |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00124`] | Variable names.                                                                                                          | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00125`] | Enumerator and constant names.                                                                                           | [:need:`SWS_SM_91010`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91014`]                                               |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00127`] | Usage of ara::core types.                                                                                                | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00128`] | Error reporting.                                                                                                         | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00129`] | Public types defined by functional clusters shall be designed to allow implementation without dynamic memory allocation. | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00132`] | noexcept behavior of API functions                                                                                       | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00133`] | noexcept behavior of move and swap operations                                                                            | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00134`] | noexcept behavior of class destructors                                                                                   | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00135`] | Avoidance of shared ownership.                                                                                           | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00136`] | Usage of string types.                                                                                                   | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00137`] | Connecting run-time interface with model.                                                                                | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00138`] | Return type of asynchronous function calls.                                                                              | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00139`] | Return type of synchronous function calls.                                                                               | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00140`] | Usage of "final specifier" in ara types.                                                                                 | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00141`] | Usage of out parameters.                                                                                                 | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00142`] | Handling of unsuccessful operations.                                                                                     | [:need:`SWS_SM_91010`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91014`] [:need:`SWS_SM_91017`]                        |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00143`] | Use 32-bit integral types by default.                                                                                    | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00144`] | Availability of a named constructor.                                                                                     | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00145`] | Availability of special member functions.                                                                                | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00146`] | Classes whose construction requires interaction by the ARA framework.                                                    | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00147`] | Classes which are created by an InstanceSpecifer shall not be copyable, but at most movable.                             | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00148`] | Default arguments are not allowed in virtual functions.                                                                  | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00149`] | Guidance on error handling.                                                                                              | [:need:`SWS_SM_91010`]                                                                                             |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00150`] | Provide only interfaces that are intended to be used by AUTOSAR applications and other Functional Clusters.              | [:need:`SWS_SM_91001`] [:need:`SWS_SM_91002`] [:need:`SWS_SM_91003`] [:need:`SWS_SM_91004`] [:need:`SWS_SM_91007`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91008`] [:need:`SWS_SM_91009`] [:need:`SWS_SM_91010`] [:need:`SWS_SM_91011`] [:need:`SWS_SM_91012`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91014`] [:need:`SWS_SM_91015`] [:need:`SWS_SM_91016`] [:need:`SWS_SM_91017`] [:need:`SWS_SM_91018`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91019`] [:need:`SWS_SM_91020`]                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00151`] | C++ Core Guidelines.                                                                                                     | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00152`] | Faults inside constructor.                                                                                               | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00153`] | Assignment operators should restrict "this" to lvalues                                                                   | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00154`] | Internal namespaces.                                                                                                     | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_AP_00155`] | Avoidance of cluster-specific initialization functions.                                                                  | [:need:`SWS_SM_NA`]                                                                                                |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00001`] | `State Management`_ shall coordinate and control multiple sets of `Application`_.                                        | [:need:`SWS_SM_00001`] [:need:`SWS_SM_00005`] [:need:`SWS_SM_00006`] [:need:`SWS_SM_00400`] [:need:`SWS_SM_00401`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91011`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91013`] [:need:`SWS_SM_91014`] [:need:`SWS_SM_91015`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91016`] [:need:`SWS_SM_91017`] [:need:`SWS_SM_91020`] [:need:`SWS_SM_CONSTR_00001`]                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00004`] | `State Management`_ shall provide standardized interfaces.                                                               | [:need:`SWS_SM_00020`] [:need:`SWS_SM_00021`] [:need:`SWS_SM_00202`] [:need:`SWS_SM_00204`] [:need:`SWS_SM_00205`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_00206`] [:need:`SWS_SM_00207`] [:need:`SWS_SM_00208`] [:need:`SWS_SM_00209`] [:need:`SWS_SM_91001`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91002`] [:need:`SWS_SM_91003`] [:need:`SWS_SM_91004`] [:need:`SWS_SM_91007`] [:need:`SWS_SM_91008`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91009`] [:need:`SWS_SM_91010`] [:need:`SWS_SM_91011`] [:need:`SWS_SM_91012`] [:need:`SWS_SM_91013`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91014`] [:need:`SWS_SM_91015`] [:need:`SWS_SM_91016`] [:need:`SWS_SM_91017`]                        |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                  |                                                                                                                          | [:need:`SWS_SM_91018`] [:need:`SWS_SM_91019`] [:need:`SWS_SM_91020`]                                               |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00005`] | `State Management`_ internal states.                                                                                     | [:need:`SWS_SM_00020`] [:need:`SWS_SM_00021`] [:need:`SWS_SM_91001`] [:need:`SWS_SM_91002`] [:need:`SWS_SM_91003`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_91007`] [:need:`SWS_SM_91008`] [:need:`SWS_SM_91009`]                                               |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00100`] | `State Management`_ shall support ECU reset                                                                              | [:need:`SWS_SM_00101`] [:need:`SWS_SM_00103`] [:need:`SWS_SM_00104`] [:need:`SWS_SM_00105`] [:need:`SWS_SM_00106`] |
   |                  |                                                                                                                          | [:need:`SWS_SM_00107`] [:need:`SWS_SM_00203`] [:need:`SWS_SM_91013`] [:need:`SWS_SM_91014`] [:need:`SWS_SM_91015`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00101`] | `State Management`_ shall support diagnostic reset cause                                                                 | [:need:`SWS_SM_00103`] [:need:`SWS_SM_00104`] [:need:`SWS_SM_00105`]                                               |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00200`] | `State Management`_ shall provide an interface between `State Management`_ instances.                                    | [:need:`SWS_SM_00500`] [:need:`SWS_SM_00501`]                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00300`] | `State Management`_ shall support variant handling based on calibration data.                                            | [:need:`SWS_SM_00005`] [:need:`SWS_SM_00006`]                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00400`] | `State Management`_ shall establish communication paths dynamically.                                                     | [:need:`SWS_SM_00300`] [:need:`SWS_SM_00301`] [:need:`SWS_SM_00303`] [:need:`SWS_SM_00304`] [:need:`SWS_SM_91004`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | [_`RS_SM_00401`] | `State Management`_ shall control `Application`_ depending on dynamic communication paths .                              | [:need:`SWS_SM_00302`]                                                                                             |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+


************************
Functional specification
************************

Please note that the semantics in the following chapter is not yet fully specified.

`State Management`_ is a functional cluster contained in the `Adaptive Platform Services`_. `State Management`_ is
responsible for all aspects of Operational `State Management`_ including handling of incoming events, prioritization of
these events/requests setting the corresponding internal States. Incoming events are issued when `AUTOSAR Adaptive
Platform`_ or `Adaptive Application`_ which are configured to have write access permissions change the value of
"Trigger" fields provided by `State Management`_. `State Management`_ may consist of one or more state machines, which
might be more or less loosely coupled depending on project needs.

Additionally the `State Management`_ takes care of not shutting down the system as long as any diagnostic or update
session is active as part of `State Management`_ internal State. `State Management`_ supervises the shutdown prevention
with a project-specific timeout.

In dependency of the current internal States, `State Management`_ might decide to request `Function Group`_ or `Machine
State`_ to enter specific state by using interfaces of `Execution Management`_.

`State Management`_ is responsible for en- and disabling (partial) networks by means of `Network Management`_. `Network
Management`_ provides ara::com fields (NetworkHandle) where each of the fields represents a set of (partial) networks.
`State Management`_ can influence these fields in dependency of `Function Group`_ states and - vice versa - can set
`Function Group`_ to a defined state depending on the value of `Network Management`_\ s NetworkHandle fields.

`Adaptive Application`_ and `AUTOSAR Adaptive Platform`_ `Application`_ can register to the events of the "Notifier"
fields provided by `State Management`_. They can change their internal behavior based on the value provided in the
fields. `Adaptive Application`_ and `AUTOSAR Adaptive Platform`_ `Application`_ can influence the internal States of
`State Management`_ by writing to the "Trigger" fields provided by `State Management`_.

This chapter describes the functional behavior of `State Management`_ and the relation to other `AUTOSAR Adaptive
Platform`_ `Application`_ `State Management`_ interacts with.

- Section `State Management Responsibilities`_ covers the core `State Management`_ run-time responsibilities including
  the start of `Application`_.
- Section `State Management and Adaptive (Platform) Applications`_ describes how `Adaptive Application`_ and `AUTOSAR
  Adaptive Platform`_ Applications could be influenced in their behavior based on provided "Notifier" fields of `State
  Management`_ and how they can influence the internal states of `State Management`_ by using provided "Trigger" fields.
- Section `Interaction with Diagnostic Management`_ covers several topics related to `Diagnostic Management`_ including
  execution of different reset types
- Section `Interaction with Update and Configuration Management`_ describes how `Update and Configuration Management`_
  interacts with `State Management`_
- Section `Interaction with Network Management`_ documents support provided by `Network Management`_ to de-/activate
  (partial) networks in dependency of `Function Group State`_ and vice versa.
- Section `Interaction with Execution Management`_ describes how `Execution Management`_ is used to change `Function
  Group State`_ or `Machine State`_.
- Section `State Management in a virtualized/hierarchical environment`_ provides an introduction to how `State
  Management`_ will work within a virtualized/hierarchical environment.


State Management Responsibilities
=================================

`State Management`_ is the functional cluster which is responsible for determining the current internal States, and for
initiating `Function Group`_ and `Machine State`_ transitions by requesting them from `Execution Management`_.

`State Management`_ is the central point where any operation event is received that might have an influence to the
internal States of `State Management`_. The `State Management`_ is responsible to evaluate these events and decide
based on

- Event type (defined in project specific implementation based on project specific requirements).
- Event priority (defined in project specific implementation based on project specific requirements).
- Application identifier (Application identifier is not supported in this release. It is under discussion with FT-SEC if
  such an identifier could be provided by `Identity and Access Management`_\ ).

If an `State Management`_ internal State change is triggered then `Execution Management`_ may be requested to set
`Function Group`_ or `Machine State`_ into new `Function Group State`_.

The state change request for `Function Group`_ can be issued by several `AUTOSAR Adaptive Platform`_ `Application`_:

- `Platform Health Management`_ to trigger error recovery, e.g. to activate fallback Functionality.
- `Diagnostic Management`_, to switch the system into different diagnostic states and to issue resets of the system.
- `Update and Configuration Management`_ to switch the system into states where software or configuration can be updated
  and updates can be verified.
- `Network Management`_ to coordinate required functionality and network state. This is no active request by `Network
  Management`_. `Network Management`_ provides several sets of NetworkHandle fields, where `State Management`_ registers
  to and reacts on changes of these fields issued by `Network Management`_.

The final decision if any effect is performed is taken by `State Management`_ internal logic based on project-specific
requirements.

`Adaptive Application`_ may provide their own property or event via an ara com interface, where the `State Management`_
is subscribing to, to trigger `State Management`_ internal events. Since `State Management`_ functionality is critical,
access from other `Adaptive Application`_ must be secured, e.g. by `Identity and Access Management`_.

- `State Management`_ shall be monitored and supervised by `Platform Health Management`_.
- `State Management`_ provides ara::com fields as interface to provide information about its current internal States

`State Management`_ is responsible for handling the following states:

- Machine State see :ref:`Machine State<sec_3a_MachineState>`
- Function Group State see :ref:`Function Group State<sec_3a_EMFunctionGroupState>`


.. _sec_3a_MachineState:

Machine State
-------------

A `Machine State`_ is a specific type of `Function Group State`_ (see :ref:`Function Group
State<sec_3a_EMFunctionGroupState>`\ ). `Machine State`_ and all other `Function Group State`_ are determined and
requested by the `State Management`_ functional cluster, see :ref:`State Management
Architecture<sec_3a_StateManagement>`. The set of active States is significantly influenced by vehicle-wide events and
modes which are evaluated into `State Management`_ internal States.

The `Function Group State`_, including the `Machine State`_, define the current set of running `Modelled Process`_.
Each `Application`_ can declare in its `Execution Manifest`_ in which `Function Group State`_ its `Modelled Process`_
have to be running.

The start-up sequence from initial state ``Startup``  to the point where `State Management`_, ``SM`` , requests the
initial running machine state ``Driving``  is illustrated in Figure `Start-up Sequence -- from Startup to initial
running state Driving`_ as an example ``Driving``  `Function Group State`_ is no mandatory `Function Group State`_.

.. _`Start-up Sequence -- from Startup to initial running state Driving`:

.. figure:: img/Sequence_Startup_to_Initial_Driving_State.png
   
   Start-up Sequence -- from ``Startup``  to initial running state ``Driving`` 
   
An arbitrary state change sequence to machine state ``StateXYZ``  is illustrated in Figure `State Change Sequence --
Transition to machine state StateXYZ`_. Here, on receipt of the state change request, `Execution Management`_
terminates running `Modelled Process`_ and then starts `Modelled Process`_ active in the new state before confirming
the state change to `State Management`_.

.. _`State Change Sequence -- Transition to machine state StateXYZ`:

.. figure:: img/Sequence_Transition_to_Machine_State_StateXYZ.png
   
   State Change Sequence -- Transition to machine state ``StateXYZ`` 
   

.. _sec_3a_MSStartup:

Startup
^^^^^^^

`Execution Management`_ will be controlled by `State Management`_ and therefore it should not execute any `Function
Group State`_ changes on its own. This creates some expectations towards system configuration. The configuration shall
be done in this way that `State Management`_ will run in every `Machine State`_ (this includes *Startup*, ``Shutdown`` 
and ``Restart`` \ ). Above expectation is needed in order to ensure that there is always a software entity that can
introduce changes in the current state of the `Machine`_. If (for example) system integrator doesn't configure `State
Management`_ to be started in *Startup* `Machine State`_, then `Machine`_ will never be able transit to any other state
and will be stuck forever in it. This also applies to any other `Machine State`_ state that doesn't have `State
Management`_ configured.


.. _sec_3a_MSShutdown:

Shutdown
^^^^^^^^

As mentioned in :ref:`Startup<sec_3a_MSStartup>` AUTOSAR assumes that `State Management`_ will be configured to run in
``Shutdown`` . State transition is not a trivial system change and it can fail for a number of reasons. When ever this
happens you may want `State Management`_ to be still alive, so you can report an error and wait for further
instructions. Please note that the very purpose of this state is to shutdown `Machine`_ (this includes `State
Management`_\ ) in a clean manner. Unfortunately this means that at some point `State Management`_ will no longer be
available and it will not be able to report errors anymore. Those errors will be handled in a implementation specific
way.


.. _sec_3a_MSRestart:

Restart
^^^^^^^

As mentioned in :ref:`Startup<sec_3a_MSStartup>` AUTOSAR assumes that `State Management`_ will be configured to run in
``Restart`` . The reasons for doing so are the same as for :ref:`Shutdown<sec_3a_MSShutdown>`.


.. _sec_3a_EMFunctionGroupState:

Function Group State
--------------------

If more than one group of functionally coherent `Application`_ is installed on the same machine, the `Machine State`_
mechanism is not flexible enough to control these functional clusters individually, in particular if they have to be
started and terminated with interleaving lifecycles. Many different `Machine State`_ would be required in this case to
cover all possible combinations of active functional clusters.

To support this use case, additional `Function Group`_ and `Function Group State`_ can be configured. Other use cases
where starting and terminating individual groups of `Modelled Process`_ might be necessary including diagnostic and
error recovery.

In general, `Machine State`_ are used to control machine lifecycle (startup/shutdown/restart) and `Modelled Process`_
of platform level `Application`_ while other `Function Group State`_ individually control `Modelled Process`_ which
belong to groups of functionally coherent user level `Application`_.

.. sw_req:: Available Function Group (states)
   :id: SWS_SM_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
				      SC_STM_FGM,
                  SC_STM_PLUGINMANAGER
   

   `State Management`_ shall obtain available `Function Group`_ and their potential states from the `Machine Manifest`_ to
   set-up the `Function Group`_ specific state management.
   
   (`RS_SM_00001`_)
   
   .. verify:: VC_SWS_SM_00001
      :id: VC_SWS_SM_00001
      
      Verify that a newly added FunctionGroup and their states are considered during next start-up.
   
`Modelled Process`_ reference in their `Execution Manifest`_ the states in which they want to be executed. A state can
be any `Function Group State`_, including a `Machine State`_. For details see `DOC_TPS_2d_ManifestSpecification`_,
especially "Mode-dependent Startup Configuration" chapter and "Function Groups" chapter.

The arbitrary state change sequence as shown in Figure `State Change Sequence -- Transition to machine state StateXYZ`_
applies to state changes of any `Function Group`_ - just replace ``"MachineState"``  by the name of the `Function
Group`_. On receipt of the state change request, `Execution Management`_ terminates not longer needed `Modelled
Process`_ and then starts `Modelled Process`_ active in the new `Function Group State`_ before confirming the state
change to `State Management`_.

From the point of view of `Execution Management`_, `Function Group`_ are independent entities that doesn't influence
each other. However from the point of view of `State Management`_ this may not always be the true. Let's consider a
simple use case of `Machine`_ shutdown. From the point of view of `Execution Management`_ `State Management`_ (at some
point in time) will request a `Machine State`_ transition to ``Shutdown``  state. One of the `Modelled Process`_
configured to run in that particular state, will initiate OS / HW shutdown and the `Machine`_ will power off. However
from the point of view of `State Management`_ you will need to asses, if it's valid to request a `Machine State`_
transition to ``Shutdown``  state. Even if the assessment was positive and the `Machine`_ can be powered off, project
specific requirements may mandate to switch all available `Function Group`_ to ``Off``  state before we start power off
sequence. For this reason we are considering existence of dependencies between `Function Group`_. Please note that
currently those dependencies are implementation specific and configurable by integrator (i.e. all `Function Group`_ are
independent unless integrator change this).

The system might contain calibration data for variant handling. This might include that some of the `Function Group`_
configured in the `Machine Manifest`_ are not intended to be executed on this system. therefore `State Management`_ has
to evaluate calibration data to gather information about `Function Group`_ not configured for the system variant

.. sw_req:: Function Group Calibration Support
   :id: SWS_SM_00005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
				      SC_STM_FGM,
                  SC_STM_PLUGINMANAGER
   
   
   `State Management`_ shall receive information about deactivated `Function Group`_ from calibration data.
   
   (`RS_SM_00001`_, `RS_SM_00300`_)
   
   .. verify:: VC_SWS_SM_00005
      :id: VC_SWS_SM_00005
      
      Assumption: calibration data means Machine Manifest. 
      
      Change the calibration data to disable a FunctionGroup and check if there is no state change on next start-up.
   
The storage and reception of calibration data is implementation specific.

.. sw_req:: Function Group Calibration Support
   :id: SWS_SM_00006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
				      SC_STM_FGM,
                  SC_STM_PLUGINMANAGER
  
   
   `State Management`_ shall decline the request of `Adaptive Application`_ and `AUTOSAR Adaptive Platform`_
   `Application`_ to change the `Function Group State`_ of a `Function Group`_ which is not configured to run in this
   variant.
   
   (`RS_SM_00001`_, `RS_SM_00300`_)
   
   .. verify:: VC_SWS_SM_00006
      :id: VC_SWS_SM_00006
      
      Verify that a state change request for a previously disabled FunctionGroup is rejected.
   

.. _sec_3a_StateManagement:

State Management Architecture
-----------------------------

`State Management`_ is the functional cluster which is responsible for determining the current set of active `Function
Group State`_, including the `Machine State`_, and for initiating State transitions by requesting them from `Execution
Management`_. `Execution Management`_ performs the State transitions and controls the actual set of running `Modelled
Process`_, depending on the current States.

`State Management`_ is the central point where new `Function Group State`_ can be requested and where the requests are
arbitrated, including coordination of contradicting requests from different sources. Additional data and events might
need to be considered for arbitration.

`State Management`_ functionality is highly project specific, and AUTOSAR decided against specifying functionality like
the Classic Platforms BswM for the Adaptive Platform. It is planned to only specify set of basic service interfaces,
and to encapsulate the actual arbitration logic into project specific code (e.g. a library), which can be plugged into
the `State Management`_ framework and has standardized interfaces between framework and arbitration logic, so the code
can be reused on different platforms.

The arbitration logic code might be individually developed or (partly) generated, based on standardized configuration
parameters.

An overview of the interaction of `State Management`_, `AUTOSAR Adaptive Platform`_ `Application`_ and `Adaptive
Application`_ is shown in Figure :ref:`State Management Architecture<fig_3a_ArchitectureViewEMSM>`.

.. _fig_3a_ArchitectureViewEMSM:

.. figure:: img/ArchitectureView.png
   
   State Management Architecture
   

State Management and Adaptive (Platform) Applications
=====================================================


Interaction between the SM and Adaptive Applications
----------------------------------------------------

Some `Adaptive Application`_, including `AUTOSAR Adaptive Platform`_ `Application`_, might have the need to interact
with `State Management`_. Therefor `State Management`_ provides a service interface `TriggerOut`_ with a
`TriggerOut.Notifier`_ (see section `State Management TriggerOut`_\ ) field, where each `Adaptive Application`_ can
subscribe to, thus it is informed whenever a `State Management`_ internal State changes. When an `Adaptive
Application`_ recognizes the change it can carry out the appropriate action.

In the opposite way each `Adaptive Application`_ can influence the behavior of `State Management`_ by writing to the
`TriggerIn.Trigger`_ fields provided (as part of the service interface `TriggerIn`_\ ) by `State Management`_.
Therefore the `Adaptive Application`_ has to by configured in a way that write access to `State Management`_ fields is
granted.

`State Management`_ provides a third service interface(\ `TriggerInOut`_\ ), where both fields are available:
`TriggerInOut.Trigger`_ and `TriggerInOut.Notifier`_. This combined field is provided with the intention that whenever
the `TriggerInOut.Trigger`_ field changes the `TriggerInOut.Notifier`_ field changes as well after `State Management`_
has carried out its operation issued by the `TriggerInOut.Trigger`_ change.

.. sw_req:: InternalState Propagation
   :id: SWS_SM_00020
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
                  SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
                  PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
                  SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
		      		SC_STM_CM,
				      SC_STM_ECUCFG,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
				      SC_STM_OSM
   
   
   `State Management`_ shall support implementation of multiple instances of `TriggerOut`_ with a `TriggerOut.Notifier`_
   field which reflect `State Management`_ internal states thus Application can get `State Management`_ states.
   
   (`RS_SM_00004`_, `RS_SM_00005`_)
   
   .. verify:: VC_SWS_SM_00020
      :id: VC_SWS_SM_00020
      
      Register a test-application on relevant Notifier and verify that State change information is received. This can be performed
      on Operational States as well as on FunctionGroup states
   
.. sw_req:: InternalState Influence
   :id: SWS_SM_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
		      		SC_STM_CM,
				      SC_STM_ECUCFG,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
				      SC_STM_OSM
				  
   
   `State Management`_ shall support implementation of multiple instances of `TriggerIn`_ with a `TriggerIn.Trigger`_
   field which affect `State Management`_ internal states thus Application can influence `State Management`_ states.
   
   (`RS_SM_00004`_, `RS_SM_00005`_)
   
   .. verify:: VC_SWS_SM_00021
      :id: VC_SWS_SM_00021
      
      Register a test-application on FunctionGroup_TriggerInOut interace and verify that State change request is executed by Statemanagement. 
      This can be performed for Operational States as well as for FunctionGroups which provide corresponding interfaces.
   
Please note that the types (and therefore the content) of the provided fields are project-specific.

An overview of the interaction of `State Management`_ and `Adaptive Application`_ for a non-synchronized behavior is
shown in Figure `Non-Synchronized Application State handling`_.

.. _`Non-Synchronized Application State handling`:

.. figure:: img/ApplicationStatetransitionasynchronous.png
   
   Non-Synchronized Application State handling
   

Synchronization across multiple Adaptive Applications
-----------------------------------------------------

Some scenarios in `AUTOSAR Adaptive Platform`_ might require a more sophisticated handling, where a change in `State
Management`_ internal state could only be finally carried out, when related `Modelled Process`_ have entered a
dedicated 'State', which is triggered by `State Management`_.

These triggers will be probably dedicated to a different set of Processes, depending on the functionality to be
achieved. `State Management`_ sees currently two different use-cases:

- addressing all running `Modelled Process`_ in a machine for PowerModes
- addressing running `Modelled Process`_ for diagnostic reset reasons.

To have the possibility and flexibility to address different groups of `Modelled Process`_ a new communication pattern
called CommunicationGroups (see SWS-CommunicationManagement `DOC_SWS_2d_CommunicationManagement`_\ ) was introduced.

This pattern defines a kind of compound service with a proxy and a skeleton for the server as well as for the clients.

With this approach a server can:

- broadcast a message to all clients in the group
- send a message to a dedicated client in the group
- can get a list of all clients in the group
- receive the replies from all clients in the group

Conclusively a client can

- receive messages from the server
- send a reply to the server

Please note that it is essential, that a client replies to each server request, independently if the request could be
fulfilled by the client or not.

To have a unique understanding of the messages and replies these will be defined as a template and the tooling will
generate corresponding proxies and skeletons.(for details see SWS-CommunicationManagement)

So now `State Management`_ as a server of (multiple) CommunicationGroups can send a message to all the clients in a
group and can check if

- all clients answered the request
- all clients sent the expected answer

If any of the clients did not answer or did not reply with the expected answer `State Management`_ can retry to achieve
the requested state by addressing the misbehaving client directly. When the client still does not answer(or does not
answer with expected reply) `State Management`_ can do further project-specific actions. Due to the asynchronous nature
of CommunicationGroups it is necessary that `State Management`_ supervises the reception of the answers from all
clients with a project-specific timeout.

An overview of the interaction of `State Management`_ and `Adaptive Application`_ for a synchronized behavior is shown
in Figure `PowerModes as example of Synchronized Application State handling`_.

.. _`PowerModes as example of Synchronized Application State handling`:

.. figure:: img/PowerModesequenceCG.png
   
   PowerModes as example of Synchronized Application State handling
   

.. _sec_3a_PowerModeSpec:

PowerModes for Adaptive (Platform) Applications
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The PowerModes are intended to influence the internal behavior of all Processes in the system. Currently, there are
three modes supported, but there might be more modes introduced in future releases of this document.

The modes are defined as follows:

- "On" : A `Modelled Process`_ that receives this `PowerMode`_ behaves normally as it has been spawned by
  ExecutionManagement. It is used to "undo" the other `PowerMode`_ requests. `Modelled Process`_ that are just spawned
  should behave like an "On" is requested as `PowerMode`_.
- "Suspend" : This `PowerMode`_ is intended to be used as a signal to the `Modelled Process`_ that the system is
  suspended( e.g. to RAM or to disc). The implementation of the necessary actions(e.g. setting drivers to a proprietary
  mode, ...) will be project-specific and might depend on the environment(e.g. used OS).
- "Off" : A `Modelled Process`_ that receives this `PowerMode`_ behaves like it receives a SIGTERM from `Execution
  Management`_, beside exiting.

This `PowerMode`_ is used to realize the so called "late-wakeup", where a new wakeup reason is found during a
proceeding shutdown(e.g. short-time low voltage). When the new wakeup reason is found an "On" request will be sent to
the `Modelled Process`_, thus they can immediately continue with their "normal" work without the need to be spawned
again(e.g. from the filesystem). A `Modelled Process`_ which has just received the "Off" `PowerMode`_ (and carried out
the necessary actions) and receives a SIGTERM from `Execution Management`_ afterward, can perform its shutdown much
faster because it has already done all the necessary steps to be prepared for exiting.

`Modelled Process`_ that support the PowerModes are expected to behave like they would have received an "On" request
when they are entering "Running" state when being spawned by `Execution Management`_ to keep compatibility with
`Modelled Process`_ which do not support the PowerModes.

.. _fig_3a_powerm:

.. figure:: img/PowerModes.png
   
   PowerModes for Adaptive (Platform) Applications
   
Please note that `Modelled Process`_ that support either "Off" or "Suspend" or both of these PowerModes support the
"On" `PowerMode`_, too.

The service interface for the `PowerMode`_, the defined messages and replies can be found in `PowerMode`_ Service
Interface and `PowerMode types`_ Type definition.


Diagnostic Reset for Adaptive (Platform) Applications
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The Diagnostic Reset Service is provided for Diagnostic Reset functionality of `Diagnostic Management`_. The rationale
behind this is to change the behavior of `Modelled Process`_ without the need to terminate and restart them. This
service is intended to influence `Modelled Process`_ that are addressed by `Diagnostic Address`_. If all `Modelled
Process`_ or only a subset is affected depends on the system design. Therefore it is recommended to limit access to the
service by IAM.

The reaction of the Adaptive (Platform) Applications to the request itself is project-specific.

Details for the complete interaction of `Diagnostic Management`_ and `State Management`_ can be found in `Interaction
with Diagnostic Management`_ Interaction with `Diagnostic Management`_.

The service interface for the Diagnostic Reset, the defined messages, and replies can be found in `DiagnosticReset`_
Service Interface and `DiagnosticReset types`_ Type definition.

Please note that this interface just provides means to the developer of `State Management`_ to realize the
project-specific needs for Diagnostic Reset use cases.


Interaction with Platform Health Management
===========================================

`Platform Health Management`_ is responsible for monitoring supervised entities via local supervision(s) and checking
the status of health channels. Failures in local super- vision(s) will be accumulated in a global supervision. The
scope of a global supervision is a single `Function Group`_ (or a part of it). For details see
SWS-PlatformHealthManagement\ `DOC_SWS_2d_PlatformHealthManagement`_. As soon as a global supervision enters the
stopped state or a health channel contains information that is relevant for `State Management`_, `Platform Health
Management`_ will notify `State Management`_ via C++ API provided by Platform Health Manager. C++ interface is provided
as a class with virtual functions, which have to be implemented by `State Management`_.

When `State Management`_ receives notification from `Platform Health Management`_ it can evaluate the information from
the notification and initiate the project-specific actions to recover from the failure(e.g. request `Execution
Management`_ to switch a `Function Group`_ to another `Function Group State`_, request `Execution Management`_ for a
restart of the Machine, ...).

Note: `Platform Health Management`_ monitors the return of the RecoverHandler() with a configurable timeout. If after a
configurable amount of retries the `State Management`_ will still not regularly return from the RecoveryHandler()
`Platform Health Management`_ will do its own countermeasures by wrongly triggering or stop triggering the serviced
watchdog.


Interaction with Diagnostic Management
======================================

`Diagnostic Management`_ is responsible for diagnosing, configuring and resetting `Diagnostic Address`_. The relation
between a `Diagnostic Address`_ and a Software Cluster is project specific. The interface between `Diagnostic
Management`_ and `State Management`_ is provided by `Diagnostic Management`_ as C++ API. The interface is provided as a
class with virtual functions, which have to be implemented by `State Management`_.

`Diagnostic Management`_ provides the ara::diag::EcuResetRequest interface to forward ECU Reset service requests to
`State Management`_. `State Management`_ processes the request and executes the reset of the `Diagnostic Address`_
related entity.

From `Diagnostic Management`_ point of view several different reset types have to be carried out to fulfill
functionality of `Diagnostic Management`_. Because the interpretation of the reset types (defined in ISO 14229-1)

- hardReset
- keyOffOnReset
- softReset
- customReset

is done differently by each OEM, parts of the reset functionality have to be delegated by `State Management`_ to
`Adaptive Application`_ and AUTOSAR Adaptive Platform Applications.

A "keyOffOnReset" may be translated by `State Management`_ internal logic to stop and start the `Function Group`_ which
relate to the requested `Diagnostic Address`_.

A "softReset" may be translated by `State Management`_ internal logic to request `Modelled Process`_ (within the
`Function Group`_ which relate to the requested `Diagnostic Address`_\ ) to perform internal functionality without the
need to terminate and start them again. Therefor `State Management`_ provides a service interface in the scope of a
CommunicationGroup. All `Modelled Process`_ which should support this feature have to use the ara::com methods and
fields generated from the message and reply message definition provided in `DiagnosticReset types`_

.. sw_req:: Diagnostic Reset
   :id: SWS_SM_00101
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
                  PUB_ARA_STM_ENABLERAPIDSHUTDOWN,
      				PUB_ARA_STM_EXECUTERESET,
		      		PUB_ARA_STM_REQUESTRESET,
				      SC_STM_OSM,
                  SC_STM_SEH_RR,
                  SC_STM_FGM,
                  SC_STM_ECUCFG,
                  SC_STM_EH
   
   `State Management`_ shall implement means to receive reset requests for `Diagnostic Address`_ from `Diagnostic
   Management`_. `State Management`_ shall carry out the project specific actions for the specific reset type.
   
   (`RS_SM_00100`_)
   
   .. verify:: VC_SWS_SM_00101
      :id: VC_SWS_SM_00101
      
      Verify that the reset request for a specific Diagnostic Adress is mapped to a reset of correct type 
      and performed for the corresponding SoftwareCluster.
   
This functionality is project specific. So therefore the correct mapping has to be done by the project specific code.

`State Management`_ is the central point in the system, where a reset for the `Machine`_ could be requested. So `State
Management`_ has to keep track of reset causes and has to reset the persistent reset cause when it is newly spawned.

.. sw_req:: Diagnostic Reset Last Cause
   :id: SWS_SM_00103
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: this requirement was expected to be removed in AR21-11. No customer requirement know as of now.
   
   `State Management`_ shall provide functionality to persist reset type before `Machine`_ reset is carried out.
   
   this requirement was expected to be removed in AR21-11 -> implementation on hold since 
   no customer requirement know as of now. It is still available in AR21-11 due to an merge issue on Autosar Adaptive side. 
   See Bug report #107204 at ARA-Jira! Therefore VRTE-STM rejects this SWS.
   
   (`RS_SM_00100`_, `RS_SM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_00103
      
      <Verification criteria text>
   
.. sw_req:: Diagnostic Reset Last Cause Retrieval
   :id: SWS_SM_00104
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: this requirement was expected to be removed in AR21-11. No customer requirement know as of now.
   
   `State Management`_ shall read out the last persisted reset cause when `State Management`_ is spawned. This reset cause
   has to be provided via C++ interface towards `Adaptive Diagnostics`_.
   
   this requirement is expected to be removed in AR21-11 -> implementation on hold since 
   no customer requirement know as of now. 
   It is still available in AR21-11 due to an merge issue on Autosar Adaptive side. 
   See Bug report #107204 at ARA-Jira! Therefore VRTE-STM rejects this SWS.
   
   (`RS_SM_00100`_, `RS_SM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_00104
      
      <Verification criteria text>
   
.. sw_req:: Diagnostic Reset Last Cause Reset
   :id: SWS_SM_00105
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: this requirement was expected to be removed in AR21-11. No customer requirement know as of now.

   `State Management`_ shall reset the last persisted reset cause immediately after `State Management`_ has read out the
   current value.
   
   this requirement is expected to be removed in AR21-11 -> implementation on hold since 
   no customer requirement know as of now.
   It is still available in AR21-11 due to an merge issue on Autosar Adaptive side. 
   See Bug report #107204 at ARA-Jira! Therefore VRTE-STM rejects this SWS.
   
   (`RS_SM_00100`_, `RS_SM_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_00105
      
      <Verification criteria text>
   
When `State Management`_ does not see any reason(project specific) to keep the machine alive any longer it will
normally not shutdown the machine immediately, but will keep it alive for a configurable amount of time. Under some
conditions it is needed that this waitingtime is reduced as much as possible (e.g. end of line diagnostics). This has
to be supported by `State Management`_ too.

.. sw_req:: Enabling of rapid shutdown
   :id: SWS_SM_00106
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
      				PUB_ARA_STM_EXECUTERESET,
		      		PUB_ARA_STM_REQUESTRESET,
                  PUB_ARA_STM_ENABLERAPIDSHUTDOWN,
				      SC_STM_OSM

   `State Management`_ shall implement means to reduce the waitingtime to shutdown the machine as much as possible.
   
   (`RS_SM_00100`_)
   
   .. verify:: VC_SWS_SM_00106
      :id: VC_SWS_SM_00106
      
      Verify that a Reset of the appropriate type is performed immediately when Rapid Shutdown is enabled.
   
There might be reasons that `Diagnostic Management`_ needs to withdraw a previously enabled rapid shutdown. This
usecase has to be supported by `State Management`_ too.

.. sw_req:: Disabling of rapid shutdown
   :id: SWS_SM_00107
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
      				PUB_ARA_STM_EXECUTERESET,
		      		PUB_ARA_STM_REQUESTRESET,
                  PUB_ARA_STM_ENABLERAPIDSHUTDOWN,
				      SC_STM_OSM

				
				
   `State Management`_ shall implement means to set the waitingtime to shutdown the machine to the configured value.
   
   (`RS_SM_00100`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_00107
      
      Verify that a reset of the adressed Software Cluster considers an afterrun timeout when Rapid Shutdown is disabled.    
   

Interaction with Update and Configuration Management
====================================================

`Update and Configuration Management`_ is responsible for installing, removing or updating `Software Cluster`_ as
smallest updatable entity. To enable `Update and Configuration Management`_ to fulfill its functionality `State
Management`_ offers a service interface (see `UpdateRequest`_\ ) to be used by `Update and Configuration Management`_.

Please note that system integrator has to limit usage of this interface to `Update and Configuration Management`_ by
configuring `Identity and Access Management`_.

In a first step `Update and Configuration Management`_ will ask `State Management`_ if it is allowed to perform an
update. The decision will depend on current state of the machine (or whole vehicle) and has to be done in a project
specific way.

.. sw_req:: Start update session
   :id: SWS_SM_00203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_REQUESTUPDATE,
                  SC_STM_OSM
 

   `State Management`_ shall provide the service interface `UpdateRequest`_ to `Update and Configuration Management`_ with
   the method call `UpdateRequest.RequestUpdateSession`_ to check if an update can be performed.
   
   (`RS_SM_00100`_)
   
   .. verify:: VC_SWS_SM_00203
      :id: VC_SWS_SM_00203
      
      Verify that Statemanagement provides an interface method `UpdateRequest.RequestUpdateSession`_ .
       
   
As soon as `State Management`_ allows updating, it is necessary that `State Management`_ denies any further request for
a new update session. To assure a higher consistency in the `AUTOSAR Adaptive Platform`_, multiple update sessions at a
time shall be not allowed.

.. sw_req:: Preventing multiple update sessions
   :id: SWS_SM_00209
   :status: verified
   :securityrelevant: False
   :safety_level: QM
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
                  PUB_ARA_STM_REQUESTUPDATE,
                  SC_STM_OSM,
                  PUB_ARA_STM_PERSISTENCYHANDLER
  
   
   `UpdateRequest.RequestUpdateSession`_ shall return ``kNotAllowedMultipleUpdateSessions`` in case the method
   `UpdateRequest.RequestUpdateSession`_ is called during an already active Update Session
   
   (`RS_SM_00004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_00209
      
      Verify that multiple UpdateSessions are prevented via rejecting subsequent UpdateRequest.RequestUpdateSession calls with ``kNotAllowedMultipleUpdateSessions``. 
   
As soon as `State Management`_ allows updating, it is necessary that `State Management`_ prevents system from shutting
down.

However AUTOSAR fully recognizes that there could be valid reasons to restart/shutdown machine even during an active
update session (e.g. low voltage, high temperature,...). For that reasons AUTOSAR does not prevent `State Management`_
from restarting/shutting down machine, but advises that such a decision should be carefully evaluated before being
executed. Please note that AUTOSAR also recognizes that projects could have an arbitrary timeout restriction on the
duration of the update session. This could be done for practical reasons and is allowed from the perspective of the
AUTOSAR.

Additionally `State Management`_ has to persist the information about an ongoing update session, thus, after a machine
restart (independently if restart was expected or not), `Update and Configuration Management`_ can continue to update.
To continue the update in a consistent way it will be needed that only a few `Function Group`_ will be set to a
meaningful `Function Group State`_ (project specific). At least `Update and Configuration Management`_ has to be in a
running state.

.. sw_req:: Persist session status
   :id: SWS_SM_00204
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_STOPUPDATE,
                  PUB_ARA_STM_REQUESTUPDATE,
                  SC_STM_OSM,
                  PUB_ARA_STM_PERSISTENCYHANDLER
   
   
   `State Management`_ shall persist information about ongoing update session, thus it can be read out after any kind of
   `Machine`_ reset.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00204
      :id: VC_SWS_SM_00204
      
      Verify on target at a certain point in time during an Update Session that update session information is persisted and after
      resuming from Shutdown this information is retrieved and used.
      It might be verified with a design review in case of on target verification is too complicated.
   
In some cases it is needed that `Update and Configuration Management`_ issues a reset of the `Machine`_ (expected
reset), e.g. when `Functional Cluster`_ like `State Management`_, `Platform Health Management`_ or `Execution
Management`_ are affected by the update. This has to be supported by `State Management`_. At least this might be simply
implemented by requesting `Machine State`_ restart from `Execution Management`_.

.. sw_req:: Reset Execution
   :id: SWS_SM_00202
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_RESETMACHINE,
		      		PUB_ARA_STM_SETSTATE,				      
                  SC_STM_EH,
		      		SC_STM_FGM,
                  SC_STM_OSM
   

   `State Management`_ shall implement the service interface `UpdateRequest`_ to `Update and Configuration Management`_
   with the method call `UpdateRequest.ResetMachine`_ to request a `Machine`_ reset.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00202
      :id: VC_SWS_SM_00202
      
      Verify that `UpdateRequest.ResetMachine`_ can be called at Statemanagement and a MachineReset is performed accordingly.
   
`Update and Configuration Management`_ has to inform `State Management`_ when no more operations for the update have to
be done, thus `State Management`_ can clear now the information about an ongoing update and can continue its regular
job. Please note, that all `State Management`_ activities after the `UpdateRequest.StopUpdateSession`_ is requested are
fully project specific, like setting the impacted `Function Group`_ into a meaningful `Function Group State`_.

.. sw_req:: Stop update session
   :id: SWS_SM_00205
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_STOPUPDATE,
		      		PUB_ARA_STM_SETSTATE,				      
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM,
                  SC_STM_OSM
   
   
   `State Management`_ shall provide the service interface `UpdateRequest`_ to `Update and Configuration Management`_ with
   the method call `UpdateRequest.StopUpdateSession`_ thus it can inform `State Management`_ that the update session is
   finished.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00205
      :id: VC_SWS_SM_00205
      
      Verify that `UpdateRequest.StopUpdateSession`_ can be called at STM. Check that all persisted Update-relevant information is reset
       and a new  `UpdateRequest.RequestUpdateSession`_ call will not be rejected.
   
During the update there will be up to three different steps, depending if a `Software Cluster`_ is installed, removed
or updated. If and when the steps are done depends additionally on the success or fail of the previous steps. To
support `Update and Configuration Management`_ to request these steps `State Management`_ provides three different
methods as part of the service interface `UpdateRequest`_.

.. sw_req:: prepare update
   :id: SWS_SM_00206
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_PREPAREUPDATE,
		      		PUB_ARA_STM_SETSTATE,				      
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM
   

   `State Management`_ shall provide the service interface `UpdateRequest`_ to `Update and Configuration Management`_ with
   the method call `UpdateRequest.PrepareUpdate`_ thus it can request `State Management`_ to perform a preparation of the
   given `Function Group`_ to be updated.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00206
      :id: VC_SWS_SM_00206
      
      Verify that UpdateRequest::PrepareUpdate() can be called by UCM and the given Functiongroups are brought to state "Off".
   
.. sw_req:: prepare verify
   :id: SWS_SM_00207
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_VERIFYUPDATE,
		      		PUB_ARA_STM_SETSTATE,				      
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM
   
   
   `State Management`_ shall provide the service interface `UpdateRequest`_ to `Update and Configuration Management`_ with
   the method call `UpdateRequest.VerifyUpdate`_ thus it can request `State Management`_ to perform a verification of the
   given `Function Group`_.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00207
      :id: VC_SWS_SM_00207
      
      Verify that UpdateRequest::VerifyUpdate() can be called by UCM and the given Functiongroups are brought to state "Verify"
   
.. sw_req:: prepare rollback
   :id: SWS_SM_00208
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
      				PUB_ARA_STM_PREPAREROLLBACK,
		      		PUB_ARA_STM_SETSTATE,				      
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM
				   
   
   `State Management`_ shall provide the service interface `UpdateRequest`_ to `Update and Configuration Management`_ with
   the method call `UpdateRequest.PrepareRollback`_ thus it can request `State Management`_ to perform a preparation of
   the given `Function Group`_ to be rolled back.
   
   (`RS_SM_00004`_)
   
   .. verify:: VC_SWS_SM_00208
      :id: VC_SWS_SM_00208
      
      Verify that UpdateRequest::PrepareRollback() can be called by UCM and the given Functiongroups are brought to state "Off" 
      as this is the preferred state for all affected Functiongroups to be rolled back. 
   
For updating a `Software Cluster`_ `Update and Configuration Management`_ will call the method
`UpdateRequest.PrepareUpdate`_ (as part of the service interface `UpdateRequest`_\ ) in a first step. `State
Management`_ will at least set all the `Function Group`_, given as parameter, to Off state. In next step `Update and
Configuration Management`_ will perform the real update (e.g. exchange executable, change manifests,...). As following
step `Update and Configuration Management`_ uses the `UpdateRequest.VerifyUpdate`_ to request `State Management`_ to
perform a verification of the update. Therefore `State Management`_ will at least set all the `Function Group`_, given
as parameter, to Verify state. These request will be reported to `Update and Configuration Management`_ as failed when
any of the `Function Group`_ could not be set to the requested `Function Group State`_. A failure will also be reported
when one of these functions is called, before `State Management`_ granted the right to update.

When any of these steps fails, `Update and Configuration Management`_ can decide to revert previous changes. Therefore
`Update and Configuration Management`_ uses `UpdateRequest.PrepareRollback`_ function, where `State Management`_ will
at least set all the `Function Group`_, given as parameter, to Off state.

When a `Software Cluster`_ is removed by `Update and Configuration Management`_, `UpdateRequest.VerifyUpdate`_ will
never be called by `Update and Configuration Management`_. Contrary to that `UpdateRequest.PrepareUpdate`_ will never
be called, when a new `Software Cluster`_ is installed into the `Machine`_.

For more detail about the update process see sequence diagrams and descriptions in
`DOC_SWS_2d_UpdateAndConfigurationManagement`_.


Interaction with Network Management
===================================

To be portable between different ECUs the `Adaptive Application`_ should not have the need to know which networks are
needed to fulfill its functionality, because on different ECUs the networks could be configured differently. To control
the availability of networks for several `Adaptive Application`_ `State Management`_ interacts with `Network
Management`_ via a service interface.

`Network Management`_ provides multiple instances of NetworkHandles, where each represents a set of (partial) networks.

The NetworkHandles are defined in the `Machine Manifest`_ and are there assigned to a `Function Group State`_.

An overview of the interaction of `State Management`_, `Network Management`_ and `Adaptive Application`_ is shown in
Figure `Switching FunctionGroup State by "Trigger"`_.

.. _`Switching Network State by "Trigger"`:

.. figure:: img/NetworkStateTransition.png
   
   Switching Network State by "Trigger"
   
.. sw_req:: NetworkHandle Configuration
   :id: SWS_SM_00300
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
				      SC_STM_NM

				
				  
   
   `State Management`_ shall receive information about NetworkHandles and their associated `Function Group State`_ from
   `Machine Manifest`_.
   
   (`RS_SM_00400`_)
   
   .. verify:: VC_SWS_SM_00300
      :id: VC_SWS_SM_00300
      
      The NM configuration is properly parsed from the processed manifest into the ConfigManger. The mappings between the 
      NMNetworkHandle and FunctionGroupStates are locally stored in the STM database.
   
Whenever (partial) networks are activated or deactivated from outside request and this set of (partial) networks is
represented by a NetworkHandle in `Machine Manifest`_ `Network Management`_ will change the value of the corresponding
NetworkHandle. `State Management`_ is notified about the change, because it has registered to all availabe
NetworkHandle fields. When `State Management`_ recognizes a change in a fields value it sets the corresponding
`Function Group`_ in the `Function Group State`_ where the NetworkHandle is configured for in the `Machine Manifest`_.

.. sw_req:: NetworkHandle Registration
   :id: SWS_SM_00301
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_NETWORK_STATE,
      				PUB_ARA_STM_NETWORKCURRENTSTATE,
		      		PUB_ARA_STM_NETWORKREQUESTEDTSTATE,
				      SC_STM_ECUCFG,
				      SC_STM_NM
				   
   
   `State Management`_ shall register for all NetworkHandles provided by `Network Management`_ which are available from
   `Machine Manifest`_.
   
   (`RS_SM_00400`_)
   
   .. verify:: VC_SWS_SM_00301
      :id: VC_SWS_SM_00301
      
      Once both the Network Manager daemon and State Manager daemon are running, the State Manager shall be able to subscribe to the 
      offered service interface by Network Manager and register to all provided Service Instances (all NetworkHandle instances).
   
.. sw_req:: NetworkHandle to FunctionGroupState
   :id: SWS_SM_00302
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_NETWORK_STATE,
			      	PUB_ARA_STM_NETWORKCURRENTSTATE,
      				PUB_ARA_STM_NETWORKREQUESTEDTSTATE,
		      		SC_STM_ECUCFG,				      
                  SC_STM_EH,
		      		SC_STM_FGM,
      				SC_STM_NM
				
				
				   
   
   `State Management`_ shall set `Function Group`_ to the corresponding `Function Group State`_ which is configured in the
   `Machine Manifest`_ for the NetworkHandle when it recognizes a change in NetworkHandle value.
   
   (`RS_SM_00401`_)
   
   .. verify:: VC_SWS_SM_00302
      :id: VC_SWS_SM_00302
      
      Whenever a NetworkHandle is active and the State Manager receives the notification via the NetworkState service interface, 
      the State Management shall request the mapped FunctionGroupState to Execution Mamangement.
   
Vice versa `State Management`_ shall change the value of the NetworkHandle when a `Function Group`_ has to change its
`Function Group State`_ and an association between this `Function Group State`_ and the Network handle is available in
`Machine Manifest`_. `Network Management`_ will recognize this change and will change the state of the (partial)
networks accordingly to the NetworkHandle.

.. sw_req:: FunctionGroupState to NetworkHandle
   :id: SWS_SM_00303
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_NETWORK_STATE,
			      	PUB_ARA_STM_NETWORKCURRENTSTATE,
				      PUB_ARA_STM_NETWORKREQUESTEDTSTATE,                  
                  SC_STM_EH,
                  SC_STM_FGM,
      		      SC_STM_ECUCFG,
				      SC_STM_NM

				
				  
   
   `State Management`_ shall change the value of NetworkHandle when `Function Group`_ changes its `Function Group State`_
   and a NetworkHandle is associated to this `Function Group State`_ in the `Machine Manifest`_.
   
   (`RS_SM_00400`_)
   
   .. verify:: VC_SWS_SM_00303
      :id: VC_SWS_SM_00303
      
      Whenever a FunctionGroupState is requested to the State Management, if an NmNetworkHandle is mapped to it, State Management
      shall request the activation of it via the NetworkState service interface towards Network Managment.
   
It might be needed that a `Function Group`_ stays longer in its `Function Group State`_ when the causing (partial)
network set has been switched off or a (partial) network is longer available than the causing `Function Group`_ has
been switched to `Function Group State`_ 'Off'. This is called 'afterrun'. The corresponding timeoutvalue has to be
configured in `Machine Manifest`_

.. sw_req:: Network Afterrun
   :id: SWS_SM_00304
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_OSM

   `State Management`_ shall support means to support 'afterrun' to switch off related `Function Group`_ or (partial)
   networks. The timeout value for this 'afterrun' has to be read from e.g. `Machine Manifest`_.
   
   (`RS_SM_00400`_)
   
   .. verify:: Verify that FunctionGroups or NetworkHandles are switched after the configured timeout value
      :id: VC_SWS_SM_00304
      
      Verify that FunctionGroups or NetworkHandles are switched after the configured timeout value
   

Interaction with Execution Management
=====================================

`Execution Management`_ is used to execute the `Function Group State`_ changes. The decision to change the state of
`Machine State`_ or the `Function Group State`_ of `Function Group`_ might come from inside of `State Management`_
based on `State Management`_ States (or other project specific requirements) or might be requested at `State
Management`_ from an external `Adaptive Application`_.

An overview of the interaction of `State Management`_, `Execution Management`_ and `Adaptive Application`_ is shown in
Figure `Switching FunctionGroup State by "Trigger"`_.

.. _`Switching FunctionGroup State by "Trigger"`:

.. figure:: img/FunctionGroupStateTransition.png
   
   Switching FunctionGroup State by "Trigger"
   
.. sw_req:: Execution Management
   :id: SWS_SM_00400
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_SETSTATE,
				      PUB_ARA_STM_GETINITIALMACHINESTATETRANSITIONRESULT,
				      SC_STM_FGM,
                  SC_STM_EH

   
   `State Management`_ shall use API of `Execution Management`_ to change the state of `Machine State`_ or `Function Group
   State`_ of `Function Group`_.
   
   (`RS_SM_00001`_)
   
   .. verify:: VC_SWS_SM_00400
      :id: VC_SWS_SM_00400
      
      Verify that a FunctionGroupState change is requested via ExM::StateClient Interface at ExM.
   
`Execution Management`_ might not be able to carry out the requested `Function Group State`_ change due to several
reasons (e.g. corrupted binary). `Execution Management`_ returns the result of the request.

.. sw_req:: Execution Management Results
   :id: SWS_SM_00401
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
				      PUB_ARA_STM_RECOVERYHANDLER,
				      PUB_ARA_STM_SETSTATE,
				      PUB_ARA_STM_GETINITIALMACHINESTATETRANSITIONRESULT,
				      SC_STM_FGM,
                  PUB_ARA_STM_GETEXECUTIONERROR,
                  SC_STM_EH
 

   `State Management`_ shall evaluate the results of request to `Execution Management`_. Based on the results `State
   Management`_ may do project-specific actions
   
   (`RS_SM_00001`_)
   
   .. verify:: VC_SWS_SM_00401
      :id: VC_SWS_SM_00401
      
      Verify that for each possible return value Statemanagement behaves as specified. 
      
   
.. sw_req:: Function Group State Change Results
   :id: SWS_SM_00402
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER,
                  SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT,
				      SC_STM_FGM,
				      SC_STM_NM,
				      SC_STM_OSM

      
   `State Management`_ shall provide `Function Group State`_ based on the results of `Function Group State`_ change
   requests to `Execution Management`_ via its service interface
   
   (`RS_SM_00001`_)
   
   .. verify:: VC_SWS_SM_00402
      :id: VC_SWS_SM_00402
      
      Verify that Statemangement is responding to the requesting application the result from ExM via TriggerInOut_FG interface.
   

State Management in a virtualized/hierarchical environment
==========================================================

On an ECU several machines might run in a virtualized environment. Each of the virtual machines might contain an
AUTOSAR Adaptive platform. So therefore each of the virtual machines contain `State Management`_. To have coordinated
control over the several virtual machines there has to be virtual machine which supervises the whole ECU state. This is
not only valid for a virtualized environment, but for a hierarchical environment, too.

.. sw_req:: Virtualized/hierarchical State Management
   :id: SWS_SM_00500
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   `State Management`_ shall be able to register to the "Trigger" fields of a supervising `State Management`_ instance to
   receive information about the whole ECU state.
   
   (`RS_SM_00200`_)
   
   .. verify:: VC_SWS_SM_00500
      :id: VC_SWS_SM_00500
      
      Verify that STM is able to register to all Events belonging to a supervsing Statemanagement instance (fka uC-modeforwarder)
         
.. sw_req:: Virtualized/hierarchical State Management internal State
   :id: SWS_SM_00501
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   `State Management`_ shall implement means to calculate its internal States based on information from a supervising
   `State Management`_ instance.
   
   (`RS_SM_00200`_)
   
   .. verify:: VC_SWS_SM_00501
      :id: VC_SWS_SM_00501
      
      Verify that STM is able to change its internal state according to Events from a supervsing Statemanagement instance (fka uC-modeforwarder).
   

StateManagement lifecyle
========================


.. _sec_3a_StateManagementLifecycleStartup:

Startup
-------

State management lifecycle fully depends on machine state. Details can be found in :ref:`Startup<sec_3a_MSStartup>`


.. _sec_3a_StateManagementLifecycleShutdown:

Shutdown
--------

State management lifecycle fully depends on machine state. Details can be found in :ref:`Shutdown<sec_3a_MSShutdown>`


.. _sec_3a_StateManagementLifecycleRestart:

Restart
-------

State management lifecycle fully depends on machine state. Details can be found in :ref:`Restart<sec_3a_MSRestart>`


Configuration
=============

State Management should be configured to run in every Machine State (this includes Startup, Shutdown and Restart) other
than Off. This expectation is needed to ensure that there is always a software entity that can introduce changes in the
current state of the Machine. If (for example) the system integrator does not configure State Management to be started
in Startup Machine State, then Machine will never be able transit to any other state and will be stuck forever in it.

.. sw_req:: Existence of State Management
   :id: SWS_SM_CONSTR_00001
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: This constraint can't be fulfilled by StateManagement as it is related to integration process.
   
   At least one `Modelled Process`_ with Process.functionClusterAffinity with the value STATE_MANAGEMENT shall be
   configured to run in each MachineFG state except Off, whenever one such `Modelled Process`_ is configured to run in
   MachineFG state Startup. 
   This constraint can't be fulfilled by StateManagement as it is related to integration process. Therefore it is rejected.
   
   (`RS_SM_00001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_CONSTR_00001
      
      Check via Code inspection that State Management is configured to run in every Machine State (this includes Startup, Shutdown and Restart) other
      than Off.
   

*****************
API specification
*****************

`State Management`_ does not provide any API. All functional interfaces will be found in Chapter `Service Interfaces`_
Service Interfaces.


******************
Service Interfaces
******************


Type definitions
================


PowerMode types
---------------

.. sw_req:: SWS_SM_91011
   :id: SWS_SM_91011
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                         | PowerModeMsg\ ``PowerModeMsg``                                                                                                             |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind**                         | STRING                                                                                                                                     |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Derived from**                 | -                                                                                                                                          |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description**                  | Message to all running Processes in the system to indicate a request for a PowerMode switch                                                |
   +----------------------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | **Range / Symbol**               | **Limit**                                                                                   | **Description**                              |
   +----------------------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | On\ _`PowerModeMsg.On`           | 'On'                                                                                        | normal operation.                            |
   +----------------------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | Off\ _`PowerModeMsg.Off`         | 'Off'                                                                                       | persist data preparation for shutdown.       |
   +----------------------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | Suspend\ _`PowerModeMsg.Suspend` | 'Suspend'                                                                                   | prepare for suspend2ram.                     |
   +----------------------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00001`_, `RS_AP_00150`_, `RS_AP_00122`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_SM_91011
      
      Verify (Covered by code review) whether the strings are used as specified.
   
.. sw_req:: SWS_SM_91012
   :id: SWS_SM_91012
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +--------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                                         | PowerModeRespMsg\ ``PowerModeRespMsg``                                                                                                                   |
   +--------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind**                                         | VALUE                                                                                                                                                    |
   +--------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Derived from**                                 | -                                                                                                                                                        |
   +--------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description**                                  | Reply message from Process, which received PowerModeMessage from State Management                                                                        |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | **Range / Symbol**                               | **Limit**                                                                         | **Description**                                                      |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | kDone\ _`PowerModeRespMsg.kDone`                 | 0                                                                                 | requested mode sucessfully reached.                                  |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | kFailed\ _`PowerModeRespMsg.kFailed`             | 1                                                                                 | requested mode not reached.                                          |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | kBusy\ _`PowerModeRespMsg.kBusy`                 | 2                                                                                 | cant process requested mode e.g. important things are ongoing.       |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | kNotSupported\ _`PowerModeRespMsg.kNotSupported` | 3                                                                                 | requested mode not supported.                                        |
   +--------------------------------------------------+-----------------------------------------------------------------------------------+----------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00001`_, `RS_AP_00150`_, `RS_AP_00122`_, `RS_AP_00142`_, `RS_AP_00119`_, `RS_AP_00125`_)
   
   .. verify:: VC_SWS_SM_91012
      :id: VC_SWS_SM_91012
      
      Verify (Covered by code review) whether the correct enums are used as specified
   

DiagnosticReset types
---------------------

.. sw_req:: SWS_SM_91013
   :id: SWS_SM_91013
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                                   | DiagnosticResetMsg\ ``DiagnosticResetMsg``                                                                                     |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Kind**                                   | STRING                                                                                                                         |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Derived from**                           | -                                                                                                                              |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Description**                            | Message to all Processes(in a SoftwareCluster) to indicate a request to perform Diagnostic SoftReset                           |
   +--------------------------------------------+------------------------------------------------------------------------------------------------------+-------------------------+
   | **Range / Symbol**                         | **Limit**                                                                                            | **Description**         |
   +--------------------------------------------+------------------------------------------------------------------------------------------------------+-------------------------+
   | SoftReset\ _`DiagnosticResetMsg.SoftReset` | 'SoftReset'                                                                                          | normal operation.       |
   +--------------------------------------------+------------------------------------------------------------------------------------------------------+-------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_SM_00100`_, `RS_AP_00122`_)
   
   .. verify:: VC_SWS_SM_91013
      :id: VC_SWS_SM_91013
      
     Verify that the interface can be used as specified by external interface call
   
.. sw_req:: SWS_SM_91014
   :id: SWS_SM_91014
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                                               | DiagnosticResetRespMsg\ ``DiagnosticResetRespMsg``                                                                                                      |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind**                                               | VALUE                                                                                                                                                   |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Derived from**                                       | -                                                                                                                                                       |
   +--------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description**                                        | Reply message from Process, which received DiagnosticResetMessage from State Management                                                                 |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | **Range / Symbol**                                     | **Limit**                                                                               | **Description**                                               |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kDone\ _`DiagnosticResetRespMsg.kDone`                 | 0                                                                                       | reset performed sucessfully.                                  |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kFailed\ _`DiagnosticResetRespMsg.kFailed`             | 1                                                                                       | reset not sucessfully performed.                              |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kBusy\ _`DiagnosticResetRespMsg.kBusy`                 | 2                                                                                       | can't perform reset(e.g. important things are ongoing).       |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+
   | kNotSupported\ _`DiagnosticResetRespMsg.kNotSupported` | 3                                                                                       | reset not supported.                                          |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------+---------------------------------------------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_SM_00100`_, `RS_AP_00150`_, `RS_AP_00122`_, `RS_AP_00142`_, `RS_AP_00119`_, `RS_AP_00125`_)
   
   .. verify:: VC_SWS_SM_91014
      :id: VC_SWS_SM_91014
      
       Verify that the interface can be used as specified by external interface call
   

Data types for Update And Configuration Managemet interaction
-------------------------------------------------------------

.. sw_req:: SWS_SM_91018
   :id: SWS_SM_91018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
				      PUB_ARA_STM_PREPAREUPDATE,
				      PUB_ARA_STM_VERIFYUPDATE,
				      PUB_ARA_STM_PREPAREROLLBACK
   
   +------------------+-----------------------------------------------------------+
   | **Name**         | FunctionGroupListType\ ``FunctionGroupListType``          |
   +------------------+-----------------------------------------------------------+
   | **Kind**         | VECTOR                                                    |
   +------------------+-----------------------------------------------------------+
   | **Subelements**  | ``FunctionGroupNameType``                                 |
   +------------------+-----------------------------------------------------------+
   | **Derived from** | -                                                         |
   +------------------+-----------------------------------------------------------+
   | **Description**  | A list of FunctionGroups.                                 |
   +------------------+-----------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00122`_)
   
   .. verify:: VC_SWS_SM_91018
      :id: VC_SWS_SM_91018
      
       Verify that the interface can be used as specified by external interface call
   
.. sw_req:: SWS_SM_91019
   :id: SWS_SM_91019
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
				      PUB_ARA_STM_PREPAREUPDATE,
				      PUB_ARA_STM_VERIFYUPDATE,
				      PUB_ARA_STM_PREPAREROLLBACK
   
   +------------------+-----------------------------------------------------------+
   | **Name**         | FunctionGroupNameType\ ``FunctionGroupNameType``          |
   +------------------+-----------------------------------------------------------+
   | **Kind**         | STRING                                                    |
   +------------------+-----------------------------------------------------------+
   | **Derived from** | -                                                         |
   +------------------+-----------------------------------------------------------+
   | **Description**  | full qualified FunctionGroup shortName.                   |
   +------------------+-----------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00122`_)
   
   .. verify:: VC_SWS_SM_91019
      :id: VC_SWS_SM_91019
      
      Verify that the interface can be used as specified by external interface call
   

Provided Service Interfaces
===========================


State Management TriggerIn
--------------------------

Port

.. sw_req:: SWS_SM_91001
   :id: SWS_SM_91001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
				      PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
                  PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_NOTIFIER

   
   +-----------------+---------------------------------------------------------------------------------------------------------+
   | **Name**        | TriggerIn_{State}                                                                                       |
   +-----------------+--------------------------------------------------------------------------+---------------+--------------+
   | **Kind**        | ProvidedPort                                                             | **Interface** | `TriggerIn`_ |
   +-----------------+--------------------------------------------------------------------------+---------------+--------------+
   | **Description** | To be used by Adaptive (Platform) Applications to tigger State Management to change its internal state. |
   +-----------------+---------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                         |
   |                 | .. code-block::                                                                                         |
   |                 |                                                                                                         |
   |                 |                                                                                                         |
   |                 |                                                                                                         |
   +-----------------+---------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_)
   
   .. verify:: VC_SWS_SM_91001
      :id: VC_SWS_SM_91001
      
      Verify that the interface TriggerIn_ can be used as specified by external interface call
   
Service Interface

.. sw_req:: SWS_SM_91007
   :id: SWS_SM_91007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
				      PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST
   
   +---------------+-----------------------------------------+
   | **Name**      | TriggerIn_{StateGroup}\ _`TriggerIn`    |
   +---------------+-----------------------------------------+
   | **NameSpace** | ara::sm                                 |
   +---------------+-----------------------------------------+

   
   +-----------------+---------------------------------------------------------------------+
   | **Field**       | Trigger\ _`TriggerIn.Trigger`                                       |
   +-----------------+---------------------------------------------------------------------+
   | **Description** | Value to be evaluated by State Management in a projectspecific way. |
   +-----------------+---------------------------------------------------------------------+
   | **Type**        | ``project_specific``                                                |
   +-----------------+---------------------------------------------------------------------+
   | **HasGetter**   | false                                                               |
   +-----------------+---------------------------------------------------------------------+
   | **HasNotifier** | false                                                               |
   +-----------------+---------------------------------------------------------------------+
   | **HasSetter**   | true                                                                |
   +-----------------+---------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_, `RS_AP_00115`_)
   
   .. verify:: VC_SWS_SM_91007
      :id: VC_SWS_SM_91007
      
      Verify that the interface TriggerIn_ can be used as specified by external interface call
   

State Management TriggerOut
---------------------------

Port

.. sw_req:: SWS_SM_91002
   :id: SWS_SM_91002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS
 
   
   +-----------------+---------------------------------------------------------------------------------------------------------------------+
   | **Name**        | TriggerOut_{State}                                                                                                  |
   +-----------------+-------------------------------------------------------------------------------------+---------------+---------------+
   | **Kind**        | ProvidedPort                                                                        | **Interface** | `TriggerOut`_ |
   +-----------------+-------------------------------------------------------------------------------------+---------------+---------------+
   | **Description** | To be used by Adaptive (Platform) Applications to be informed when State Management has changed its internal state. |
   +-----------------+---------------------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                                     |
   |                 | .. code-block::                                                                                                     |
   |                 |                                                                                                                     |
   |                 |                                                                                                                     |
   |                 |                                                                                                                     |
   +-----------------+---------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_)
   
   .. verify:: VC_SWS_SM_91002
      :id: VC_SWS_SM_91002
      
      Verify that the interface TriggerOut_ can be used as specified by external interface call
   
Service Interface

.. sw_req:: SWS_SM_91008
   :id: SWS_SM_91008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS


   
   +---------------+-------------------------------------------+
   | **Name**      | TriggerOut_{StateGroup}\ _`TriggerOut`    |
   +---------------+-------------------------------------------+
   | **NameSpace** | ara::sm                                   |
   +---------------+-------------------------------------------+

   
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Field**       | Notifier\ _`TriggerOut.Notifier`                                                                                       |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description** | To be set by State Management in a projectspecific way to inform Adaptive (Platform) Applications about changes within |
   |                 | State Management                                                                                                       |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Type**        | ``project_specific``                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasGetter**   | true                                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasNotifier** | true                                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasSetter**   | false                                                                                                                  |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_, `RS_AP_00115`_)
   
   .. verify:: VC_SWS_SM_91008
      :id: VC_SWS_SM_91008
      
     Verify that the interface TriggerOut_ can be used as specified by external interface call
   

State Management TriggerInOut
-----------------------------

Port

.. sw_req:: SWS_SM_91003
   :id: SWS_SM_91003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER,
                  SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT

   
   +-----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Name**        | TriggerInOut_{State}                                                                                              |
   +-----------------+---------------------------------------------------------------------------------+---------------+-----------------+
   | **Kind**        | ProvidedPort                                                                    | **Interface** | `TriggerInOut`_ |
   +-----------------+---------------------------------------------------------------------------------+---------------+-----------------+
   | **Description** | To be used by Adaptive (Platform) Applications to tigger State Management to change its internal state and to get |
   |                 | information when it is carried out.                                                                               |
   +-----------------+-------------------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                                   |
   |                 | .. code-block::                                                                                                   |
   |                 |                                                                                                                   |
   |                 |                                                                                                                   |
   |                 |                                                                                                                   |
   +-----------------+-------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_)
   
   .. verify:: VC_SWS_SM_91003
      :id: VC_SWS_SM_91003
      
      Verify that the interface TriggerInOut_ can be used as specified by external interface call
   
Service Interface

.. sw_req:: SWS_SM_91009
   :id: SWS_SM_91009
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER,
                  SC_PLUGIN_INTERFACE_TRIGGER_IN_OUT
   
   +---------------+-----------------------------------------------+
   | **Name**      | TriggerInOut_{StateGroup}\ _`TriggerInOut`    |
   +---------------+-----------------------------------------------+
   | **NameSpace** | ara::sm                                       |
   +---------------+-----------------------------------------------+

   
   +-----------------+---------------------------------------------------------------------+
   | **Field**       | Trigger\ _`TriggerInOut.Trigger`                                    |
   +-----------------+---------------------------------------------------------------------+
   | **Description** | Value to be evaluated by State Management in a projectspecific way. |
   +-----------------+---------------------------------------------------------------------+
   | **Type**        | ``project_specific``                                                |
   +-----------------+---------------------------------------------------------------------+
   | **HasGetter**   | false                                                               |
   +-----------------+---------------------------------------------------------------------+
   | **HasNotifier** | false                                                               |
   +-----------------+---------------------------------------------------------------------+
   | **HasSetter**   | true                                                                |
   +-----------------+---------------------------------------------------------------------+

   
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Field**       | Notifier\ _`TriggerInOut.Notifier`                                                                                     |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description** | To be set by State Management in a projectspecific way to inform Adaptive (Platform) Applications about changes within |
   |                 | State Management                                                                                                       |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **Type**        | ``project_specific``                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasGetter**   | true                                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasNotifier** | true                                                                                                                   |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+
   | **HasSetter**   | false                                                                                                                  |
   +-----------------+------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00005`_, `RS_AP_00150`_, `RS_AP_00115`_)
   
   .. verify:: VC_SWS_SM_91009
      :id: VC_SWS_SM_91009
      
      Verify that the interface TriggerInOut_ can be used as specified by external interface call
   

UpdateRequest
-------------

The `UpdateRequest`_ interface is intended to be used by `Update and Configuration Management`_ to interact with `State
Management`_ to perform updates (including installation and removal) of `Software Cluster`_.

Port

.. sw_req:: SWS_SM_91016
   :id: SWS_SM_91016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_ECURESET_REQUEST,
		      		PUB_ARA_STM_EXECUTERESET,
				      PUB_ARA_STM_REQUESTRESET,
		      		SC_PLUGIN_INTERFACE_NETWORK_STATE,
				      PUB_ARA_STM_NETWORKCURRENTSTATE,
				      PUB_ARA_STM_NETWORKREQUESTEDTSTATE,
		      		SC_PLUGIN_INTERFACE_PHMREPORTER,
      				PUB_ARA_PHM_REPORT_CHECKPOINT,
				      SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
				      SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
				      PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
				      PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
				      PUB_ARA_STM_RECOVERYHANDLER,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      PUB_ARA_STM_TRIGGERIN_FUNCTIONGROUP_STATE_TRIGGER,
				      PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
				      PUB_ARA_STM_REQUESTUPDATE,
				      PUB_ARA_STM_STOPUPDATE,
				      PUB_ARA_STM_PREPAREUPDATE,
				      PUB_ARA_STM_VERIFYUPDATE,
				      PUB_ARA_STM_PREPAREROLLBACK,
				      PUB_ARA_STM_RESETMACHINE,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
				      PUB_ARA_DIA_CONVERSATION_ACTIVITY_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
				      PUB_ARA_DIA_MONITOR_INIT_MONITOR,
				      PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
				      PUB_ARA_STM_REPORTEXECUTIONSTATE,
				      PUB_ARA_STM_SETSTATE,
				      PUB_ARA_STM_GETINITIALMACHINESTATETRANSITIONRESULT,
				      PUB_ARA_STM_PERSISTENCYHANDLER,
				      SC_STM_CM,
				      SC_STM_ECUCFG,				      
				      SC_STM_PLUGINMANAGER,
				      SC_STM_SEH_RR,
				      SC_STM_FGM,
				      SC_STM_NM,
				      SC_STM_OSM,
				      SC_STM_SM

				
				

   +-----------------+-------------------------------------------------------------------------------------------------------------+
   | **Name**        | UpdateRequest                                                                                               |
   +-----------------+--------------------------------------------------------------------------+---------------+------------------+
   | **Kind**        | ProvidedPort                                                             | **Interface** | `UpdateRequest`_ |
   +-----------------+--------------------------------------------------------------------------+---------------+------------------+
   | **Description** | To be used by Update And Configuration Management to request State Management to perform steps for updating |
   |                 | SoftwareClusters.                                                                                           |
   +-----------------+-------------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                             |
   |                 | .. code-block::                                                                                             |
   |                 |                                                                                                             |
   |                 |                                                                                                             |
   |                 |                                                                                                             |
   +-----------------+-------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_AP_00150`_)
   
   .. verify:: VC_SWS_SM_91016
      :id: VC_SWS_SM_91016
      
      Verify that the interface UpdateRequest_ can be used as specified by external interface call
   
Service Interface

.. sw_req:: SWS_SM_91017
   :id: SWS_SM_91017
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
				      PUB_ARA_STM_REQUESTUPDATE,
				      PUB_ARA_STM_STOPUPDATE,
				      PUB_ARA_STM_PREPAREUPDATE,
				      PUB_ARA_STM_VERIFYUPDATE,
				      PUB_ARA_STM_PREPAREROLLBACK,
				      PUB_ARA_STM_RESETMACHINE

   +---------------+------------------------------------+
   | **Name**      | UpdateRequest\ _`UpdateRequest`    |
   +---------------+------------------------------------+
   | **NameSpace** | ara::sm                            |
   +---------------+------------------------------------+

   
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Method**             | ResetMachine\ _`UpdateRequest.ResetMachine`                                                                           |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description**        | Requests a reset of the machine. Before the reset is performed all information within the machine shall be persisted. |
   |                        | Request will be rejected when RequestUpdateSession was not called successfully before.                                |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                                 |
   +------------------------+----------------------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``                    | Requested operation was rejected due to State Managements/machines internal state. |
   +------------------------+----------------------------------+------------------------------------------------------------------------------------+

   
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Method**             | StopUpdateSession\ _`UpdateRequest.StopUpdateSession`                                                                 |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by Update And Configuration Management once the update is finished to let State Management know that |
   |                        | the update is done and the Machine is in a stable state. Request will be rejected when RequestUpdateSession was not   |
   |                        | called successfully before.                                                                                           |
   +------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                                 |
   +------------------------+----------------------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``                    | Requested operation was rejected due to State Managements/machines internal state. |
   +------------------------+----------------------------------+------------------------------------------------------------------------------------+

   
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Method**             | RequestUpdateSession\ _`UpdateRequest.RequestUpdateSession`                                                                     |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by Update And Configuration Management once it has to start interaction with State Management. State           |
   |                        | Management might decline this request when machine is not in a state to be updated.                                             |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                                           |
   +------------------------+---------------------------------------+-----------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``                         | Requested operation was rejected due to State Managements/machines internal state.      |
   +------------------------+---------------------------------------+-----------------------------------------------------------------------------------------+
   | **Application Errors** | ``kNotAllowedMultipleUpdateSessions`` | Request for new session was rejected as only single active (update) session is allowed. |
   +------------------------+---------------------------------------+-----------------------------------------------------------------------------------------+

   
   +------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Method**             | PrepareUpdate\ _`UpdateRequest.PrepareUpdate`                                                                           |
   +------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by Update And Configuration Management after State Management allowed to update. State Management will |
   |                        | decline this request when RequestUpdateSession was not called before successfully.                                      |
   +------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                                   |
   +------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameter**          | functionGroupList\ _`UpdateRequest.PrepareUpdate.functionGroupList`                                                     |
   +                        +-----------------------------------+-------------------------------------------------------------------------------------+
   |                        | **Description**                   | The list of FunctionGroups within the SoftwareCluster to be prepared to be updated. |
   +                        +-----------------------------------+-------------------------------------------------------------------------------------+
   |                        | **Type**                          | ``functionGroupListType``                                                           |
   +                        +-----------------------------------+-------------------------------------------------------------------------------------+
   |                        | **Variation**                     |                                                                                     |
   |                        |                                   | .. code-block::                                                                     |
   |                        |                                   |                                                                                     |
   |                        |                                   |                                                                                     |
   |                        |                                   |                                                                                     |
   +                        +-----------------------------------+-------------------------------------------------------------------------------------+
   |                        | **Direction**                     | IN                                                                                  |
   +------------------------+-----------------------------------+-------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``                     | Requested operation was rejected due to State Managements/machines internal state.  |
   +------------------------+-----------------------------------+-------------------------------------------------------------------------------------+
   | **Application Errors** | ``kPrepareFailed``                | Preparation step of update failed.                                                  |
   +------------------------+-----------------------------------+-------------------------------------------------------------------------------------+

   
   +------------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Method**             | VerifyUpdate\ _`UpdateRequest.VerifyUpdate`                                                                     |
   +------------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by Update And Configuration Management after State Management allowed to update and the update |
   |                        | preparation has been done. State Management will decline this request when PrepareUpdate was not called before  |
   |                        | successfully.                                                                                                   |
   +------------------------+-----------------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                           |
   +------------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Parameter**          | functionGroupList\ _`UpdateRequest.VerifyUpdate.functionGroupList`                                              |
   +                        +----------------------------+------------------------------------------------------------------------------------+
   |                        | **Description**            | The list of FunctionGroups within the SoftwareCluster to be verified.              |
   +                        +----------------------------+------------------------------------------------------------------------------------+
   |                        | **Type**                   | ``functionGroupListType``                                                          |
   +                        +----------------------------+------------------------------------------------------------------------------------+
   |                        | **Variation**              |                                                                                    |
   |                        |                            | .. code-block::                                                                    |
   |                        |                            |                                                                                    |
   |                        |                            |                                                                                    |
   |                        |                            |                                                                                    |
   +                        +----------------------------+------------------------------------------------------------------------------------+
   |                        | **Direction**              | IN                                                                                 |
   +------------------------+----------------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``              | Requested operation was rejected due to State Managements/machines internal state. |
   +------------------------+----------------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kVerifyFailed``          | Verification step of update failed.                                                |
   +------------------------+----------------------------+------------------------------------------------------------------------------------+

   
   +------------------------+----------------------------------------------------------------------------------------------------------+
   | **Method**             | PrepareRollback\ _`UpdateRequest.PrepareRollback`                                                        |
   +------------------------+----------------------------------------------------------------------------------------------------------+
   | **Description**        | Has to be called by Update And Configuration Management after State Management allowed to update.        |
   +------------------------+----------------------------------------------------------------------------------------------------------+
   | **FireAndForget**      | false                                                                                                    |
   +------------------------+----------------------------------------------------------------------------------------------------------+
   | **Parameter**          | functionGroupList\ _`UpdateRequest.PrepareRollback.functionGroupList`                                    |
   +                        +---------------------+------------------------------------------------------------------------------------+
   |                        | **Description**     | The list of FunctionGroups within the SoftwareCluster to be prepared to roll back. |
   +                        +---------------------+------------------------------------------------------------------------------------+
   |                        | **Type**            | ``functionGroupListType``                                                          |
   +                        +---------------------+------------------------------------------------------------------------------------+
   |                        | **Variation**       |                                                                                    |
   |                        |                     | .. code-block::                                                                    |
   |                        |                     |                                                                                    |
   |                        |                     |                                                                                    |
   |                        |                     |                                                                                    |
   +                        +---------------------+------------------------------------------------------------------------------------+
   |                        | **Direction**       | IN                                                                                 |
   +------------------------+---------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRejected``       | Requested operation was rejected due to State Managements/machines internal state. |
   +------------------------+---------------------+------------------------------------------------------------------------------------+
   | **Application Errors** | ``kRollbackFailed`` | Rollback step of update failed.                                                    |
   +------------------------+---------------------+------------------------------------------------------------------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00115`_, `RS_AP_00120`_, `RS_AP_00142`_, `RS_AP_00119`_, `RS_AP_00121`_)
   
   .. verify:: VC_SWS_SM_91017
      :id: VC_SWS_SM_91017
      
      Verify that the interface UpdateRequest_ can be used as specified by external interface call
   

Application interaction
-----------------------

Application interface is intended to be used by every `Adaptive Application`_ to enable StateManagement to achieve a
synchronized behavior of all applications


PowerMode
^^^^^^^^^

Service Interface

.. sw_req:: SWS_SM_91020
   :id: SWS_SM_91020
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   
   +---------------+----------------------------+
   | **Name**      | PowerMode\ _`PowerMode`    |
   +---------------+----------------------------+
   | **NameSpace** | ara::sm                    |
   +---------------+----------------------------+

   
   +-----------------+-------------------------------------------------------------------------------------------------------------+
   | **Method**      | message\ _`PowerMode.message`                                                                               |
   +-----------------+-------------------------------------------------------------------------------------------------------------+
   | **Description** | sends PowerModeMsg defined in 9.1 Type definition to all Processes to request a PowerMode.                  |
   +-----------------+-------------------------------------------------------------------------------------------------------------+
   | **Parameter**   | msg\ _`PowerMode.message.msg`                                                                               |
   +                 +-----------------+-------------------------------------------------------------------------------------------+
   |                 | **Description** | Message to all running Processes in the system to indicate a request to enter this state. |
   +                 +-----------------+-------------------------------------------------------------------------------------------+
   |                 | **Type**        | ``PowerModeMsg``                                                                          |
   +                 +-----------------+-------------------------------------------------------------------------------------------+
   |                 | **Variation**   |                                                                                           |
   |                 |                 | .. code-block::                                                                           |
   |                 |                 |                                                                                           |
   |                 |                 |                                                                                           |
   |                 |                 |                                                                                           |
   +                 +-----------------+-------------------------------------------------------------------------------------------+
   |                 | **Direction**   | OUT                                                                                       |
   +-----------------+-----------------+-------------------------------------------------------------------------------------------+

   
   +-----------------+------------------------------------------------------------------------------------------------------------+
   | **Method**      | event\ _`PowerMode.event`                                                                                  |
   +-----------------+------------------------------------------------------------------------------------------------------------+
   | **Description** | All Processes which got a PowerMode request sends this as answer to State Management                       |
   +-----------------+------------------------------------------------------------------------------------------------------------+
   | **Parameter**   | respMsg\ _`PowerMode.event.respMsg`                                                                        |
   +                 +-----------------+------------------------------------------------------------------------------------------+
   |                 | **Description** | ResponseMessage from a Processes which received PowerMode request from State Management. |
   +                 +-----------------+------------------------------------------------------------------------------------------+
   |                 | **Type**        | ``PowerModeRespMsg``                                                                     |
   +                 +-----------------+------------------------------------------------------------------------------------------+
   |                 | **Variation**   |                                                                                          |
   |                 |                 | .. code-block::                                                                          |
   |                 |                 |                                                                                          |
   |                 |                 |                                                                                          |
   |                 |                 |                                                                                          |
   +                 +-----------------+------------------------------------------------------------------------------------------+
   |                 | **Direction**   | OUT                                                                                      |
   +-----------------+-----------------+------------------------------------------------------------------------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00115`_)
   
   .. verify:: VC_SWS_SM_91020
      :id: VC_SWS_SM_91020
      
      <Verification criteria text>
   

DiagnosticReset
^^^^^^^^^^^^^^^

Service Interface

.. sw_req:: SWS_SM_91015
   :id: SWS_SM_91015
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +---------------+----------------------------------------+
   | **Name**      | DiagnosticReset\ _`DiagnosticReset`    |
   +---------------+----------------------------------------+
   | **NameSpace** | ara::sm                                |
   +---------------+----------------------------------------+

   
   +-----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Method**      | message\ _`DiagnosticReset.message`                                                                                   |
   +-----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description** | sends DiagnosticResetMsg defined in 9.1 Type definition to all Processes in a SoftwareCluster.                        |
   +-----------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Parameter**   | msg\ _`DiagnosticReset.message.msg`                                                                                   |
   +                 +-----------------+-----------------------------------------------------------------------------------------------------+
   |                 | **Description** | Message to all running Processes in the SoftwareCluster to indicate a request to perform softReset. |
   +                 +-----------------+-----------------------------------------------------------------------------------------------------+
   |                 | **Type**        | ``DiagnosticResetMsg``                                                                              |
   +                 +-----------------+-----------------------------------------------------------------------------------------------------+
   |                 | **Variation**   |                                                                                                     |
   |                 |                 | .. code-block::                                                                                     |
   |                 |                 |                                                                                                     |
   |                 |                 |                                                                                                     |
   |                 |                 |                                                                                                     |
   +                 +-----------------+-----------------------------------------------------------------------------------------------------+
   |                 | **Direction**   | OUT                                                                                                 |
   +-----------------+-----------------+-----------------------------------------------------------------------------------------------------+

   
   +-----------------+------------------------------------------------------------------------------------------------------------------+
   | **Method**      | event\ _`DiagnosticReset.event`                                                                                  |
   +-----------------+------------------------------------------------------------------------------------------------------------------+
   | **Description** | All Processes which got a DiagnosticReset request sends this as answer to State Management                       |
   +-----------------+------------------------------------------------------------------------------------------------------------------+
   | **Parameter**   | respMsg\ _`DiagnosticReset.event.respMsg`                                                                        |
   +                 +-----------------+------------------------------------------------------------------------------------------------+
   |                 | **Description** | ResponseMessage from a Processes which received DiagnosticReset request from State Management. |
   +                 +-----------------+------------------------------------------------------------------------------------------------+
   |                 | **Type**        | ``DiagnosticResetRespMsg``                                                                     |
   +                 +-----------------+------------------------------------------------------------------------------------------------+
   |                 | **Variation**   |                                                                                                |
   |                 |                 | .. code-block::                                                                                |
   |                 |                 |                                                                                                |
   |                 |                 |                                                                                                |
   |                 |                 |                                                                                                |
   +                 +-----------------+------------------------------------------------------------------------------------------------+
   |                 | **Direction**   | OUT                                                                                            |
   +-----------------+-----------------+------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00001`_, `RS_SM_00004`_, `RS_SM_00100`_, `RS_AP_00150`_, `RS_AP_00115`_, `RS_AP_00121`_)
   
   .. verify:: VC_SWS_SM_91015
      :id: VC_SWS_SM_91015
      
      Verify that the interface DiagnosticReset_ can be used as specified by external interface call
   

Required Service Interfaces
===========================


.. _sec_3a_SM_NM:

Network Management
------------------


NetworkManagement NetworkState
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Port

.. sw_req:: SWS_SM_91004
   :id: SWS_SM_91004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_NETWORK_STATE,
				      PUB_ARA_STM_NETWORKCURRENTSTATE,
				      PUB_ARA_STM_NETWORKREQUESTEDTSTATE

				
				
  
   
   +-----------------+------------------------------------------------------------------------------------------------------------+
   | **Name**        | NetworkState_{NetworkHandle}                                                                               |
   +-----------------+--------------------------------------------------------------------------+---------------+-----------------+
   | **Kind**        | RequiredPort                                                             | **Interface** | `NetworkState`_ |
   +-----------------+--------------------------------------------------------------------------+---------------+-----------------+
   | **Description** | Provides information about network status per NetworkHandle. Intended to be only used by State Management! |
   +-----------------+------------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                            |
   |                 | .. code-block::                                                                                            |
   |                 |                                                                                                            |
   |                 |    FOR NetworkHandle   : MODEL.filterType("NetworkHandle");                                                |
   |                 |                                                                                                            |
   +-----------------+------------------------------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_SM_00400`_, `RS_AP_00150`_, `RS_AP_00115`_)
   
   .. verify:: VC_SWS_SM_91004
      :id: VC_SWS_SM_91004
      
      Verify that the interface NetworkState_ can be used as an ara-com service interface as described by AUTOSAR.
   

Application Errors
==================

This chapter lists all errors of `State Management`_


StateManagement Error Domain
----------------------------

.. sw_req:: SWS_SM_91010
   :id: SWS_SM_91010
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
				      PUB_ARA_STM_REQUESTUPDATE,
				      PUB_ARA_STM_STOPUPDATE,
				      PUB_ARA_STM_PREPAREUPDATE,
				      PUB_ARA_STM_VERIFYUPDATE,
				      PUB_ARA_STM_PREPAREROLLBACK,
				      PUB_ARA_STM_RESETMACHINE

				
				
   
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | **Name**                          | **Code** | **Description**                                                                         |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kNotAllowedMultipleUpdateSessions | 9        | Request for new session was rejected as only single active (update) session is allowed. |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kPrepareFailed                    | 7        | Preparation step of update failed.                                                      |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kRejected                         | 5        | Requested operation was rejected due to State Managements/machines internal state.      |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kRollbackFailed                   | 8        | Rollback step of update failed.                                                         |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+
   | kVerifyFailed                     | 6        | Verification step of update failed.                                                     |
   +-----------------------------------+----------+-----------------------------------------------------------------------------------------+

   
   (`RS_SM_00004`_, `RS_AP_00150`_, `RS_AP_00125`_, `RS_AP_00142`_, `RS_AP_00119`_, `RS_AP_00149`_)
   
   .. verify:: VC_SWS_SM_91010
      :id: VC_SWS_SM_91010
      
      Verify that the error codes are returned as specified when external interface is called
   

********
Appendix
********


Interfunctional Cluster Interfaces
==================================

No IFC-Interfaces are provided by `State Management`_.


Not applicable requirements
===========================

.. sw_req:: Not applicable requirements
   :id: SWS_SM_NA
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: rejected as these are non applicatble requirements

   These requirements are not applicable as they are not within the scope of this release.
   
   (`RS_AP_00132`_, `RS_AP_00134`_, `RS_AP_00133`_, `RS_AP_00153`_, `RS_AP_00144`_, `RS_AP_00152`_, `RS_AP_00145`_, `RS_AP_00146`_, `RS_AP_00147`_, `RS_AP_00127`_, `RS_AP_00143`_, `RS_AP_00129`_, `RS_AP_00135`_, `RS_AP_00136`_, `RS_AP_00137`_, `RS_AP_00140`_, `RS_AP_00148`_, `RS_AP_00155`_, `RS_AP_00128`_, `RS_AP_00114`_, `RS_AP_00151`_, `RS_AP_00154`_, `RS_AP_00116`_, `RS_AP_00124`_, `RS_AP_00141`_, `RS_AP_00138`_, `RS_AP_00139`_)
   
   .. verify:: No verification needed
      :id: VC_SWS_SM_NA
      
      No verification needed, as these are unreferenced Main requirements
   

History of Constraints and Specification Items
==============================================

Please note that the lists in this chapter also include constraints and specification items that have been removed from
the specification in a later version. These constraints and specification items do not appear as hyperlinks in the
document.


Constraint and Specification Item History of this document according to AUTOSAR Release R21-11
----------------------------------------------------------------------------------------------


Added Traceables "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Added_Traceables__in_R21_11_:
   
   +-------------------------------+----------------------------------------------------------+
   | **Number**                    | **Heading**                                              |
   +===============================+==========================================================+
   | [:need:`SWS_SM_00001`]        | Available Function Group (states)                        |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00005`]        | Function Group Calibration Support                       |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00006`]        | Function Group Calibration Support                       |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00020`]        | InternalState Propagation                                |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00021`]        | InternalState Influence                                  |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00101`]        | Diagnostic Reset                                         |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00103`]        | Diagnostic Reset Last Cause                              |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00104`]        | Diagnostic Reset Last Cause Retrieval                    |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00105`]        | Diagnostic Reset Last Cause Reset                        |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00106`]        | Enabling of rapid shutdown                               |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00107`]        | Disabling of rapid shutdown                              |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00202`]        | Reset Execution                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00203`]        | Start update session                                     |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00204`]        | Persist session status                                   |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00205`]        | Stop update session                                      |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00206`]        | prepare update                                           |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00207`]        | prepare verify                                           |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00208`]        | prepare rollback                                         |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00209`]        | Preventing multiple update sessions                      |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00300`]        | NetworkHandle Configuration                              |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00301`]        | NetworkHandle Registration                               |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00302`]        | NetworkHandle to FunctionGroupState                      |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00303`]        | FunctionGroupState to NetworkHandle                      |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00304`]        | Network Afterrun                                         |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00400`]        | Execution Management                                     |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00401`]        | Execution Management Results                             |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00500`]        | Virtualized/hierarchical State Management                |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00501`]        | Virtualized/hierarchical State Management internal State |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91001`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91002`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91003`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91004`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91007`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91008`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91009`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91010`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91011`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91012`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91013`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91014`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91015`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91016`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91017`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91018`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91019`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91020`]        |                                                          |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_CONSTR_00001`] | Existence of State Management                            |
   +-------------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_NA`]           | Not applicable requirements                              |
   +-------------------------------+----------------------------------------------------------+


Changed Traceables "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Traceables "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Added Constraints "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Changed Constraints "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Constraints "in R21-11"
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Constraint and Specification Item History of this document according to AUTOSAR Release R20-11
----------------------------------------------------------------------------------------------


Added Traceables in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Added_Traceables_in_R20_11:
   
   +------------------------+----------------------------------------------------------+
   | **Number**             | **Heading**                                              |
   +========================+==========================================================+
   | [:need:`SWS_SM_00001`] | Available Function Group (states)                        |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00005`] | Function Group Calibration Support                       |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00006`] | Function Group Calibration Support                       |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00020`] | InternalState Propagation                                |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00021`] | InternalState Influence                                  |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00100]         | Prevent Shutdown due to Diagnostic Session               |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00101`] | Diagnostic Reset                                         |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00103`] | Diagnostic Reset Last Cause                              |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00104`] | Diagnostic Reset Last Cause Retrieval                    |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00105`] | Diagnostic Reset Last Cause Reset                        |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00200]         | Prevent Shutdown during to Update Session                |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00201]         | Supervision of Shutdown Prevention                       |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00202`] | Reset Execution                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00203`] | Start update session                                     |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00204`] | Persist session status                                   |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00205`] | Stop update session                                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00206`] | prepare update                                           |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00207`] | prepare verify                                           |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00208`] | prepare rollback                                         |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00300`] | NetworkHandle Configuration                              |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00301`] | NetworkHandle Registration                               |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00302`] | NetworkHandle to FunctionGroupState                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00303`] | FunctionGroupState to NetworkHandle                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00304`] | Network Afterrun                                         |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00400`] | Execution Management                                     |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00401`] | Execution Management Results                             |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00402]         | Function Group State Change Results                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00500`] | Virtualized/hierarchical State Management                |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00501`] | Virtualized/hierarchical State Management internal State |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91001`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91002`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91003`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91004`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91007`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91008`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91009`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91010`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91011`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91012`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91013`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91014`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91015`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91016`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91017`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91018`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91019`] |                                                          |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_91020`] |                                                          |
   +------------------------+----------------------------------------------------------+


Changed Traceables in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Traceables in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Added Constraints in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Changed Constraints in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Constraints in R20-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Constraint and Specification Item History of this document according to AUTOSAR Release R19-11
----------------------------------------------------------------------------------------------


Added Traceables in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^

none


Changed Traceables in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Changed_Traceables_in_19_11:
   
   +------------------------+----------------------------------------------------------+
   | **Number**             | **Heading**                                              |
   +========================+==========================================================+
   | [:need:`SWS_SM_00500`] | Virtualized/hierarchical State Management                |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00501`] | Virtualized/hierarchical State Management internal State |
   +------------------------+----------------------------------------------------------+


Deleted Traceables in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Added Constraints in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Changed Constraints in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Constraints in 19-11
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Constraint and Specification Item History of this document according to AUTOSAR Release R19-03
----------------------------------------------------------------------------------------------


Added Traceables in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Added_Traceables_in_19_03:
   
   +------------------------+---------------------------+
   | **Number**             | **Heading**               |
   +========================+===========================+
   | [:need:`SWS_SM_00020`] | InternalState Propagation |
   +------------------------+---------------------------+
   | [:need:`SWS_SM_00021`] | InternalState Influence   |
   +------------------------+---------------------------+
   | [:need:`SWS_SM_00202`] | Reset Execution           |
   +------------------------+---------------------------+


Changed Traceables in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Changed_Traceables_in_19_03:
   
   +------------------------+----------------------------------------------------------+
   | **Number**             | **Heading**                                              |
   +========================+==========================================================+
   | [SWS_SM_00002]         | Function Group State Change Request                      |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00003]         | Function Group State Retrieval                           |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00004]         | Function Group State Change Request Result               |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00006`] | Function Group Calibration Support                       |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00200]         | Prevent Shutdown during to Update Session                |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00201]         | Supervision of Shutdown Prevention                       |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00302`] | NetworkHandle to FunctionGroupState                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00401`] | Execution Management Results                             |
   +------------------------+----------------------------------------------------------+
   | [SWS_SM_00402]         | Function Group State Change Results                      |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00500`] | Virtualized/hierarchical State Management                |
   +------------------------+----------------------------------------------------------+
   | [:need:`SWS_SM_00501`] | Virtualized/hierarchical State Management internal State |
   +------------------------+----------------------------------------------------------+


Deleted Traceables in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^^^


.. _Deleted_Traceables_in_19_03:
   
   +----------------+----------------------------------+
   | **Number**     | **Heading**                      |
   +================+==================================+
   | [SWS_SM_00010] | Component (states)               |
   +----------------+----------------------------------+
   | [SWS_SM_00011] | Component (states) Handling      |
   +----------------+----------------------------------+
   | [SWS_SM_00012] | Component (states) Registration  |
   +----------------+----------------------------------+
   | [SWS_SM_00013] | Component (states) Configuration |
   +----------------+----------------------------------+
   | [SWS_SM_00014] | Component (states) Enforcement   |
   +----------------+----------------------------------+
   | [SWS_SM_00015] | Component (states) Transitions   |
   +----------------+----------------------------------+
   | [SWS_SM_00102] | Component States for Reset       |
   +----------------+----------------------------------+


Added Constraints in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Changed Constraints in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none


Deleted Constraints in 19-03
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

none

