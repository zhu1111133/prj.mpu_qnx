.. _SWS_LogAndTrace:

##############################
Specification of Log and Trace
##############################

   ========================== ==============================
   Document Title             Specification of Log and Trace
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 853
   Document Classification
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== ==============================

   +------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Document Change History                              |                                                                                                                       |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Release    | Changed by | Description                |                                                                                                                       |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11     | AUTOSAR Release Management | - Removed useless exceptionalsafety elements                                                                          |
   |            |            |                            | - Provided a logmode to logchannel mapping configuration possibility                                                  |
   |            |            |                            | - Header files, c++ syntax errors clean-up                                                                            |
   |            |            |                            | - Validation sets, typos and up-traces updates                                                                        |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11     | AUTOSAR Release Management | - Introduced ``Non-modeled messages``  and ``Modeled messages``  to Chapter 7.3 Log Messages                          |
   |            |            |                            | - Introduced ``Logger::WithLevel()``  API, to log messages and pass the LogLevel as an API parameter                  |
   |            |            |                            | - Refactoring and editorial changes                                                                                   |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11     | AUTOSAR Release Management | - Removed Class LogManager. Moved ``remoteClientState()``  to Chapter 8.2 Function definitions (logging.h)            |
   |            |            |                            | - Added Functional Cluster shutdown behavior. Added Funtional Cluster initialization via ``ara::core::Initialize()``  |
   |            |            |                            | - Removed TSYNC related spec items from Chapter 7.4                                                                   |
   |            |            |                            | - Refactoring and editorial changes                                                                                   |
   |            |            |                            | - Changed Document Status from Final to published                                                                     |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2019-03-29 | 19-03      | AUTOSAR Release Management | - Changed APIs (Logstream, Logmanager, Logging)                                                                       |
   |            |            |                            | - Refactoring and editorial changes                                                                                   |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2018-10-31 | 18-10      | AUTOSAR Release Management | - Changed initialization APIs                                                                                         |
   |            |            |                            | - Improved references                                                                                                 |
   |            |            |                            | - Log file definition                                                                                                 |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2018-03-29 | 18-03      | AUTOSAR Release Management | - Refactoring and editorial changes                                                                                   |
   |            |            |                            | - Log and Trace extensions added                                                                                      |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2017-10-27 | 17-10      | AUTOSAR Release Management | No content changes                                                                                                    |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2017-03-31 | 17-03      | AUTOSAR Release Management | Initial release                                                                                                       |
   +------------+------------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means, without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.


************************************
Introduction and functional overview
************************************

This specification specifies the functionality of the `AUTOSAR Adaptive Platform`_ `Log and Trace`_.

The `Log and Trace`_ provides interfaces for `Adaptive Application`_\ s to forward logging information onto the communication bus, the console, or to the file system. Each of the provided logging information has its own severity level. For each severity level, a separate method is provided to be used by applications or `Adaptive Platform Service`_\ s, e.g. ara::com. In addition, utility methods are provided to convert decimal values into the hexadecimal numeral system, or into the binary numeral system.

To pack the provided logging information into a standardized delivery and presentation format, a protocol is needed. For this purpose, the `LT protocol`_ can be used, which is standardized within the AUTOSAR consortium.

The `LT protocol`_ can add additional information to the provided logging information. This information can be used by a `Logging client`_ to relate, sort or filter the received logging frames.

Detailed information regarding the use cases and the `LT protocol`_ itself are provided by the PRS Log and Trace protocol specification. For more information regarding the `LT protocol`_ refer to `DOC_PRS_2d_LogAndTraceProtocol`_.

.. _`Architecture overview`:

.. figure:: img/ArchitectureOverview.png

   Architecture overview

Furthermore, this document introduces additional specification extensions for the `AUTOSAR Adaptive Platform`_ `Log and Trace`_.


**************************
Acronyms and Abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to the Log and Trace module that are not included in the `DOC_TR_2d_Glossary`_.


   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Abbreviation / Acronym:**                                        | **Description:**                                                                                                      |
   +====================================================================+=======================================================================================================================+
   | _`Log and Trace`\ Log and Trace                                    | The official `Functional Cluster`_ name that manages the logging                                                      |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`L&T`\ L&T                                                        | Acronym for `Log and Trace`_                                                                                          |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`LT protocol`\ LT protocol                                        | Original name of the protocol itself (Log and Trace), specified in the PRS document `DOC_PRS_2d_LogAndTraceProtocol`_ |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Logging API`\ _`Acronym Identifier`\ Logging API                 | The main logging interface towards user applications as a library                                                     |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Logging back-end`\ _`Acronym Identifier`\ Logging back-end       | Implementation of the `LT protocol`_, e.g. `DLT`_                                                                     |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Logging client`\ _`Acronym Identifier`\ Logging Client           | An external tool which can remotely interact with the `Logging framework`_                                            |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Logging framework`\ _`Acronym Identifier`\ Logging framework     | Implementation of the software solution used for logging purposes                                                     |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Logging instance`\ _`Acronym Identifier`\ Logging instance       | The class that enables the logging functionality and handles a single logging context                                 |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Log message`\ _`Acronym Identifier`\ Log message                 | Log message, including message header(s)                                                                              |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Log severity level`\ _`Acronym Identifier`\ Log severity level   | Meta information about the severity of a passed logging information                                                   |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`DLT`\ _`Acronym Identifier`\ DLT                                 | Diagnostics Log and Trace - a GENIVI Log and Trace daemon implementation of the `LT protocol`_                        |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | _`Application process`\ _`Acronym Identifier`\ Application process | An executable instance (process) that is running on a `Machine`_                                                      |
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   +--------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+

The following technical terms used throughout this document are defined in the official `DOC_TR_2d_Glossary`_ AUTOSAR Glossary or `DOC_TPS_2d_ManifestSpecification`_ TPS Manifest Specification -- they are repeated here for tracing purposes.


.. _table_3a_Glossary_20_Defined_20_Technical_20_Terms:

   +---------------------------------------------------------------+--------------------------------------------+
   | **Term**                                                      | **Description**                            |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Application`\ Adaptive Application                 | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Application`\ Application                                   | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`AUTOSAR Adaptive Platform`\ AUTOSAR Adaptive Platform       | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Platform Foundation`\ Adaptive Platform Foundation | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Manifest`\ Manifest                                         | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Executable`\ Executable                                     | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Functional Cluster`\ Functional Cluster                     | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Adaptive Platform Service`\ Adaptive Platform Service       | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Machine`\ Machine                                           | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Service`\ Service                                           | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Service Interface`\ Service Interface                       | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+
   | _`Service Discovery`\ Service Discovery                       | see `DOC_TR_2d_Glossary`_ AUTOSAR Glossary |
   +---------------------------------------------------------------+--------------------------------------------+


*********************************************
Input documents & related standards and norms
*********************************************


Input documents
===============

_`DOC_PRS_2d_LogAndTraceProtocol`: "Log and Trace Protocol Specification"; Publisher: AUTOSAR

_`DOC_TR_2d_Glossary`: "Glossary"; Publisher: AUTOSAR

_`DOC_RS_2d_RSGeneral`: "General Requirements specific to Adaptive Platform"; Publisher: AUTOSAR

_`DOC_SWS_2d_AdaptivePlatformCore`: "Specification of Adaptive Platform Core"; Publisher: AUTOSAR

_`DOC_PRS_2d_LogAndTraceProtocol_2d_R21_2d_11`: "Log and Trace Protocol Specification with protocol version "2""; Publisher: AUTOSAR

_`DOC_PRS_2d_LogAndTraceProtocol_2d_R20_2d_11`: "Log and Trace Protocol Specification with protocol version "1""; Publisher: AUTOSAR

_`DOC_TPS_2d_ManifestSpecification`: "Specification of Manifest"; Publisher: AUTOSAR

_`DOC_RS_2d_RSLogAndTrace`: "Requirements on Log and Trace"; Publisher: AUTOSAR

_`DOC_SWS_2d_TimeSynchronization`: "Specification of Time Synchronization"; Publisher: AUTOSAR

NOTE: `DOC_RS_2d_RSGeneral`_ is listed here as an input document because it applies to SWS LogAndTrace as well as to all SWS documents of the Adaptive Platform. Since it includes only non-functional requirements the tracing is not necessary.


Further applicable specification
================================

AUTOSAR provides a core specification `DOC_SWS_2d_AdaptivePlatformCore`_ which is also applicable for `Log and Trace`_. The chapter "General requirements for all Functional Clusters" of this specification shall be considered as an additional and required specification for implementation of `Log and Trace`_.


***************************
Constraints and assumptions
***************************


Known limitations
=================

The provided `Logging framework`_ API is designed to be independent from the underlying `Logging back-end`_ implementation and as such doesn't impose limitations.

Although Log and Trace Protocol version "2" (compare `DOC_PRS_2d_LogAndTraceProtocol_2d_R21_2d_11`_\ ) is already available, Log and Trace currently only supports version "1" of the Log and Trace Protocol `DOC_PRS_2d_LogAndTraceProtocol_2d_R20_2d_11`_.


Applicability to car domains
============================

No restrictions to applicability.


*****************************************
Dependencies to other Functional Clusters
*****************************************

There are no dependencies to other `Functional Cluster`_\ s.


Platform dependencies
=====================

This specification is part of the AUTOSAR `AUTOSAR Adaptive Platform`_ and therefore depends on it.


********************
Requirements Tracing
********************

The following table references the requirements specified in RS Log And Trace `DOC_RS_2d_RSLogAndTrace`_ and links to the fulfillment of these. Please note that if column \`\`Satisfied by'' is empty for a specific requirement this means that this requirement is not fulfilled by this document.


   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Requirement**  | **Description**                                                                                                                            | **Satisfied by**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   +==================+============================================================================================================================================+=================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | [_`RS_AP_00155`] | Avoidance of cluster-specific initialization functions.                                                                                    | [:need:`SWS_LOG_00122`] [:need:`SWS_LOG_00123`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00003`] | Applications shall have the possibility to send log or trace messages to the LT module.                                                    | [:need:`SWS_LOG_00001`] [:need:`SWS_LOG_00002`] [:need:`SWS_LOG_00004`] [:need:`SWS_LOG_00005`] [:need:`SWS_LOG_00006`] [:need:`SWS_LOG_00007`] [:need:`SWS_LOG_00008`] [:need:`SWS_LOG_00009`] [:need:`SWS_LOG_00010`] [:need:`SWS_LOG_00011`] [:need:`SWS_LOG_00012`] [:need:`SWS_LOG_00013`] [:need:`SWS_LOG_00015`] [:need:`SWS_LOG_00016`] [:need:`SWS_LOG_00017`] [:need:`SWS_LOG_00018`] [:need:`SWS_LOG_00019`] [:need:`SWS_LOG_00021`] [:need:`SWS_LOG_00022`] [:need:`SWS_LOG_00023`] [:need:`SWS_LOG_00024`] [:need:`SWS_LOG_00025`] [:need:`SWS_LOG_00026`] [:need:`SWS_LOG_00027`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                  |                                                                                                                                            | [:need:`SWS_LOG_00028`] [:need:`SWS_LOG_00029`] [:need:`SWS_LOG_00030`] [:need:`SWS_LOG_00031`] [:need:`SWS_LOG_00032`] [:need:`SWS_LOG_00033`] [:need:`SWS_LOG_00034`] [:need:`SWS_LOG_00035`] [:need:`SWS_LOG_00036`] [:need:`SWS_LOG_00037`] [:need:`SWS_LOG_00039`] [:need:`SWS_LOG_00040`] [:need:`SWS_LOG_00041`] [:need:`SWS_LOG_00042`] [:need:`SWS_LOG_00043`] [:need:`SWS_LOG_00044`] [:need:`SWS_LOG_00045`] [:need:`SWS_LOG_00046`] [:need:`SWS_LOG_00047`] [:need:`SWS_LOG_00048`] [:need:`SWS_LOG_00049`] [:need:`SWS_LOG_00050`] [:need:`SWS_LOG_00051`] [:need:`SWS_LOG_00053`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                  |                                                                                                                                            | [:need:`SWS_LOG_00054`] [:need:`SWS_LOG_00055`] [:need:`SWS_LOG_00056`] [:need:`SWS_LOG_00057`] [:need:`SWS_LOG_00058`] [:need:`SWS_LOG_00059`] [:need:`SWS_LOG_00060`] [:need:`SWS_LOG_00062`] [:need:`SWS_LOG_00063`] [:need:`SWS_LOG_00064`] [:need:`SWS_LOG_00065`] [:need:`SWS_LOG_00066`] [:need:`SWS_LOG_00067`] [:need:`SWS_LOG_00068`] [:need:`SWS_LOG_00069`] [:need:`SWS_LOG_00070`] [:need:`SWS_LOG_00082`] [:need:`SWS_LOG_00083`] [:need:`SWS_LOG_00091`] [:need:`SWS_LOG_00095`] [:need:`SWS_LOG_00098`] [:need:`SWS_LOG_00108`] [:need:`SWS_LOG_00109`] [:need:`SWS_LOG_00110`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                  |                                                                                                                                            | [:need:`SWS_LOG_00111`] [:need:`SWS_LOG_00112`] [:need:`SWS_LOG_00113`] [:need:`SWS_LOG_00114`] [:need:`SWS_LOG_00115`] [:need:`SWS_LOG_00120`] [:need:`SWS_LOG_00122`] [:need:`SWS_LOG_00123`] [:need:`SWS_LOG_00124`] [:need:`SWS_LOG_00128`] [:need:`SWS_LOG_00129`] [:need:`SWS_LOG_00130`] [:need:`SWS_LOG_00131`] [:need:`SWS_LOG_00173`] [:need:`SWS_LOG_00201`] [:need:`SWS_LOG_00203`] [:need:`SWS_LOG_00204`] [:need:`SWS_LOG_00205`]                                                                                                                                                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00017`] | Each log and trace message shall contain a timestamp, which will be added to the message during reception of the message in the LT module. | [:need:`SWS_LOG_00083`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00030`] | Logging shall be able to monitor and shape the amount of LT log and trace events.                                                          | [:need:`SWS_LOG_00095`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00045`] | Logging shall enable applications to check the current severity level.                                                                     | [:need:`SWS_LOG_00007`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00046`] | Logging shall provide conversion functions for hexadecimal and binary values.                                                              | [:need:`SWS_LOG_00015`] [:need:`SWS_LOG_00016`] [:need:`SWS_LOG_00017`] [:need:`SWS_LOG_00120`] [:need:`SWS_LOG_00206`] [:need:`SWS_LOG_00207`] [:need:`SWS_LOG_00208`] [:need:`SWS_LOG_00209`] [:need:`SWS_LOG_00210`] [:need:`SWS_LOG_00211`] [:need:`SWS_LOG_00212`] [:need:`SWS_LOG_00213`] [:need:`SWS_LOG_00214`] [:need:`SWS_LOG_00215`] [:need:`SWS_LOG_00216`] [:need:`SWS_LOG_00217`] [:need:`SWS_LOG_00218`] [:need:`SWS_LOG_00219`] [:need:`SWS_LOG_00220`] [:need:`SWS_LOG_00221`] [:need:`SWS_LOG_00222`] [:need:`SWS_LOG_00223`] [:need:`SWS_LOG_00224`] [:need:`SWS_LOG_00225`] |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                  |                                                                                                                                            | [:need:`SWS_LOG_00226`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00047`] | Logging shall support initialization and registration.                                                                                     | [:need:`SWS_LOG_00004`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00048`] | Logging shall enable applications to provide meta information.                                                                             | [:need:`SWS_LOG_00004`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00049`] | Logging shall enable applications to provide Logging Information.                                                                          | [:need:`SWS_LOG_00008`] [:need:`SWS_LOG_00009`] [:need:`SWS_LOG_00010`] [:need:`SWS_LOG_00011`] [:need:`SWS_LOG_00012`] [:need:`SWS_LOG_00013`] [:need:`SWS_LOG_00125`] [:need:`SWS_LOG_00126`] [:need:`SWS_LOG_00127`] [:need:`SWS_LOG_00130`]                                                                                                                                                                                                                                                                                                                                                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00050`] | Logging shall support grouping of Logging Information.                                                                                     | [:need:`SWS_LOG_00005`] [:need:`SWS_LOG_00006`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | [_`RS_LT_00052`] | Logging shall provide early logging capabilities.                                                                                          | [:need:`SWS_LOG_00001`]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


************************
Functional specification
************************

This specification defines the usage of the defined C++ `Logging API`_ for the `Log and Trace`_. `Adaptive Application`_\ s can use these functions to forward `Log message`_\ s to various sinks, for example the network, a serial bus, the console or the file system.

The following functionalities are provided:

#. [1)] Methods for initializing the `Logging framework`_ (see `Log Messages`_\ )
#. [2)] Utility methods to convert decimal values into hexadecimal or binary values (see `Conversion Functions`_\ )
#. [3)] Automatic timestamping of `Log message`_\ s (see `Log and Trace Timestamp`_\ )
#. [4)] Log and trace network bandwith limitation (see chapter `Log and Trace data loss prevention`_\ )

`Adaptive Application`_\ s and Functional Clusters can startup (see `Startup`_\ ) and shutdown (see `Shutdown`_\ ) all Functional Clusters with direct ARA interfaces (e.g. the `Logging framework`_\ ), by calling ``ara::core::Initialize()``  or ``ara::core::Deinitialize()`` .


Functional Cluster Lifecyle
===========================


Startup
-------

In order to initialize the Logging framework, mandatory information needs to be provided to the `Logging framework`_. These information are extracted from the application execution manifest and the AUTOSAR Meta-Model. The execution manifest parameter ``Executable.loggingBehavior``  defines if the logging functionality should be initialized. Initialization of the Logging framework (via ``ara::core::Initialize`` \ ) is mandatory before usage of any ``ara::log``  API. Failure to do so will result in undefined behavior.

.. sw_req:: SWS_LOG_00001
   :id: SWS_LOG_00001
   :status: rejected
   :reject_reason: This is a bug in the ARA 21-11 Log&Trace Specification. :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` has no defined parameter called "queueSize" in the corresponding TPS Manifest.

   Log message logged before the `Logging framework`_ is able to process them (e.g. daemon communication is not established) shall be queued. The queue size is defined by :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`.queueSize. If this size is exceeded the oldest entries shall be discarded.

   (`RS_LT_00003`_, `RS_LT_00052`_)


Shutdown
--------

.. sw_req:: SWS_LOG_00122
   :id: SWS_LOG_00122
   :status: rejected
   :reject_reason: This requirement cannot be realized since the DLT client connection handling is performed by DLT-Daemon and not the ara-log libraries

   When ara::core::Deinitialize() is called, the `Logging framework`_ shall make sure, that no new client connections can be established.

   (`RS_LT_00003`_, `RS_AP_00155`_)


.. sw_req:: No log messages shall be lost during graceful process exit
   :id: SWS_LOG_00123
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_MSG_HANDLER

   When ara::core::Deinitialize() is called, the `Logging framework`_ shall take care that all remaining messages in the buffer can be collected, if a client is connected.

   (`RS_LT_00003`_, `RS_AP_00155`_)

   .. verify:: VC_SWS_LOG_00123
      :id: VC_SWS_LOG_00123

      Verify that all remaining log messages in the internal ringbuffer are flushed out upon invocation of
      ``ara::core::Deinitialize()`` to ensure that no log messages are lost.


Necessary Parameters and Initialization
=======================================

_`sec_3a_NecessaryParameters`\ The concept of identifying the user application:

To be able to distinguish the logs of different application instances within a system (e.g. an ECU or even the whole vehicle), every `Application process`_, in that system, has to get a particular ID and a description.

The concept of log contexts:

In order to be able to distinguish the logs from different logical groups within an `Application process`_, for every context within an `Application process`_ a particular ID and a description has to be assigned. Every `Application process`_ can have an arbitrary amount of contexts, but at least one -- the default context.

:ref:`Machine<ARMetaClass_Machine>`-specific configuration settings for the Log and Trace functional cluster are collected in :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`. The `Application process`_\ es using the `Logging framework`_ need to supply the following configuration through the application execution manifest:

- Application ID
- Application description
- The default log level, if not set through the manifest a default predefined value is set
- The log mode
- The log file path, in case of a specific log mode that indicates logging to a file

The `Application process`_ using the `Logging framework`_ creates a `Logging instance`_ per context. The context is defined at creation of the `Logging instance`_ and the following information should be provided:

- Context ID
- Context description
- The default log level, if not set through the manifest a default predefined value is set


Application ID
--------------

The Application ID is an identifier that allows to associate generated logging information with its user application. The Application ID is passed as a string value. Depending on the `Logging framework`_ actual implementation, i.e. `Logging back-end`_, the length of the Application ID might be limited. To be able to unambiguously associate the received logging information to the origin, it is recommended to assign unique Application IDs within one ECU. There is no need for uniqueness of Application IDs across ECUs as the ECU ID will be the differentiator. The system integrator has the overall responsibility to ensure that each `Application process`_ instance has a unique Application ID. By having this value defined in the manifest the integrator is able to perform consistency checks. The `DltApplication.applicationId`_ in the :ref:`DltApplication<ARMetaClass_DltApplication>` identifies the application instance and is put as *ApplicationId* into the log and trace message.

**Note**:

The Application IDs are unique IDs per `Application process`_, meaning if the same `Application process`_ is started multiple times it shall have an own ID per instance.

The length limits of the Application ID apply only to version-1 of the PRS LogAndTraceProtocol.


Application Description
^^^^^^^^^^^^^^^^^^^^^^^

Since the length of the Application ID can be quite short, an additional descriptive text can be provided. This description is passed as a string and the maximum length is implementation dependent. The `DltApplication.applicationDescription`_ in the :ref:`DltApplication<ARMetaClass_DltApplication>` is an optional setting that allows to describe the `DltApplication.applicationId`_ as descriptive text.


Default Log Level
-----------------

The `Log severity level`_ represents the severity of the log messages. Severity levels are defined in chapter `Log Messages`_. `DltLogSink.defaultLogThreshold`_ in the :ref:`DltLogSink<ARMetaClass_DltLogSink>` defines the initial log reporting level for the application instance.

Each initiated log message is qualified with such a severity level. The default `Log severity level`_ is set through the application configuration per `Application process`_. The `Log severity level`_ acts as a reporting filter. Only log messages having a higher or the same severity will be processed by the `Logging framework`_, while the others are ignored.

The default `Log severity level`_ is the initially configured log reporting level for a certain `Application process`_, though it can be overriden per context.

The `Application process`_ wide log reporting level shall be adjustable during runtime. The realization is an implementation detail of the underlying back-end. E.g. remotely via a `Logging client`_ for example `DLT`_ Viewer. The same applies for the context reporting level.

The design rationale for providing an initial default `Log severity level`_ application wide against having per context default `Log severity level`_\ s is the following:

- It simplifies the API usage. Otherwise the user will have to define a context default `Log severity level`_ for each group before using the API.
- The context separation of `Log message`_\ s is possible during runtime.


Log Mode
--------

Depending on the `Logging framework`_ implementation, the passed logging information can be processed in different ways. The destination (the `Log message`_ sink) can be the console output, a file on the file system or the communication bus. The system integrator is responsible to populate this information in the machine manifest. A direct API for dynamically changing this value for development purposes is provided. In the AUTOSAR Meta-Model the `Identifiable.category`_ of :ref:`DltLogSink<ARMetaClass_DltLogSink>` is equivalent to the log mode described here, for more information see `DOC_TPS_2d_ManifestSpecification`_. The `Identifiable.category`_ of :ref:`DltLogSink<ARMetaClass_DltLogSink>` defines the destination to which the log messages will be forwarded.

.. _`Log mode`:

.. figure:: img/LogMode.png

   Log mode

As shown in the diagram, once the log mode is set to use the `Logging back-end`_ the configuration is of that back-end is centralized in the :ref:`Machine<ARMetaClass_Machine>` manifest configuration. For example, the `Logging back-end`_ can be configured to store the logging information locally and that configuration would be kept in the :ref:`Machine<ARMetaClass_Machine>`-specific manifest. Furthermore, the output channel on Ethernet for `Log message`_\ s is configured with the :ref:`PlatformModuleEthernetEndpointConfiguration<ARMetaClass_PlatformModuleEthernetEndpointConfiguration>` that is referenced by :ref:`DltLogSink<ARMetaClass_DltLogSink>` in the role `DltLogSink.endpointConfiguration`_.


Log File Path
^^^^^^^^^^^^^

In case the log mode is set to log to a file, a destination directory path needs to be provided. `DltLogSink.path`_ in the :ref:`DltLogSink<ARMetaClass_DltLogSink>` defines the destination file to which the logging information is passed. This option is provided for development, integration and prototyping purposes and is not suitable for production.


Context ID
----------

The Context ID is an identifier that is used to logically group logging information within the scope of an `Application process`_. The Context ID is passed as a string value. Depending on the actual implementation of the `Logging back-end`_, the length of the Context ID might be limited. Context ID is unique in the scope of an `Application process`_ and as such the developer is responsible for assigning it and this information is not modeled in the manifest. There is no need for uniqueness of Context IDs across multiple different `Application process`_\ es as the Application ID will be the differentiator.

**Note**:

Special attention should be paid to library components. The libraries are meant to be used by `Application process`_\ es and therefore are running within the `Application process`_' scope. Logging executed from those libraries will end up inside the scope of the parent `Application process`_. In order to distinguish the internal library logs from the `Application process`_ logs or from other library logs within same process, each library might need to reserve its own Context IDs system wide -- at least when it shall be used by more than one `Application process`_.

The length limits of the Context ID apply only to version-1 of the PRS LogAndTraceProtocol.


Context Description
-------------------

Since the length of the Context ID can be quite short, an additional descriptive text must be provided. This Context description is passed as a string. The maximum length of the Context description is implementation dependent.


Initialization of the Logging framework
---------------------------------------

The Application ID and description are used to identify and to associate the provided logging information with the exact process. The log mode and sink information defines where the logging information is routed. Possible destinations are the console, the file system or the communication bus.

From the `Application process`_' perspective, the `Logging framework`_ is intialized and a logger instance is created when an `Application process`_ decides to register a logging context. These contexts are used to logically cluster logging information.

.. sw_req:: Error Handling by the Logging Framework
   :id: SWS_LOG_00002
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   In case of any errors occurring inside the `Logging framework`_ or underlying system, it is intended to not bother the `Application process`_ and silently discard the function calls. For this purpose, the relevant interfaces neither specify return values nor throw exceptions.

   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00002
      :id: VC_SWS_LOG_00002

      Verify that all APIs of the logging libraries are ``noexcept`` and do not return any error codes, preventing interference
      with the user application.


.. sw_req:: SWS_LOG_00004
   :id: SWS_LOG_00004
   :status: rejected
   :reject_reason: Instead of treating a missing Application ID as a non-recoverable error, an alternate approach with :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_00004` is used

   Logging framework shall be initialized if the execution manifest provides the following information for the `Logging framework`_ :

   - [-] An application ID (Mandatory; if missing, a *Violation* shall be issued)
   - [-] An application description (if missing, it can be filled with string with no characters or default values)
   - [-] The default `Log severity level`_ (default value: ``kWarn`` \ )
   - [-] The log mode (default value: ``kConsole`` \ )
   - [-] The directory path (only necessary if ``LogMode::kFile`` is given as log mode)

   (`RS_LT_00003`_, `RS_LT_00047`_, `RS_LT_00048`_)


.. sw_req:: Creation of Logger objects
   :id: SWS_LOG_00005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGING

   The function `SWS_LOG_00021.ara::log::CreateLogger`_ shall create a logger context instance internally inside the `Logging framework`_ and return it as reference to the using application. Before a `Log message`_ can be processed, at least one logger context shall be available.

   (`RS_LT_00003`_, `RS_LT_00050`_)

   .. verify:: VC_SWS_LOG_00005
      :id: VC_SWS_LOG_00005

      Verify that a new Logger instance is created upon calling the ``CreateLogger()`` API, and that the user-supplied
      arguments to the function are used to configure the respective Logger object.

**Note:**

This strong ownership relationship of contexts to the `Logging framework`_ ensure correct housekeeping of the involved resources. The design rationale is, once a context is registered against the `Logging back-end`_, its lifetime must be ensured until the end of the `Application process`_.


.. sw_req:: Parameters to be supplied when creating Logger objects
   :id: SWS_LOG_00006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, PUB_ARA_LOG_LOGGING

   By calling ``CreateLogger()``, the following parameters need to be provided:

   - [-] The context ID
   - [-] The context description
   - [-] The `Log severity level`_ (as an optional parameter, defaults to ``LogLevel::kWarn`` \ )

   (`RS_LT_00003`_, `RS_LT_00050`_)

   .. verify:: VC_SWS_LOG_00006
      :id: VC_SWS_LOG_00006

      Verify that a ``Logger`` instance:
      
      - Is created with the given parameters via a call to the ``CreateLogger()`` function
      - Has its default log level set to ``LogLevel::kWarn`` when no log level is provided/configured


.. sw_req:: Configured loglevel for a Logger instance
   :id: SWS_LOG_00007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, PUB_ARA_LOG_LOGGER

   `Application process`_\ es should be able to check if a desired `Log severity level`_ is configured through the function `SWS_LOG_00070.ara::log::Logger::IsEnabled`_. This mechanism conserves CPU and memory resources that are used during preparation of logging information, as this logging information is filtered by the `Logging framework`_ later on.

   (`RS_LT_00003`_, `RS_LT_00045`_)

   .. verify:: VC_SWS_LOG_00007
      :id: VC_SWS_LOG_00007

      Verify that:
      
      - The loglevel configured for a ``Logger`` instance when it was originally created via the ``CreateLogger()``
        function can be queried via a call to ``IsEnabled()`` API
      - The API returns TRUE if the queried loglevel is less-than-or-equal to the configured loglevel, else FALSE


Log Messages
============

Log messages can generally be output to different targets. The Log and Trace Functional Cluster supports these logging targets:

- [-] the console
- [-] a file on a local file system
- [-] a network

Most of the discussion in this section assumes that messages are being output to a network, as this use case requires the additional consideration of minimizing network load.

The Log And Trace Functional Cluster offers two principal \`\`classes'' of log messages: *Modeled* and *Non-Modeled* messages. Both these support adding one or more \`\`arguments'' to a log message. A log message without any arguments serves no purpose and is discarded.

*Non-Modeled* messages are the traditional way of composing log messages: All arguments of the message are added to an internal message buffer and then eventually serialized for output, either to a console/file, or via network. All parts of the messages will be sent via network. In the DLT protocol, these messages are called \`\`verbose'' messages.

*Modeled* messages are designed to reduce traffic on the network, by omitting certain static (i.e. unchanging) parts of a message from the network. As the name suggests, these parts are instead added to the application ARXML model. In the DLT protocol, these messages are called \`\`non-verbose'' messages. A log message viewer application is able to display the full message by combining the static parts from the model with the dynamic parts from the received message.

Non-modeled messages are mainly used during development, as the information required for the modeled messages may not be available at that time. However, non-modeled messages can impose a high load on the network, making modeled messages usually the preferred choice in production systems.

The ``ara::log``  Functional Cluster supports defining and using both modeled and non-modeled messages in a single application at the same time.


Non-modeled messages
--------------------

The ``ara::log``  Functional Cluster defines a \`\`Builder''-pattern inspired set of APIs for constructing non-modeled messages. The `SWS_LOG_00131.ara::log::Logger::WithLevel`_ member function is used for creating a `ara::log::LogStream`_ object which is then subsequently filled with message content (i.e. message arguments). Alternatively to `SWS_LOG_00131.ara::log::Logger::WithLevel`_, there are also separate member functions for creating a `ara::log::LogStream`_ object, one per supported log level.

Arguments are added to a verbose message by calling an appropriate ``operator<<``  overload for the desired argument:

``logger.WithLevel(LogLevel::kInfo) << "text" << 4.2;``

The ``ara::log``  Functional Cluster defines such ``operator<<``  overloads for all C++ arithmetic types, for bool, for string types, and for a number of ``ara::core``  types. Application-defined data types can be logged as well, by providing suitable ``operator<<``  overloads for them.

As the application model allows \`\`annotating'' arguments with attributes, the ``ara::log``  API for non-modeled messages also supports this. Arguments of certain types can be annotated with a \`\`name'' and possibly also a \`\`unit'' attribute. For instance:


.. code-block::

   logger.WithLevel(LogLevel::kInfo)
       << Arg("text", "identifier")
       << Arg(4.2, "velocity", "m/s");

The string argument \`\`text'' is annotated with a \`\`name'' attribute called \`\`identifier''. The double argument 4.2 is annotated with a \`\`name'' attribute \`\`velocity'' and a \`\`unit'' of \`\`m/s''. These attributes can only be set for some of the built-in types that the ``ara::log``  API supports, i.e. all arithmetic types, bool, strings, and raw data blobs.

Non-modeled messages can also contain information about the location of the log message call in source code. For this purpose, the member function `SWS_LOG_00129.ara::log::LogStream::WithLocation`_ is called with the filename and line number of the call site. These should usually come from the compiler-defined ``__FILE__``  and ``__LINE__``  symbols:


.. code-block::

   logger
       .WithLevel(LogLevel::kInfo)
       .WithLocation(__FILE__, __LINE__) << ...;

These are easiest set via a macro-based frontend for ``ara::log`` , but no such macro has yet been defined in the Adaptive Platform.


Modeled messages
----------------


API principles
^^^^^^^^^^^^^^

The ``ara::log``  Functional Cluster defines a single member function `SWS_LOG_00204.ara::log::Logger::Log`_ for sending modeled messages. Unlike the non-modeled message APIs, it represents a single-call interface, i.e. a single function call passes all arguments to the *Logger* instance and performs all necessary actions to generate and send the message.

This has the advantage that the runtime cost for a modeled message that is eventually not being output (because the message's log level does not reach the configured log level threshold) can be made very small: after parameter passing and function call, a single ``if``  clause checks the log level threshold and immediately returns if the threshold is not reached. This contrasts with the non-modeled message APIs, where multiple function calls are performed for constructing a message object, even if that is then eventually discarded.


Log message model
^^^^^^^^^^^^^^^^^

All modeled messages are defined as :ref:`DltMessage<ARMetaClass_DltMessage>`\ s, which are aggregated by a :ref:`LogAndTraceMessageCollectionSet<ARMetaClass_LogAndTraceMessageCollectionSet>`. Each :ref:`DltMessage<ARMetaClass_DltMessage>` contains a `DltMessage.messageId`_, which needs to be unique within an ECU, and the `DltMessage.messageTypeInfo`_ denoting the log level, and optionally the `DltMessage.messageSourceFile`_ and `DltMessage.messageLineNumber`_. The :ref:`DltMessage<ARMetaClass_DltMessage>` aggregates an ordered list of :ref:`DltArgument<ARMetaClass_DltArgument>`\ s, which in turn aggregate :ref:`SwDataDefProps<ARMetaClass_SwDataDefProps>` in the role `DltArgument.networkRepresentation`_. The name of a log message argument is taken from the `Referrable.shortName`_ of the :ref:`DltArgument<ARMetaClass_DltArgument>`, while the type and unit are taken from the :ref:`SwDataDefProps<ARMetaClass_SwDataDefProps>`.

At design time it is possible to define an :ref:`Executable<ARMetaClass_Executable>` with a :ref:`SwComponentPrototype<ARMetaClass_SwComponentPrototype>` that has a :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by an :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>`. Such a :ref:`PortPrototype<ARMetaClass_PortPrototype>` is used to describe that the :ref:`SwComponentPrototype<ARMetaClass_SwComponentPrototype>` is able to forward logging information onto the external Dlt Log Viewer. The :ref:`DltMessage<ARMetaClass_DltMessage>`\ s that are used by the :ref:`SwComponentPrototype<ARMetaClass_SwComponentPrototype>` are collected in the :ref:`LogAndTraceMessageCollectionSet<ARMetaClass_LogAndTraceMessageCollectionSet>` that is referenced from the :ref:`PortPrototype<ARMetaClass_PortPrototype>`.

At deployment time a mapping of the :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` to a :ref:`DltLogSink<ARMetaClass_DltLogSink>` is described with the :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` that takes a :ref:`Process<ARMetaClass_Process>` of the :ref:`Executable<ARMetaClass_Executable>` as context into account.

The :ref:`DltLogSink<ARMetaClass_DltLogSink>` is referenced by the :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` that in turn is associated with the :ref:`DltEcu<ARMetaClass_DltEcu>` that carries the `DltEcu.ecuId`_. The :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` itself defines with `LogAndTraceInstantiation.sessionIdSupport`_ whether session IDs are used or not. The :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` defines the `DltLogSinkToPortPrototypeMapping.dltSessionId`_ and contains a reference to :ref:`DltContext<ARMetaClass_DltContext>` that defines the `DltContext.contextId`_ and the corresponding `DltContext.contextDescription`_. The :ref:`Process<ARMetaClass_Process>` in which the :ref:`Executable<ARMetaClass_Executable>` is executed is assigned with the :ref:`DltApplication<ARMetaClass_DltApplication>` that defines the `DltApplication.applicationId`_ and the corresponding `DltApplication.applicationDescription`_.

The :ref:`DltLogSink<ARMetaClass_DltLogSink>` defines with the `Identifiable.category`_ the type of the output sink: ``DltLogSinkRemote`` , ``DltLogSinkDlt`` , ``DltLogSinkFile`` , ``DltLogSinkConsole`` .

In case the :ref:`DltLogSink<ARMetaClass_DltLogSink>` has the category ``DltLogSinkRemote``  to provide means to forward logging information to a Dlt log channel the `DltLogSink.logChannelId`_ is defined. In case the :ref:`DltLogSink<ARMetaClass_DltLogSink>` has the category ``DltLogSinkDlt``  to provide means to forward logging information onto on a specific VLAN the `DltLogSink.endpointConfiguration`_ is defined in addition to `DltLogSink.logChannelId`_. The `DltLogSink.nonVerboseMode`_ describes whether the modeled messages will be sent as verbose messages as if they were non-modeled messages. In case the :ref:`DltLogSink<ARMetaClass_DltLogSink>` has the category ``DltLogSinkFile``  to provide means to forward logging information to a file in path of a file system a `DltLogSink.path`_ is defined. In case the :ref:`DltLogSink<ARMetaClass_DltLogSink>` has the category ``DltLogSinkConsole``  to provide means to forward logging information the console the `DltLogSink.bufferOutput`_ attribute defines whether a buffer is used or not.


Usage
^^^^^

The C++ API assumes the existence of a tool that scans source code for modeled log message call sites and generates the expected symbols with unique IDs on-demand.

The framework is required to scan all source code for invocations of the `SWS_LOG_00204.ara::log::Logger::Log`_ member function, and generate a symbol that matches the first argument of that member function call.

For instance, if the ARXML representation of the manifest contains the following:


.. code-block::

   <LOG-AND-TRACE-COLLECTION-SET>
     <SHORT-NAME>DltMessages</SHORT-NAME>
     <DLT-MESSAGES>
       <DLT-MESSAGE>
         <SHORT-NAME>SpeedMsg</SHORT-NAME>
         ...
       </DLT-MESSAGE>
     </DLT-MESSAGES>
   </LOG-AND-TRACE-COLLECTION-SET>

and the source code contains this code sequence:


.. code-block::

   Logger& logger = ...
   logger.Log(SpeedMsg, 4.2);

then the framework will define a global constexpr variable called ``SpeedMsg``  of an implementation-defined type. This variable contains knowledge about the message's modeled aspects, such as parameter types and log level, allowing the ``ara::log``  implementation to verify that the number of types of parameters given to `SWS_LOG_00204.ara::log::Logger::Log`_ matches the model of the particular message.

The message variable definitions will be made available via ``ara/log/logger.h`` .

**Store LogStream objects in a variable**:

It is also possible to use the `Logging API`_ in an alternative way by storing a `ara::log::LogStream`_ object locally in some named variable. The difference to the temporary object is that it won't go out of scope already at the end of the statement, but stays valid and re-usable as long as the variable exists. Hence, it can be fed with data distributed over multiple lines of code. To get the message buffer processed by the `Logging framework`_, the `SWS_LOG_00039.ara::log::LogStream::Flush`_ method needs to be called, otherwise the buffer will be processed when the object dies, i.e. when the variable goes out of scope, at the end of the function block.

**Performance remark**:

Due to the fact that a `ara::log::LogStream`_ is no longer created per message but rather could be re-used for multiple messages, the costs for this object creation is paid only once -- per log level. How much this really influences the actual performance depends on the `Logging framework`_ implementation. However the main goal of this alternative usage of the `Logging API`_ is to get the multi-line builder functionality.

.. _aralog_not_mtsafe:

**Note**:

It is highly advised NOT to hold global `ara::log::LogStream`_ objects in multi-threaded `Application`_\ s, because then concurrent access protection will no longer be covered by the `Logging API`_.

**Usage examples**:


.. code-block::

   Logger& ctx0 = CreateLogger("CTX0", "Context Description CTX0");
   ctx0.LogInfo() << "Some log information" << 123;


.. code-block::

   // Locally stored LogStream object will process the arguments
   // until either Flush() is called or it goes out of scope from
   // the block is was created
   Logger& ctx1 = CreateLogger("CTX1", "Context Description CTX1");
   LogStream localLogInfo = ctx1.LogInfo();
   localLogInfo << "Some log information" << 123;
   localLogInfo << "Some other information";
   localLogInfo.Flush();
   localLogInfo << "a new message..." << 456;

**Exception safety**: All ``Log*()``  interfaces are designed to guarantee no-throw behavior. This applies for the whole `Logging API`_.

**New line**: Because of convenience purposes the `Logging framework`_ automatically appends a newline to the `Log message`_.

**Multiple payload arguments**: When one message consists of more than one payload argument, payload arguments are separated by single whitespaces for console output.

.. sw_req:: Log messages with severity level Fatal
   :id: SWS_LOG_00008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Fatal`` , the API `SWS_LOG_00064.ara::log::Logger::LogFatal`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00008
      :id: VC_SWS_LOG_00008

      Verify that logging a message with loglevel ``Fatal`` is sucessful by calling the ``LogFatal()`` API.


.. sw_req:: Log messages with severity level Error
   :id: SWS_LOG_00009
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Error`` , the API `SWS_LOG_00065.ara::log::Logger::LogError`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00009
      :id: VC_SWS_LOG_00009

      Verify that logging a message with loglevel ``Error`` is sucessful by calling the ``LogError()`` API.


.. sw_req:: Log messages with severity level Warning
   :id: SWS_LOG_00010
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Warning`` , the API `SWS_LOG_00066.ara::log::Logger::LogWarn`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00010
      :id: VC_SWS_LOG_00010

      Verify that logging a message with loglevel ``Warning`` is sucessful by calling the ``LogWarn()`` API.


.. sw_req:: Log messages with severity level Info
   :id: SWS_LOG_00011
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Info`` , the API `SWS_LOG_00067.ara::log::Logger::LogInfo`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00011
      :id: VC_SWS_LOG_00011

      Verify that logging a message with loglevel ``Info`` is sucessful by calling the ``LogInfo()`` API.


.. sw_req:: Log messages with severity level Debug
   :id: SWS_LOG_00012
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Debug`` , the API `SWS_LOG_00068.ara::log::Logger::LogDebug`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00012
      :id: VC_SWS_LOG_00012

      Verify that logging a message with loglevel ``Debug`` is sucessful by calling the ``LogDebug()`` API.


.. sw_req:: Log messages with severity level Verbose
   :id: SWS_LOG_00013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   To initiate a `Log message`_ with the Log level ``Verbose`` , the API `SWS_LOG_00069.ara::log::Logger::LogVerbose`_ shall be called. This API returns a `ara::log::LogStream`_ object that has to be used by passing arguments via the insert stream operator<<.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00013
      :id: VC_SWS_LOG_00013

      Verify that logging a message with loglevel ``Verbose`` is sucessful by calling the ``LogVerbose()`` API.


.. sw_req:: Log Messages with pre-determined loglevel
   :id: SWS_LOG_00130
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   To write a Log message with a programmatically determined log level, the API `SWS_LOG_00131.ara::log::Logger::WithLevel`_ shall be called.

   (`RS_LT_00003`_, `RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00130
      :id: VC_SWS_LOG_00130

      Verify that a log message has the pre-determined log level used to generate it via a call to the ``Logger::WithLevel(LogLevel logLevel)`` API.


Conversion Functions
====================

Sometimes it makes sense to represent integer numbers in hexadecimal or binary format instead of decimal format.

For this purpose, the following functions are defined to convert provided decimal numbers into the hexadecimal or binary system.


.. sw_req:: SWS_LOG_00120
   :id: SWS_LOG_00120
   :status: rejected
   :reject_reason: This requirement is too generic and superfluous, since it is covered by :need:`SWS_LOG_00016` and :need:`SWS_LOG_00017`

   Dedicated conversion functions are provided for conversion of positive decimal numbers into a string with hexadecimal or binary representation.

   (`RS_LT_00003`_, `RS_LT_00046`_)


.. sw_req:: SWS_LOG_00015
   :id: SWS_LOG_00015
   :status: rejected
   :reject_reason: The feature to set most significant bit to '1' for negative numbers is not supported by the COVESA DLT backend implementation, so it cannot be implemented in ara-log

   Dedicated conversion functions are provided for conversion of decimal numbers into a string with hexadecimal or binary representation, where the most significant bit shall be set to '1' for negative numbers.

   (`RS_LT_00003`_, `RS_LT_00046`_)


.. sw_req:: Conversion of Integer Decimal Numbers to String in Hex Format
   :id: SWS_LOG_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR

   Function ``HexFormat()`` shall provide functionality to convert an integer decimal number into a string with hexadecimal representation.

   (`RS_LT_00003`_, `RS_LT_00046`_)

   .. verify:: Converting integer to corresponding Hex format is successful
      :id: VC_SWS_LOG_00016

      Verify that representing an integer decimal number as a string in hex format is successful via the ``HexFormat()``
      API. This requirement is implicitly validated by verifying the following set of requirements:

      - :need:`SWS_LOG_00022` Conversion of a uint8 into a hexadecimal value
      - :need:`SWS_LOG_00023` Conversion of a int8 into a hexadecimal value
      - :need:`SWS_LOG_00024` Conversion of a uint16 into a hexadecimal value
      - :need:`SWS_LOG_00025` Conversion of a int16 into a hexadecimal value
      - :need:`SWS_LOG_00026` Conversion of a uint32 into a hexadecimal value
      - :need:`SWS_LOG_00027` Conversion of a int32 into a hexadecimal value
      - :need:`SWS_LOG_00028` Conversion of a uint64 into a hexadecimal value
      - :need:`SWS_LOG_00029` Conversion of a int64 into a hexadecimal value


.. sw_req:: Conversion of Integer Decimal Numbers to String in Binary Format
   :id: SWS_LOG_00017
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR

   Function ``BinFormat()`` shall provide functionality to convert an integer decimal number into a string with binary representation.

   (`RS_LT_00003`_, `RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00017
      :id: VC_SWS_LOG_00017

      Verify that representing an integer decimal number as a string in binary format is successful via the ``BinFormat()``
      API. This requirement is implicitly validated by verifying the following set of requirements:

      - :need:`SWS_LOG_00030` Conversion of a uint8 into a binary value
      - :need:`SWS_LOG_00031` Conversion of a int8 into a binary value
      - :need:`SWS_LOG_00032` Conversion of a uint16 into a binary value
      - :need:`SWS_LOG_00033` Conversion of a int16 into a binary value
      - :need:`SWS_LOG_00034` Conversion of a uint32 into a binary value
      - :need:`SWS_LOG_00035` Conversion of a int32 into a binary value
      - :need:`SWS_LOG_00036` Conversion of a uint64 into a binary value
      - :need:`SWS_LOG_00037` Conversion of a int64 into a binary value


Log and Trace Timestamp
=======================

The `Log and Trace`_ information is transmitted by means of the `LT protocol`_ which is bus agnostic.

This protocol offers the possibility to include a timestamp in each sent message, as long as such messages are sent with an extended header (refer to  `DOC_RS_2d_RSLogAndTrace`_ for more information).



The synchronized time base is supplied by the Time Synchronization `Functional Cluster`_. The ``now()``  method is used by the `Adaptive Application`_\ s in order to retrieve the current time from the TS (refer to  `DOC_SWS_2d_TimeSynchronization`_ for more information).



According to the requirement [TPS_MANI_03162], the reference time base is derived from the machine manifest `LogAndTraceInstantiation.timeBaseResource`_.

.. sw_req:: SWS_LOG_00082
   :id: SWS_LOG_00082
   :status: rejected
   :reject_reason: The requirement is valid but it should be implemented by tooling

   `Log and Trace`_ should have accesss to a synchronized time base. The attribute `LogAndTraceInstantiation.timeBaseResource`_ in :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` shall be used to identify the time base.

   (`RS_LT_00003`_)


.. sw_req:: SWS_LOG_00083
   :id: SWS_LOG_00083
   :status: rejected
   :reject_reason:
      The timestamp information in a log message is too valuable to be skipped during transmission. The current design always adds
      the elapsed system time as the log message timestamp, implemented as part of :need:`SWS_AUTOSAR_LOGANDTRACE_EXT_10015`

   If the time base resource is referenced by the Log and Trace module in the manifest configuration :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`.\ `LogAndTraceInstantiation.timeBaseResource`_, the current timestamp information shall be included in each DLT message, otherwise not In case there is no time base resource referenced by the `Log and Trace`_ module in the manifest configuration, no timestamp information shall be transmitted.

   (`RS_LT_00003`_, `RS_LT_00017`_)


.. sw_req:: SWS_LOG_00091
   :id: SWS_LOG_00091
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   When the ``CreateLogger()`` function is called, `Log and Trace`_ shall send a message, "local time base used" in case the used time base is a local time base or "global time base used" in case the used time base is a globally synchronized time base.

   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00091
      :id: VC_SWS_LOG_00091

      Verify that the message "local time base used" is sent when the used timebase is a local time base and "global time base used"
      is sent when the used timebase is a globally synchronized timebase when ``CreateLogger()`` API is called.


Log and Trace data loss prevention
==================================

.. sw_req:: Buffering of log messages
   :id: SWS_LOG_00095
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR

   When `Log and Trace`_ receives simultaneously a high load of trace information generated by multiple `Adaptive Application`_\ s, it shall buffer this data internally to prevent the data loss during its continuous transmission.

   (`RS_LT_00003`_, `RS_LT_00030`_)

   .. verify:: VC_SWS_LOG_00095
      :id: VC_SWS_LOG_00095

      Create a high logging frequency scenario and verify that all generated test log messages are captured/received in
      the output sink without any data loss.


*****************
API specification
*****************


API Common Data Types
=====================


LogLevel
--------

.. sw_req:: LogLevel enumeration
   :id: SWS_LOG_00018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGING

   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | LogLevel\ _`ara::log::LogLevel`                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::log                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class LogLevel : std::uint8_t {...};``                                                                |
   +----------------------+------------------------------------------------+-------------------------------------------------------------+
   | **Values:**          | kOff= 0x00\ _`ara::log::LogLevel.kOff`         | No logging.                                                 |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kFatal= 0x01\ _`ara::log::LogLevel.kFatal`     | Fatal error, not recoverable.                               |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kError= 0x02\ _`ara::log::LogLevel.kError`     | Error with impact to correct functionality.                 |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kWarn= 0x03\ _`ara::log::LogLevel.kWarn`       | Warning if correct behavior cannot be ensured.              |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kInfo= 0x04\ _`ara::log::LogLevel.kInfo`       | Informational, providing high level understanding.          |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kDebug= 0x05\ _`ara::log::LogLevel.kDebug`     | Detailed information for programmers.                       |
   +                      +------------------------------------------------+-------------------------------------------------------------+
   |                      | kVerbose= 0x06\ _`ara::log::LogLevel.kVerbose` | Extra-verbose debug messages (highest grade of information) |
   +----------------------+------------------------------------------------+-------------------------------------------------------------+
   | **Header file:**     | #include "ara/log/common.h"                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Description:**     | List of possible severity levels.                                                                            |
   +----------------------+--------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00018
      :id: VC_SWS_LOG_00018

      Verify that:

      - The ``LogLevel`` enum class exists and is an enumeration type
      - The specified range of enum values are implemented and available when compared against their corresponding
        integral values


LogMode
-------

.. sw_req:: LogMode enumeration
   :id: SWS_LOG_00019
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGGING

   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**          | LogMode\ _`ara::log::LogMode`                                                                    |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::log                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class LogMode : std::uint8_t {...};``                                                     |
   +----------------------+----------------------------------------------------------------------------+---------------------+
   | **Values:**          | kRemote= 0x01\ _`ara::log::LogMode.kRemote`                                | Send remotely.      |
   +                      +----------------------------------------------------------------------------+---------------------+
   |                      | kFile= 0x02\ _`ara::log::LogMode.kFile`                                    | Save to file.       |
   +                      +----------------------------------------------------------------------------+---------------------+
   |                      | kConsole= 0x04\ _`ara::log::LogMode.kConsole`                              | Forward to console. |
   +----------------------+----------------------------------------------------------------------------+---------------------+
   | **Header file:**     | #include "ara/log/common.h"                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Description:**     | Log mode. Flags, used to configure the sink for log messages.                                    |
   +----------------------+--------------------------------------------------------------------------------------------------+
   | **Notes:**           | In order to combine flags, at least the OR and AND operators needs to be provided for this type. |
   +----------------------+--------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00019
      :id: VC_SWS_LOG_00019

      Verify that:

      - The ``LogMode`` enum class exists and is an enumeration type
      - The specified range of enum values are implemented and available when compared against their corresponding
        integral values


Format specifier
----------------

.. sw_req:: Message Format enumeration
   :id: SWS_LOG_00206
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +----------------------+--------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                |
   +----------------------+--------------------------------------------------------------------------------------------+
   | **Symbol:**          | Fmt\ _`ara::log::Fmt`                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::log                                                                         |
   +----------------------+--------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint16_t                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class Fmt : std::uint16_t {...};``                                                  |
   +----------------------+--------------------------------------------+-----------------------------------------------+
   | **Values:**          | kDefault= 0\ _`ara::log::Fmt.kDefault`     | implementation-defined formatting             |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kDec= 1\ _`ara::log::Fmt.kDec`             | decimal (signed/unsigned)                     |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kOct= 2\ _`ara::log::Fmt.kOct`             | octal                                         |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kHex= 3\ _`ara::log::Fmt.kHex`             | hexadecimal                                   |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kBin= 4\ _`ara::log::Fmt.kBin`             | binary                                        |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kDecFloat= 5\ _`ara::log::Fmt.kDecFloat`   | decimal float (like printf "%f")              |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kEngFloat= 6\ _`ara::log::Fmt.kEngFloat`   | engineering float (like printf "%e")          |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kHexFloat= 7\ _`ara::log::Fmt.kHexFloat`   | hex float (like printf "%a")                  |
   +                      +--------------------------------------------+-----------------------------------------------+
   |                      | kAutoFloat= 8\ _`ara::log::Fmt.kAutoFloat` | automatic "shortest" float (like printf "%g") |
   +----------------------+--------------------------------------------+-----------------------------------------------+
   | **Header file:**     | #include "ara/log/logger.h"                                                                |
   +----------------------+--------------------------------------------------------------------------------------------+
   | **Description:**     | Format specifiers for log message arguments.                                               |
   +----------------------+--------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00206
      :id: VC_SWS_LOG_00206

      Verify the existence of the ``Fmt`` enum class by validating its possible range of enum values via tests.


.. sw_req:: Format structure
   :id: SWS_LOG_00207
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | struct                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | Format\ _`ara::log::Format`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``struct Format final {...};``                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/log/logger.h"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | A type holding a formatting hint.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       |
   |                  |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                  | The interpretation of precision depends on fmt: For integral types (i.e. Fmt::kDec, Fmt::kOct, Fmt::kHex, Fmt::kBin), precision is interpreted as the minimum number of digits to output, similar to e.g. std::printf("%.7d"). For the floating-point specifiers Fmt::kDecFloat, Fmt::kEngFloat and Fmt::kHexFloat, precision denotes the exact number of digits to be shown after the decimal point; for Fmt::kAutoFloat, precision denotes the number of significant digits to be shown according to the rules of the std::printf "%g" specifier. If fmt is Fmt::kDefault, the precision field is ignored, and an implementation-defined formatting is applied. For integral types, if @precision is 0, it is interpreted the same as if it was 1.    |
   +------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00207
      :id: VC_SWS_LOG_00207

      Verify the existence of the ``Format`` structure via instantiation in tests together with values from the ``Fmt`` enum class.


.. sw_req:: Format Specifier variable
   :id: SWS_LOG_00225
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +------------------+---------------------------------+
   | **Kind:**        | variable                        |
   +------------------+---------------------------------+
   | **Symbol:**      | fmt\ _`ara::log::Format.fmt`    |
   +------------------+---------------------------------+
   | **Scope:**       | struct ara::log::Format         |
   +------------------+---------------------------------+
   | **Type:**        | Fmt                             |
   +------------------+---------------------------------+
   | **Syntax:**      | ``Fmt fmt;``                    |
   +------------------+---------------------------------+
   | **Header file:** | #include "ara/log/logger.h"     |
   +------------------+---------------------------------+
   | **Description:** | the format specifier            |
   +------------------+---------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00225
      :id: VC_SWS_LOG_00225

      Verify the existence of the ``fmt`` variable within the ``Format`` structure via instantiation in tests together
      with values from the ``Fmt`` enum class.


.. sw_req:: Format Precision variable
   :id: SWS_LOG_00226
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +------------------+---------------------------------------------+
   | **Kind:**        | variable                                    |
   +------------------+---------------------------------------------+
   | **Symbol:**      | precision\ _`ara::log::Format.precision`    |
   +------------------+---------------------------------------------+
   | **Scope:**       | struct ara::log::Format                     |
   +------------------+---------------------------------------------+
   | **Type:**        | std::uint16_t                               |
   +------------------+---------------------------------------------+
   | **Syntax:**      | ``std::uint16_t precision;``                |
   +------------------+---------------------------------------------+
   | **Header file:** | #include "ara/log/logger.h"                 |
   +------------------+---------------------------------------------+
   | **Description:** | the precision to use                        |
   +------------------+---------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00226
      :id: VC_SWS_LOG_00226

      Verify the existence of the ``precision`` variable within the ``Format`` structure via instantiation in tests
      together with values from the ``Fmt`` enum class.

For convenience, there are helper functions to create specific instances of ``struct Format`` ; these should generally be used instead of creating ``Format``  instances manually.

.. sw_req:: Default Format helper API
   :id: SWS_LOG_00208
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------+
   | **Kind:**             | function                                                     |
   +-----------------------+--------------------------------------------------------------+
   | **Symbol:**           | Dflt()\ _`SWS_LOG_00208.ara::log::Dflt`                      |
   +-----------------------+--------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                           |
   +-----------------------+--------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Dflt () noexcept;``                       |
   +-----------------------+------------------------------------------+-------------------+
   | **Return value:**     | Format                                   | a Format instance |
   +-----------------------+------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                     |
   +-----------------------+--------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                  |
   +-----------------------+--------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kDefault formatting hint. |
   +-----------------------+--------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00208
      :id: VC_SWS_LOG_00208

      Verify that a Format struct instance with ``Fmt::kDefault`` formatting hint can be created by invocation
      of the ``Dflt()`` API.


.. sw_req:: Decimal Format helper API
   :id: SWS_LOG_00211
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Symbol:**           | Dec()\ _`SWS_LOG_00211.ara::log::Dec`                                          |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                             |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Dec () noexcept;``                                          |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                     | a Format instance |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                    |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kDec formatting hint and default precision. |
   +-----------------------+--------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00211
      :id: VC_SWS_LOG_00211

      Verify that a Format struct instance with ``Fmt::kDec`` formatting hint and default precision can be created by
      invocation of the ``Dec()`` API.


.. sw_req:: Decimal Format with Precision helper API
   :id: SWS_LOG_00212
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**           | Dec(std::uint16_t precision)\ _`SWS_LOG_00212.ara::log::Dec`                          |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Dec (std::uint16_t precision) noexcept;``                          |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00212.ara::log::Dec.precision` | the precision to use |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                         | a Format instance    |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                           |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kDec formatting hint and given precision.          |
   +-----------------------+---------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00212
      :id: VC_SWS_LOG_00212

      Verify that a Format struct instance with ``Fmt::kDec`` formatting hint and user-provided precision can be created
      by invocation of the ``Dec(std::uint16_t precision)`` API.


.. sw_req:: Octal Format helper API
   :id: SWS_LOG_00213
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Symbol:**           | Oct()\ _`SWS_LOG_00213.ara::log::Oct`                                          |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                             |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Oct () noexcept;``                                          |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                     | a Format instance |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                    |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kOct formatting hint and default precision. |
   +-----------------------+--------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00213
      :id: VC_SWS_LOG_00213

      Verify that a Format struct instance with ``Fmt::kOct`` formatting hint and default precision can be created by
      invocation of the ``Oct()`` API.


.. sw_req:: Octal Format with Precision helper API
   :id: SWS_LOG_00214
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**           | Oct(std::uint16_t precision)\ _`SWS_LOG_00214.ara::log::Oct`                          |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Oct (std::uint16_t precision) noexcept;``                          |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00214.ara::log::Oct.precision` | the precision to use |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                         | a Format instance    |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                           |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kOct formatting hint and given precision.          |
   +-----------------------+---------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00214
      :id: VC_SWS_LOG_00214

      Verify that a Format struct instance with ``Fmt::kOct`` formatting hint and user-provided precision can be created
      by invocation of the ``Oct(std::uint16_t precision)`` API.


.. sw_req:: Hexadecimal Format helper API
   :id: SWS_LOG_00209
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Symbol:**           | Hex()\ _`SWS_LOG_00209.ara::log::Hex`                                          |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                             |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Hex () noexcept;``                                          |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                     | a Format instance |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                    |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kHex formatting hint and default precision. |
   +-----------------------+--------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00209
      :id: VC_SWS_LOG_00209

      Verify that a Format struct instance with ``Fmt::kHex`` formatting hint and default precision can be created
      by invocation of the ``Hex()`` API.


.. sw_req:: Hexadecimal Format with Precision helper API
   :id: SWS_LOG_00210
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**           | Hex(std::uint16_t precision)\ _`SWS_LOG_00210.ara::log::Hex`                          |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Hex (std::uint16_t precision) noexcept;``                          |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00210.ara::log::Hex.precision` | the precision to use |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                         | a Format instance    |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                           |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kHex formatting hint and given precision.          |
   +-----------------------+---------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00210
      :id: VC_SWS_LOG_00210

      Verify that a Format struct instance with ``Fmt::kHex`` formatting hint and user-provided precision can be created
      by invocation of the ``Hex(std::uint16_t precision)`` API.


.. sw_req:: Binary Format helper API
   :id: SWS_LOG_00215
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Symbol:**           | Bin()\ _`SWS_LOG_00215.ara::log::Bin`                                          |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                             |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Bin () noexcept;``                                          |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                     | a Format instance |
   +-----------------------+------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                       |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                    |
   +-----------------------+--------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kBin formatting hint and default precision. |
   +-----------------------+--------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00215
      :id: VC_SWS_LOG_00215

      Verify that a Format struct instance with ``Fmt::kBin`` formatting hint and default precision can be created
      by invocation of the ``Bin()`` API.


.. sw_req:: Binary Format with Precision helper API
   :id: SWS_LOG_00216
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**           | Bin(std::uint16_t precision)\ _`SWS_LOG_00216.ara::log::Bin`                          |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format Bin (std::uint16_t precision) noexcept;``                          |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00216.ara::log::Bin.precision` | the precision to use |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                         | a Format instance    |
   +-----------------------+----------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                           |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kBin formatting hint and given precision.          |
   +-----------------------+---------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00216
      :id: VC_SWS_LOG_00216

      Verify that a Format struct instance with ``Fmt::kBin`` formatting hint and user-provided precision can be created
      by invocation of the ``Bin(std::uint16_t precision)`` API.


.. sw_req:: Decimal Float Format with Precision helper API
   :id: SWS_LOG_00217
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Symbol:**           | DecFloat(std::uint16_t precision=6)\ _`SWS_LOG_00217.ara::log::DecFloat`                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format DecFloat (std::uint16_t precision=6) noexcept;``                        |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00217.ara::log::DecFloat.precision` | the precision to use |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                              | a Format instance    |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kDecFloat formatting hint and given precision.          |
   +-----------------------+--------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00217
      :id: VC_SWS_LOG_00217

      Verify that a Format struct instance with ``Fmt::kDecFloat`` formatting hint and user-provided precision can be created
      by invocation of the ``DecFloat(std::uint16_t precision)`` API.


.. sw_req:: Decimal Float Format with maximum Precision helper API
   :id: SWS_LOG_00218
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DecFloatMax()\ _`SWS_LOG_00218.ara::log::DecFloatMax`                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format DecFloatMax () noexcept;``                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                                                                  | a Format instance |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kDecFloat formatting hint and a precision that is sufficient for full round-trip safety. |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00218
      :id: VC_SWS_LOG_00218

      Verify that a Format struct instance with ``Fmt::kDecFloat`` formatting hint and maximum precision can be created
      by invocation of the ``DecFloatMax()`` API.


.. sw_req:: Engineering Float Format with Precision helper API
   :id: SWS_LOG_00219
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Symbol:**           | EngFloat(std::uint16_t precision=6)\ _`SWS_LOG_00219.ara::log::EngFloat`                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format EngFloat (std::uint16_t precision=6) noexcept;``                        |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00219.ara::log::EngFloat.precision` | the precision to use |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                              | a Format instance    |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kEngFloat formatting hint and given precision.          |
   +-----------------------+--------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00219
      :id: VC_SWS_LOG_00219

      Verify that a Format struct instance with ``Fmt::kEngFloat`` formatting hint and user-provided precision can be created
      by invocation of the ``EngFloat(std::uint16_t precision)`` API.


.. sw_req:: Engineering Float Format with maximum Precision helper API
   :id: SWS_LOG_00220
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | EngFloatMax()\ _`SWS_LOG_00220.ara::log::EngFloatMax`                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format EngFloatMax () noexcept;``                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                                                                  | a Format instance |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kEngFloat formatting hint and a precision that is sufficient for full round-trip safety. |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00220
      :id: VC_SWS_LOG_00220

      Verify that a Format struct instance with ``Fmt::kEngFloat`` formatting hint and maximum precision can be created
      by invocation of the ``EngFloatMax()`` API.


.. sw_req:: Hexadecimal Float Format with Precision helper API
   :id: SWS_LOG_00221
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFloat(std::uint16_t precision)\ _`SWS_LOG_00221.ara::log::HexFloat`                     |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format HexFloat (std::uint16_t precision) noexcept;``                          |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00221.ara::log::HexFloat.precision` | the precision to use |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                              | a Format instance    |
   +-----------------------+---------------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kHexFloat formatting hint and given precision.          |
   +-----------------------+--------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00221
      :id: VC_SWS_LOG_00221

      Verify that a Format struct instance with ``Fmt::kHexFloat`` formatting hint and user-provided precision can be created
      by invocation of the ``HexFloat(std::uint16_t precision)`` API.


.. sw_req:: Hexadecimal Float Format with maximum Precision helper API
   :id: SWS_LOG_00222
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFloatMax()\ _`SWS_LOG_00222.ara::log::HexFloatMax`                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format HexFloatMax () noexcept;``                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                                                                  | a Format instance |
   +-----------------------+---------------------------------------------------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kHexFloat formatting hint and a precision that is sufficient for full round-trip safety. |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00222
      :id: VC_SWS_LOG_00222

      Verify that a Format struct instance with ``Fmt::kHexFloat`` formatting hint and maximum precision can be created
      by invocation of the ``HexFloatMax()`` API.


.. sw_req:: Automatic Float Format with Precision helper API
   :id: SWS_LOG_00223
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Symbol:**           | AutoFloat(std::uint16_t precision=6)\ _`SWS_LOG_00223.ara::log::AutoFloat`                  |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format AutoFloat (std::uint16_t precision=6) noexcept;``                        |
   +-----------------------+----------------------------------------------------------------------+----------------------+
   | **Parameters (in):**  | precision\ _`ARCppParam_SWS_LOG_00223.ara::log::AutoFloat.precision` | the precision to use |
   +-----------------------+----------------------------------------------------------------------+----------------------+
   | **Return value:**     | Format                                                               | a Format instance    |
   +-----------------------+----------------------------------------------------------------------+----------------------+
   | **Exception Safety:** | noexcept                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                 |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kAutoFloat formatting hint and given precision.          |
   +-----------------------+---------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00223
      :id: VC_SWS_LOG_00223

      Verify that a Format struct instance with ``Fmt::kAutoFloat`` formatting hint and user-provided precision can be created
      by invocation of the ``AutoFloat(std::uint16_t precision)`` API.


.. sw_req:: Automatic Float Format with maximum Precision helper API
   :id: SWS_LOG_00224
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | AutoFloatMax()\ _`SWS_LOG_00224.ara::log::AutoFloatMax`                                                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr Format AutoFloatMax () noexcept;``                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------+-------------------+
   | **Return value:**     | Format                                                                                                   | a Format instance |
   +-----------------------+----------------------------------------------------------------------------------------------------------+-------------------+
   | **Exception Safety:** | noexcept                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                  |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a Format instance with Fmt::kAutoFloat formatting hint and a precision that is sufficient for full round-trip safety. |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00046`_)

   .. verify:: VC_SWS_LOG_00224
      :id: VC_SWS_LOG_00224

      Verify that a Format struct instance with ``Fmt::kAutoFloat`` formatting hint and maximum precision can be created
      by invocation of the ``AutoFloatMax()`` API.


LogHex8
-------

.. sw_req:: 8 bit Hexadecimal value type
   :id: SWS_LOG_00108
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | struct                                                                                                              |
   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | LogHex8\ _`ara::log::LogHex8`                                                                                       |
   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                                                                                  |
   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``struct LogHex8 {...};``                                                                                           |
   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"                                                                                     |
   +------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Represents a 8 bit hexadecimal value data type.                                                                     |
   |                  |                                                                                                                     |
   |                  | Helper struct that is utilized as custom type. Holds an integer value that will be logged with a special format.    |
   +------------------+---------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00108
      :id: VC_SWS_LOG_00108

      Verify that an integer value can be logged using the ``LogHex8`` custom type and is represented in a special format.


LogHex16
--------

.. sw_req:: 16 bit Hexadecimal value type
   :id: SWS_LOG_00109
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+------------------------------------------------------+
   | **Kind:**        | struct                                               |
   +------------------+------------------------------------------------------+
   | **Symbol:**      | LogHex16\ _`ara::log::LogHex16`                      |
   +------------------+------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                   |
   +------------------+------------------------------------------------------+
   | **Syntax:**      | ``struct LogHex16 {...};``                           |
   +------------------+------------------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"                      |
   +------------------+------------------------------------------------------+
   | **Description:** | Represents a 16 bit hexadecimal value data type.     |
   +------------------+------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00109
      :id: VC_SWS_LOG_00109

      Verify that an integer value can be logged using the ``LogHex16`` custom type and is represented in a special format.


LogHex32
--------

.. sw_req:: 32 bit Hexadecimal value type
   :id: SWS_LOG_00110
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+------------------------------------------------------+
   | **Kind:**        | struct                                               |
   +------------------+------------------------------------------------------+
   | **Symbol:**      | LogHex32\ _`ara::log::LogHex32`                      |
   +------------------+------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                   |
   +------------------+------------------------------------------------------+
   | **Syntax:**      | ``struct LogHex32 {...};``                           |
   +------------------+------------------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"                      |
   +------------------+------------------------------------------------------+
   | **Description:** | Represents a 32 bit hexadecimal value data type.     |
   +------------------+------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00110
      :id: VC_SWS_LOG_00110

      Verify that an integer value can be logged using the ``LogHex32`` custom type and is represented in a special format.


LogHex64
--------

.. sw_req:: 64 bit Hexadecimal value type
   :id: SWS_LOG_00111
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+------------------------------------------------------+
   | **Kind:**        | struct                                               |
   +------------------+------------------------------------------------------+
   | **Symbol:**      | LogHex64\ _`ara::log::LogHex64`                      |
   +------------------+------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                   |
   +------------------+------------------------------------------------------+
   | **Syntax:**      | ``struct LogHex64 {...};``                           |
   +------------------+------------------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"                      |
   +------------------+------------------------------------------------------+
   | **Description:** | Represents a 64 bit hexadecimal value data type.     |
   +------------------+------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00111
      :id: VC_SWS_LOG_00111

      Verify that an integer value can be logged using the ``LogHex64`` custom type and is represented in a special format.


LogBin8
-------

.. sw_req:: 8 bit Binary value type
   :id: SWS_LOG_00112
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+------------------------------------------+
   | **Kind:**        | struct                                   |
   +------------------+------------------------------------------+
   | **Symbol:**      | LogBin8\ _`ara::log::LogBin8`            |
   +------------------+------------------------------------------+
   | **Scope:**       | namespace ara::log                       |
   +------------------+------------------------------------------+
   | **Syntax:**      | ``struct LogBin8 {...};``                |
   +------------------+------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"          |
   +------------------+------------------------------------------+
   | **Description:** | Represents a 8 bit binary data type.     |
   +------------------+------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00112
      :id: VC_SWS_LOG_00112

      Verify that an integer value can be logged using the ``LogBin8`` custom type and is represented in a special format.


LogBin16
--------

.. sw_req:: 16 bit Binary value type
   :id: SWS_LOG_00113
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+-------------------------------------------+
   | **Kind:**        | struct                                    |
   +------------------+-------------------------------------------+
   | **Symbol:**      | LogBin16\ _`ara::log::LogBin16`           |
   +------------------+-------------------------------------------+
   | **Scope:**       | namespace ara::log                        |
   +------------------+-------------------------------------------+
   | **Syntax:**      | ``struct LogBin16 {...};``                |
   +------------------+-------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"           |
   +------------------+-------------------------------------------+
   | **Description:** | Represents a 16 bit binary data type.     |
   +------------------+-------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00113
      :id: VC_SWS_LOG_00113

      Verify that an integer value can be logged using the ``LogBin16`` custom type and is represented in a special format.


LogBin32
--------

.. sw_req:: 32 bit Binary value type
   :id: SWS_LOG_00114
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+-------------------------------------------+
   | **Kind:**        | struct                                    |
   +------------------+-------------------------------------------+
   | **Symbol:**      | LogBin32\ _`ara::log::LogBin32`           |
   +------------------+-------------------------------------------+
   | **Scope:**       | namespace ara::log                        |
   +------------------+-------------------------------------------+
   | **Syntax:**      | ``struct LogBin32 {...};``                |
   +------------------+-------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"           |
   +------------------+-------------------------------------------+
   | **Description:** | Represents a 32 bit binary data type.     |
   +------------------+-------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00114
      :id: VC_SWS_LOG_00114

      Verify that an integer value can be logged using the ``LogBin32`` custom type and is represented in a special format.


LogBin64
--------

.. sw_req:: 64 bit Binary value type
   :id: SWS_LOG_00115
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+-------------------------------------------+
   | **Kind:**        | struct                                    |
   +------------------+-------------------------------------------+
   | **Symbol:**      | LogBin64\ _`ara::log::LogBin64`           |
   +------------------+-------------------------------------------+
   | **Scope:**       | namespace ara::log                        |
   +------------------+-------------------------------------------+
   | **Syntax:**      | ``struct LogBin64 {...};``                |
   +------------------+-------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"           |
   +------------------+-------------------------------------------+
   | **Description:** | Represents a 64 bit binary data type.     |
   +------------------+-------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00115
      :id: VC_SWS_LOG_00115

      Verify that an integer value can be logged using the ``LogBin64`` custom type and is represented in a special format.


ClientState
-----------

.. sw_req:: ClientState Enumeration class
   :id: SWS_LOG_00098
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGGING

   +----------------------+-------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                             |
   +----------------------+-------------------------------------------------------------------------+
   | **Symbol:**          | ClientState\ _`ara::log::ClientState`                                   |
   +----------------------+-------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::log                                                      |
   +----------------------+-------------------------------------------------------------------------+
   | **Underlying type:** | std::int8_t                                                             |
   +----------------------+-------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class ClientState : std::int8_t {...};``                         |
   +----------------------+--------------------------------------------------------------------+----+
   | **Values:**          | kUnknown= -1\ _`ara::log::ClientState.kUnknown`                    | -- |
   +                      +--------------------------------------------------------------------+----+
   |                      | kNotConnected\ _`ara::log::ClientState.kNotConnected`              | -- |
   +                      +--------------------------------------------------------------------+----+
   |                      | kConnected\ _`ara::log::ClientState.kConnected`                    | -- |
   +----------------------+--------------------------------------------------------------------+----+
   | **Header file:**     | #include "ara/log/common.h"                                             |
   +----------------------+-------------------------------------------------------------------------+
   | **Description:**     | Client state representing the connection state of an external client.   |
   +----------------------+-------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00098
      :id: VC_SWS_LOG_00098

      Verify that:

      - The ``ClientState`` enum class exists and is an enumeration type
      - The specified range of enum values are implemented and available when compared against their corresponding
        integral values


Function definitions
====================


CreateLogger
------------

.. sw_req:: Creation of a Logger object
   :id: SWS_LOG_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGGING

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription, LogLevel ctxDefLogLevel=LogLevel::kWarn)\ _`SWS_LOG_00021.ara::log::CreateLogger`                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::Logger& CreateLogger (ara::core::StringView ctxId, ara::core::StringView ctxDescription, ara::log::LogLevel ctxDefLogLevel=LogLevel::kWarn) noexcept;``                             |
   +-----------------------+-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | ctxId\ _`ARCppParam_SWS_LOG_00021.ara::log::CreateLogger.ctxId`                   | The context ID.                                                                                             |
   +                       +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+
   |                       | ctxDescription\ _`ARCppParam_SWS_LOG_00021.ara::log::CreateLogger.ctxDescription` | The description of the provided context ID.                                                                 |
   +                       +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+
   |                       | ctxDefLogLevel\ _`ARCppParam_SWS_LOG_00021.ara::log::CreateLogger.ctxDefLogLevel` | The default log level, set to Warning severity if not explicitly specified.                                 |
   +-----------------------+-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | Logger &                                                                          | Reference to the internal managed instance of a Logger object. Ownership stays within the Logging framework |
   +-----------------------+-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates a Logger object, holding the context which is registered in the Logging framework.                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00021
      :id: VC_SWS_LOG_00021

      Verify with a Binary Test that:

      - The created Logger object holds the user supplied parameters for ``ctxId`` and ``ctxDescription``
      - The default loglevel for the Logger object is ``kWarn``, else the user-supplied loglevel via configuration or the API
      - The created Logger object is registered with the backend DLT-Daemon process


HexFormat (uint8)
-----------------

.. sw_req:: Log Decimal numbers (uint8) in Hexadecimal format
   :id: SWS_LOG_00022
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::uint8_t value)\ _`SWS_LOG_00022.ara::log::HexFormat`                                                            |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex8 HexFormat (std::uint8_t value) noexcept;``                                                                 |
   +-----------------------+---------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00022.ara::log::HexFormat.value`  | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+---------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex8                                                       | LogHex8 type that has a built-in stream handler.               |
   +-----------------------+---------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint8 into a hexadecimal value.                                                                                |
   |                       |                                                                                                                                |
   |                       | Negatives are represented in 2's complement. The number of represented digits depends on the overloaded parameter type length. |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format.                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00022
      :id: VC_SWS_LOG_00022

      Verify that an 8-bit unsigned integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (int8)
----------------

.. sw_req:: Log Decimal numbers (int8) in Hexadecimal format
   :id: SWS_LOG_00023
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::int8_t value)\ _`SWS_LOG_00023.ara::log::HexFormat`                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex8 HexFormat (std::int8_t value) noexcept;``                                                                 |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00023.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex8                                                      | LogHex8 type that has a built-in stream handler.               |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int8 into a hexadecimal value.                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format. Negatives are represented in 2's complement.                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00023
      :id: VC_SWS_LOG_00023

      Verify that an 8-bit signed integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (uint16)
------------------

.. sw_req:: Log Decimal numbers (uint16) in Hexadecimal format
   :id: SWS_LOG_00024
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::uint16_t value)\ _`SWS_LOG_00024.ara::log::HexFormat`                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex16 HexFormat (std::uint16_t value) noexcept;``                                                              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00024.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex16                                                     | LogHex16 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint16 into a hexadecimal value.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format.                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00024
      :id: VC_SWS_LOG_00024

      Verify that a 16-bit unsigned integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (int16)
-----------------

.. sw_req:: Log Decimal numbers (int16) in Hexadecimal format
   :id: SWS_LOG_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::int16_t value)\ _`SWS_LOG_00025.ara::log::HexFormat`                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex16 HexFormat (std::int16_t value) noexcept;``                                                               |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00025.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex16                                                     | LogHex16 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int16 into a hexadecimal value.                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format. Negatives are represented in 2's complement.                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00025
      :id: VC_SWS_LOG_00025

      Verify that a 16-bit signed integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (uint32)
------------------

.. sw_req:: Log Decimal numbers (uint32) in Hexadecimal format
   :id: SWS_LOG_00026
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::uint32_t value)\ _`SWS_LOG_00026.ara::log::HexFormat`                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex32 HexFormat (std::uint32_t value) noexcept;``                                                              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00026.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex32                                                     | LogHex32 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint32 into a hexadecimal value.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format.                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00026
      :id: VC_SWS_LOG_00026

      Verify that a 32-bit unsigned integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (int32)
-----------------

.. sw_req:: Log Decimal numbers (int32) in Hexadecimal format
   :id: SWS_LOG_00027
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::int32_t value)\ _`SWS_LOG_00027.ara::log::HexFormat`                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex32 HexFormat (std::int32_t value) noexcept;``                                                               |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00027.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex32                                                     | LogHex32 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int32 into a hexadecimal value.                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format. Negatives are represented in 2's complement.                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00027
      :id: VC_SWS_LOG_00027

      Verify that a 32-bit signed integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (uint64)
------------------

.. sw_req:: Log Decimal numbers (uint64) in Hexadecimal format
   :id: SWS_LOG_00028
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::uint64_t value)\ _`SWS_LOG_00028.ara::log::HexFormat`                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex64 HexFormat (std::uint64_t value) noexcept;``                                                              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00028.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex64                                                     | LogHex64 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint64 into a hexadecimal value.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format.                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00028
      :id: VC_SWS_LOG_00028

      Verify that a 64-bit unsigned integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


HexFormat (int64)
-----------------

.. sw_req:: Log Decimal numbers (int64) in Hexadecimal format
   :id: SWS_LOG_00029
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HexFormat(std::int64_t value)\ _`SWS_LOG_00029.ara::log::HexFormat`                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogHex64 HexFormat (std::int64_t value) noexcept;``                                                               |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00029.ara::log::HexFormat.value` | Decimal number to be converted into hexadecimal number system. |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Return value:**     | LogHex64                                                     | LogHex64 type that has a built-in stream handler.              |
   +-----------------------+--------------------------------------------------------------+----------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int64 into a hexadecimal value.                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in hexadecimal format. Negatives are represented in 2's complement.                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00029
      :id: VC_SWS_LOG_00029

      Verify that a 64-bit signed integer decimal value can be logged using the ``HexFormat`` API and is represented
      in hexadecimal format in the output log message.


BinFormat (uint8)
-----------------

.. sw_req:: Log Decimal numbers (uint8) in Binary format
   :id: SWS_LOG_00030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::uint8_t value)\ _`SWS_LOG_00030.ara::log::BinFormat`                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin8 BinFormat (std::uint8_t value) noexcept;``                                                     |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00030.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin8                                                      | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint8 into a binary value.                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00030
      :id: VC_SWS_LOG_00030

      Verify that an 8-bit unsigned integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (int8)
----------------

.. sw_req:: Log Decimal numbers (int8) in Binary format
   :id: SWS_LOG_00031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::int8_t value)\ _`SWS_LOG_00031.ara::log::BinFormat`                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin8 BinFormat (std::int8_t value) noexcept;``                                                      |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00031.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin8                                                      | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int8 into a binary value.                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format. Negatives are represented in 2’s complement.                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00031
      :id: VC_SWS_LOG_00031

      Verify that an 8-bit signed integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (uint16)
------------------

.. sw_req:: Log Decimal numbers (uint16) in Binary format
   :id: SWS_LOG_00032
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::uint16_t value)\ _`SWS_LOG_00032.ara::log::BinFormat`                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin16 BinFormat (std::uint16_t value) noexcept;``                                                   |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00032.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin16                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint16 into a binary value.                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00032
      :id: VC_SWS_LOG_00032

      Verify that a 16-bit unsigned integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (int16)
-----------------

.. sw_req:: Log Decimal numbers (int16) in Binary format
   :id: SWS_LOG_00033
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::int16_t value)\ _`SWS_LOG_00033.ara::log::BinFormat`                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin16 BinFormat (std::int16_t value) noexcept;``                                                    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00033.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin16                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int16 into a binary value.                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format. Negatives are represented in 2’s complement.                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00033
      :id: VC_SWS_LOG_00033

      Verify that a 16-bit signed integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (uint32)
------------------

.. sw_req:: Log Decimal numbers (uint32) in Binary format
   :id: SWS_LOG_00034
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::uint32_t value)\ _`SWS_LOG_00034.ara::log::BinFormat`                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin32 BinFormat (std::uint32_t value) noexcept;``                                                   |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00034.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin32                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint32 into a binary value.                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00034
      :id: VC_SWS_LOG_00034

      Verify that a 32-bit unsigned integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (int32)
-----------------

.. sw_req:: Log Decimal numbers (int32) in Binary format
   :id: SWS_LOG_00035
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::int32_t value)\ _`SWS_LOG_00035.ara::log::BinFormat`                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin32 BinFormat (std::int32_t value) noexcept;``                                                    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00035.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin32                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int32 into a binary value.                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format. Negatives are represented in 2’s complement.                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00035
      :id: VC_SWS_LOG_00035

      Verify that a 32-bit signed integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (uint64)
------------------

.. sw_req:: Log Decimal numbers (uint64) in Binary format
   :id: SWS_LOG_00036
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::uint64_t value)\ _`SWS_LOG_00036.ara::log::BinFormat`                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin64 BinFormat (std::uint64_t value) noexcept;``                                                   |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00036.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin64                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a uint64 into a binary value.                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00036
      :id: VC_SWS_LOG_00036

      Verify that a 64-bit unsigned integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


BinFormat (int64)
-----------------

.. sw_req:: Log Decimal numbers (int64) in Binary format
   :id: SWS_LOG_00037
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | BinFormat(std::int64_t value)\ _`SWS_LOG_00037.ara::log::BinFormat`                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr LogBin64 BinFormat (std::int64_t value) noexcept;``                                                    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00037.ara::log::BinFormat.value` | Decimal number to be converted into a binary value. |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Return value:**     | LogBin64                                                     | LogBin8 type that has a built-in stream handler.    |
   +-----------------------+--------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Conversion of a int64 into a binary value.                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Logs decimal numbers in binary format. Negatives are represented in 2’s complement.                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00037
      :id: VC_SWS_LOG_00037

      Verify that a 64-bit signed integer decimal value can be logged using the ``BinFormat`` API and is represented
      in binary format in the output log message.


RegisterConnectionStateHandler
------------------------------

.. sw_req:: Notifier API for changes in Client Connections
   :id: SWS_LOG_00205
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGGER

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | RegisterConnectionStateHandler(std::function< void(ClientState)> callback)\ _`SWS_LOG_00205.ara::log::RegisterConnectionStateHandler`                          |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void RegisterConnectionStateHandler (std::function< void(ara::log::ClientState)> callback) noexcept;``                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | **Parameters (in):**  | callback\ _`ARCppParam_SWS_LOG_00205.ara::log::RegisterConnectionStateHandler.callback` | a callback that is invoked whenever the connection state has changed |
   +-----------------------+-----------------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                                                    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Register a callback to be invoked whenever the connection state changes.                                                                                       |
   |                       |                                                                                                                                                                |
   |                       | Only a single function can be installed this way; if a callback was already registered before, only the newly registered one is used henceforth.               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00205
      :id: VC_SWS_LOG_00205

      Verify with a Binary-Test that:

      - A callback function is successfully registered via invocation of the ``RegisterConnectionStateHandler``
        API, which is invoked when the Client application state changes
      - If there is an existing callback registered - then the newly registered function is used


Wrapper object creator
----------------------

.. sw_req:: Creation of a custom wrapper object with given arguments to be logged
   :id: SWS_LOG_00201
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGER

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Arg(T &&arg, const char \*name=nullptr, const char \*unit=nullptr, Format format=Dflt())\ _`SWS_LOG_00201.ara::log::Arg`                                                                                                                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                                                                                                                                                                                                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``template <typename T>``                                                                                                                                                                                                                                                                                                                                                             |
   |                       |                                                                                                                                                                                                                                                                                                                                                                                       |
   |                       | ``ara::log::Argument<T> Arg (T &&arg, const char *name=nullptr, const char *unit=nullptr, ara::log::Format format=Dflt()) noexcept;``                                                                                                                                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | arg\ _`ARCppParam_SWS_LOG_00201.ara::log::Arg.arg`                                                                                                                                                                                             | an argument payload object                                                                                                           |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   |                       | name\ _`ARCppParam_SWS_LOG_00201.ara::log::Arg.name`                                                                                                                                                                                           | an optional "name" attribute for arg                                                                                                 |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   |                       | unit\ _`ARCppParam_SWS_LOG_00201.ara::log::Arg.unit`                                                                                                                                                                                           | an optional "unit" attribute for arg                                                                                                 |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   |                       | format\ _`ARCppParam_SWS_LOG_00201.ara::log::Arg.format`                                                                                                                                                                                       | an optional formatting hint for integral or floating-point arguments; the default is to use the implementation's standard formatting |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | Argument< T >                                                                                                                                                                                                                                  | a wrapper object holding the supplied arguments                                                                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                                                                                                                                                                                                                                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a wrapper object for the given arguments.                                                                                                                                                                                                                                                                                                                                      |
   |                       |                                                                                                                                                                                                                                                                                                                                                                                       |
   |                       | Calling this function shall be ill-formed if any of these conditions are met: T is not an arithmetic type and not "bool" and not convertible to "ara::core::StringView" and not convertible to "ara::core::Span<const ara::core::Byte>" T is convertible to "ara::core::StringView" or convertible to "ara::core::Span<const ara::core::Byte>" or "bool", and "unit" is not "nullptr" |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00201
      :id: VC_SWS_LOG_00201

      Verify with a test that a wrapper object is created by invoking the ``Arg()`` API with user-supplied arguments.
      Additionally, validate that the Argument wrapper object is created successfully with the provided argument values.


Logger of an argument with attributes
-------------------------------------

.. sw_req:: SWS_LOG_00203
   :id: SWS_LOG_00203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const Argument< T > &arg)\ _`SWS_LOG_00203.ara::log::LogStream::operator`                 |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``template <typename T>``                                                                            |
   |                       |                                                                                                      |
   |                       | ``ara::log::LogStream& operator<< (const ara::log::Argument< T > &arg) noexcept;``                   |
   +-----------------------+------------------------------------------------------------------------+-----------------------------+
   | **Template param:**   | T\ _`ARCppTemplateParam_SWS_LOG_00203.ara::log::LogStream::operator.T` | the argument payload type   |
   +-----------------------+------------------------------------------------------------------------+-----------------------------+
   | **Parameters (in):**  | arg\ _`ARCppParam_SWS_LOG_00203.ara::log::LogStream::operator.arg`     | the argument wrapper object |
   +-----------------------+------------------------------------------------------------------------+-----------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                      |
   +-----------------------+------------------------------------------------------------------------+-----------------------------+
   | **Exception Safety:** | noexcept                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Description:**      | Log an argument with attributes.                                                                     |
   |                       |                                                                                                      |
   |                       | When output to the console, the value and all its attributes shall be shown as a single argument.    |
   +-----------------------+------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00203
      :id: VC_SWS_LOG_00203

      Verify with a Binary-Test that:

      - A wrapper object created via the ``Arg()`` API with different attribute types can be logged using a LogStream object
      - When printed to console, all value attributes of the wrapper object appear as a single argument


Logger of modeled message
-------------------------

.. sw_req:: Logging support for modeled messages
   :id: SWS_LOG_00204
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Log(const MsgId &id, const Params &... args)\ _`SWS_LOG_00204.ara::log::Logger::Log`                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``template <typename MsgId, typename... Params>``                                                                                      |
   |                       |                                                                                                                                        |
   |                       | ``void Log (const MsgId &id, const Params &... args) noexcept;``                                                                       |
   +-----------------------+------------------------------------------------------------------------+---------------------------------------------------------------+
   | **Template param:**   | MsgId\ _`ARCppTemplateParam_SWS_LOG_00204.ara::log::Logger::Log.MsgId` | the type of the id parameter                                  |
   +                       +------------------------------------------------------------------------+---------------------------------------------------------------+
   |                       | Args\ _`ARCppTemplateParam_SWS_LOG_00204.ara::log::Logger::Log.Args`   | the types of the args parameters                              |
   +-----------------------+------------------------------------------------------------------------+---------------------------------------------------------------+
   | **Parameters (in):**  | id\ _`ARCppParam_SWS_LOG_00204.ara::log::Logger::Log.id`               | an implementation-defined type identifying the message object |
   +                       +------------------------------------------------------------------------+---------------------------------------------------------------+
   |                       | args\ _`ARCppParam_SWS_LOG_00204.ara::log::Logger::Log.args`           | the arguments to add to the message                           |
   +-----------------------+------------------------------------------------------------------------+---------------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                            |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Log a modeled message.                                                                                                                 |
   |                       |                                                                                                                                        |
   |                       | If this function is called with an argument list that does not match the modeled message, the program is ill-formed.                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00204
      :id: VC_SWS_LOG_00204

      Check modeled message is logged.


Class definitions
=================


Class LogStream
---------------

The class `ara::log::LogStream`_ represents a `Log message`_, allowing stream operators to be used for appending data.

.. sw_req:: Existence of the LogStream class
   :id: SWS_LOG_00173
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +------------------+--------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                |
   +------------------+--------------------------------------------------------------------------------------+
   | **Symbol:**      | LogStream\ _`ara::log::LogStream`                                                    |
   +------------------+--------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::log                                                                   |
   +------------------+--------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class LogStream final {...};``                                                     |
   +------------------+--------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/log/log_stream.h"                                                      |
   +------------------+--------------------------------------------------------------------------------------+
   | **Description:** | Class LogStream Initiates it with the given log level directly on the back-end.      |
   +------------------+--------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00173
      :id: VC_SWS_LOG_00173

      Verify the existence of the LogStream class via instantiation and its finality property via a type-trait check.

**Note:**

Normally `Application process`_\ es would not use this class directly. Instead one of the log methods provided in the main `Logging API`_ shall be used. Those methods automatically setup a temporary object of this class with the given log severity level. The only reason to use this class directly is, if the user wants to hold a `ara::log::LogStream`_ object longer than the default one-statement scope. This is useful in order to create log messages that are distributed over multiple code lines. See the `SWS_LOG_00039.ara::log::LogStream::Flush`_ method for further information. Once this temporary object gets out of scope, its destructor takes care that the message buffer is ready to be processed by the Logging framework.


Extending the Logging API to understand custom types
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The `ara::log::LogStream`_ class supports natively the formats stated in chapter `Function definitions`_, it can be easily extended for other derived types by providing a stream operator that makes use of already supported types.



Example:


.. code-block::

   struct MyCustomType {
     int8_t foo;
     ara::core::String bar;
   };

   LogStream& operator<<(LogStream& out, const MyCustomType& value) {
     return (out << value.foo << value.bar);
   }

   // Producing the output "42 the answer is."
   Logger& ctx0 = CreateLogger("CTX0", "Context Description CTX0");
   ctx0.LogDebug () << MyCustomType{42, " the answer is."};


LogStream::Flush
^^^^^^^^^^^^^^^^

.. sw_req:: Flushing the LogStream message buffer
   :id: SWS_LOG_00039
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------+
   | **Kind:**             | function                                                                |
   +-----------------------+-------------------------------------------------------------------------+
   | **Symbol:**           | Flush()\ _`SWS_LOG_00039.ara::log::LogStream::Flush`                    |
   +-----------------------+-------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                               |
   +-----------------------+-------------------------------------------------------------------------+
   | **Syntax:**           | ``void Flush () noexcept;``                                             |
   +-----------------------+-------------------------------------------------------------------------+
   | **Return value:**     | None                                                                    |
   +-----------------------+-------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                |
   +-----------------------+-------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                               |
   +-----------------------+-------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                         |
   +-----------------------+-------------------------------------------------------------------------+
   | **Description:**      | Sends out the current log buffer and initiates a new message stream.    |
   +-----------------------+-------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00039
      :id: VC_SWS_LOG_00039

      Verify with a dedicated Binary-Test that invocation of the ``Flush()`` API on a LogStream object:
      
      - Dispatches its current buffer content as a log message
      - Creates a new stream buffer to accommodate new messages

**Note:**

Calling `SWS_LOG_00039.ara::log::LogStream::Flush`_ is only necessary if the `ara::log::LogStream`_ object is going to be re-used within the same scope. Otherwise, if the object goes out of scope (e.g. end of function block) then the flushing operation will be done internally by the destructor. It is important to note that the `SWS_LOG_00039.ara::log::LogStream::Flush`_ command does not empty the buffer, but it forwards the buffer's current contents to the `Logging framework`_.


Built-in operators for natively supported types
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: The overloaded stream operator shall support logging a boolean value
   :id: SWS_LOG_00040
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(bool value)\ _`SWS_LOG_00040.ara::log::LogStream::operator`                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (bool value) noexcept;``                                                                    |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00040.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Appends given value to the internal message buffer.                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00040
      :id: VC_SWS_LOG_00040

      Verify that it is possible to log a message payload of type boolean using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a uint8_t value
   :id: SWS_LOG_00041
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::uint8_t value)\ _`SWS_LOG_00041.ara::log::LogStream::operator`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::uint8_t value) noexcept;``                                                            |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00041.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int 8 bit parameter into message.                                                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00041
      :id: VC_SWS_LOG_00041

      Verify that it is possible to log a message payload of type 8-bit unsigned integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a uint16_t value
   :id: SWS_LOG_00042
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::uint16_t value)\ _`SWS_LOG_00042.ara::log::LogStream::operator`                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::uint16_t value) noexcept;``                                                           |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00042.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int 16 bit parameter into message.                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00042
      :id: VC_SWS_LOG_00042

      Verify that it is possible to log a message payload of type 16-bit unsigned integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a uint32_t value
   :id: SWS_LOG_00043
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::uint32_t value)\ _`SWS_LOG_00043.ara::log::LogStream::operator`                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::uint32_t value) noexcept;``                                                           |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00043.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int 32 bit parameter into message.                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00043
      :id: VC_SWS_LOG_00043

      Verify that it is possible to log a message payload of type 32-bit unsigned integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a uint64_t value
   :id: SWS_LOG_00044
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::uint64_t value)\ _`SWS_LOG_00044.ara::log::LogStream::operator`                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::uint64_t value) noexcept;``                                                           |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00044.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int 64 bit parameter into message.                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00044
      :id: VC_SWS_LOG_00044

      Verify that it is possible to log a message payload of type 64-bit unsigned integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a int8_t value
   :id: SWS_LOG_00045
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::int8_t value)\ _`SWS_LOG_00045.ara::log::LogStream::operator`                                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::int8_t value) noexcept;``                                                             |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00045.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes signed int 8 bit parameter into message.                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00045
      :id: VC_SWS_LOG_00045

      Verify that it is possible to log a message payload of type 8-bit signed integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a int16_t value
   :id: SWS_LOG_00046
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::int16_t value)\ _`SWS_LOG_00046.ara::log::LogStream::operator`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::int16_t value) noexcept;``                                                            |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00046.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes signed int 16 bit parameter into message.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00046
      :id: VC_SWS_LOG_00046

      Verify that it is possible to log a message payload of type 16-bit signed integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a int32_t value
   :id: SWS_LOG_00047
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::int32_t value)\ _`SWS_LOG_00047.ara::log::LogStream::operator`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::int32_t value) noexcept;``                                                            |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00047.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes signed int 32 bit parameter into message.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00047
      :id: VC_SWS_LOG_00047

      Verify that it is possible to log a message payload of type 32-bit signed integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a int64_t value
   :id: SWS_LOG_00048
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(std::int64_t value)\ _`SWS_LOG_00048.ara::log::LogStream::operator`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (std::int64_t value) noexcept;``                                                            |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00048.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes signed int 64 bit parameter into message.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00048
      :id: VC_SWS_LOG_00048

      Verify that it is possible to log a message payload of type 64-bit signed integer using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a floating-point value
   :id: SWS_LOG_00049
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(float value)\ _`SWS_LOG_00049.ara::log::LogStream::operator`                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (float value) noexcept;``                                                                   |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00049.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes float 32 bit parameter into message.                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00049
      :id: VC_SWS_LOG_00049

      Verify that it is possible to log a message payload of floating-point type using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type double
   :id: SWS_LOG_00050
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(double value)\ _`SWS_LOG_00050.ara::log::LogStream::operator`                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (double value) noexcept;``                                                                  |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00050.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes float 64 bit parameter into message.                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00050
      :id: VC_SWS_LOG_00050

      Verify that it is possible to log a message payload of type ``double`` using the Stream operator overload of a LogStream object.


Built-in operators for conversion types
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: The overloaded stream operator shall support logging a value of type LogHex8
   :id: SWS_LOG_00053
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogHex8 &value)\ _`SWS_LOG_00053.ara::log::LogStream::operator`                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogHex8 &value) noexcept;``                                                |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00053.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as hexadecimal 8 digits.                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00053
      :id: VC_SWS_LOG_00053

      Verify that it is possible to log a message payload of type ``LogHex8`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogHex16
   :id: SWS_LOG_00054
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogHex16 &value)\ _`SWS_LOG_00054.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogHex16 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00054.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as hexadecimal 16 digits.                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00054
      :id: VC_SWS_LOG_00054

      Verify that it is possible to log a message payload of type ``LogHex16`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogHex32
   :id: SWS_LOG_00055
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogHex32 &value)\ _`SWS_LOG_00055.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogHex32 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00055.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as hexadecimal 32 digits.                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00055
      :id: VC_SWS_LOG_00055

      Verify that it is possible to log a message payload of type ``LogHex32`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogHex64
   :id: SWS_LOG_00056
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogHex64 &value)\ _`SWS_LOG_00056.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogHex64 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00056.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as hexadecimal 64 digits.                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00056
      :id: VC_SWS_LOG_00056

      Verify that it is possible to log a message payload of type ``LogHex64`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogBin8
   :id: SWS_LOG_00057
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogBin8 &value)\ _`SWS_LOG_00057.ara::log::LogStream::operator`                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogBin8 &value) noexcept;``                                                |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00057.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as binary 8 digits.                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00057
      :id: VC_SWS_LOG_00057

      Verify that it is possible to log a message payload of type ``LogBin8`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogBin16
   :id: SWS_LOG_00058
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogBin16 &value)\ _`SWS_LOG_00058.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogBin16 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00058.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as binary 16 digits.                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00058
      :id: VC_SWS_LOG_00058

      Verify that it is possible to log a message payload of type ``LogBin16`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogBin32
   :id: SWS_LOG_00059
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogBin32 &value)\ _`SWS_LOG_00059.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogBin32 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00059.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as binary 32 digits.                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00059
      :id: VC_SWS_LOG_00059

      Verify that it is possible to log a message payload of type ``LogBin32`` using the Stream operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a value of type LogBin64
   :id: SWS_LOG_00060
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const LogBin64 &value)\ _`SWS_LOG_00060.ara::log::LogStream::operator`                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::log::LogBin64 &value) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00060.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes unsigned int parameter into message, formatted as binary 64 digits.                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00060
      :id: VC_SWS_LOG_00060

      Verify that it is possible to log a message payload of type ``LogBin64`` using the Stream operator overload of a LogStream object.


Built-in operators for extra types
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: The overloaded stream operator shall support logging a StringView value
   :id: SWS_LOG_00062
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const ara::core::StringView value)\ _`SWS_LOG_00062.ara::log::LogStream::operator`                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const ara::core::StringView value) noexcept;``                                             |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00062.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes ara::core::StringView into message.                                                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00062
      :id: VC_SWS_LOG_00062

      Verify that it is possible to log a message payload of type ``ara::core::StringView`` using the Stream operator
      overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a null-terminated UTF8 string
   :id: SWS_LOG_00051
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(const char \*const value)\ _`SWS_LOG_00051.ara::log::LogStream::operator`                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (const char *const value) noexcept;``                                                       |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Parameters (in):**  | value\ _`ARCppParam_SWS_LOG_00051.ara::log::LogStream::operator.value` | Value to be appended to the internal message buffer. |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Return value:**     | LogStream &                                                            | \*this                                               |
   +-----------------------+------------------------------------------------------------------------+------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes null terminated UTF8 string into message.                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00051
      :id: VC_SWS_LOG_00051

      Verify that it is possible to log a null-terminated UTF8 string as message payload using the Stream operator
      overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a LogLevel enumeration value
   :id: SWS_LOG_00063
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(LogStream &out, LogLevel value)\ _`SWS_LOG_00063.ara::log::operator`                                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (ara::log::LogStream &out, ara::log::LogLevel value) noexcept;``                                           |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Parameters (in):**  | out\ _`ARCppParam_SWS_LOG_00063.ara::log::operator.out`     | LogStream Object which is used to append the logged LogLevel (value) to        |
   +                       +-------------------------------------------------------------+--------------------------------------------------------------------------------+
   |                       | value\ _`ARCppParam_SWS_LOG_00063.ara::log::operator.value` | LogLevel enum parameter as text to be appended to the internal message buffer. |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Return value:**     | LogStream &                                                 | \*this                                                                         |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                                    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Appends LogLevel enum parameter as text into message.                                                                                        |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00063
      :id: VC_SWS_LOG_00063

      Verify that it is possible to append a message payload of type ``ara::log::LogLevel`` using the Stream operator
      overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging an ara::core::ErrorCode value
   :id: SWS_LOG_00124
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(LogStream &out, const core::ErrorCode &ec)\ _`SWS_LOG_00124.ara::log::operator`                                                                                                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (ara::log::LogStream &out, const core::ErrorCode &ec) noexcept;``                                                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------+
   | **Parameters (in):**  | out\ _`ARCppParam_SWS_LOG_00124.ara::log::operator.out`                                                                                                                    | the LogStream object into which to add the value |
   +                       +----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------+
   |                       | ec\ _`ARCppParam_SWS_LOG_00124.ara::log::operator.ec`                                                                                                                      | the ErrorCode instance to log                    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------+
   | **Return value:**     | LogStream &                                                                                                                                                                | out                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                                                                                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Write a core::ErrorCode instance into the message.                                                                                                                                                                            |
   |                       |                                                                                                                                                                                                                               |
   |                       | When output to the console, the ErrorCode shall be shown in an implementation-defined way as a String holding the result of ErrorCode:Domain().Name() (i.e. the ErrorDomain's Shortname), and the integral error code number. |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00124
      :id: VC_SWS_LOG_00124

      Verify that:

      - It is possible to append a message payload of type ``ara::core::ErrorCode`` using the Stream operator overload of a LogStream object
      - The ``ErrorDomain`` name and integer value associated with the ``ErrorCode`` are printed out as a string


.. sw_req:: The overloaded stream operator shall support logging a time value of type std::chrono::duration
   :id: SWS_LOG_00125
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(LogStream &out, const std::chrono::duration< Rep, Period > &value)\ _`SWS_LOG_00125.ara::log::operator`                                                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                                                                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``template <typename Rep, typename Period>``                                                                                                                                                                                               |
   |                       |                                                                                                                                                                                                                                            |
   |                       | ``ara::log::LogStream& operator<< (ara::log::LogStream &out, const std::chrono::duration< Rep, Period > &value) noexcept;``                                                                                                                |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Template param:**   | Rep\ _`ARCppTemplateParam_SWS_LOG_00125.ara::log::operator.Rep`                                                                                                  | arithmetic type representing the number of ticks in this duration       |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   |                       | Period\ _`ARCppTemplateParam_SWS_LOG_00125.ara::log::operator.Period`                                                                                            | a std::ratio type representing the tick period of the clock, in seconds |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Parameters (in):**  | out\ _`ARCppParam_SWS_LOG_00125.ara::log::operator.out`                                                                                                          | the LogStream object into which to add the value                        |
   +                       +------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   |                       | value\ _`ARCppParam_SWS_LOG_00125.ara::log::operator.value`                                                                                                      | the duration instance to log                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Return value:**     | LogStream &                                                                                                                                                      | out                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                                                                                                                                            |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Write a std::chrono::duration instance into the message.                                                                                                                                                                                   |
   |                       |                                                                                                                                                                                                                                            |
   |                       | When output to the console, the duration shall be shown as a decimal integer value, together with the duration's unit in SI notation, for at least all units in [std::nano, std::micro, std::milli, std::centi, std::deci, std::ratio<1>]. |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00125
      :id: VC_SWS_LOG_00125

      Verify that:

      - It is possible to log a message payload of type ``std::chrono::duration`` using the Stream operator overload of a LogStream object
      - The value is printed as a decimal together with the duration's unit in SI notation


.. sw_req:: The overloaded stream operator shall support logging an ara::core::InstanceSpecifier value
   :id: SWS_LOG_00126
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(LogStream &out, const ara::core::InstanceSpecifier &value)\ _`SWS_LOG_00126.ara::log::operator`           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (ara::log::LogStream &out, const ara::core::InstanceSpecifier &value) noexcept;``  |
   +-----------------------+-------------------------------------------------------------------+--------------------------------------------------+
   | **Parameters (in):**  | out\ _`ARCppParam_SWS_LOG_00126.ara::log::operator.out`           | the LogStream object into which to add the value |
   +                       +-------------------------------------------------------------------+--------------------------------------------------+
   |                       | value\ _`ARCppParam_SWS_LOG_00126.ara::log::operator.value`       | the InstanceSpecifier to log                     |
   +-----------------------+-------------------------------------------------------------------+--------------------------------------------------+
   | **Return value:**     | LogStream &                                                       | out                                              |
   +-----------------------+-------------------------------------------------------------------+--------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                      |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Write a core::InstanceSpecifier into the message.                                                                    |
   |                       |                                                                                                                      |
   |                       | The InstanceSpecifier shall be shown as the result of calling InstanceSpecifier::ToString.                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00126
      :id: VC_SWS_LOG_00126

      Verify that it is possible to log a message payload of type ``ara::core::InstanceSpecifier`` using the Stream
      operator overload of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging pointer address values
   :id: SWS_LOG_00127
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(LogStream &out, const void \*const value)\ _`SWS_LOG_00127.ara::log::operator`                      |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::log                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream & operator<< (ara::log::LogStream &out, const void *const value) noexcept;``             |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------+
   | **Parameters (in):**  | out\ _`ARCppParam_SWS_LOG_00127.ara::log::operator.out`     | the LogStream object into which to add the value |
   +                       +-------------------------------------------------------------+--------------------------------------------------+
   |                       | value\ _`ARCppParam_SWS_LOG_00127.ara::log::operator.value` | to log                                           |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------+
   | **Return value:**     | LogStream &                                                 | out                                              |
   +-----------------------+-------------------------------------------------------------+--------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes pointer address into message, formatted as hexadecimal.                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00049`_)

   .. verify:: VC_SWS_LOG_00127
      :id: VC_SWS_LOG_00127

      Verify that it is possible to log a message payload of type ``const void *const`` using the Stream operator overload
      of a LogStream object.


.. sw_req:: The overloaded stream operator shall support logging a sequence of bytes
   :id: SWS_LOG_00128
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(core::Span< const core::Byte > data)\ _`SWS_LOG_00128.ara::log::LogStream::operator`                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& operator<< (core::Span< const core::Byte > data) noexcept;``                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Parameters (in):**  | data\ _`ARCppParam_SWS_LOG_00128.ara::log::LogStream::operator.data`                                           | a Span<const Byte> covering the range to be logged |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Return value:**     | LogStream &                                                                                                    | \*this                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Write a byte sequence into message.                                                                                                                                 |
   |                       |                                                                                                                                                                     |
   |                       | This call shall copy the sequence of core::Byte objects as-is into the message.                                                                                     |
   |                       |                                                                                                                                                                     |
   |                       | When output to the console, this byte sequence shall be shown as a sequence of apostrophe-separated list of hexadecimal octet-pairs, for instance: "48'65'6c'6c'6f" |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00128
      :id: VC_SWS_LOG_00128

      Verify that:

      - It is possible to log a message payload of type ``ara::core::Span<ara::core::Byte>`` using the Stream operator
        overload of a LogStream object
      - The byte sequence in the message is shown as a sequence of apostrophe-separated list of hexadecimal octet-pairs


.. sw_req:: ara-log shall offer an API for users to output the source file location into a log message
   :id: SWS_LOG_00129
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | WithLocation(core::StringView file, int line)\ _`SWS_LOG_00129.ara::log::LogStream::WithLocation`                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream& WithLocation (core::StringView file, int line) noexcept;``                                        |
   +-----------------------+--------------------------------------------------------------------------------------------+-----------------------------+
   | **Parameters (in):**  | file\ _`ARCppParam_SWS_LOG_00129.ara::log::LogStream::WithLocation.file`                   | the source file identifier  |
   +                       +--------------------------------------------------------------------------------------------+-----------------------------+
   |                       | line\ _`ARCppParam_SWS_LOG_00129.ara::log::LogStream::WithLocation.line`                   | the source file line number |
   +-----------------------+--------------------------------------------------------------------------------------------+-----------------------------+
   | **Return value:**     | LogStream &                                                                                | \*this                      |
   +-----------------------+--------------------------------------------------------------------------------------------+-----------------------------+
   | **Exception Safety:** | noexcept                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Add source file location into the message.                                                                               |
   |                       |                                                                                                                          |
   |                       | This function has no effect if another member function that adds content to the current message has already been called. |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00129
      :id: VC_SWS_LOG_00129

      Verify that it is possible to output the source-file location into a log message using the ``WithLocation()`` API.


Class Logger
------------

The class ``Logger``  represents a logger context. The `Logging framework`_ defines contexts which can be seen as logger instances within one `Application process`_ or process scope.

The contexts have the following properties:

#. [1)] Context ID
#. [2)] Description of the Context ID
#. [3)] Default log level

A context will be automatically registered against the `Logging back-end`_ during creation phase, as well as automatically deregistered during process shutdown phase. So the end user does not care for the objects life time. To ensure such housekeeping functionality, a strong ownership of the logger instances needs to be ensured towards the `Logging framework`_. This means that the `Application process`_ are not supposed to call the Logger constructor themselves.

The user is not allowed to create a Logger object by himself. Logger context needs to be created by the provided API call ``CreateLogger()`` .


Logger::LogFatal
^^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity FATAL
   :id: SWS_LOG_00064
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | LogFatal()\ _`SWS_LOG_00064.ara::log::Logger::LogFatal`                                                                                                                                                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                                                                                                                                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogFatal () const noexcept;``                                                                                                                                                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------+
   | **Return value:**     | LogStream                                                                                                                                                                                                                   | LogStream object of Fatal severity. |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                                                                                                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates a LogStream object.                                                                                                                                                                                                                                       |
   |                       |                                                                                                                                                                                                                                                                   |
   |                       | Returned object will accept arguments via the insert stream operator "@c <<".                                                                                                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | In the normal usage scenario, the object's life time of the created LogStream is scoped within one statement (ends with ; after last passed argument). If one wants to extend the LogStream object's life time, the object might be assigned to a named variable. |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00064
      :id: VC_SWS_LOG_00064

      Verify that it is possible for users to generate log messages with loglevel/severity ``FATAL`` using the returned
      LogStream object from invocation of the ``LogFatal()`` API.


Logger::LogError
^^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity ERROR
   :id: SWS_LOG_00065
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+---------------------------------------------------------+
   | **Kind:**             | function                                                |
   +-----------------------+---------------------------------------------------------+
   | **Symbol:**           | LogError()\ _`SWS_LOG_00065.ara::log::Logger::LogError` |
   +-----------------------+---------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                  |
   +-----------------------+---------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogError () const noexcept;``     |
   +-----------------------+-------------------+-------------------------------------+
   | **Return value:**     | LogStream         | LogStream object of Error severity. |
   +-----------------------+-------------------+-------------------------------------+
   | **Exception Safety:** | noexcept                                                |
   +-----------------------+---------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                             |
   +-----------------------+---------------------------------------------------------+
   | **Description:**      | Same as Logger::LogFatal().                             |
   +-----------------------+---------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00065
      :id: VC_SWS_LOG_00065

      Verify that it is possible for users to generate log messages with loglevel/severity ``ERROR`` using the returned
      LogStream object from invocation of the ``LogError()`` API.


Logger::LogWarn
^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity WARNING
   :id: SWS_LOG_00066
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------+
   | **Kind:**             | function                                              |
   +-----------------------+-------------------------------------------------------+
   | **Symbol:**           | LogWarn()\ _`SWS_LOG_00066.ara::log::Logger::LogWarn` |
   +-----------------------+-------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                |
   +-----------------------+-------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogWarn () const noexcept;``    |
   +-----------------------+------------------+------------------------------------+
   | **Return value:**     | LogStream        | LogStream object of Warn severity. |
   +-----------------------+------------------+------------------------------------+
   | **Exception Safety:** | noexcept                                              |
   +-----------------------+-------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                           |
   +-----------------------+-------------------------------------------------------+
   | **Description:**      | Same as Logger::LogFatal().                           |
   +-----------------------+-------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00066
      :id: VC_SWS_LOG_00066

      Verify that it is possible for users to generate log messages with loglevel/severity ``WARNING`` using the returned
      LogStream object from invocation of the ``LogWarn()`` API.


Logger::LogInfo
^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity INFO
   :id: SWS_LOG_00067
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------+
   | **Kind:**             | function                                              |
   +-----------------------+-------------------------------------------------------+
   | **Symbol:**           | LogInfo()\ _`SWS_LOG_00067.ara::log::Logger::LogInfo` |
   +-----------------------+-------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                |
   +-----------------------+-------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogInfo () const noexcept;``    |
   +-----------------------+------------------+------------------------------------+
   | **Return value:**     | LogStream        | LogStream object of Info severity. |
   +-----------------------+------------------+------------------------------------+
   | **Exception Safety:** | noexcept                                              |
   +-----------------------+-------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                           |
   +-----------------------+-------------------------------------------------------+
   | **Description:**      | Same as Logger::LogFatal().                           |
   +-----------------------+-------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00067
      :id: VC_SWS_LOG_00067

      Verify that it is possible for users to generate log messages with loglevel/severity ``INFO`` using the returned
      LogStream object from invocation of the ``LogInfo()`` API.


Logger::LogDebug
^^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity DEBUG
   :id: SWS_LOG_00068
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+---------------------------------------------------------+
   | **Kind:**             | function                                                |
   +-----------------------+---------------------------------------------------------+
   | **Symbol:**           | LogDebug()\ _`SWS_LOG_00068.ara::log::Logger::LogDebug` |
   +-----------------------+---------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                  |
   +-----------------------+---------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogDebug () const noexcept;``     |
   +-----------------------+-------------------+-------------------------------------+
   | **Return value:**     | LogStream         | LogStream object of Debug severity. |
   +-----------------------+-------------------+-------------------------------------+
   | **Exception Safety:** | noexcept                                                |
   +-----------------------+---------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                             |
   +-----------------------+---------------------------------------------------------+
   | **Description:**      | Same as Logger::LogFatal().                             |
   +-----------------------+---------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00068
      :id: VC_SWS_LOG_00068

      Verify that it is possible for users to generate log messages with loglevel/severity ``DEBUG`` using the returned
      LogStream object from invocation of the ``LogDebug()`` API.


Logger::LogVerbose
^^^^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer an API for users to output log messages with severity VERBOSE
   :id: SWS_LOG_00069
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+-------------------------------------------------------------+
   | **Kind:**             | function                                                    |
   +-----------------------+-------------------------------------------------------------+
   | **Symbol:**           | LogVerbose()\ _`SWS_LOG_00069.ara::log::Logger::LogVerbose` |
   +-----------------------+-------------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                      |
   +-----------------------+-------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream LogVerbose () const noexcept;``       |
   +-----------------------+---------------------+---------------------------------------+
   | **Return value:**     | LogStream           | LogStream object of Verbose severity. |
   +-----------------------+---------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                    |
   +-----------------------+-------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                 |
   +-----------------------+-------------------------------------------------------------+
   | **Description:**      | Same as Logger::LogFatal().                                 |
   +-----------------------+-------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00069
      :id: VC_SWS_LOG_00069

      Verify that it is possible for users to generate log messages with loglevel/severity ``VERBOSE`` using the returned
      LogStream object from invocation of the ``LogVerbose()`` API.


Logger::IsEnabled
^^^^^^^^^^^^^^^^^

.. sw_req:: It shall be possible for users of ara-log to check the current configured loglevel for a Logger instance
   :id: SWS_LOG_00070
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | IsEnabled(LogLevel logLevel)\ _`SWS_LOG_00070.ara::log::Logger::IsEnabled`                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``bool IsEnabled (ara::log::LogLevel logLevel) const noexcept;``                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Parameters (in):**  | logLevel\ _`ARCppParam_SWS_LOG_00070.ara::log::Logger::IsEnabled.logLevel`         | The to be checked log level.                                        |
   +-----------------------+------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Return value:**     | bool                                                                               | True if desired log level satisfies the configured reporting level. |
   +-----------------------+------------------------------------------------------------------------------------+---------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Check current configured log reporting level.                                                                                                            |
   |                       |                                                                                                                                                          |
   |                       | Applications may want to check the actual configured reporting log level of certain loggers before doing log data preparation that is runtime intensive. |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00070
      :id: VC_SWS_LOG_00070

      Verify that the ``IsEnabled()`` API returns ``true`` if the loglevel value passed as argument is less-than-or-equal
      to the current configured loglevel for the Logger instance, else ``false``.


Logger::WithLevel
^^^^^^^^^^^^^^^^^

.. sw_req:: ara-log shall offer a generic API that can create log messages with any user-supplied loglevel
   :id: SWS_LOG_00131
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | WithLevel(LogLevel logLevel)\ _`SWS_LOG_00131.ara::log::Logger::WithLevel`                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::Logger                                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::log::LogStream WithLevel (ara::log::LogLevel logLevel) const noexcept;``                                                |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------+
   | **Parameters (in):**  | logLevel\ _`ARCppParam_SWS_LOG_00131.ara::log::Logger::WithLevel.logLevel` | the log level to use for this LogStream instance  |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------+
   | **Return value:**     | LogStream                                                                  | a new LogStream instance with the given log level |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/logger.h"                                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Log message with a programmatically determined log level can be written.                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+


   (`RS_LT_00003`_)

   .. verify:: VC_SWS_LOG_00131
      :id: VC_SWS_LOG_00131

      Verify that users can generate a log message with a defined loglevel passed as argument to the ``WithLevel()`` API
      and that the output message contains the same loglevel.


********
Appendix
********


Mentioned Manifest Elements
===========================

For the sake of completeness, this chapter contains a set of class tables representing meta-classes mentioned in the context of this document.


.. _Table__AR_MetaModel_DltApplication:

   +------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                        | **DltApplication**\ _`ARMetaClass_DltApplication`                                                                                                                                     |
   +==================================================================+=======================================================================================================================================================================================+
   | **Package**                                                      | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                                              |
   +------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                         | This meta-class represents the application from which the log and trace message originates.                                                                                           |
   +------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                         | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                           |
   +------------------------------------------------------------------+-------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                    | **Type**                                  | **Mult.** | **Kind** | **Note**                                                                                                           |
   +------------------------------------------------------------------+-------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | applicationDescription\ _`DltApplication.applicationDescription` | String                                    | 0..1      | attr     | This attribute can be used to describe the applicationId that is used in the log and trace message in more detail. |
   +------------------------------------------------------------------+-------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | applicationId\ _`DltApplication.applicationId`                   | String                                    | 0..1      | attr     | This attribute identifies the SW-C/BSW module in the log and trace message.                                        |
   +------------------------------------------------------------------+-------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | context\ _`DltApplication.context`                               | :ref:`DltContext<ARMetaClass_DltContext>` | \*        | ref      | Definition of ContextIds for the Application.                                                                      |
   |                                                                  |                                           |           |          |                                                                                                                    |
   |                                                                  |                                           |           |          | **Stereotypes:** atpSplitable; atpVariation                                                                        |
   |                                                                  |                                           |           |          |                                                                                                                    |
   |                                                                  |                                           |           |          | \ **Tags:**                                                                                                        |
   |                                                                  |                                           |           |          |                                                                                                                    |
   |                                                                  |                                           |           |          | atp.Splitkey=context.dltContext, context.variationPoint.shortLabel                                                 |
   |                                                                  |                                           |           |          |                                                                                                                    |
   |                                                                  |                                           |           |          | vh.latestBindingTime=systemDesignTime                                                                              |
   +------------------------------------------------------------------+-------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltArgument:

   +-------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **DltArgument**\ _`ARMetaClass_DltArgument`                                                                                                                                                                               |
   +=============================================================+===========================================================================================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                                                                                  |
   +-------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This element defines an Argument in a DltMessage.                                                                                                                                                                         |
   +-------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                               | **Type**                                          | **Mult.** | **Kind** | **Note**                                                                                                                                       |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | dltArgumentEntry\ _`DltArgument.dltArgumentEntry`           | :ref:`DltArgument<ARMetaClass_DltArgument>`       | \*        | aggr     | This aggregation is used to describe subElements of a DltArgument that defines a Structure.                                                    |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | length\ _`DltArgument.length`                               | PositiveInteger                                   | 0..1      | attr     | Describes the DltArgument length in case of Arrays and Strings in number of BaseTypes.                                                         |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | networkRepresentation\ _`DltArgument.networkRepresentation` | :ref:`SwDataDefProps<ARMetaClass_SwDataDefProps>` | 0..1      | aggr     | Definition of the networkRepresentation of the DltArgument.                                                                                    |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | optional\ _`DltArgument.optional`                           | Boolean                                           | 0..1      | attr     | This attribute defines whether the argument is optional or not. If set to True, the argument can be omitted from the payload of a DLT message. |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | predefinedText\ _`DltArgument.predefinedText`               | Boolean                                           | 0..1      | attr     | This attribute defines whether the DltArgument is a predefinedText (Static Data).                                                              |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+
   | variableLength\ _`DltArgument.variableLength`               | Boolean                                           | 0..1      | attr     | This attribute defines whether the length of the DltArgument is variable (determined at runtime) or not.                                       |
   +-------------------------------------------------------------+---------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltContext:

   +------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                            | **DltContext**\ _`ARMetaClass_DltContext`                                                                                                                                          |
   +======================================================+====================================================================================================================================================================================+
   | **Package**                                          | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                                           |
   +------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                             | This meta-class represents the Context that groups Log and Trace Messages that are generated by an application.                                                                    |
   |                                                      |                                                                                                                                                                                    |
   |                                                      | **Tags:**\ atp.recommendedPackage=DltContexts                                                                                                                                      |
   +------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                             | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`     |
   +------------------------------------------------------+-------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                        | **Type**                                  | **Mult.** | **Kind** | **Note**                                                                                                        |
   +------------------------------------------------------+-------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | contextDescription\ _`DltContext.contextDescription` | String                                    | 0..1      | attr     | This attribute can be used to describe the contextId that is used in the log and trace message in more detail.  |
   +------------------------------------------------------+-------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | contextId\ _`DltContext.contextId`                   | String                                    | 0..1      | attr     | This attribute is used to group log and trace messages produced by an application to distinguish functionality. |
   +------------------------------------------------------+-------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+
   | dltMessage\ _`DltContext.dltMessage`                 | :ref:`DltMessage<ARMetaClass_DltMessage>` | \*        | ref      | Group of Log and Trace Messages assigned to the DltContext                                                      |
   |                                                      |                                           |           |          |                                                                                                                 |
   |                                                      |                                           |           |          | **Stereotypes:** atpSplitable; atpVariation                                                                     |
   |                                                      |                                           |           |          |                                                                                                                 |
   |                                                      |                                           |           |          | \ **Tags:**                                                                                                     |
   |                                                      |                                           |           |          |                                                                                                                 |
   |                                                      |                                           |           |          | atp.Splitkey=dltMessage.dltMessage, dltMessage.variationPoint.shortLabel                                        |
   |                                                      |                                           |           |          |                                                                                                                 |
   |                                                      |                                           |           |          | vh.latestBindingTime=systemDesignTime                                                                           |
   +------------------------------------------------------+-------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltEcu:

   +------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                          | **DltEcu**\ _`ARMetaClass_DltEcu`                                                                                                                                              |
   +====================================+================================================================================================================================================================================+
   | **Package**                        | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                                       |
   +------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                           | This element represents an Ecu or Machine that produces logging and tracing information.                                                                                       |
   |                                    |                                                                                                                                                                                |
   |                                    | **Tags:**\ atp.recommendedPackage=DltEcus                                                                                                                                      |
   +------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                           | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>` |
   +------------------------------------+---------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | **Attribute**                      | **Type**                                                                  | **Mult.** | **Kind** | **Note**                                                                    |
   +------------------------------------+---------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | application\ _`DltEcu.application` | :ref:`DltApplication<ARMetaClass_DltApplication>`                         | \*        | aggr     | Application on DltEcu that provides log or trace data.                      |
   |                                    |                                                                           |           |          |                                                                             |
   |                                    |                                                                           |           |          | **Stereotypes:** atpSplitable; atpVariation                                 |
   |                                    |                                                                           |           |          |                                                                             |
   |                                    |                                                                           |           |          | \ **Tags:**                                                                 |
   |                                    |                                                                           |           |          |                                                                             |
   |                                    |                                                                           |           |          | atp.Splitkey=application.shortName, application.variationPoint.shortLabel   |
   |                                    |                                                                           |           |          |                                                                             |
   |                                    |                                                                           |           |          | vh.latestBindingTime=systemDesignTime                                       |
   +------------------------------------+---------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | ecuId\ _`DltEcu.ecuId`             | String                                                                    | 0..1      | attr     | This attribute defines the name of the ECU for use within the Dlt protocol. |
   +------------------------------------+---------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltLogSink:

   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **DltLogSink**\ _`ARMetaClass_DltLogSink`                                                                                                                                                                                                                                    |
   +============================================================+==============================================================================================================================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                                |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | The meta-class defines the output sink for DltLogMessages                                                                                                                                                                                                                    |
   |                                                            |                                                                                                                                                                                                                                                                              |
   |                                                            | **Tags:**                                                                                                                                                                                                                                                                    |
   |                                                            |                                                                                                                                                                                                                                                                              |
   |                                                            | atp.Status=draft                                                                                                                                                                                                                                                             |
   |                                                            |                                                                                                                                                                                                                                                                              |
   |                                                            | atp.recommendedPackage=DltLogSinks                                                                                                                                                                                                                                           |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   |                                                            |                                                                                                                                                                                                                                                                              |
   |                                                            | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement                                                                     |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                                                                    | **Mult.** | **Kind** | **Note**                                                                                                                                |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | bufferOutput\ _`DltLogSink.bufferOutput`                   | Boolean                                                                                                     | 0..1      | attr     | This attribute defines whether a buffer is used in case that the output sink is the console.                                            |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | defaultLogThreshold\ _`DltLogSink.defaultLogThreshold`     | LogTraceDefaultLogLevelEnum                                                                                 | 0..1      | attr     | This attribute allows to set a log level Threshold for Log Level filtering.                                                             |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | defaultTraceState\ _`DltLogSink.defaultTraceState`         | Boolean                                                                                                     | 0..1      | attr     | This attributes defines the default trace status.                                                                                       |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | endpointConfiguration\ _`DltLogSink.endpointConfiguration` | :ref:`PlatformModuleEthernetEndpointConfiguration<ARMetaClass_PlatformModuleEthernetEndpointConfiguration>` | 0..1      | ref      | Network configuration (Protocol, Port, IP Address) for transmission of dlt messages on a specific VLAN.                                 |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | logChannelId\ _`DltLogSink.logChannelId`                   | String                                                                                                      | 0..1      | attr     | This attribute identifies the LogChannel for usage within the Log And Trace protocol.                                                   |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | nonVerboseMode\ _`DltLogSink.nonVerboseMode`               | Boolean                                                                                                     | 0..1      | attr     | This attribute defines whether this DltLogSink supports non-Verbose Dlt messages. If disabled only verbose mode messages shall be used. |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | path\ _`DltLogSink.path`                                   | UriString                                                                                                   | 0..1      | attr     | This attribute defines the path to the file that is used as output sink.                                                                |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | queueSize\ _`DltLogSink.queueSize`                         | PositiveInteger                                                                                             | 0..1      | attr     | Length of the queue (in which messages can be stored before processing) in the unit "Log message".                                      |
   |                                                            |                                                                                                             |           |          |                                                                                                                                         |
   |                                                            |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltLogSinkToPortPrototypeMapping:

   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                          | **DltLogSinkToPortPrototypeMapping**\ _`ARMetaClass_DltLogSinkToPortPrototypeMapping`                                                                                                                    |
   +====================================================================+==========================================================================================================================================================================================================+
   | **Package**                                                        | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                            |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                           | This meta-class maps a PortPrototype to an output sink of a log and trace message.                                                                                                                       |
   |                                                                    |                                                                                                                                                                                                          |
   |                                                                    | **Tags:**                                                                                                                                                                                                |
   |                                                                    |                                                                                                                                                                                                          |
   |                                                                    | atp.Status=draft                                                                                                                                                                                         |
   |                                                                    |                                                                                                                                                                                                          |
   |                                                                    | atp.recommendedPackage=DltLogSinkToPortPrototypeMappings                                                                                                                                                 |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                           | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                           |
   |                                                                    |                                                                                                                                                                                                          |
   |                                                                    | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                      | **Type**                                                           | **Mult.** | **Kind** | **Note**                                                                                                     |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | dltContext\ _`DltLogSinkToPortPrototypeMapping.dltContext`         | :ref:`DltContext<ARMetaClass_DltContext>`                          | 0..1      | ref      | Assignement of the DltContext that groups log and trace messages that will be transmitted to the DltLogSink. |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | dltLogSink\ _`DltLogSinkToPortPrototypeMapping.dltLogSink`         | :ref:`DltLogSink<ARMetaClass_DltLogSink>`                          | \*        | ref      | Reference to the output sink to which the log or trace message will be transmitted,                          |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | dltSessionId\ _`DltLogSinkToPortPrototypeMapping.dltSessionId`     | PositiveInteger                                                    | 0..1      | attr     | This attribute allows distinguishing log/trace messages from different instances of the same SW-C.           |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | pPortPrototype\ _`DltLogSinkToPortPrototypeMapping.pPortPrototype` | PPortPrototype                                                     | 0..1      | iref     | Reference to PPortPrototype that is mapped to the DltLogSink.                                                |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | \ **InstanceRef implemented by:**\ PPortPrototypeInExecutableInstanceRef                                     |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | process\ _`DltLogSinkToPortPrototypeMapping.process`               | :ref:`Process<ARMetaClass_Process>`                                | 0..1      | ref      | This reference represents the process required as context for the mapping.                                   |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | rPortPrototype\ _`DltLogSinkToPortPrototypeMapping.rPortPrototype` | RPortPrototype                                                     | 0..1      | iref     | Reference to RPortPrototype that is mapped to a DltLogSink                                                   |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   |                                                                    |                                                                    |           |          |                                                                                                              |
   |                                                                    |                                                                    |           |          | \ **InstanceRef implemented by:**\ RPortPrototypeInExecutableInstanceRef                                     |
   +--------------------------------------------------------------------+--------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_DltMessage:

   +----------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                          | **DltMessage**\ _`ARMetaClass_DltMessage`                                                                                                                           |
   +====================================================+=====================================================================================================================================================================+
   | **Package**                                        | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                            |
   +----------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                           | This element defines a DltMessage.                                                                                                                                  |
   +----------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                           | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                         |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | **Attribute**                                      | **Type**                                    | **Mult.** | **Kind** | **Note**                                                                                       |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | dltArgument\ _`DltMessage.dltArgument` (ordered)   | :ref:`DltArgument<ARMetaClass_DltArgument>` | \*        | aggr     | Ordered collection of DltArguments in the DltMessage.                                          |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | messageId\ _`DltMessage.messageId`                 | PositiveInteger                             | 0..1      | attr     | This attribute defines the unique Id for the DltMessage.                                       |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | messageLineNumber\ _`DltMessage.messageLineNumber` | PositiveInteger                             | 0..1      | attr     | This attribute describes the position in the source file in which this log message was called. |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | messageSourceFile\ _`DltMessage.messageSourceFile` | String                                      | 0..1      | attr     | This attribute describes the source file in which this log message was called.                 |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | messageTypeInfo\ _`DltMessage.messageTypeInfo`     | String                                      | 0..1      | attr     | This attribute describes the message Type                                                      |
   +----------------------------------------------------+---------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Executable:

   +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                        | **Executable**\ _`ARMetaClass_Executable`                                                                                                                                                                                                                                                       |
   +==================================================================+=================================================================================================================================================================================================================================================================================================+
   | **Package**                                                      | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::ApplicationStructure                                                                                                                                                                                                                 |
   +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                         | This meta-class represents an executable program.                                                                                                                                                                                                                                               |
   |                                                                  |                                                                                                                                                                                                                                                                                                 |
   |                                                                  | **Tags:**                                                                                                                                                                                                                                                                                       |
   |                                                                  |                                                                                                                                                                                                                                                                                                 |
   |                                                                  | atp.Status=draft                                                                                                                                                                                                                                                                                |
   |                                                                  |                                                                                                                                                                                                                                                                                                 |
   |                                                                  | atp.recommendedPackage=Executables                                                                                                                                                                                                                                                              |
   +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                         | ARElement, ARObject, AtpClassifier, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                   |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                    | **Type**                            | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                           |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | buildType\ _`Executable.buildType`                               | BuildTypeEnum                       | 0..1      | attr     | This attribute describes the buildType of a module and/or platform implementation.                                                                                                                                                 |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | loggingBehavior\ _`Executable.loggingBehavior`                   | LoggingBehaviorEnum                 | 0..1      | attr     | This attribute indicates the intended logging behavior of the enclosing Executable.                                                                                                                                                |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | minimumTimerGranularity\ _`Executable.minimumTimerGranularity`   | TimeValue                           | 0..1      | attr     | This attribute describes the minimum timer resolution (TimeValue of one tick) that is required by the Executable.                                                                                                                  |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | reportingBehavior\ _`Executable.reportingBehavior`               | ExecutionStateReportingBehaviorEnum | 0..1      | attr     | this attribute controls the execution state reporting behavior of the enclosing Executable.                                                                                                                                        |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | rootSwComponentPrototype\ _`Executable.rootSwComponentPrototype` | RootSwComponentPrototype            | 0..1      | aggr     | This represents the root SwCompositionPrototype of the Executable. This aggregation is required (in contrast to a direct reference of a SwComponentType) in order to support the definition of instanceRefs in Executable context. |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | version\ _`Executable.version`                                   | StrongRevisionLabelString           | 0..1      | attr     | Version of the executable.                                                                                                                                                                                                         |
   |                                                                  |                                     |           |          |                                                                                                                                                                                                                                    |
   |                                                                  |                                     |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +------------------------------------------------------------------+-------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Identifiable:

   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                  | **Identifiable**\ _`ARMetaClass_Identifiable` (abstract)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +============================================+==========================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                | M2::AUTOSARTemplates::GenericStructure::GeneralTemplateClasses::Identifiable                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                   | Instances of this class can be referred to by their identifier (within the namespace borders). In addition to this, Identifiables are objects which contribute significantly to the overall structure of an AUTOSAR description. In particular, Identifiables might contain Identifiables.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                   | ARObject, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                             | ARPackage, AbstractDoIpLogicAddressProps, AbstractEvent, AbstractImplementationDataTypeElement, AbstractSecurityEventFilter, AbstractSecurityIdsmInstanceFilter, AbstractServiceInstance, AdaptiveModuleInstantiation, ApplicationEndpoint, ApplicationError, ArtifactChecksum, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpFeature, AutosarOperationArgumentInstance, AutosarVariableInstance, BlockState, BuildActionEntity, BuildActionEnvironment, Chapter, ClassContentConditional, ClientIdDefinition, ClientServerOperation, Code, CollectableElement, ComManagementMapping, CommConnectorPort, CommunicationConnector, CommunicationController, Compiler, ConsistencyNeeds, ConsumedEventGroup, CouplingPort, CouplingPortStructuralElement, CryptoKeySlot, CryptoServiceMapping, DataPrototypeGroup, DataTransformation, DependencyOnArtifact, DiagEventDebounceAlgorithm, DiagnosticConnectedIndicator, DiagnosticDataElement, DiagnosticDebounceAlgorithmProps, DiagnosticFunctionInhibitSource, DiagnosticRoutineSubfunction, :ref:`DltApplication<ARMetaClass_DltApplication>`, :ref:`DltArgument<ARMetaClass_DltArgument>`, :ref:`DltMessage<ARMetaClass_DltMessage>`, DoIpInterface, DoIpLogicAddress, DoIpRoutingActivation, EndToEndProtection, EthernetWakeupSleepOnDatalineConfig, EventHandler, ExclusiveArea, ExecutableEntity, ExecutionTime, FMAttributeDef, FMFeatureMapAssertion, FMFeatureMapCondition, FMFeatureMapElement, FMFeatureRelation, FMFeatureRestriction, FMFeatureSelection, FlexrayArTpNode, FlexrayTpPduPool, FrameTriggering, GeneralParameter, GlobalTimeGateway, GlobalTimeMaster, GlobalTimeSlave, HeapUsage, HwAttributeDef, HwAttributeLiteralDef, HwPin, HwPinGroup, IPSecRule, IPv6ExtHeaderFilterList, ISignalToIPduMapping, ISignalTriggering, IdentCaption, InternalTriggeringPoint, Keyword, LifeCycleState, Linker, MacMulticastGroup, McDataInstance, MemorySection, ModeDeclaration, ModeDeclarationMapping, ModeSwitchPoint, NetworkEndpoint, NmCluster, NmNode, PackageableElement, ParameterAccess, PduActivationRoutingGroup, PduToFrameMapping, PduTriggering, PerInstanceMemory, PhysicalChannel, PortGroup, PortInterfaceMapping, PossibleErrorReaction, ResourceConsumption, RootSwCompositionPrototype, RptComponent, RptContainer, RptExecutableEntity, RptExecutableEntityEvent, RptExecutionContext, RptProfile, RptServicePoint, RunnableEntityGroup, SdgAttribute, SdgClass, SecureCommunicationAuthenticationProps, SecureCommunicationFreshnessProps, SecurityEventContextProps, ServiceNeeds, SignalServiceTranslationEventProps, SignalServiceTranslationProps, SocketAddress, SomeipTpChannel, SpecElementReference, StackUsage, StaticSocketConnection, StructuredReq, SwGenericAxisParamType, SwServiceArg, SwcServiceDependency, SystemMapping, TimeBaseResource, TimingCondition, TimingConstraint, TimingDescription, TimingExtensionResource, TimingModeInstance, Topic1, TpAddress, TraceableTable, TraceableText, TracedFailure, TransformationProps, TransformationTechnology, Trigger, VariableAccess, VariationPointProxy, ViewMap, VlanConfig, WaitPoint                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            | ARPackage, AbstractDoIpLogicAddressProps, AbstractEvent, AbstractImplementationDataTypeElement, AbstractSecurityEventFilter, AbstractSecurityIdsmInstanceFilter, AbstractServiceInstance, AbstractSignalBasedToISignalTriggeringMapping, AdaptiveModuleInstantiation, AdaptiveSwcInternalBehavior, ApApplicationEndpoint, ApplicationEndpoint, ApplicationError, ArtifactChecksum, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpFeature, AutosarOperationArgumentInstance, AutosarVariableInstance, BuildActionEntity, BuildActionEnvironment, Chapter, CheckpointTransition, ClassContentConditional, ClientIdDefinition, ClientServerOperation, Code, CollectableElement, ComManagementMapping, CommConnectorPort, CommunicationConnector, CommunicationController, Compiler, ConsistencyNeeds, ConsumedEventGroup, CouplingPort, CouplingPortStructuralElement, CryptoCertificate, CryptoKeySlot, CryptoProvider, CryptoServiceMapping, DataPrototypeGroup, DataTransformation, DdsDomainRange, DependencyOnArtifact, DeterministicClientResourceNeeds, DiagEventDebounceAlgorithm, DiagnosticConnectedIndicator, DiagnosticDataElement, DiagnosticDebounceAlgorithmProps, DiagnosticFunctionInhibitSource, DiagnosticRoutineSubfunction, :ref:`DltApplication<ARMetaClass_DltApplication>`, :ref:`DltArgument<ARMetaClass_DltArgument>`, :ref:`DltMessage<ARMetaClass_DltMessage>`, DoIpInterface, DoIpLogicAddress, DoIpRoutingActivation, E2EProfileConfiguration, End2EndEventProtectionProps, End2EndMethodProtectionProps, EndToEndProtection, EthernetWakeupSleepOnDatalineConfig, EventHandler, EventMapping, ExclusiveArea, ExecutableEntity, ExecutionTime, FMAttributeDef, FMFeatureMapAssertion, FMFeatureMapCondition, FMFeatureMapElement, FMFeatureRelation, FMFeatureRestriction, FMFeatureSelection, FieldMapping, FireAndForgetMapping, FlexrayArTpNode, FlexrayTpPduPool, FrameTriggering, GeneralParameter, GlobalSupervision, GlobalTimeGateway, GlobalTimeMaster, GlobalTimeSlave, HealthChannel, HeapUsage, HwAttributeDef, HwAttributeLiteralDef, HwPin, HwPinGroup, IPSecRule, IPv6ExtHeaderFilterList, ISignalToIPduMapping, ISignalTriggering, IdentCaption, InternalTriggeringPoint, Keyword, LifeCycleState, Linker, MacMulticastGroup, McDataInstance, MemorySection, MethodMapping, ModeDeclaration, ModeDeclarationMapping, ModeSwitchPoint, NetworkEndpoint, NmCluster, NmNode, PackageableElement, ParameterAccess, PduActivationRoutingGroup, PduToFrameMapping, PduTriggering, PerInstanceMemory, PersistencyDeploymentElement, PersistencyInterfaceElement, PhmSupervision, PhysicalChannel, PortGroup, PortInterfaceMapping, PossibleErrorReaction, ProcessToMachineMapping, Processor, ProcessorCore, PskIdentityToKeySlotMapping, RecoveryNotification, ResourceConsumption, ResourceGroup, RootSwClusterDesignComponentPrototype, RootSwComponentPrototype, RootSwCompositionPrototype, RptComponent, RptContainer, RptExecutableEntity, RptExecutableEntityEvent, RptExecutionContext, RptProfile, RptServicePoint, RunnableEntityGroup, SdgAttribute, SdgClass, SecOcJobMapping, SecOcJobRequirement, SecureCommunicationAuthenticationProps, SecureCommunicationDeployment, SecureCommunicationFreshnessProps, SecurityEventContextProps, ServiceEventDeployment, ServiceFieldDeployment, ServiceInterfaceElementSecureComConfig, ServiceMethodDeployment, ServiceNeeds, SignalServiceTranslationEventProps, SignalServiceTranslationProps, SocketAddress, SoftwarePackageStep, SomeipEventGroup, SomeipProvidedEventGroup, SomeipTpChannel, SpecElementReference, StackUsage, StaticSocketConnection, StructuredReq, SupervisionCheckpoint, SupervisionMode, SupervisionModeCondition, SwGenericAxisParamType, SwServiceArg, SwcServiceDependency, SystemMapping, SystemMemoryUsage, TimeBaseResource, TimingCondition, TimingConstraint, TimingDescription, TimingExtensionResource, TimingModeInstance, TlsCryptoCipherSuite, TlsCryptoCipherSuiteProps, TlsJobMapping, Topic1, TpAddress, TraceableTable, TraceableText, TracedFailure, TransformationProps, TransformationTechnology, Trigger, UcmDescription, UcmStep, VariableAccess, VariationPointProxy, VehicleRolloutStep, ViewMap, VlanConfig, WaitPoint |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                              | **Type**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | adminData\ _`Identifiable.adminData`       | AdminData                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              | 0..1      | aggr     | This represents the administrative data for the identifiable object.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Stereotypes:** atpSplitable                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | \ **Tags:**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | atp.Splitkey=adminData                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | xml.sequenceOffset=-40                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | annotation\ _`Identifiable.annotation`     | Annotation                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             | \*        | aggr     | Possibility to provide additional notes while defining a model element (e.g. the ECU Configuration Parameter Values). These are not intended as documentation but are mere design notes.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Tags:**\ xml.sequenceOffset=-25                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | category\ _`Identifiable.category`         | CategoryString                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         | 0..1      | attr     | The category is a keyword that specializes the semantics of the Identifiable. It affects the expected existence of attributes and the applicability of constraints.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Tags:**\ xml.sequenceOffset=-50                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | desc\ _`Identifiable.desc`                 | MultiLanguageOverviewParagraph                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         | 0..1      | aggr     | This represents a general but brief (one paragraph) description what the object in question is about. It is only one paragraph! Desc is intended to be collected into overview tables. This property helps a human reader to identify the object in question.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | More elaborate documentation, (in particular how the object is built or used) should go to "introduction".                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Tags:**\ xml.sequenceOffset=-60                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | introduction\ _`Identifiable.introduction` | DocumentationBlock                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     | 0..1      | aggr     | This represents more information about how the object in question is built or is used. Therefore it is a DocumentationBlock.                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Tags:**\ xml.sequenceOffset=-30                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | uuid\ _`Identifiable.uuid`                 | String                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | 0..1      | attr     | The purpose of this attribute is to provide a globally unique identifier for an instance of a meta-class. The values of this attribute should be globally unique strings prefixed by the type of identifier. For example, to include a DCE UUID as defined by The Open Group, the UUID would be preceded by "DCE:". The values of this attribute may be used to support merging of different AUTOSAR models. The form of the UUID (Universally Unique Identifier) is taken from a standard defined by the Open Group (was Open Software Foundation). This standard is widely used, including by Microsoft for COM (GUIDs) and by many companies for DCE, which is based on CORBA. The method for generating these 128-bit IDs is published in the standard and the effectiveness and uniqueness of the IDs is not in practice disputed. If the id namespace is omitted, DCE is assumed. An example is "DCE:2fac1234-31f8-11b4-a222-08002b34c003". The uuid attribute has no semantic meaning for an AUTOSAR model and there is no requirement for AUTOSAR tools to manage the timestamp. |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                            |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |           |          | **Tags:**\ xml.attribute=true                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   +--------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_LogAndTraceInstantiation:

   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                      | **LogAndTraceInstantiation**\ _`ARMetaClass_LogAndTraceInstantiation`                                                                                                                                                                                                      |
   +================================================================+============================================================================================================================================================================================================================================================================+
   | **Package**                                                    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                              |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                       | This meta-class defines the attributes for the Log&Trace configuration on a specific machine.                                                                                                                                                                              |
   |                                                                |                                                                                                                                                                                                                                                                            |
   |                                                                | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                       | ARObject, AdaptiveModuleInstantiation, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, NonOsModuleInstantiation, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                         |
   |                                                                |                                                                                                                                                                                                                                                                            |
   |                                                                | ARObject, AdaptiveModuleInstantiation, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, NonOsModuleInstantiation, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                         |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                  | **Type**                                  | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dltEcu\ _`LogAndTraceInstantiation.dltEcu`                     | :ref:`DltEcu<ARMetaClass_DltEcu>`         | 0..1      | ref      | Reference to the Ecu representation in the Log And Trace Extract.                                                                                                                                       |
   |                                                                |                                           |           |          |                                                                                                                                                                                                         |
   |                                                                |                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | logSink\ _`LogAndTraceInstantiation.logSink`                   | :ref:`DltLogSink<ARMetaClass_DltLogSink>` | \*        | ref      | Reference to output sinks for log or trace messages that are produced on the Machine.                                                                                                                   |
   |                                                                |                                           |           |          |                                                                                                                                                                                                         |
   |                                                                |                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sessionIdSupport\ _`LogAndTraceInstantiation.sessionIdSupport` | Boolean                                   | 0..1      | attr     | This attribute defines whether the sessionId is used or not.                                                                                                                                            |
   |                                                                |                                           |           |          |                                                                                                                                                                                                         |
   |                                                                |                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | timeBaseResource\ _`LogAndTraceInstantiation.timeBaseResource` | TimeBaseResource                          | 0..1      | ref      | This reference is used to describe to which time base the Log and Trace module has access. From the Time Base Resource the Log and Trace module gets the needed information to generate the time stamp. |
   |                                                                |                                           |           |          |                                                                                                                                                                                                         |
   |                                                                |                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_LogAndTraceInterface:

   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **LogAndTraceInterface**\ _`ARMetaClass_LogAndTraceInterface`                                                                                                                                                                                         |
   +===============+=======================================================================================================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                              |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class provides the ability to implement a PortInterface for support of Logging or Tracing.                                                                                                                                                  |
   |               |                                                                                                                                                                                                                                                       |
   |               | **Tags:**                                                                                                                                                                                                                                             |
   |               |                                                                                                                                                                                                                                                       |
   |               | atp.Status=draft                                                                                                                                                                                                                                      |
   |               |                                                                                                                                                                                                                                                       |
   |               | atp.recommendedPackage=PortInterfaces                                                                                                                                                                                                                 |
   +---------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARElement, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, PortInterface, :ref:`Referrable<ARMetaClass_Referrable>` |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                                                                                                                                            | **Mult.** | **Kind** | **Note** |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                                                                                                                                                  | --        | --       | --       |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_LogAndTraceMessageCollectionSet:

   +-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                 | **LogAndTraceMessageCollectionSet**\ _`ARMetaClass_LogAndTraceMessageCollectionSet`                                                                                            |
   +===========================================================+================================================================================================================================================================================+
   | **Package**                                               | M2::AUTOSARTemplates::LogAndTraceExtract                                                                                                                                       |
   +-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                  | Collection of DltMessages                                                                                                                                                      |
   |                                                           |                                                                                                                                                                                |
   |                                                           | **Tags:**\ atp.recommendedPackage=LogAndTraceMessageCollectionSets                                                                                                             |
   +-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                  | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>` |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+
   | **Attribute**                                             | **Type**                                                                      | **Mult.** | **Kind** | **Note**                                                                |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+
   | dltMessage\ _`LogAndTraceMessageCollectionSet.dltMessage` | :ref:`DltMessage<ARMetaClass_DltMessage>`                                     | \*        | aggr     | Collection of DltMessages in the DltMessageCollectionSet.               |
   |                                                           |                                                                               |           |          |                                                                         |
   |                                                           |                                                                               |           |          | **Stereotypes:** atpSplitable; atpVariation                             |
   |                                                           |                                                                               |           |          |                                                                         |
   |                                                           |                                                                               |           |          | \ **Tags:**                                                             |
   |                                                           |                                                                               |           |          |                                                                         |
   |                                                           |                                                                               |           |          | atp.Splitkey=dltMessage.shortName, dltMessage.variationPoint.shortLabel |
   |                                                           |                                                                               |           |          |                                                                         |
   |                                                           |                                                                               |           |          | vh.latestBindingTime=systemDesignTime                                   |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Machine:

   +---------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                   | **Machine**\ _`ARMetaClass_Machine`                                                                                                                                                                                            |
   +=============================================================================================+================================================================================================================================================================================================================================+
   | **Package**                                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                                                                                                        |
   +---------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                    | Machine that represents an Adaptive Autosar Software Stack.                                                                                                                                                                    |
   |                                                                                             |                                                                                                                                                                                                                                |
   |                                                                                             | **Tags:**                                                                                                                                                                                                                      |
   |                                                                                             |                                                                                                                                                                                                                                |
   |                                                                                             | atp.Status=draft                                                                                                                                                                                                               |
   |                                                                                             |                                                                                                                                                                                                                                |
   |                                                                                             | atp.recommendedPackage=Machines                                                                                                                                                                                                |
   +---------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                    | ARElement, ARObject, AtpClassifier, AtpFeature, AtpStructureElement, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>` |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                               | **Type**                                    | **Mult.** | **Kind** | **Note**                                                                                                                                                  |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | defaultApplicationTimeout\ _`Machine.defaultApplicationTimeout`                             | EnterExitTimeout                            | 0..1      | aggr     | This aggration defines a default timeout in the context of a given Machine with respect to the launching and termination of applications.                 |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                                               |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | environmentVariable\ _`Machine.environmentVariable`                                         | TagWithOptionalValue                        | \*        | aggr     | This aggregation represents the collection of environment variables that shall be added to the environment defined on the level of the enclosing Machine. |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Stereotypes:** atpSplitable                                                                                                                             |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | \ **Tags:**                                                                                                                                               |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Splitkey=environmentVariable, environmentVariable.variationPoint.shortLabel                                                                           |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Status=draft                                                                                                                                          |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | machineDesign\ _`Machine.machineDesign`                                                     | MachineDesign                               | 1         | ref      | Reference to the MachineDesign this Machine is implementing.                                                                                              |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                                               |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | moduleInstantiation\ _`Machine.moduleInstantiation`                                         | AdaptiveModuleInstantiation                 | \*        | aggr     | Configuration of Adaptive Autosar module instances that are running on the machine.                                                                       |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Stereotypes:** atpSplitable                                                                                                                             |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | \ **Tags:**                                                                                                                                               |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Splitkey=moduleInstantiation.shortName                                                                                                                |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Status=draft                                                                                                                                          |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | processor\ _`Machine.processor`                                                             | Processor                                   | 1..\*     | aggr     | This represents the collection of processors owned by the enclosing machine.                                                                              |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                                               |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | secureCommunicationDeployment\ _`Machine.secureCommunicationDeployment`                     | SecureCommunicationDeployment               | \*        | aggr     | Deployment of secure communication protocol configuration settings to crypto module entities.                                                             |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Stereotypes:** atpSplitable                                                                                                                             |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | \ **Tags:**                                                                                                                                               |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Splitkey=secureCommunicationDeployment.shortName                                                                                                      |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | atp.Status=draft                                                                                                                                          |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | trustedPlatformExecutableLaunchBehavior\ _`Machine.trustedPlatformExecutableLaunchBehavior` | TrustedPlatformExecutableLaunchBehaviorEnum | 1         | attr     | This attribute controls the behavior of how authentication affects the ability to launch for each Executable.                                             |
   |                                                                                             |                                             |           |          |                                                                                                                                                           |
   |                                                                                             |                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                                               |
   +---------------------------------------------------------------------------------------------+---------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PlatformModuleEthernetEndpointConfiguration:

   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                     | **PlatformModuleEthernetEndpointConfiguration**\ _`ARMetaClass_PlatformModuleEthernetEndpointConfiguration`                                                                                                         |
   +===============================================================================================+=====================================================================================================================================================================================================================+
   | **Package**                                                                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                                                                                                                      |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                      | This meta-class defines the attributes for the configuration of a port, protocol type and IP address of the communication on a VLAN.                                                                                |
   |                                                                                               |                                                                                                                                                                                                                     |
   |                                                                                               | **Tags:**                                                                                                                                                                                                           |
   |                                                                                               |                                                                                                                                                                                                                     |
   |                                                                                               | atp.Status=draft                                                                                                                                                                                                    |
   |                                                                                               |                                                                                                                                                                                                                     |
   |                                                                                               | atp.recommendedPackage=PlatformModuleEndpointConfigurations                                                                                                                                                         |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                      | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, PlatformModuleEndpointConfiguration, :ref:`Referrable<ARMetaClass_Referrable>` |
   |                                                                                               |                                                                                                                                                                                                                     |
   |                                                                                               | ARElement, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, PlatformModuleEndpointConfiguration, :ref:`Referrable<ARMetaClass_Referrable>` |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                                 | **Type**                                                                                    | **Mult.** | **Kind** | **Note**                                                                                       |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | communicationConnector\ _`PlatformModuleEthernetEndpointConfiguration.communicationConnector` | EthernetCommunicationConnector                                                              | 0..1      | ref      | Reference to the CommunicationConnector (VLAN) for which the network configuration is defined. |
   |                                                                                               |                                                                                             |           |          |                                                                                                |
   |                                                                                               |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                    |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | ipv4MulticastIpAddress\ _`PlatformModuleEthernetEndpointConfiguration.ipv4MulticastIpAddress` | Ip4AddressString                                                                            | 0..1      | attr     | Multicast IPv4 Address to which the message will be transmitted.                               |
   |                                                                                               |                                                                                             |           |          |                                                                                                |
   |                                                                                               |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                    |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | ipv6MulticastIpAddress\ _`PlatformModuleEthernetEndpointConfiguration.ipv6MulticastIpAddress` | Ip6AddressString                                                                            | 0..1      | attr     | Multicast IPv6 Address to which the message will be transmitted.                               |
   |                                                                                               |                                                                                             |           |          |                                                                                                |
   |                                                                                               |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                    |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | tcpPort\ _`PlatformModuleEthernetEndpointConfiguration.tcpPort`                               | ApApplicationEndpoint                                                                       | 0..1      | ref      | This reference allows to configure a tcp port number.                                          |
   |                                                                                               |                                                                                             |           |          |                                                                                                |
   |                                                                                               |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                    |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | udpPort\ _`PlatformModuleEthernetEndpointConfiguration.udpPort`                               | ApApplicationEndpoint                                                                       | 0..1      | ref      | This reference allows to configure a udp port number.                                          |
   |                                                                                               |                                                                                             |           |          |                                                                                                |
   |                                                                                               |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                    |
   +-----------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PortPrototype:

   +-----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                         | **PortPrototype**\ _`ARMetaClass_PortPrototype` (abstract)                                                                                                                                                          |
   +===================================================================================+=====================================================================================================================================================================================================================+
   | **Package**                                                                       | M2::AUTOSARTemplates::SWComponentTemplate::Components                                                                                                                                                               |
   +-----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                          | Base class for the ports of an AUTOSAR software component.                                                                                                                                                          |
   |                                                                                   |                                                                                                                                                                                                                     |
   |                                                                                   | The aggregation of PortPrototypes is subject to variability with the purpose to support the conditional existence of ports.                                                                                         |
   +-----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                          | ARObject, AtpBlueprintable, AtpFeature, AtpPrototype, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                             |
   +-----------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                                    | AbstractProvidedPortPrototype, AbstractRequiredPortPrototype                                                                                                                                                        |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                     | **Type**                                                                            | **Mult.** | **Kind** | **Note**                                                                                               |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | clientServerAnnotation\ _`PortPrototype.clientServerAnnotation`                   | ClientServerAnnotation                                                              | \*        | aggr     | Annotation of this PortPrototype with respect to client/server communication.                          |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | delegatedPortAnnotation\ _`PortPrototype.delegatedPortAnnotation`                 | DelegatedPortAnnotation                                                             | 0..1      | aggr     | Annotations on this delegated port.                                                                    |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | ioHwAbstractionServerAnnotation\ _`PortPrototype.ioHwAbstractionServerAnnotation` | IoHwAbstractionServerAnnotation                                                     | \*        | aggr     | Annotations on this IO Hardware Abstraction port.                                                      |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | logAndTraceMessageCollectionSet\ _`PortPrototype.logAndTraceMessageCollectionSet` | :ref:`LogAndTraceMessageCollectionSet<ARMetaClass_LogAndTraceMessageCollectionSet>` | 0..1      | ref      | Reference to a collection of Log or Trace messages that will be used by the application.               |
   |                                                                                   |                                                                                     |           |          |                                                                                                        |
   |                                                                                   |                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                            |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | modePortAnnotation\ _`PortPrototype.modePortAnnotation`                           | ModePortAnnotation                                                                  | \*        | aggr     | Annotations on this mode port.                                                                         |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | nvDataPortAnnotation\ _`PortPrototype.nvDataPortAnnotation`                       | NvDataPortAnnotation                                                                | \*        | aggr     | Annotations on this non voilatile data port.                                                           |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | parameterPortAnnotation\ _`PortPrototype.parameterPortAnnotation`                 | ParameterPortAnnotation                                                             | \*        | aggr     | Annotations on this parameter port.                                                                    |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | portPrototypeProps\ _`PortPrototype.portPrototypeProps`                           | PortPrototypeProps                                                                  | 0..1      | aggr     | This attribute allows for the definition of further qualification of the semantics of a PortPrototype. |
   |                                                                                   |                                                                                     |           |          |                                                                                                        |
   |                                                                                   |                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                            |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | senderReceiverAnnotation\ _`PortPrototype.senderReceiverAnnotation`               | SenderReceiverAnnotation                                                            | \*        | aggr     | Collection of annotations of this ports sender/receiver communication.                                 |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+
   | triggerPortAnnotation\ _`PortPrototype.triggerPortAnnotation`                     | TriggerPortAnnotation                                                               | \*        | aggr     | Annotations on this trigger port.                                                                      |
   +-----------------------------------------------------------------------------------+-------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Process:

   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                           | **Process**\ _`ARMetaClass_Process`                                                                                                                                                                                                               |
   +=====================================================================+===================================================================================================================================================================================================================================================+
   | **Package**                                                         | M2::AUTOSARTemplates::AdaptivePlatform::ExecutionManifest                                                                                                                                                                                         |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                            | This meta-class provides information required to execute the referenced executable.                                                                                                                                                               |
   |                                                                     |                                                                                                                                                                                                                                                   |
   |                                                                     | **Tags:**                                                                                                                                                                                                                                         |
   |                                                                     |                                                                                                                                                                                                                                                   |
   |                                                                     | atp.Status=draft                                                                                                                                                                                                                                  |
   |                                                                     |                                                                                                                                                                                                                                                   |
   |                                                                     | atp.recommendedPackage=Processes                                                                                                                                                                                                                  |
   +---------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                            | ARElement, ARObject, AtpClassifier, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`                                                     |
   |                                                                     |                                                                                                                                                                                                                                                   |
   |                                                                     | ARElement, ARObject, AbstractExecutionContext, AtpClassifier, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PackageableElement, :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                       | **Type**                                                                                         | **Mult.** | **Kind** | **Note**                                                                                                                |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | design\ _`Process.design`                                           | ProcessDesign                                                                                    | 0..1      | ref      | This reference represents the identification of the design-time representation for the Process that owns the reference. |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | deterministicClient\ _`Process.deterministicClient`                 | DeterministicClient                                                                              | 0..1      | ref      | This reference adds further execution characteristics for deterministic clients.                                        |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | executable\ _`Process.executable`                                   | :ref:`Executable<ARMetaClass_Executable>`                                                        | 0..1      | ref      | Reference to executable that is executed in the process.                                                                |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Stereotypes:** atpUriDef                                                                                              |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | \ **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | functionClusterAffiliation\ _`Process.functionClusterAffiliation`   | String                                                                                           | 0..1      | attr     | This attribute specifies which functional cluster the process is affiliated with.                                       |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | numberOfRestartAttempts\ _`Process.numberOfRestartAttempts`         | PositiveInteger                                                                                  | 0..1      | attr     | This attribute defines how often a process shall be restarted if the start fails.                                       |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | numberOfRestartAttempts = "0" OR Attribute not existing, start once                                                     |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | numberOfRestartAttempts = "1", start a second time                                                                      |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | preMapping\ _`Process.preMapping`                                   | Boolean                                                                                          | 0..1      | attr     | This attribute describes whether the executable is preloaded into the memory.                                           |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | processStateMachine\ _`Process.processStateMachine`                 | ModeDeclarationGroupPrototype                                                                    | 0..1      | aggr     | Set of Process States that are defined for the process.                                                                 |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | securityEvent\ _`Process.securityEvent`                             | SecurityEventDefinition                                                                          | \*        | ref      | The reference identifies the collection of SecurityEvents that can be reported by the enclosing SoftwareCluster.        |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Stereotypes:** atpSplitable; atpUriDef                                                                                |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | \ **Tags:**                                                                                                             |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | atp.Splitkey=securityEvent                                                                                              |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | atp.Status=draft                                                                                                        |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+
   | stateDependentStartupConfig\ _`Process.stateDependentStartupConfig` | StateDependentStartupConfig                                                                      | \*        | aggr     | Applicable startup configurations.                                                                                      |
   |                                                                     |                                                                                                  |           |          |                                                                                                                         |
   |                                                                     |                                                                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                             |
   +---------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Referrable:

   +----------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                          | **Referrable**\ _`ARMetaClass_Referrable` (abstract)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |
   +====================================================+==================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                        | M2::AUTOSARTemplates::GenericStructure::GeneralTemplateClasses::Identifiable                                                                                                                                                                                                                                                                                                                                                                                                                                                                     |
   +----------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                           | Instances of this class can be referred to by their identifier (while adhering to namespace borders).                                                                                                                                                                                                                                                                                                                                                                                                                                            |
   +----------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                           | ARObject                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   +----------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                     | AtpDefinition, BswDistinguishedPartition, BswModuleCallPoint, BswModuleClientServerEntry, BswVariableAccess, CouplingPortTrafficClassAssignment, DiagnosticEnvModeElement, EthernetPriorityRegeneration, ExclusiveAreaNestingOrder, HwDescriptionEntity, ImplementationProps, ModeTransition, MultilanguageReferrable, PncMappingIdent, SingleLanguageReferrable, SoConIPduIdentifier, SocketConnectionBundle, TimeSyncServerConfiguration, TpConnectionIdent                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
   |                                                    | AtpDefinition, BswDistinguishedPartition, BswModuleCallPoint, BswModuleClientServerEntry, BswVariableAccess, CouplingPortTrafficClassAssignment, CppImplementationDataTypeContextTarget, DiagnosticEnvModeElement, EthernetPriorityRegeneration, ExclusiveAreaNestingOrder, HwDescriptionEntity, ImplementationProps, ModeTransition, MultilanguageReferrable, NmNetworkHandle, PncMappingIdent, SingleLanguageReferrable, SoConIPduIdentifier, SocketConnectionBundle, SomeipRequiredEventGroup, TimeSyncServerConfiguration, TpConnectionIdent |
   +----------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                      | **Type**                                                                                                                                                                                                                                                                                                                                             | **Mult.** | **Kind** | **Note**                                                                                                                                                           |
   +----------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | shortName\ _`Referrable.shortName`                 | Identifier                                                                                                                                                                                                                                                                                                                                           | 1         | attr     | This specifies an identifying shortName for the object. It needs to be unique within its context and is intended for humans but even more for technical reference. |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          |                                                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          | **Stereotypes:** atpIdentityContributor                                                                                                                            |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          |                                                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          | \ **Tags:**                                                                                                                                                        |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          |                                                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          | xml.enforceMinMultiplicity=true                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          |                                                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          | xml.sequenceOffset=-100                                                                                                                                            |
   +----------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | shortNameFragment\ _`Referrable.shortNameFragment` | ShortNameFragment                                                                                                                                                                                                                                                                                                                                    | \*        | aggr     | This specifies how the Referrable.shortName is composed of several shortNameFragments.                                                                             |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          |                                                                                                                                                                    |
   |                                                    |                                                                                                                                                                                                                                                                                                                                                      |           |          | **Tags:**\ xml.sequenceOffset=-90                                                                                                                                  |
   +----------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_SwComponentPrototype:

   +------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                          | **SwComponentPrototype**\ _`ARMetaClass_SwComponentPrototype`                                                                                         |
   +====================================+=======================================================================================================================================================+
   | **Package**                        | M2::AUTOSARTemplates::SWComponentTemplate::Composition                                                                                                |
   +------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                           | Role of a software component within a composition.                                                                                                    |
   +------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                           | ARObject, AtpFeature, AtpPrototype, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>` |
   +------------------------------------+----------------------------------------------------------------------------------------------------+-----------+----------+---------------------------+
   | **Attribute**                      | **Type**                                                                                           | **Mult.** | **Kind** | **Note**                  |
   +------------------------------------+----------------------------------------------------------------------------------------------------+-----------+----------+---------------------------+
   | type\ _`SwComponentPrototype.type` | SwComponentType                                                                                    | 0..1      | tref     | Type of the instance.     |
   |                                    |                                                                                                    |           |          |                           |
   |                                    |                                                                                                    |           |          | **Stereotypes:** isOfType |
   +------------------------------------+----------------------------------------------------------------------------------------------------+-----------+----------+---------------------------+


.. _Table__AR_MetaModel_SwDataDefProps:

   +--------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                      | <<atpVariation>> **SwDataDefProps**\ _`ARMetaClass_SwDataDefProps`                                                                                                                                                                                                                                                                                                                                                      |
   +================================================================================+=========================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                    | M2::MSR::DataDictionary::DataDefProperties                                                                                                                                                                                                                                                                                                                                                                              |
   +--------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                       | This class is a collection of properties relevant for data objects under various aspects. One could consider this class as a "pattern of inheritance by aggregation". The properties can be applied to all objects of all classes in which SwDataDefProps is aggregated.                                                                                                                                                |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | Note that not all of the attributes or associated elements are useful all of the time. Hence, the process definition (e.g. expressed with an OCL or a Document Control Instance MSR-DCI) has the task of implementing limitations.                                                                                                                                                                                      |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | SwDataDefProps covers various aspects:                                                                                                                                                                                                                                                                                                                                                                                  |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | - Structure of the data element for calibration use cases: is it a single value, a curve, or a map, but also the recordLayouts which specify how such elements are mapped/converted to the DataTypes in the programming language (or in AUTOSAR). This is mainly expressed by properties like swRecordLayout and swCalprmAxisSet                                                                                        |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | - Implementation aspects, mainly expressed by swImplPolicy, swVariableAccessImplPolicy, swAddrMethod, swPointerTagetProps, baseType, implementationDataType and additionalNativeTypeQualifier                                                                                                                                                                                                                           |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | - Access policy for the MCD system, mainly expressed by swCalibrationAccess                                                                                                                                                                                                                                                                                                                                             |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | - Semantics of the data element, mainly expressed by compuMethod and/or unit, dataConstr, invalidValue                                                                                                                                                                                                                                                                                                                  |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | - Code generation policy provided by swRecordLayout                                                                                                                                                                                                                                                                                                                                                                     |
   |                                                                                |                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                                | **Tags:**\ vh.latestBindingTime=codeGenerationTime                                                                                                                                                                                                                                                                                                                                                                      |
   +--------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                       | ARObject                                                                                                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                  | **Type**                       | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                                                                                                                                                                        |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | additionalNativeTypeQualifier\ _`SwDataDefProps.additionalNativeTypeQualifier` | NativeDeclarationString        | 0..1      | attr     | This attribute is used to declare native qualifiers of the programming language which can neither be deduced from the baseType (e.g. because the data object describes a pointer) nor from other more abstract attributes. Examples are qualifiers like "volatile", "strict" or "enum" of the C-language. All such declarations have to be put into one string. |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=235                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | annotation\ _`SwDataDefProps.annotation`                                       | Annotation                     | \*        | aggr     | This aggregation allows to add annotations (yellow pads ...) related to the current data object.                                                                                                                                                                                                                                                                |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**                                                                                                                                                                                                                                                                                                                                                       |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.roleElement=true                                                                                                                                                                                                                                                                                                                                            |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.roleWrapperElement=true                                                                                                                                                                                                                                                                                                                                     |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.sequenceOffset=20                                                                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.typeElement=false                                                                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.typeWrapperElement=false                                                                                                                                                                                                                                                                                                                                    |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | baseType\ _`SwDataDefProps.baseType`                                           | SwBaseType                     | 0..1      | ref      | Base type associated with the containing data object.                                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=50                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | compuMethod\ _`SwDataDefProps.compuMethod`                                     | CompuMethod                    | 0..1      | ref      | Computation method associated with the semantics of this data object.                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=180                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dataConstr\ _`SwDataDefProps.dataConstr`                                       | DataConstr                     | 0..1      | ref      | Data constraint for this data object.                                                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=190                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | displayFormat\ _`SwDataDefProps.displayFormat`                                 | DisplayFormatString            | 0..1      | attr     | This property describes how a number is to be rendered e.g. in documents or in a measurement and calibration system.                                                                                                                                                                                                                                            |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=210                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | displayPresentation\ _`SwDataDefProps.displayPresentation`                     | DisplayPresentationEnum        | 0..1      | attr     | This attribute controls the presentation of the related data for measurement and calibration tools.                                                                                                                                                                                                                                                             |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | implementationDataType\ _`SwDataDefProps.implementationDataType`               | AbstractImplementationDataType | 0..1      | ref      | This association denotes the ImplementationDataType of a data declaration via its aggregated SwDataDefProps. It is used whenever a data declaration is not directly referring to a base type. Especially                                                                                                                                                        |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | - redefinition of an ImplementationDataType via a "typedef" to another ImplementationDatatype                                                                                                                                                                                                                                                                   |
   |                                                                                |                                |           |          | - the target type of a pointer (see SwPointerTargetProps), if it does not refer to a base type directly                                                                                                                                                                                                                                                         |
   |                                                                                |                                |           |          | - the data type of an array or record element within an ImplementationDataType, if it does not refer to a base type directly                                                                                                                                                                                                                                    |
   |                                                                                |                                |           |          | - the data type of an SwServiceArg, if it does not refer to a base type directly                                                                                                                                                                                                                                                                                |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=215                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | invalidValue\ _`SwDataDefProps.invalidValue`                                   | ValueSpecification             | 0..1      | aggr     | Optional value to express invalidity of the actual data element.                                                                                                                                                                                                                                                                                                |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=255                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | stepSize\ _`SwDataDefProps.stepSize`                                           | Float                          | 0..1      | attr     | This attribute can be used to define a value which is added to or subtracted from the value of a DataPrototype when using up/down keys while calibrating.                                                                                                                                                                                                       |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swAddrMethod\ _`SwDataDefProps.swAddrMethod`                                   | SwAddrMethod                   | 0..1      | ref      | Addressing method related to this data object. Via an association to the same SwAddrMethod it can be specified that several DataPrototypes shall be located in the same memory without already specifying the memory section itself.                                                                                                                            |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=30                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swAlignment\ _`SwDataDefProps.swAlignment`                                     | AlignmentType                  | 0..1      | attr     | The attribute describes the intended typical alignment of the DataPrototype. If the attribute is not defined the alignment is determined by the swBaseType size and the memoryAllocationKeywordPolicy of the referenced SwAddrMethod.                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=33                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swBitRepresentation\ _`SwDataDefProps.swBitRepresentation`                     | SwBitRepresentation            | 0..1      | aggr     | Description of the binary representation in case of a bit variable.                                                                                                                                                                                                                                                                                             |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=60                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swCalibrationAccess\ _`SwDataDefProps.swCalibrationAccess`                     | SwCalibrationAccessEnum        | 0..1      | attr     | Specifies the read or write access by MCD tools for this data object.                                                                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=70                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swCalprmAxisSet\ _`SwDataDefProps.swCalprmAxisSet`                             | SwCalprmAxisSet                | 0..1      | aggr     | This specifies the properties of the axes in case of a curve or map etc. This is mainly applicable to calibration parameters.                                                                                                                                                                                                                                   |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=90                                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swComparisonVariable\ _`SwDataDefProps.swComparisonVariable`                   | SwVariableRefProxy             | \*        | aggr     | Variables used for comparison in an MCD process.                                                                                                                                                                                                                                                                                                                |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**                                                                                                                                                                                                                                                                                                                                                       |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.sequenceOffset=170                                                                                                                                                                                                                                                                                                                                          |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.typeElement=false                                                                                                                                                                                                                                                                                                                                           |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swDataDependency\ _`SwDataDefProps.swDataDependency`                           | SwDataDependency               | 0..1      | aggr     | Describes how the value of the data object has to be calculated from the value of another data object (by the MCD system).                                                                                                                                                                                                                                      |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=200                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swHostVariable\ _`SwDataDefProps.swHostVariable`                               | SwVariableRefProxy             | 0..1      | aggr     | Contains a reference to a variable which serves as a host-variable for a bit variable. Only applicable to bit objects.                                                                                                                                                                                                                                          |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**                                                                                                                                                                                                                                                                                                                                                       |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.sequenceOffset=220                                                                                                                                                                                                                                                                                                                                          |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.typeElement=false                                                                                                                                                                                                                                                                                                                                           |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swImplPolicy\ _`SwDataDefProps.swImplPolicy`                                   | SwImplPolicyEnum               | 0..1      | attr     | Implementation policy for this data object.                                                                                                                                                                                                                                                                                                                     |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=230                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swIntendedResolution\ _`SwDataDefProps.swIntendedResolution`                   | Numerical                      | 0..1      | attr     | The purpose of this element is to describe the requested quantization of data objects early on in the design process.                                                                                                                                                                                                                                           |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | The resolution ultimately occurs via the conversion formula present (compuMethod), which specifies the transition from the physical world to the standardized world (and vice-versa) (here, "the slope per bit" is present implicitly in the conversion formula).                                                                                               |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | In the case of a development phase without a fixed conversion formula, a pre-specification can occur through swIntendedResolution.                                                                                                                                                                                                                              |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | The resolution is specified in the physical domain according to the property "unit".                                                                                                                                                                                                                                                                            |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=240                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swInterpolationMethod\ _`SwDataDefProps.swInterpolationMethod`                 | Identifier                     | 0..1      | attr     | This is a keyword identifying the mathematical method to be applied for interpolation. The keyword needs to be related to the interpolation routine which needs to be invoked.                                                                                                                                                                                  |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=250                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swIsVirtual\ _`SwDataDefProps.swIsVirtual`                                     | Boolean                        | 0..1      | attr     | This element distinguishes virtual objects. Virtual objects do not appear in the memory, their derivation is much more dependent on other objects and hence they shall have a swDataDependency .                                                                                                                                                                |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=260                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swPointerTargetProps\ _`SwDataDefProps.swPointerTargetProps`                   | SwPointerTargetProps           | 0..1      | aggr     | Specifies that the containing data object is a pointer to another data object.                                                                                                                                                                                                                                                                                  |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=280                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swRecordLayout\ _`SwDataDefProps.swRecordLayout`                               | SwRecordLayout                 | 0..1      | ref      | Record layout for this data object.                                                                                                                                                                                                                                                                                                                             |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=290                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swRefreshTiming\ _`SwDataDefProps.swRefreshTiming`                             | MultidimensionalTime           | 0..1      | aggr     | This element specifies the frequency in which the object involved shall be or is called or calculated. This timing can be collected from the task in which write access processes to the variable run. But this cannot be done by the MCD system.                                                                                                               |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | So this attribute can be used in an early phase to express the desired refresh timing and later on to specify the real refresh timing.                                                                                                                                                                                                                          |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=300                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swTextProps\ _`SwDataDefProps.swTextProps`                                     | SwTextProps                    | 0..1      | aggr     | the specific properties if the data object is a text object.                                                                                                                                                                                                                                                                                                    |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=120                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swValueBlockSize\ _`SwDataDefProps.swValueBlockSize`                           | Numerical                      | 0..1      | attr     | This represents the size of a Value Block                                                                                                                                                                                                                                                                                                                       |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Stereotypes:** atpVariation                                                                                                                                                                                                                                                                                                                                   |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | \ **Tags:**                                                                                                                                                                                                                                                                                                                                                     |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | vh.latestBindingTime=preCompileTime                                                                                                                                                                                                                                                                                                                             |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | xml.sequenceOffset=80                                                                                                                                                                                                                                                                                                                                           |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | swValueBlockSizeMult\ _`SwDataDefProps.swValueBlockSizeMult` (ordered)         | Numerical                      | \*        | attr     | This attribute is used to specify the dimensions of a value block (VAL_BLK) for the case that that value block has more than one dimension.                                                                                                                                                                                                                     |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | The dimensions given in this attribute are ordered such that the first entry represents the first dimension, the second entry represents the second dimension, and so on.                                                                                                                                                                                       |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | For one-dimensional value blocks the attribute swValueBlockSize shall be used and this attribute shall not exist.                                                                                                                                                                                                                                               |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Stereotypes:** atpVariation                                                                                                                                                                                                                                                                                                                                   |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | \ **Tags:**\ vh.latestBindingTime=preCompileTime                                                                                                                                                                                                                                                                                                                |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | unit\ _`SwDataDefProps.unit`                                                   | Unit                           | 0..1      | ref      | Physical unit associated with the semantics of this data object. This attribute applies if no compuMethod is specified. If both units (this as well as via compuMethod) are specified the units shall be compatible.                                                                                                                                            |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=350                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | valueAxisDataType\ _`SwDataDefProps.valueAxisDataType`                         | ApplicationPrimitiveDataType   | 0..1      | ref      | The referenced ApplicationPrimitiveDataType represents the primitive data type of the value axis within a compound primitive (e.g. curve, map). It supersedes CompuMethod, Unit, and BaseType.                                                                                                                                                                  |
   |                                                                                |                                |           |          |                                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                |                                |           |          | **Tags:**\ xml.sequenceOffset=355                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------------+--------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
