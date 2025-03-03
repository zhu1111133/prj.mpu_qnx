
###########################################
TPS Manifest Specification of Log and Trace
###########################################

.. warning::

    This file is reduced to the Log and Trace specific parts! Chapter numbers are
    taken over from original reference document AUTOSAR_TPS_ManifestSpecification.

..
   NOTES:
   - Section "Specification of Manifest" on '#'-level removed to align with other AUTOSAR rst documents.

.. _TPS_ManifestSpecification:

   ========================== =================================
   Document Title             Specification of Manifest
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 713
   Document Classification
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== =================================

   +-------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                 |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                         |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Removal of REST support                                           |
   |            |         |                            | - Rework of signal-to-service conversion                            |
   |            |         |                            | - Rework of raw data stream configuration                           |
   |            |         |                            | - Rework of diagnostic mapping                                      |
   |            |         |                            | - minor corrections / clarifications / editorial changes            |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Remodeling of Phm contribution                                    |
   |            |         |                            | - Reporting of Security Events                                      |
   |            |         |                            | - Support for cryptographic Operations                              |
   |            |         |                            | - Remodeling of Diagnostic Mapping                                  |
   |            |         |                            | - minor corrections / clarifications / editorial changes            |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Overhaul of Signal-to-Service Translation                         |
   |            |         |                            | - Support for Raw Data Streams                                      |
   |            |         |                            | - Support for Vehicle Package                                       |
   |            |         |                            | - Support for Service Versioning                                    |
   |            |         |                            | - Changed Document Status from Final to published                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Introduction of Diagnostic Port Interfaces                        |
   |            |         |                            | - Overhaul of Software Cluster and introduction of Software Package |
   |            |         |                            | - Support for Identity and Access Management                        |
   |            |         |                            | - Network Management Configuration                                  |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Finish introduction of CppImplementationDataType                  |
   |            |         |                            | - Support for optional elements in structures                       |
   |            |         |                            | - Rework configuration of adaptive platform modules                 |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - Time Synchronization                                              |
   |            |         |                            | - DDS Deployment                                                    |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-10-27 | 17-10   | AUTOSAR Release Management | - Optional elements in Service Interfaces                           |
   |            |         |                            | - Interaction with web services                                     |
   |            |         |                            | - Secure Communication                                              |
   |            |         |                            | - Support for interaction with crypto and persistency               |
   |            |         |                            | - Signal-to-Service translation                                     |
   |            |         |                            | - Support for E2E communication                                     |
   |            |         |                            | - Platform Health Management                                        |
   |            |         |                            | - Uploadable Software Package                                       |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-03-31 | 17-03   | AUTOSAR Release Management | - Initial release                                                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+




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

.. _References:

**References**

[_`DOC_EXP_2d_LayeredSoftwareArchitecture`] "Layered Software Architecture"; Publisher: AUTOSAR

[_`DOC_TR_2d_Glossary`] "Glossary"; Publisher: AUTOSAR

[_`DOC_SOA_2d_RM_2d_CS`] "Reference Model for Service Oriented Architecture 1.0"; Publisher: OASIS; URL:
https://www.oasis-open.org/committees/download.php/19679/soa-rm-cs.pdf

[_`DOC_SWS_2d_Persistency`] "Specification of Persistency"; Publisher: AUTOSAR

.. NOTE: URL from AUTOSAR document replaced with a valid URL. Title of document fixed.

[_`DOC_IEEE1003_2e_13_2d_2003`] "IEEE Standard for Information Technology - Standardized Application Environment Profile
(AEP) - POSIX(TM) Realtime and Embedded Application Support"; Publisher: ; URL:
https://standards.ieee.org/ieee/1003.13/3322/

[_`DOC_SWS_2d_IdentityAndAccessManagement`] "Specification of Identity and Access Management"; Publisher: AUTOSAR

[_`DOC_EXP_2d_ARAComAPI`] "Explanation of ara::com API"; Publisher: AUTOSAR

[_`DOC_ISO_2d_10646`] "Information technology -- Universal Coded Character Set (UCS)"; Publisher: ISO; URL:
http://www.iso.org

[_`DOC_PRS_2d_SOMEIPProtocol`] "SOME/IP Protocol Specification"; Publisher: AUTOSAR

[_`DOC_TPS_2d_DiagnosticExtractTemplate`] "Diagnostic Extract Template"; Publisher: AUTOSAR

[_`DOC_SWS_2d_Diagnostics`] "Specification of Diagnostics"; Publisher: AUTOSAR

[_`DOC_SWS_2d_ExecutionManagement`] "Specification of Execution Management"; Publisher: AUTOSAR

[_`DOC_TPS_2d_SecurityExtractTemplate`] "Security Extract Template"; Publisher: AUTOSAR

[_`DOC_SWS_2d_PlatformHealthManagement`] "Specification of Platform Health Management"; Publisher: AUTOSAR

[_`DOC_SWS_2d_TimeSynchronization`] "Specification of Time Synchronization"; Publisher: AUTOSAR

[_`DOC_ISO_2d_13400`] "Road vehicles -- Diagnostic communication over Internet Protocol (DoIP)"; Publisher: ISO; URL:
http://www.iso.org

[_`DOC_PRS_2d_LogAndTraceProtocol`] "Log and Trace Protocol Specification"; Publisher: AUTOSAR

[_`DOC_SWS_2d_Cryptography`] "Specification of Cryptography"; Publisher: AUTOSAR

[_`DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`] "SOME/IP Service Discovery Protocol Specification"; Publisher: AUTOSAR

[_`DOC_DDS_2d_RPC`] "RPC over DDS, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-RPC/1.0

[_`DOC_DDS`] "Data Distribution Service (DDS), Version 1.4"; Publisher: OMG; URL: http://www.omg.org/spec/DDS/1.4

[_`DOC_DDS_2d_XML`] "DDS Consolidated XML Syntax, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-XML

[_`DOC_SWS_2d_E2ELibrary`] "Specification of SW-C End-to-End Communication Protection Library"; Publisher: AUTOSAR

[_`DOC_PRS_2d_E2EProtocol`] "E2E Protocol Specification"; Publisher: AUTOSAR

[_`DOC_DDS_2d_SECURITY`] "DDS Security, Version 1.1"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-SECURITY/1.1

[_`DOC_SWS_2d_CommunicationManagement`] "Specification of Communication Management"; Publisher: AUTOSAR

[_`DOC_TPS_2d_SoftwareComponentTemplate`] "Software Component Template"; Publisher: AUTOSAR

[_`DOC_SWS_2d_SecureOnboardCommunication`] "Specification of Secure Onboard Communication"; Publisher: AUTOSAR

[_`DOC_TPS_2d_SystemTemplate`] "System Template"; Publisher: AUTOSAR

[_`DOC_TPS_2d_GenericStructureTemplate`] "Generic Structure Template"; Publisher: AUTOSAR


**************
1 Introduction
**************

This document contains the specification of the so-called the *Manifest* on the *AUTOSAR adaptive platform*. A
description of the overall modeling approach can be found in section `1.1 Modeling Approach`_. A reference to the
definition of the term *service* is given in section `1.2 The Term Service`_.

The term *Manifest* is used in this specification in the meaning of a formal specification of configuration content.
Please find a more detailed description of the term and the implications for the *AUTOSAR adaptive platform* in
section **2 Big Picture of Manifest Definition**.

Please note that the content of the document (despite the name) extends to the description of design elements necessary
to develop software for the *AUTOSAR adaptive platform*.

The design-related modeling mainly is focused on the development of application software on the *AUTOSAR adaptive
platform* as well as the connection between application and diagnostics and is described in detail\ [#d1e1242]_ in
section `3 Application Design`_ and section **4 Diagnostic Design**.

Section **5 System Design**, in particular, describes the big picture of *AUTOSAR classic platform* and *AUTOSAR adaptive
platform* communicating via service-oriented communication.

Section **7 Machine Manifest** describes the options for configuring a machine by means of a
*manifest*.

Section **8 Execution Manifest** represents that counterpart to section `3 Application
Design`_ on deployment level, it describes the content of the so-called *execution manifest*.

Section `9 Platform Module Development`_ contains a string of sub-sections that explain the manifest content of platform
module functionality.

Section **10 Service Instance Manifest** provides a detailed description of how
service-oriented communication shall be configured on *manifest* level.

Section **11 Raw Data Stream Manifest** describes the deployment modeling for raw data stream communication.

Section **12 Signal-based communication** explains how signal-based communication can be transformed into service-oriented
communication and vice versa in order to participate in the communication between ECUs on the *AUTOSAR classic
platform*.

Section **13 Cross-FunctionalCluster interaction** explains the modeling of interactions among functional clusters in the
AUTOSAR stack.

Section **14 Software Distribution** describes the idea behind and the configuration of
the concept of an uploadable software package.

Finally, section **15 Interoperability between Classic Platform and Adaptive Platform** makes some remarks about the
interaction of the *AUTOSAR adaptive platform* with software on the *AUTOSAR adaptive platform*.

1.1 Modeling Approach
=====================

The *AUTOSAR adaptive platform* has been introduced when the *AUTOSAR classic platform* was already a stable and
well-established standard in the automotive domain.

And yet, the *AUTOSAR adaptive platform* is no successor of the *AUTOSAR classic platform*. Both platforms complement
each other for specific use cases that can be better implemented by one or the other platform.

In this situation, two possible approaches for modeling on the *AUTOSAR adaptive platform* could have been taken:

- The *AUTOSAR adaptive platform* is based on different principles than the *AUTOSAR classic platform*, and hence the
  modeling approach could also **decouple from the canon of the AUTOSAR classic platform as much as possible** to
  advertise the fact that the two platforms have different purposes.

  Consequentially, even if specific model elements have clear counterparts in the respective other platform, use a
  different terminology to not confuse the users of both platforms.
- Despite the undeniable differences between the two platforms, there is still a significant number of striking
  similarities that strongly encourage the **usage of existing modeling concepts** from the *AUTOSAR classic platform*,
  especially from the specification of the AUTOSAR Software-Component Template [`DOC_TPS_2d_SoftwareComponentTemplate`_],
  as much as possible.

  Consequentially, the conclusion is to use the identical meta-classes for similar purposes on both platforms. It will
  then be necessary to extend some of the affected meta-classes platform specific where applicable and add constraints
  that clarify the platform-specific usage of the mentioned extensions.

Without further ado, the modeling approach for the *AUTOSAR adaptive platform* follows the second alternative.

This means, for example, that a piece of application software on the *AUTOSAR adaptive platform* shall be represented
by an **SwComponentType**. This includes the definition of **CompositionSwComponentType** 's that in turn aggregate
**SwComponentPrototype** 's typed by e.g. (in case of the *AUTOSAR adaptive
platform*\ ) **AdaptiveApplicationSwComponentType** 's.

The reuse of existing model-elements for the definition of the meta-model for the *AUTOSAR adaptive platform* has the
side effect that the descriptions of existing model elements may contain references to technical details that only make
sense on the *AUTOSAR classic platform*.

After all, the model elements were created when only the *AUTOSAR classic platform* existed.

These references shall be taken with a grain of salt. It is expected that readers can abstract from those details and
extract the aspects of these model elements that create relevance for the description of the *AUTOSAR adaptive
platform*.


1.2 The Term Service
====================

It is essential to keep in mind that the term *service* is frequently used within this document in particular and the
*AUTOSAR adaptive platform* in general.

This usage has its reasons despite the fact that the meaning of the term *service* on the *AUTOSAR adaptive platform*
collides with other meanings used within AUTOSAR.

In summary, the following meaning of the term *service* exist in the scope of AUTOSAR:

- The Term *service* is used in the layered software architecture [`DOC_EXP_2d_LayeredSoftwareArchitecture`_] to denote the
  highest layer of the AUTOSAR software architecture that interacts with the application. In this context, model elements
  like **ServiceSwComponentType** , **SwcServiceDependency** , **ServiceNeeds** , or
  **PortInterface**. *isService* have been created on the *AUTOSAR classic platform*.
- The term *service* is used to express that information is related or required in a workshop where a car is
  **serviced**. In this context, *service-only diagnostic trouble codes* (DTC) are defined.
- The term *service* is used to describe the handling of **diagnostic services**, e.g. UDS service
  *ReadDataByIdentifier*, for the communication between a diagnostic tester and a diagnostic stack on an (AUTOSAR) ECU.
- the term *service* is used in the meaning defined by the **service-oriented architecture**
  (SOA) [`DOC_SOA_2d_RM_2d_CS`_]. This meaning has the strongest relation to the usage of the term *service* on the
  *AUTOSAR adaptive platform*.


1.3 Terms and Abbreviations
===========================

The main list of terms and abbreviations are defined in [`DOC_TR_2d_Glossary`_]. The following table contains the list of
terms and abbreviations used in the scope of this document which are not already defined in [`DOC_TR_2d_Glossary`_] along
with the spelled-out meaning of each of the abbreviations.


.. _table_3a_List_of_abbreviations:

   +----------------+-----------------------------------------------------------------+
   | *Abbreviation* | *Meaning*                                                       |
   +================+=================================================================+
   | AES            | Advanced Encryption Standard                                    |
   +----------------+-----------------------------------------------------------------+
   | ATP            | AUTOSAR Template Profile                                        |
   +----------------+-----------------------------------------------------------------+
   | ARXML          | AUTOSAR XML                                                     |
   +----------------+-----------------------------------------------------------------+
   | CTM            | Counter Mode                                                    |
   +----------------+-----------------------------------------------------------------+
   | DDS            | Data Distribution Service                                       |
   +----------------+-----------------------------------------------------------------+
   | DES            | Data Encryption Standard                                        |
   +----------------+-----------------------------------------------------------------+
   | DM             | Diagnostic Manager                                              |
   +----------------+-----------------------------------------------------------------+
   | DTC            | Diagnostic Trouble Code                                         |
   +----------------+-----------------------------------------------------------------+
   | ECB            | Electronic Code Book                                            |
   +----------------+-----------------------------------------------------------------+
   | ECC            | Elliptic Curve Cryptography                                     |
   +----------------+-----------------------------------------------------------------+
   | ECDSA          | Elliptic Curve Digital Signature Algorithm                      |
   +----------------+-----------------------------------------------------------------+
   | ECIES          | Elliptic Curve Integrated Encryption Scheme                     |
   +----------------+-----------------------------------------------------------------+
   | EDDSA          | Edwards-Curve Digital Signature Algorithm                       |
   +----------------+-----------------------------------------------------------------+
   | FQDN           | Fully-Qualified Domain Name                                     |
   +----------------+-----------------------------------------------------------------+
   | GCM            | Galios/Counter Mode                                             |
   +----------------+-----------------------------------------------------------------+
   | HMAC           | Hash-based Message Authentication Code                          |
   +----------------+-----------------------------------------------------------------+
   | HTTP           | Hypertext Transport Protocol                                    |
   +----------------+-----------------------------------------------------------------+
   | ID             | Identifier                                                      |
   +----------------+-----------------------------------------------------------------+
   | IP             | Internet Protocol                                               |
   +----------------+-----------------------------------------------------------------+
   | ISO            | International Standardization Organization                      |
   +----------------+-----------------------------------------------------------------+
   | JSON           | JavaScript Object Notation\ _`JSON`                             |
   +----------------+-----------------------------------------------------------------+
   | LAN            | Local Area Network                                              |
   +----------------+-----------------------------------------------------------------+
   | MAC            | Media Access Control                                            |
   +----------------+-----------------------------------------------------------------+
   | MAC            | Message Authentication Code                                     |
   +----------------+-----------------------------------------------------------------+
   | MD             | Message Digest                                                  |
   +----------------+-----------------------------------------------------------------+
   | MTU            | Maximum Transmission Unit                                       |
   +----------------+-----------------------------------------------------------------+
   | NM             | Network Management                                              |
   +----------------+-----------------------------------------------------------------+
   | NV             | Non-Volatile                                                    |
   +----------------+-----------------------------------------------------------------+
   | PHM            | Platform Health Management                                      |
   +----------------+-----------------------------------------------------------------+
   | PKCS           | Public Key Cryptography Standards                               |
   +----------------+-----------------------------------------------------------------+
   | POSIX          | Portable Operating System Interface                             |
   +----------------+-----------------------------------------------------------------+
   | PSK            | Pre-Shared Key                                                  |
   +----------------+-----------------------------------------------------------------+
   | ROM            | Read-Only Memory                                                |
   +----------------+-----------------------------------------------------------------+
   | RSA            | Cryptographic approach according to Rivest, Shamir, and Adleman |
   +----------------+-----------------------------------------------------------------+
   | SD             | Service Discovery                                               |
   +----------------+-----------------------------------------------------------------+
   | SDG            | Special Data Group                                              |
   +----------------+-----------------------------------------------------------------+
   | SHA            | Secure Hash Algorithm                                           |
   +----------------+-----------------------------------------------------------------+
   | SOME/IP        | Scalable service-Oriented MiddlewarE over IP                    |
   +----------------+-----------------------------------------------------------------+
   | SWC            | Software Component                                              |
   +----------------+-----------------------------------------------------------------+
   | TLS            | Transport Layer Security                                        |
   +----------------+-----------------------------------------------------------------+
   | TLV            | Tag Length Value                                                |
   +----------------+-----------------------------------------------------------------+
   | TTL            | Time to Live                                                    |
   +----------------+-----------------------------------------------------------------+
   | UDS            | Unified Diagnostic Services                                     |
   +----------------+-----------------------------------------------------------------+
   | UML            | Unified Modeling Language                                       |
   +----------------+-----------------------------------------------------------------+
   | URI            | Uniform Resource Identifier\ _`URI`                             |
   +----------------+-----------------------------------------------------------------+
   | URL            | Uniform Resource Locator\ _`URL`                                |
   +----------------+-----------------------------------------------------------------+
   | UUID           | Universally Unique Identifier\ _`UUID`                          |
   +----------------+-----------------------------------------------------------------+
   | VLAN           | Virtual Local Area Network\ _`VLAN`                             |
   +----------------+-----------------------------------------------------------------+
   | VSA            | Variable Size Array                                             |
   +----------------+-----------------------------------------------------------------+

Technical terms are typeset in mono spaced font, e.g. :ref:`PortPrototype<ARMetaClass_PortPrototype>`. As a general
rule, plural forms of technical terms are created by adding "s" to the singular form, e.g.
:ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s. By this means the document resembles terminology used in the
AUTOSAR XML Schema.

This document contains constraints in textual form that are distinguished from the rest of the text by a unique
numerical constraint ID, a headline, and the actual constraint text starting after the \ :math:`\lceil` character and
terminated by the \ :math:`\rfloor` character.

The purpose of these constraints is to literally constrain the interpretation of the AUTOSAR meta-model such that it is
possible to detect violations of the standardized behavior implemented in an instance of the meta-model (i.e. on M1
level).

Makers of AUTOSAR tools are encouraged to add the numerical ID of a constraint that corresponds to an M1 modeling issue
as part of the diagnostic message issued by the tool.

The attributes of the classes introduced in this document are listed in form of class tables. They have the form shown
in the example of the top-level element AUTOSAR:

Please note that constraints are not supposed to be enforceable at any given time in an AUTOSAR workflow. During the
development of a model, constraints may legitimately be violated because an incomplete model will obviously show
inconsistencies.

However, at specific points in the workflow, constraints shall be enforced as a safeguard against misconfiguration.

The points in the workflow where constraints shall be enforced, sometimes also known as the “binding time” of the
constraint, are different for each model category, e.g. on the classic platform, the constraints defined for
software-components are typically enforced prior to the generation of the RTE while the constraints against the
definition of an Ecu extract shall be applied when the Ecu configuration for the Com stack is created.

For each document, possible binding times of constraints are defined and the binding times are typically mentioned in
the constraint themselves to give a proper orientation for implementers of AUTOSAR authoring tools.

Let **AUTOSAR** be an example of a typical class table. The first rows in the table have the
following meaning:

**Class**: The name of the class as defined in the UML model.

**Package**: The UML package the class is defined in. This is only listed to help locating the class in the overall
meta model.

**Note**: The comment the modeler gave for the class (class note). Stereotypes and UML tags of the class are also
denoted here.

**Base Classes**: If applicable, the list of direct base classes.

The headers in the table have the following meaning:

**Attribute**: The name of an attribute of the class. Note that AUTOSAR does not distinguish between class attributes
and owned association ends.

**Type**: The type of an attribute of the class.

**Mul.**: The assigned multiplicity of the attribute, i.e. how many instances of the given data type are associated
with the attribute.

**Kind**: Specifies, whether the attribute is aggregated in the class (\ ``aggr``  aggregation), an UML attribute in
the class (\ ``attr``  primitive attribute), or just referenced by it (\ ``ref``  reference). Instance references are
also indicated (\ ``iref``  instance reference) in this field.

**Note**: The comment the modeler gave for the class attribute (role note). Stereotypes and UML tags of the class are
also denoted here.

Please note that the chapters that start with a letter instead of a numerical value represent the appendix of the
document. The purpose of the appendix is to support the explanation of certain aspects of the document and does not
represent binding conventions of the standard.

The verbal forms for the expression of obligation specified in [TPS_STDT_00053] shall be used to indicate requirements,
see Standardization Template, chapter Support for Traceability ( **DOC_TPS_2d_StandardizationTemplate** ).

The representation of requirements in AUTOSAR documents follows the table specified in [TPS_STDT_00078], see
Standardization Template, chapter Support for Traceability ( **DOC_TPS_2d_StandardizationTemplate** ).


********************
3 Application Design
********************

.. _chap_3a_applicationDesignOverview:

3.1 Overview
============

This chapter describes all design-related modeling that applies to the creation of application software on the *AUTOSAR
adaptive platform*.

This also extends to extensions of existing modeling used on the *AUTOSAR classic platform*, e.g. the introduction of
new values of the attribute Identifiable.category.

In particular, this section of the document focuses on the following aspects:

- Definition of a dedicated subclass of SwComponentType for the *AUTOSAR adaptive platform* (section **3.2 Software
  Component** )
- Definition of data types specifically for the *AUTOSAR adaptive platform* (section **3.3 Data Type** )
- Service interface as the pivotal element for service-oriented communication (section **3.4 Service Interface** )
- Definition of domain-specific PortInterfaces, e.g. for diagnostics (section **3.10 Diagnostic Interface** ), PHM
  (section **3.9 Platform Health Management Interface** ), persistency (section **3.7 Persistency Interface** ), crypto
  (section **3.11 Crypto Interfaces** ).
- Service interface mapping as a mediator between internal and external communication (section **3.6 Service Interface
  Mapping** )
- Service interface **element** mapping as a mediator between internal and external communication (section **3.6 Service
  Interface Element Mapping** )
- Aspects of the fine-grained configuration of interaction with the \`\`outside world'' from the perspective of the
  inside of a software-component (section **3.15 Interaction Endpoint for Application** )
- Executable as the smallest executable unit (section **3.16 Executable** )
- Handling of optional elements in data structures, see section **3.17 Optional Members in complex Data Structures**
- Configuration of transformation properties (section **3.18 Serialization Properties** )
- Description of how to front-load the configuration of a Process by means of ProcessDesign, see section **3.19 Process
  Design**.
- Description of the design-level IAM configuration by means of the GrantDesign, see section **3.20 Grant Design**


3.14 Log and Trace Interface
============================

.. _chap_3a_LogInterfaceOverview:

On the *AUTOSAR adaptive platform*, a dedicated :ref:`PortInterface<ARMetaClass_PortInterface>` named :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` is defined for the interaction of application-layer software with the AUTOSAR Logging and Tracing Functional Cluster.

.. _Table__AR_MetaModel_LogAndTraceInterface:

   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **LogAndTraceInterface**\ _`ARMetaClass_LogAndTraceInterface`                                                                                                                                                                                                                                                                                                |
   +===============+==============================================================================================================================================================================================================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                                                                                                                                                     |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class provides the ability to implement a PortInterface for support of Logging or Tracing.                                                                                                                                                                                                                                                         |
   |               |                                                                                                                                                                                                                                                                                                                                                              |
   |               | **Tags:**                                                                                                                                                                                                                                                                                                                                                    |
   |               |                                                                                                                                                                                                                                                                                                                                                              |
   |               | atp.Status=draft                                                                                                                                                                                                                                                                                                                                             |
   |               |                                                                                                                                                                                                                                                                                                                                                              |
   |               | atp.recommendedPackage=PortInterfaces                                                                                                                                                                                                                                                                                                                        |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`PortInterface<ARMetaClass_PortInterface>`, :ref:`Referrable<ARMetaClass_Referrable>` |
   +---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                                                                                                                                                                                                                                                   | **Mult.** | **Kind** | **Note** |
   +---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                                                                                                                                                                                                                                                         | --        | --       | --       |
   +---------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+----------+

.. _`Specification of the LogAndTraceInterface`:

.. figure:: images/AR_MetaModel_DOC_LogAndTraceInterface.png

   Specification of the :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>`


.. sw_req:: Semantics of LogAndTraceInterface
   :id: TPS_MANI_03284
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-DLT-DAEMON,
      SC_LOG_DLT_MGR,
      CFG_LOG_DAEMON

   Each :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` is able to forward logging information onto the external Dlt Log Viewer.

   (``RS_MANI_00037``)

   .. verify:: Verify forwarding of log information to an external DLT Client
      :id: VC_TPS_MANI_03284

      - In Configuration:
         1. Configure a LogAndTraceInterface with all required attributes
         2. Configure a RPort, map the previously defined interface
         3. Create a DltLogSinkToPortPrototypeMapping element, to connect the created interface above to the test process
            via the deployed executable

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application, connect to the defined communication endpoint
         3. Verify the reception of DLT log messages on the connected DLT Client application


.. sw_req:: PPortPrototype is not allowed to be typed by LogAndTraceInterface
   :id: CONSTR_5290
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   A :ref:`PPortPrototype<ARMetaClass_PPortPrototype>` is not allowed to reference a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` in the role `PPortPrototype.providedInterface`_.

Please note that the mapping of an :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` to a :ref:`DltLogSink<ARMetaClass_DltLogSink>` is described in the deployment model in chapter :ref:`Relation between design and deployment<chap_3a_LogAndTraceDesignDeploymentMapping>`.


.. sw_req:: Allowed usage of PortPrototype.PortPrototype.logAndTraceMessageCollectionSet
   :id: CONSTR_5291
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   Only a :ref:`PortPrototype<ARMetaClass_PortPrototype>` that is typed by a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` is allowed to reference a :ref:`LogAndTraceMessageCollectionSet<ARMetaClass_LogAndTraceMessageCollectionSet>` in the role `PortPrototype.logAndTraceMessageCollectionSet`_.


.. sw_req:: Semantics of PortPrototype.PortPrototype.logAndTraceMessageCollectionSet
   :id: TPS_MANI_03285
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   With the :ref:`PortPrototype<ARMetaClass_PortPrototype>`.\ `PortPrototype.logAndTraceMessageCollectionSet`_ reference it is possible to describe at application design time a collection of Log or Trace messages that will be used by the application.

   (``RS_MANI_00023``)


*****************************
9 Platform Module Development
*****************************

The model of platform modules and their instantiation has two major use-cases:

- provide dedicated attributes to configure the platform modules
- define the potential start of the module's executable as process.

The two use-cases are combined in one modeling approach: the Machine.Machine.moduleInstantiation, which collects
sub-classes of AdaptiveModuleInstantiation. This modeling approach boils down to the variety of platform module models
found in this chapter.

The OsModuleInstantiation defines several attributes to be configured for the *Os*, however the OsModuleInstantiation
is the only AdaptiveModuleInstantiation where it is not possible to map it to a Process model element.

Of course there will be *processes* running the *Os* on the Machine anyway, however, these *processes* are not modeled.

Then there is the scenario where dedicated sub-classes of NonOsModuleInstantiation exist. Here the specific attributes
are provided individually per sub-class, e.g. NmInstantiation or LogAndTraceInstantiation.

Those NonOsModuleInstantiations are independent from the startup behavior implementation. If a stack implementation
decides to implement a specific functional cluster in a dedicated Process, then the specific NonOsModuleInstantiation
will also be part of a ProcessToMachineMapping.

But, if the stack implementation decides to implement a specific functional cluster as a library (or make the
functionality part of another functional cluster), then the specific NonOsModuleInstantiation just defines the
configuration values for that functionality and does not explicitly take part in a ProcessToMachineMapping.

Another scenario is a rather distributed nature of a functional cluster, where there is no need to provide centralized
configuration means. This is applicable for example to PersistencyDeployment or PlatformHealthManagementContribution.

The functional behavior of the functional cluster is determined by the sum of several contributions. There is no single
configuration entity provided.

Nevertheless, if a stack implementation decides to implement such a distributed functional cluster as a single
Executable, the GenericModuleInstantiation can be used to define the startup behavior for a specific machine.

The configuration settings for individual Adaptive Autosar modules are covered by specializations of the abstract class
AdaptiveModuleInstantiation.

.. _`Adaptive Autosar Module Configuration`:

.. figure:: images/AR_Metamodel_DOC_AdaptiveModuleImplementation.png

   Adaptive Autosar Module Configuration


.. _Table__AR_MetaModel_AdaptiveModuleInstantiation:

   +----------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **AdaptiveModuleInstantiation**\ _`ARMetaClass_AdaptiveModuleInstantiation` (abstract)                                                   |
   +================+==========================================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                                           |
   +----------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class defines the abstract attributes for the configuration of an adaptive autosar module instance on a specific machine.      |
   |                |                                                                                                                                          |
   |                | **Tags:**\ atp.Status=draft                                                                                                              |
   +----------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**       | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`              |
   +----------------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** | **NonOsModuleInstantiation**, **OsModuleInstantiation**                                                                                  |
   +----------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------+
   | **Attribute**  | **Type**  | **Mult.** | **Kind** | **Note**                                                                                              |
   +----------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------+
   | --             | --        | --        | --       | --                                                                                                    |
   +----------------+-----------+-----------+----------+-------------------------------------------------------------------------------------------------------+

Each Adaptive Autosar module other than OS can be assigned to a Process with the ProcessToMachineMapping.


Please note that the model relation described in **CONSTR_1490** is sketched in Figure `Adaptive Autosar Module
Configuration`_.

The meta-class GenericModuleInstantiation can be used to define configuration settings of generic modules and modules
that are not standardized by AUTOSAR. Different modules are distinguishable by the Identifiable.category attribute.

Please note that both elements are Identifiable and therefore are able to describe special data (AdminData.sdg), by
which means it is possible to define generic custom settings that are not represented by the standard model. For more
information, please refer to the AUTOSAR Generic Structure Template [`DOC_TPS_2d_GenericStructureTemplate`_].

.. _Table__AR_MetaModel_GenericModuleInstantiation:

   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **GenericModuleInstantiation**\ _`ARMetaClass_GenericModuleInstantiation`                                                                                        |
   +===============+==================================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::AdaptiveModuleImplementation                                                                   |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class defines the attributes for the generic module configuration on a specific machine.                                                               |
   |               |                                                                                                                                                                  |
   |               | Different modules are distinguishable by the category attribute. This element can also be used to                                                                |
   |               |                                                                                                                                                                  |
   |               | describe modules that are not standardized by AUTOSAR.                                                                                                           |
   |               |                                                                                                                                                                  |
   |               | **Tags:**\ atp.Status=draft                                                                                                                                      |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,   |
   |               |                                                                                                                                                                  |
   |               | **NonOsModuleInstantiation**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                          |
   +---------------+------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute** | **Type**   | **Mult.** | **Kind** | **Note**                                                                                                                     |
   +---------------+------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------+
   | --            | --         | --        | --       | --                                                                                                                           |
   +---------------+------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------+



9.6 Log and Trace Module Configuration
======================================

The Log and Trace functionality in AUTOSAR supports the monitoring of applications and provides means to forward logging information onto the communication bus, the console, or to the file system.

The logging information is put into a standardized delivery and presentation format that is described in more detail in the Log and Trace Protocol specification `DOC_PRS_2d_LogAndTraceProtocol`_. The format contains meta-data that identifies for example the application that produces the logging information.

This chapter describes settings that are available in the Machine Manifest to configure the logging framework and defines the relation between the application design and the deployment model.

Please note that the modeling elements described in this chapter are using elements from the Log And Trace Extract Template that defines a AUTOSAR platform independent format for description of log and trace messages and the source that produces these log and trace messages.

.. _fig_3a_AR_Metamodel_DOC_LogAndTrace:

.. figure:: images/AR_Metamodel_DOC_LogAndTrace.png
   
   Log and Trace module configuration


.. _chap_3a_LogDeploymentOverview:

9.6.1 Log and Trace deployment
------------------------------

.. sw_req:: Machine-specific configuration settings for the Log and Trace functional cluster
   :id: TPS_MANI_03162
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-DLT-DAEMON,
      SC_LOG_DLT_MGR,
      CFG_LOG_MACHINE

   The :ref:`Machine<ARMetaClass_Machine>`-specific configuration settings for the Log and Trace functional cluster are collected in :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`.

   (``RS_MANI_00023``)

   .. verify:: Verify that all Machine-specific configuration is part of the LogAndTraceInstantiation
      :id: VC_TPS_MANI_03162

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes
         2. Configure an executable and map it to the Machine
         3. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related
            DltExtract elements

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application, connect to the defined communication endpoint
         3. Verify during the configuration read with internal log prints that all Machine-specific configuration data
            can be accessed inside :need:`SB_LOG-DLT-DAEMON` via the :need:`CFG_LOG_MACHINE` file


.. sw_req:: Assignment of a Dlt Ecu Identifier to a LogAndTraceInstantiation
   :id: TPS_MANI_03282
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-DLT-DAEMON,
      SC_LOG_DLT_MGR,
      CFG_LOG_MACHINE

   The :ref:`Machine<ARMetaClass_Machine>` is represented in the Log And Trace Extract by the :ref:`DltEcu<ARMetaClass_DltEcu>` that is referenced from the :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` in the role `LogAndTraceInstantiation.dltEcu`_. The referenced :ref:`DltEcu<ARMetaClass_DltEcu>` defines the `DltEcu.ecuId`_ that is transported in the standard header of the log and trace message.

   (``RS_MANI_00023``)

   .. verify:: Verify that the DLT ECU configuration parameter is part of the LogAndTraceInstantiation
      :id: VC_TPS_MANI_03282

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes
         2. Configure an executable and map it to the Machine
         3. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related
            DltExtract elements including the ``DltEcu`` value

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application, connect to the defined communication endpoint
         3. Verify during the configuration read with internal log prints that the configured the ``DltEcu`` value is
            available in the :need:`CFG_LOG_MACHINE` file as part of the LogAndTraceInstantiation data


.. _Table__AR_MetaModel_LogAndTraceInstantiation:
   
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                      | **LogAndTraceInstantiation**\ _`ARMetaClass_LogAndTraceInstantiation`                                                                                                                                                                                                                  |
   +================================================================+========================================================================================================================================================================================================================================================================================+
   | **Package**                                                    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                                          |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                       | This meta-class defines the attributes for the Log&Trace configuration on a specific machine.                                                                                                                                                                                          |
   |                                                                |                                                                                                                                                                                                                                                                                        |
   |                                                                | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                            |
   +----------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                       | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`        |
   |                                                                |                                                                                                                                                                                                                                                                                        |
   |                                                                | ARObject, :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`NonOsModuleInstantiation<ARMetaClass_NonOsModuleInstantiation>`, :ref:`Referrable<ARMetaClass_Referrable>`        |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                  | **Type**                                              | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | dltEcu\ _`LogAndTraceInstantiation.dltEcu`                     | :ref:`DltEcu<ARMetaClass_DltEcu>`                     | 0..1      | ref      | Reference to the Ecu representation in the Log And Trace Extract.                                                                                                                                       |
   |                                                                |                                                       |           |          |                                                                                                                                                                                                         |
   |                                                                |                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | logSink\ _`LogAndTraceInstantiation.logSink`                   | :ref:`DltLogSink<ARMetaClass_DltLogSink>`             | \*        | ref      | Reference to output sinks for log or trace messages that are produced on the Machine.                                                                                                                   |
   |                                                                |                                                       |           |          |                                                                                                                                                                                                         |
   |                                                                |                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | sessionIdSupport\ _`LogAndTraceInstantiation.sessionIdSupport` | Boolean                                               | 0..1      | attr     | This attribute defines whether the sessionId is used or not.                                                                                                                                            |
   |                                                                |                                                       |           |          |                                                                                                                                                                                                         |
   |                                                                |                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | timeBaseResource\ _`LogAndTraceInstantiation.timeBaseResource` | :ref:`TimeBaseResource<ARMetaClass_TimeBaseResource>` | 0..1      | ref      | This reference is used to describe to which time base the Log and Trace module has access. From the Time Base Resource the Log and Trace module gets the needed information to generate the time stamp. |
   |                                                                |                                                       |           |          |                                                                                                                                                                                                         |
   |                                                                |                                                       |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +----------------------------------------------------------------+-------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. sw_req:: Existence of LogAndTraceInstantiation.LogAndTraceInstantiation.dltEcu
   :id: CONSTR_5275
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   For each :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` the reference to :ref:`DltEcu<ARMetaClass_DltEcu>` in the role `LogAndTraceInstantiation.dltEcu`_ shall exist at the time when the creation of the manifest is finished.


.. sw_req:: Existence of LogAndTraceInstantiation.LogAndTraceInstantiation.logSink
   :id: CONSTR_5276
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.
   
   Each :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` shall reference at least one :ref:`DltLogSink<ARMetaClass_DltLogSink>` in the role `LogAndTraceInstantiation.logSink`_ at the time when the creation of the manifest is finished.


.. sw_req:: Configuration of log and trace sinks
   :id: TPS_MANI_03274
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SB_LOG-DLT-DAEMON,
      SC_LOG_CONFIG,
      SC_LOG_CORE,
      CFG_LOG_PROCESS,
      CFG_LOG_DAEMON

   The output sinks for log or trace messages that are produced on the :ref:`Machine<ARMetaClass_Machine>` are defined by :ref:`DltLogSink<ARMetaClass_DltLogSink>`\ s that are referenced in the role `LogAndTraceInstantiation.logSink`_ from the :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>`.

   (``RS_MANI_00023``)

   .. verify:: Verify that the configured DltLogSink elements and their attributes are accessible and read by the middleware
      :id: VC_TPS_MANI_03274

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure multiple DltLogSink elements with the appropriate attribute values, each denoting an output destination
            for the generated log messages and map them to the previously added DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application, connect to the defined communication endpoint
         3. Verify during test execution that the configured DltLogSinks and their attributes are correctly read out during
            initialization via internal prints & the log messages are received at the configured output destinations


.. _Table__AR_MetaModel_DltLogSink:
   
   +------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **DltLogSink**\ _`ARMetaClass_DltLogSink`                                                                                                                                                                                                                                                                                  |
   +============================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                                                                              |
   +------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | The meta-class defines the output sink for DltLogMessages                                                                                                                                                                                                                                                                  |
   |                                                            |                                                                                                                                                                                                                                                                                                                            |
   |                                                            | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                            |                                                                                                                                                                                                                                                                                                                            |
   |                                                            | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                            |                                                                                                                                                                                                                                                                                                                            |
   |                                                            | atp.recommendedPackage=DltLogSinks                                                                                                                                                                                                                                                                                         |
   +------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                        |
   |                                                            |                                                                                                                                                                                                                                                                                                                            |
   |                                                            | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>` |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                                                                                                                  | **Mult.** | **Kind** | **Note**                                                                                                                                |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | bufferOutput\ _`DltLogSink.bufferOutput`                   | Boolean                                                                                                                                                   | 0..1      | attr     | This attribute defines whether a buffer is used in case that the output sink is the console.                                            |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | defaultLogThreshold\ _`DltLogSink.defaultLogThreshold`     | :ref:`LogTraceDefaultLogLevelEnum<ARMetaClass_LogTraceDefaultLogLevelEnum>`                                                                               | 0..1      | attr     | This attribute allows to set a log level Threshold for Log Level filtering.                                                             |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | defaultTraceState\ _`DltLogSink.defaultTraceState`         | Boolean                                                                                                                                                   | 0..1      | attr     | This attributes defines the default trace status.                                                                                       |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | endpointConfiguration\ _`DltLogSink.endpointConfiguration` | :ref:`PlatformModuleEthernetEndpointConfiguration<ARMetaClass_PlatformModuleEthernetEndpointConfiguration>`                                               | 0..1      | ref      | Network configuration (Protocol, Port, IP Address) for transmission of dlt messages on a specific VLAN.                                 |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | logChannelId\ _`DltLogSink.logChannelId`                   | String                                                                                                                                                    | 0..1      | attr     | This attribute identifies the LogChannel for usage within the Log And Trace protocol.                                                   |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | nonVerboseMode\ _`DltLogSink.nonVerboseMode`               | Boolean                                                                                                                                                   | 0..1      | attr     | This attribute defines whether this DltLogSink supports non-Verbose Dlt messages. If disabled only verbose mode messages shall be used. |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | path\ _`DltLogSink.path`                                   | UriString                                                                                                                                                 | 0..1      | attr     | This attribute defines the path to the file that is used as output sink.                                                                |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+
   | queueSize\ _`DltLogSink.queueSize`                         | PositiveInteger                                                                                                                                           | 0..1      | attr     | Length of the queue (in which messages can be stored before processing) in the unit "Log message".                                      |
   |                                                            |                                                                                                                                                           |           |          |                                                                                                                                         |
   |                                                            |                                                                                                                                                           |           |          | **Tags:**\ atp.Status=draft                                                                                                             |
   +------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_LogTraceDefaultLogLevelEnum:
   
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                 | **LogTraceDefaultLogLevelEnum**\ _`ARMetaClass_LogTraceDefaultLogLevelEnum`                                      |
   +=================================================+==================================================================================================================+
   | **Package**                                     | M2::AUTOSARTemplates::SystemTemplate::Dlt                                                                        |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | **Note**                                        | This enum defines available log&trace log levels that may be used to define the severity level of a log message. |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | **Literal**                                     | **Description**                                                                                                  |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | debug\ _`LogTraceDefaultLogLevelEnum.debug`     | Detailed information for programmers                                                                             |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=4                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | error\ _`LogTraceDefaultLogLevelEnum.error`     | Error with impact to correct functionality                                                                       |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=1                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | fatal\ _`LogTraceDefaultLogLevelEnum.fatal`     | Fatal error                                                                                                      |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=0                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | info\ _`LogTraceDefaultLogLevelEnum.info`       | High level information                                                                                           |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=3                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | off\ _`LogTraceDefaultLogLevelEnum.off`         | logging is turned off                                                                                            |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=6                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | verbose\ _`LogTraceDefaultLogLevelEnum.verbose` | Verbose debug message                                                                                            |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=5                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+
   | warn\ _`LogTraceDefaultLogLevelEnum.warn`       | Warning if correct behavior cannot be ensured                                                                    |
   |                                                 |                                                                                                                  |
   |                                                 | **Tags:**\ atp.EnumerationLiteralIndex=2                                                                         |
   +-------------------------------------------------+------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Standardized values for attribute DltLogSink.Identifiable.category
   :id: TPS_MANI_03283
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   AUTOSAR reserves the following values for attribute :ref:`DltLogSink<ARMetaClass_DltLogSink>`.\ `Identifiable.category`_:

   - `DLT_LOGSINK_REMOTE`_
   - `DLT_LOGSINK_DLT`_
   - `DLT_LOGSINK_FILE`_
   - `DLT_LOGSINK_CONSOLE`_

   (``RS_MANI_00023``)

   
.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_REMOTE
   :id: TPS_MANI_02384
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SB_LOG-DLT-DAEMON,
      SC_LOG_CONFIG,
      SC_LOG_MSG_HANDLER,
      CFG_LOG_PROCESS,
      CFG_LOG_DAEMON,
      CFG_LOG_MACHINE

   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ *DLT_LOGSINK_REMOTE*\ _`DLT_LOGSINK_REMOTE` provides means to forward logging information to a Dlt log channel defined by `DltLogSink.logChannelId`_.

   (``RS_MANI_00023``)
   
   .. verify:: Verify the reception of log messages in a remote DLT Client when configured
      :id: VC_TPS_MANI_02384

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure a DltLogSink element with the ``DLT_LOGSINK_REMOTE`` attribute set and map it to the previously added
            DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application, connect to the defined communication endpoint
         3. Verify the reception of DLT log messages on the connected DLT Client application


.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_DLT
   :id: TPS_MANI_02385
   :status: rejected
   :reject_reason: This requirement is not supported by middleware since the DLT multi-node setup is not well specified in AUTOSAR Adaptive.
   
   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ *DLT_LOGSINK_DLT*\ _`DLT_LOGSINK_DLT` provides means to forward logging information onto on a specific VLAN configured by `DltLogSink.endpointConfiguration`_ via a Dlt log channel defined by `DltLogSink.logChannelId`_.
   
   (``RS_MANI_00023``)


.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_FILE
   :id: TPS_MANI_02386
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SB_LOG-DLT-DAEMON,
      SC_LOG_CONFIG,
      SC_LOG_MSG_HANDLER,
      CFG_LOG_PROCESS,
      CFG_LOG_DAEMON,
      CFG_LOG_MACHINE

   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ *DLT_LOGSINK_FILE*\ _`DLT_LOGSINK_FILE` provides means to forward logging information to a file in `DltLogSink.path`_ of a file system.

   (``RS_MANI_00023``)

   .. verify:: Verify the writing of log messages into a log file on the target filesystem when configured
      :id: VC_TPS_MANI_02386

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure a DltLogSink element with the ``DLT_LOGSINK_FILE`` attribute set and map it to the previously added
            DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads.
         2. Start DLT Daemon together with the test application
         3. Verify the creation of a log file on the target filesystem in the configured file-path and that the generated
            test DLT log messages are written into the file


.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_CONSOLE
   :id: TPS_MANI_02387
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SC_LOG_CONFIG,
      SC_LOG_MSG_HANDLER,
      CFG_LOG_PROCESS

   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ *DLT_LOGSINK_CONSOLE*\ _`DLT_LOGSINK_CONSOLE` provides means to forward logging information to the console.

   (``RS_MANI_00023``)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_02387

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure a DltLogSink element with the ``DLT_LOGSINK_CONSOLE`` attribute set and map it to the previously added
            DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Verify that the generated test DLT log messages are printed to the standard output stream of the test process


.. sw_req:: applicable DltLogSink categories
   :id: CONSTR_5277
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   Table `table_3a_DltLogSinkCategoriesOverview`_ defines the applicable :ref:`DltLogSink<ARMetaClass_DltLogSink>` `Identifiable.category`_\ s vs. :ref:`DltLogSink<ARMetaClass_DltLogSink>` attributes.


.. sw_req:: Network configuration for Log and Trace messages
   :id: TPS_MANI_03163
   :status: rejected
   :reject_reason: This requirement is not supported by middleware since the network configuration for DLT is supported via its own custom ``dlt.conf`` file.

   The output channel on Ethernet for Log and Trace messages is configured with the :ref:`PlatformModuleEthernetEndpointConfiguration<ARMetaClass_PlatformModuleEthernetEndpointConfiguration>` that is referenced by the :ref:`DltLogSink<ARMetaClass_DltLogSink>` in the role `DltLogSink.endpointConfiguration`_. The attributes `PlatformModuleEthernetEndpointConfiguration.tcpPort`_ and `PlatformModuleEthernetEndpointConfiguration.udpPort`_ are used to configure the Transport Protocol (Udp or Tcp) and the used Port number. The IP Address is configured in the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced by the :ref:`PlatformModuleEthernetEndpointConfiguration<ARMetaClass_PlatformModuleEthernetEndpointConfiguration>` via the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>`.

   (``RS_MANI_00023``)


.. _table_3a_DltLogSinkCategoriesOverview:
   
   +-------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Category**            | **Applicable to ...**                                                                                                                                                                                         |
   +-------------------------+----------------------------------------+-------------------------------------------------+--------------------------------+----------------------------------------+------------------------------------------+
   |                         | **DltLogSink.DltLogSink.logChannelId** | **DltLogSink.DltLogSink.endpointConfiguration** | **DltLogSink.DltLogSink.path** | **DltLogSink.DltLogSink.bufferOutput** | **DltLogSink.DltLogSink.nonVerboseMode** |
   +=========================+========================================+=================================================+================================+========================================+==========================================+
   | **DLT_LOGSINK_REMOTE**  | x                                      |                                                 |                                |                                        |                                          |
   +-------------------------+----------------------------------------+-------------------------------------------------+--------------------------------+----------------------------------------+------------------------------------------+
   | **DLT_LOGSINK_DLT**     | x                                      | x                                               |                                |                                        | x                                        |
   +-------------------------+----------------------------------------+-------------------------------------------------+--------------------------------+----------------------------------------+------------------------------------------+
   | **DLT_LOGSINK_FILE**    |                                        |                                                 | x                              |                                        |                                          |
   +-------------------------+----------------------------------------+-------------------------------------------------+--------------------------------+----------------------------------------+------------------------------------------+
   | **DLT_LOGSINK_CONSOLE** |                                        |                                                 |                                | x                                      |                                          |
   +-------------------------+----------------------------------------+-------------------------------------------------+--------------------------------+----------------------------------------+------------------------------------------+


.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_REMOTE is only allowed to be referenced by DltLogSinkToPortPrototypeMapping
   :id: CONSTR_5278
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ `DLT_LOGSINK_REMOTE`_ shall not be referenced by :ref:`LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>` in the role `LogAndTraceInstantiation.logSink`_.


.. sw_req:: DltLogSink with Identifiable.category DLT_LOGSINK_DLT is only allowed to be referenced by LogAndTraceInstantiation
   :id: CONSTR_5279
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   :ref:`DltLogSink<ARMetaClass_DltLogSink>` with `Identifiable.category`_ `DLT_LOGSINK_DLT`_ shall not be referenced by :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` in the role `DltLogSinkToPortPrototypeMapping.dltLogSink`_.


.. sw_req:: Existence of DltLogSink.DltLogSink.defaultLogThreshold
   :id: CONSTR_5280
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   For each :ref:`DltLogSink<ARMetaClass_DltLogSink>`, attribute `DltLogSink.defaultLogThreshold`_ shall exist at the time when the creation of the manifest is finished.


.. sw_req:: Existence of DltLogSink.DltLogSink.defaultTraceState
   :id: CONSTR_5281
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   For each :ref:`DltLogSink<ARMetaClass_DltLogSink>`, attribute `DltLogSink.defaultTraceState`_ shall exist at the time when the creation of the manifest is finished.


.. _chap_3a_LogAndTraceDesignDeploymentMapping:

9.6.2 Relation between design and deployment
--------------------------------------------

The relation between the :ref:`DltLogSink<ARMetaClass_DltLogSink>` and applications that are monitored and are producing the logging information is created with the :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>`.

.. sw_req:: Semantics of DltLogSinkToPortPrototypeMapping
   :id: TPS_MANI_02388
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SB_LOG-DLT-DAEMON,
      SC_LOG_CONFIG,
      SC_LOG_CORE,
      CFG_LOG_PROCESS,
      CFG_LOG_DAEMON

   Meta-class :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` has the ability to map a specific :ref:`PortPrototype<ARMetaClass_PortPrototype>` referenced in the role `DltLogSinkToPortPrototypeMapping.rPortPrototype`_ or `DltLogSinkToPortPrototypeMapping.pPortPrototype`_ to a :ref:`DltLogSink<ARMetaClass_DltLogSink>` referenced in the role `DltLogSinkToPortPrototypeMapping.dltLogSink`_. The `DltLogSinkToPortPrototypeMapping.dltContext`_ reference to the :ref:`DltContext<ARMetaClass_DltContext>` that is defined in the Log And Trace Extract defines the relationship to :ref:`DltMessage<ARMetaClass_DltMessage>`\ s that the application produces.

   The mapping also comprises a reference to meta-class :ref:`Process<ARMetaClass_Process>` in order to accommodate for the fact that identical combinations of :ref:`DltLogSink<ARMetaClass_DltLogSink>` and :ref:`PortPrototype<ARMetaClass_PortPrototype>` may or may not apply for a given :ref:`Process<ARMetaClass_Process>` that represents the enclosing :ref:`Executable<ARMetaClass_Executable>` at runtime.

   (``RS_MANI_00023``)
   
   .. verify:: Verify that the configured DltLogSinks and their attributes are accessible via the DltLogSinkToPortPrototypeMapping element
      :id: VC_TPS_MANI_02388

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure multiple DltLogSink elements with the appropriate attribute values and map them to the previously added
            DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application
         3. Verify through internal print messages that the configured DltLogSinks and their attributes are correctly read out
            during initialization via the DltLogSinkToPortPrototypeMapping element


.. sw_req:: Existence of DltLogSinkToPortPrototypeMapping.DltLogSinkToPortPrototypeMapping.process
   :id: CONSTR_5282
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   Each :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` shall reference a :ref:`Process<ARMetaClass_Process>` in the role `DltLogSinkToPortPrototypeMapping.process`_ at the time when the creation of the manifest is finished.


.. sw_req:: Existence of DltLogSinkToPortPrototypeMapping.DltLogSinkToPortPrototypeMapping.dltLogSink
   :id: CONSTR_5283
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   Each :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` shall reference at least one :ref:`DltLogSink<ARMetaClass_DltLogSink>` in the role `DltLogSinkToPortPrototypeMapping.dltLogSink`_ at the time when the creation of the manifest is finished.


.. sw_req:: Existence of DltLogSinkToPortPrototypeMapping.DltLogSinkToPortPrototypeMapping.dltContext
   :id: CONSTR_5284
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   Each :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` shall reference a :ref:`DltContext<ARMetaClass_DltContext>` in the role `DltLogSinkToPortPrototypeMapping.dltContext`_ at the time when the creation of the manifest is finished.


.. sw_req:: Existence of PortPrototype references in DltLogSinkToPortPrototypeMapping
   :id: CONSTR_5285
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.
   
   Each :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>` shall reference exactly one :ref:`PortPrototype<ARMetaClass_PortPrototype>` in the role `DltLogSinkToPortPrototypeMapping.rPortPrototype`_ or `DltLogSinkToPortPrototypeMapping.pPortPrototype`_ at the time when the creation of the manifest is finished.


.. _Table__AR_MetaModel_DltLogSinkToPortPrototypeMapping:
   
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                          | **DltLogSinkToPortPrototypeMapping**\ _`ARMetaClass_DltLogSinkToPortPrototypeMapping`                                                                                                                                                                                                                                      |
   +====================================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                        | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                                                                              |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                           | This meta-class maps a PortPrototype to an output sink of a log and trace message.                                                                                                                                                                                                                                         |
   |                                                                    |                                                                                                                                                                                                                                                                                                                            |
   |                                                                    | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                                    |                                                                                                                                                                                                                                                                                                                            |
   |                                                                    | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                                    |                                                                                                                                                                                                                                                                                                                            |
   |                                                                    | atp.recommendedPackage=DltLogSinkToPortPrototypeMappings                                                                                                                                                                                                                                                                   |
   +--------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                           | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                        |
   |                                                                    |                                                                                                                                                                                                                                                                                                                            |
   |                                                                    | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>` |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                      | **Type**                                                                                                                                                     | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | dltContext\ _`DltLogSinkToPortPrototypeMapping.dltContext`         | :ref:`DltContext<ARMetaClass_DltContext>`                                                                                                                    | 0..1      | ref      | Assignement of the DltContext that groups log and trace messages that will be transmitted to the DltLogSink.                         |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | dltLogSink\ _`DltLogSinkToPortPrototypeMapping.dltLogSink`         | :ref:`DltLogSink<ARMetaClass_DltLogSink>`                                                                                                                    | \*        | ref      | Reference to the output sink to which the log or trace message will be transmitted,                                                  |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | dltSessionId\ _`DltLogSinkToPortPrototypeMapping.dltSessionId`     | PositiveInteger                                                                                                                                              | 0..1      | attr     | This attribute allows distinguishing log/trace messages from different instances of the same SW-C.                                   |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | pPortPrototype\ _`DltLogSinkToPortPrototypeMapping.pPortPrototype` | :ref:`PPortPrototype<ARMetaClass_PPortPrototype>`                                                                                                            | 0..1      | iref     | Reference to PPortPrototype that is mapped to the DltLogSink.                                                                        |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | \ **InstanceRef implemented by:**\ \ :ref:`PPortPrototypeInExecutableInstanceRef<ARMetaClass_PPortPrototypeInExecutableInstanceRef>` |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | process\ _`DltLogSinkToPortPrototypeMapping.process`               | :ref:`Process<ARMetaClass_Process>`                                                                                                                          | 0..1      | ref      | This reference represents the process required as context for the mapping.                                                           |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | rPortPrototype\ _`DltLogSinkToPortPrototypeMapping.rPortPrototype` | :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`                                                                                                            | 0..1      | iref     | Reference to RPortPrototype that is mapped to a DltLogSink                                                                           |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                                                    |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                                    |                                                                                                                                                              |           |          | \ **InstanceRef implemented by:**\ \ :ref:`RPortPrototypeInExecutableInstanceRef<ARMetaClass_RPortPrototypeInExecutableInstanceRef>` |
   +--------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+


.. sw_req:: Restriction applicable for DltLogSinkToPortPrototypeMapping.DltLogSinkToPortPrototypeMapping.rPortPrototype
   :id: CONSTR_5286
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   The reference :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>`.\ `DltLogSinkToPortPrototypeMapping.rPortPrototype`_ shall only be used for a :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by a :ref:`LogAndTraceInterface<ARMetaClass_LogAndTraceInterface>` or by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.


.. sw_req:: Restriction applicable for DltLogSinkToPortPrototypeMapping.DltLogSinkToPortPrototypeMapping.pPortPrototype
   :id: CONSTR_5287
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   The reference :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>`.\ `DltLogSinkToPortPrototypeMapping.pPortPrototype`_ shall only be used for a :ref:`PPortPrototype<ARMetaClass_PPortPrototype>` typed by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.

With the possibility to map a :ref:`DltLogSink<ARMetaClass_DltLogSink>` to a :ref:`PortPrototype<ARMetaClass_PortPrototype>` typed by a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` it is possible to describe the ara::com communication that is monitored by Log And Trace.


.. sw_req:: Assignment of DltApplication to a Process
   :id: TPS_MANI_03286
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_LOG-FRAMEWORK-CORE,
      SB_LOG-DLT-DAEMON,
      SC_LOG_CONFIG,
      SC_LOG_CORE,
      CFG_LOG_PROCESS,
      CFG_LOG_DAEMON

   Meta-class :ref:`DltApplicationToProcessMapping<ARMetaClass_DltApplicationToProcessMapping>` has the ability to map a specific :ref:`DltApplication<ARMetaClass_DltApplication>` that defines the `DltApplication.applicationId`_ used in the Log And Trace Protocol to a :ref:`Process<ARMetaClass_Process>`.

   (``RS_MANI_00023``)

   .. verify:: Verify that the DltApplication element can be mapped to a process via the DltApplicationToProcessMapping element
      :id: VC_TPS_MANI_03286

      - In Configuration:
         1. Configure a Machine and MachineDesign element with all required attributes, add an executable and map it to the Machine
         2. Create a LogAndTraceInstantiation element for the process mapping of the executable, and add its related DltExtract
            element values. Create a DltLogSinkToPortPrototypeMapping element and map it to the process
         3. Configure a DltApplication and DltLogSink elements with the appropriate attribute values and map them to the previously
            added DltLogSinkToPortPrototypeMapping element

      - In Test Code:
         1. Create a test app and instantiate a Logger object to generate log messages through the stream operator overloads
         2. Start DLT Daemon together with the test application
         3. Verify during the configuration read with internal log prints that the configured the ``ApplicationId`` value is
            available in the :need:`CFG_LOG_DAEMON` and :need:`CFG_LOG_PROCESS` files


.. sw_req:: Assigned DltLogSinkToPortPrototypeMapping.dltSessionId shall be consistent for the same PortPrototype
   :id: CONSTR_5292
   :status: rejected
   :reject_reason: The requirement is valid but not covered by middleware, instead by xAAP tooling (vrte_fs ecucfg generator)

   If several :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>`\ s are referencing the same :ref:`PortPrototype<ARMetaClass_PortPrototype>` in the role `DltLogSinkToPortPrototypeMapping.rPortPrototype`_ or `DltLogSinkToPortPrototypeMapping.pPortPrototype`_ then the value for the `DltLogSinkToPortPrototypeMapping.dltSessionId`_ in all these :ref:`DltLogSinkToPortPrototypeMapping<ARMetaClass_DltLogSinkToPortPrototypeMapping>`\ s shall be the same.


.. _Table__AR_MetaModel_DltApplicationToProcessMapping:
   
   +------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                        | **DltApplicationToProcessMapping**\ _`ARMetaClass_DltApplicationToProcessMapping`                                                                                                                                                                                                                                          |
   +==================================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                                                                                                                                                                              |
   +------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                         | This element assigns a DltApplicationId to a Process.                                                                                                                                                                                                                                                                      |
   |                                                                  |                                                                                                                                                                                                                                                                                                                            |
   |                                                                  | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                                  |                                                                                                                                                                                                                                                                                                                            |
   |                                                                  | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                                  |                                                                                                                                                                                                                                                                                                                            |
   |                                                                  | atp.recommendedPackage=DltApplicationToProcessMappings                                                                                                                                                                                                                                                                     |
   +------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                         | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                        |
   |                                                                  |                                                                                                                                                                                                                                                                                                                            |
   |                                                                  | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`, :ref:`UploadablePackageElement<ARMetaClass_UploadablePackageElement>` |
   +------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | **Attribute**                                                    | **Type**                                                                                                                                                                                                              | **Mult.** | **Kind** | **Note**                                                                    |
   +------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | dltApplication\ _`DltApplicationToProcessMapping.dltApplication` | :ref:`DltApplication<ARMetaClass_DltApplication>`                                                                                                                                                                     | 0..1      | ref      | Reference to a DltApplication that defines the applicationId                |
   |                                                                  |                                                                                                                                                                                                                       |           |          |                                                                             |
   |                                                                  |                                                                                                                                                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                 |
   +------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | process\ _`DltApplicationToProcessMapping.process`               | :ref:`Process<ARMetaClass_Process>`                                                                                                                                                                                   | 0..1      | ref      | Reference to the process that is assigned to a Log And Trace applicationId. |
   |                                                                  |                                                                                                                                                                                                                       |           |          |                                                                             |
   |                                                                  |                                                                                                                                                                                                                       |           |          | **Tags:**\ atp.Status=draft                                                 |
   +------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+


.. sw_req:: Existence of DltApplicationToProcessMapping.process reference in DltApplicationToProcessMapping
   :id: CONSTR_5288
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   Each :ref:`DltApplicationToProcessMapping<ARMetaClass_DltApplicationToProcessMapping>` shall reference a :ref:`Process<ARMetaClass_Process>` in the role `DltApplicationToProcessMapping.process`_ at the time when the creation of the manifest is finished.


.. sw_req:: Existence of DltApplicationToProcessMapping.dltApplication reference in DltApplicationToProcessMapping
   :id: CONSTR_5289
   :status: rejected
   :reject_reason:
      The requirement statement is intended for applications which use Log and Trace interfaces for their use-case and
      therefore this requirement cannot be fulfilled by the LOG middleware cluster implementation.

   Each :ref:`DltApplicationToProcessMapping<ARMetaClass_DltApplicationToProcessMapping>` shall reference a :ref:`DltApplication<ARMetaClass_DltApplication>` in the role `DltApplicationToProcessMapping.dltApplication`_ at the time when the creation of the manifest is finished.


.. include:: Appendix.rst

*********
Footnotes
*********

   .. [#d1e1242] The description of the design elements may be moved to other model-related documents in the future. But for the time being, there is a coexistence of manifest-related and design-related model elements in this document.
