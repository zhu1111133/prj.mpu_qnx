.. warning::

    This file is reduced to the platform health management specific parts! Chapter numbers are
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
  (section `3.9 Platform Health Management Interface`_\ ), persistency (section **3.7 Persistency Interface** ), crypto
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


3.9 Platform Health Management Interface
========================================


.. _chap_3a_PhmInterfaceOverview:

3.9.1  Overview
---------------

Platform Health Management functional cluster within the Adaptive Platform is responsible to supervise the execution of
applications, monitor their status, and triggering the State Management for respective actions.

In order to interface with the Platform Health Management foundation software an application developer needs to declare
which supervisions and status information is provided by the application software and shall be observed by the Platform
Health Management.

The interface towards the Platform Health Management follows the generic pattern of PortPrototypes and PortInterfaces
which are applied to many use-cases concerning the interaction of application software with platform software.

In contrast to the service based communication, the modeling of platform software interaction using PortPrototypes and
PortInterfaces is less detailed. The PortPrototype is a placeholder for the interaction with platform software, it does
not model the actually used APIs available for the interaction. The APIs to be used are formally specified in the
platform software SWS document [`DOC_SWS_2d_PlatformHealthManagement`_].


3.9.2 Supervised Entities and Checkpoints
-----------------------------------------

The interaction of supervision with the Platform Health Management is defined by PhmSupervisedEntityInterface and
PhmCheckpoints.

.. sw_req:: Definition of Platform Health Management Supervision and Checkpoints
   :id: TPS_MANI_03500
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_FACTORY

   The meta-class PhmSupervisedEntityInterface together with the aggregated PhmCheckpoint are used to define the
   interaction of one Supervised Entity with the Platform Health Management supervision.

   (RS_MANI_00032)

   .. verify:: Supervision and checkpoint verification criteria
      :id: VC_TPS_MANI_03500

      - In Configuration:
         1. Configure a Phm Supervised Entity Interface with checkpoints defined
         2. Configure a RPort, map the previously defined interface
         3. Create object of Supervised Entity class with instance specifier path corresponding to the above defined
            RPort as argument (from executable name to RPort prototype name).

      - In Test Code:
         1. Call the ReportCheckpoint() method using the created object.
         2. Check the status of the SupervisedEntity using the DLT logs

By defining an RPortPrototype which is typed by the PhmSupervisedEntityInterface the application indicates that it
wants to report the PhmSupervisedEntityInterface.checkpoints of this PhmSupervisedEntityInterface.

.. _`Example for the creation of an InstanceSpecifier of a SupervisedEntity`:

.. figure:: img/InstanceSpecifier.png

   Example for the creation of an *InstanceSpecifier* of a *SupervisedEntity*

.. sw_req:: Usage of PhmCheckpoint.checkpointId in application code
   :id: TPS_MANI_03623
   :status: rejected
   :reject_reason:
      The requirement statement is for the applications which use PHM interfaces for their supervisions
      and therefore this requirement cannot be fulfilled by PHM.

   The application code shall only use those PhmCheckpoint.PhmCheckpoint.checkpointId values which are defined as members
   of the PhmSupervisedEntityInterface.PhmSupervisedEntityInterface.checkpoint.

.. sw_req:: Qualified combinations of PortPrototypes and PhmSupervisedEntityInterface on application software level
   :id: CONSTR_1727
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_LIB

   Within the context of an Executable of Identifiable.category **APPLICATION_LEVEL** the usage of
   PhmSupervisedEntityInterface is **only** supported for an RPortPrototype.


   .. verify:: RPortPrototype verification criteria
      :id: VC_CONSTR_1727

      - Reporting a checkpoint by the supervised entity instance is possible only when the correct configured RPortPrototype
        referencing the correct SupervisedEntity interface is used.
      - Reporting of a checkpoint is not possible when the following combinations of RPortPrototype and SupervisedEntity
        interface are used:
        - Incorrect SupervisedEntity interface and correct RPortPrototype
        - Correct SupervisedEntity interface and incorrect RPortPrototype
        - Incorrect SupervisedEntity interface and incorrect RPortPrototype


The application software takes the active role in the interaction with foundation platform software thus a
RPortPrototype is used to represent this interaction from the application software point of view. The
*SupervisedEntity* instance is constructed using the *InstanceSpecifier* of the respective RPortPrototype.

The application code then calls the *ReportCheckpoint* API (defined in [`DOC_SWS_2d_PlatformHealthManagement`_]) of the
*SupervisedEntity* (which has been constructed in the context of the respective RPortPrototype typed by the
PhmSupervisedEntityInterface) in order to notify the Platform Health Management that a specific PhmCheckpoint has been
reached in the program flow.

.. sw_req:: Mandatory definition of PhmCheckpoint.checkpointId
   :id: CONSTR_3530
   :status: rejected
   :reject_reason: requirement is valid, but not covered by middleware, but vrte tooling (vrte_fs ecucfg generator)

   The PhmCheckpoint.checkpointId shall be defined for every PhmCheckpoint element.


The PhmCheckpoint.checkpointId is used during the call to the *ReportCheckpoint* API as a representation of the
PhmCheckpoint.

.. _`Modeling of Supervised Entities and Checkpoints`:

.. figure:: img/AR_MetaModel_DOC_PhmSupervisedEntityInterface.png

   Modeling of Supervised Entities and Checkpoints

Note that from the application design point of view there are no relations defined between the checkpoints (as to
indicate a specific observed order in reporting). The possible transitions between the checkpoints and their timing
aspects are defined in the context of the PlatformHealthManagementContribution and described in chapter `9.3.3 Supervision
deployment`_.

.. _Table__AR_MetaModel_PhmSupervisedEntityInterface:

   +--------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                              | **PhmSupervisedEntityInterface**\ _`ARMetaClass_PhmSupervisedEntityInterface`                                                                                                                                                |
   +========================================================+==============================================================================================================================================================================================================================+
   | **Package**                                            | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                                                     |
   +--------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                               | This meta-class provides the ability to implement a PortInterface for interaction with the Platform Health                                                                                                                   |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | Management Supervised Entity.                                                                                                                                                                                                |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | **Tags:**                                                                                                                                                                                                                    |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | atp.Status=draft                                                                                                                                                                                                             |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                                                                                                    |
   +--------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                               | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement,                                                                                               |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, PlatformHealthManagementInterface, PortInterface                                          |
   |                                                        |                                                                                                                                                                                                                              |
   |                                                        | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                    |
   +--------------------------------------------------------+--------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                          | **Type**                                         | **Mult.** | **Kind** | **Note**                                                                                                                                           |
   +--------------------------------------------------------+--------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | _`checkpoint`                                          | `PhmCheckpoint`_                                 | \*        | aggr     | Defines the set of checkpoints which can be reported on this supervised entity.                                                                    |
   |                                                        |                                                  |           |          |                                                                                                                                                    |
   |                                                        |                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                                                        |
   +--------------------------------------------------------+--------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmCheckpoint:

   +--------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**          | _`PhmCheckpoint`                                                                                                                            |
   +====================+=============================================================================================================================================+
   | **Package**        | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                    |
   +--------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**           | This meta-class provides the ability to implement a checkpoint for interaction with the Platform                                            |
   |                    |                                                                                                                                             |
   |                    | Health Management Supervised Entity.                                                                                                        |
   |                    |                                                                                                                                             |
   |                    | **Tags:**                                                                                                                                   |
   |                    |                                                                                                                                             |
   |                    | atp.Status=draft                                                                                                                            |
   +--------------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**           | ARObject, AtpFeature, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`     |
   +--------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | **Attribute**      | **Type**         | **Mult.** | **Kind** | **Note**                                                                                          |
   +--------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+
   | _`checkpointId`    | PositiveInteger  | 1         | attr     | Defines the numeric value which is used to indicate the reporting of this Checkpoint to the Phm.  |
   |                    |                  |           |          |                                                                                                   |
   |                    |                  |           |          | **Tags:**                                                                                         |
   |                    |                  |           |          |                                                                                                   |
   |                    |                  |           |          | atp.Status=draft                                                                                  |
   +--------------------+------------------+-----------+----------+---------------------------------------------------------------------------------------------------+


3.9.3 Health Channels
---------------------

The interaction of Health Channels with the Platform Health Management is defined by PhmHealthChannelInterface and
PhmHealthChannelStatus states.

.. sw_req:: Definition of Platform Health Management Health Channel
   :id: TPS_MANI_03534
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The meta-class PhmHealthChannelInterface together with the aggregated PhmHealthChannelStatus are used to define the
   interaction of one Health Channel with the Platform Health Management.



By defining a RPortPrototype which is typed by the PhmHealthChannelInterface (see [:need:`CONSTR_1728`]) the
application indicates that it wants to report the PhmHealthChannelInterface.status of this PhmHealthChannelInterface.

The application software takes the active role in the interaction with foundation platform software thus a
RPortPrototype is used to represent this interaction from the application software point of view. The *HealthChannel*
instance is constructed using the *InstanceSpecifier* of the respective RPortPrototype.

The application code then calls the *ReportHealthStatus* API (defined in [`DOC_SWS_2d_PlatformHealthManagement`_]) of
the *HealthChannel* (which has been constructed in the context of the respective RPortPrototype typed by the
PhmHealthChannelInterface) in order to notify the Platform Health Management that the Health Channel defined by the
RPortPrototype has changed its status.

.. sw_req:: Mandatory definition of PhmHealthChannelStatus.statusId
   :id: CONSTR_3532
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The PhmHealthChannelStatus.statusId shall be defined for every PhmHealthChannelStatus element.


.. sw_req:: Usage of PhmHealthChannelStatus.statusId in application code
   :id: TPS_MANI_03624
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The application code shall only use those PhmHealthChannelStatus.PhmHealthChannelStatus.statusId values which are
   defined as members of the PhmHealthChannelInterface.PhmHealthChannelInterface.status.


.. sw_req:: Semantics of PhmHealthChannelStatus.triggersRecoveryNotification
   :id: TPS_MANI_03630
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The attribute PhmHealthChannelStatus.triggersRecoveryNotification defines whether this specific PhmHealthChannelStatus
   shall be considered by the PHM as triggering the recovery notification.

.. _`Modeling of Health Channel`:

.. figure:: img/AR_MetaModel_DOC_PhmHealthChannelInterface.png

   Modeling of Health Channel

.. sw_req:: Qualified combinations of PortPrototypes and PhmHealthChannelInterface on application software level
   :id: CONSTR_1728
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   Within the context of an Executable of Identifiable.category **APPLICATION_LEVEL** the usage of
   PhmHealthChannelInterface is **only** supported for a RPortPrototype.

.. _Table__AR_MetaModel_PhmHealthChannelInterface:

   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                   | **PhmHealthChannelInterface**\ _`ARMetaClass_PhmHealthChannelInterface`                                                                                                      |
   +=============================================+==============================================================================================================================================================================+
   | **Package**                                 | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                     |
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                    | This meta-class provides the ability to implement a PortInterface for interaction with the Platform Health                                                                   |
   |                                             | Management Health Channel.                                                                                                                                                   |
   |                                             |                                                                                                                                                                              |
   |                                             | **Tags:**                                                                                                                                                                    |
   |                                             |                                                                                                                                                                              |
   |                                             | atp.Status=draft                                                                                                                                                             |
   |                                             |                                                                                                                                                                              |
   |                                             | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                                                    |
   +---------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                    | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement,                                               |
   |                                             |                                                                                                                                                                              |
   |                                             | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, PlatformHealthManagementInterface,        |
   |                                             |                                                                                                                                                                              |
   |                                             | PortInterface, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                     |
   +---------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | **Attribute**                               | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                        |
   +---------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | .. _`PhmHealthChannelInterface.status`:     | :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`   | \*        | aggr     | Defines the possible set of status information available to the health channel. |
   |                                             |                                                                     |           |          |                                                                                 |
   | status                                      |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                     |
   +---------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmHealthChannelStatus:

   +--------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                            | **PhmHealthChannelStatus**\ _`ARMetaClass_PhmHealthChannelStatus`                                                                                                                               |
   +======================================================================================+=================================================================================================================================================================================================+
   | **Package**                                                                          | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                                                                        |
   +--------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                             | The PhmHealthChannelStatus specifies one possible status of the health channel.                                                                                                                 |
   |                                                                                      |                                                                                                                                                                                                 |
   |                                                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                     |
   +--------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                             | ARObject, AtpFeature, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                         |
   +--------------------------------------------------------------------------------------+-------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                        | **Type**          | **Mult.** | **Kind** | **Note**                                                                                                                                             |
   +--------------------------------------------------------------------------------------+-------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`PhmHealthChannelStatus.statusId`:                                               | PositiveInteger   | 0..1      | attr     | Defines the numeric value which is used to indicate the indication of this status the Phm.                                                           |
   |                                                                                      |                   |           |          |                                                                                                                                                      |
   | statusId                                                                             |                   |           |          | **Tags:**\ atp.Status=draft                                                                                                                          |
   +--------------------------------------------------------------------------------------+-------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`PhmHealthChannelStatus.triggersRecoveryNotification`:                           | Boolean           | 0..1      | attr     | Defines whether this PhmHealthChannelStatus shall cause the Phm to trigger the Health Channel recovery notification.                                 |
   |                                                                                      |                   |           |          |                                                                                                                                                      |
   | triggersRecoveryNotification                                                         |                   |           |          | True: Indicates unhealthy state. Phm to trigger the Health Channel recovery notification when the Health channel status changes to this state.       |
   |                                                                                      |                   |           |          |                                                                                                                                                      |
   |                                                                                      |                   |           |          | False: Indicates healthy state. Phm not to trigger the Health Channel recovery notification when the Health channel status changes to this state.    |
   |                                                                                      |                   |           |          |                                                                                                                                                      |
   |                                                                                      |                   |           |          | **Tags:**\ atp.Status=draft                                                                                                                          |
   +--------------------------------------------------------------------------------------+-------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------------------+

3.9.4 Recovery notification to State Management
-----------------------------------------------

The Phm monitors the reporting of Supervised Entities and Checkpoints as well as the reported Health Channel status
information. In case of violations the Phm can be configured to report the violation to the State Management and let
the State Management deal with the recovery activities.

The example in figure `Example of a Phm monitoring and recovery setup`_ illustrates the reporting of Supervised
Entities by Application 1 and 2. The Phm is configured to perform the supervision of these reported elements. In case
of violations the Phm is configured to notify the State Management application to deal with the situation.

.. sw_req:: Semantics of meta-class PhmSupervisionRecoveryNotificationInterface
   :id: TPS_MANI_01280
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The recovery notification of a failed Supervision by PHM does issue is to call a piece of code on State Management
   software level.

   The mechanism for activating the code on the level of State Management software is to model a PPortPrototype typed by a
   PhmSupervisionRecoveryNotificationInterface.

   (RS_MANI_00032)

   .. verify:: Verify PhmSupervisionRecoveryNotificationInterface
      :id: VC_TPS_MANI_01280

      A failed supervision with enabled "recovery notification" shall lead to notification to state management.

.. sw_req:: Semantics of meta-class PhmHealthChannelRecoveryNotificationInterface
   :id: TPS_MANI_03631
   :status: rejected
   :reject_reason:
      VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The recovery notification of a failed HealthChannel monitoring by PHM does issue is to call a piece of code on State
   Management software level.

   The mechanism for activating the code on the level of State Management software is to model a PPortPrototype typed by a
   PhmHealthChannelRecoveryNotificationInterface.


The operation to be called by Phm in the context of [:need:`TPS_MANI_01280`] and [:need:`TPS_MANI_03631`] are defined
in the Platform Health Management specification document [`DOC_SWS_2d_PlatformHealthManagement`_].

As already mentioned, the State Management is supposed to implement the recovery actions. This implies that the
PhmSupervisionRecoveryNotificationInterface and PhmHealthChannelRecoveryNotificationInterface can only be used in
combination with a PPortPrototype. This aspect is clarified by [:need:`CONSTR_1729`].

.. _`Example of a Phm monitoring and recovery setup`:

.. figure:: img/PhmSupervisionRecoveryNotification.png

   Example of a Phm monitoring and recovery setup

.. _`Modeling of the PhmAbstractRecoveryNotificationInterface`:

.. figure:: img/AR_MetaModel_DOC_PhmRecoveryNotificationInterface.png

   Modeling of the PhmAbstractRecoveryNotificationInterface

.. sw_req:: Qualified combinations of PortPrototypes and PhmSupervisionRecoveryNotificationInterface / PhmHealthChannelRecoveryNotificationInterface on State Management software level
   :id: CONSTR_1729
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented as part of configuration tooling

   Within the context of an Executable of Identifiable.category **APPLICATION_LEVEL** the usage of
   PhmSupervisionRecoveryNotificationInterface and PhmHealthChannelRecoveryNotificationInterface is **only** supported for
   a PPortPrototype.


.. _Table__AR_MetaModel_PhmSupervisionRecoveryNotificationInterface:

   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **PhmSupervisionRecoveryNotificationInterface**\ _`ARMetaClass_PhmSupervisionRecoveryNotificationInterface`                                            |
   +===============+========================================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                               |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class represents a PortInterface that can be taken for implementing a PHM Supervision notification.                                          |
   |               |                                                                                                                                                        |
   |               | **Tags:**                                                                                                                                              |
   |               |                                                                                                                                                        |
   |               | atp.Status=draft                                                                                                                                       |
   |               |                                                                                                                                                        |
   |               | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                              |
   +---------------+--------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement,                         |
   |               |                                                                                                                                                        |
   |               | CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, |
   |               |                                                                                                                                                        |
   |               | :ref:`PhmAbstractRecoveryNotificationInterface<ARMetaClass_PhmAbstractRecoveryNotificationInterface>`, PlatformHealthManagementInterface,              |
   |               |                                                                                                                                                        |
   |               | PortInterface, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   +---------------+------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | **Attribute** | **Type**   | **Mult.** | **Kind** | **Note**                                                                                                           |
   +---------------+------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | --            | --         | --        | --       | --                                                                                                                 |
   +---------------+------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_PhmHealthChannelRecoveryNotificationInterface:

   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **PhmHealthChannelRecoveryNotificationInterface**\ _`ARMetaClass_PhmHealthChannelRecoveryNotificationInterface`                             |
   +===============+=============================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::ApplicationDesign::PortInterface                                                                    |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This meta-class represents a PortInterface that can be taken for implementing a PHM HealthChannel notification.                             |
   |               |                                                                                                                                             |
   |               | **Tags:**                                                                                                                                   |
   |               |                                                                                                                                             |
   |               | atp.Status=draft                                                                                                                            |
   |               |                                                                                                                                             |
   |               | atp.recommendedPackage=PlatformHealthManagementInterfaces                                                                                   |
   +---------------+---------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpBlueprint, AtpBlueprintable, AtpClassifier, AtpType, CollectableElement,              |
   |               |                                                                                                                                             |
   |               | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,          |
   |               |                                                                                                                                             |
   |               | :ref:`PhmAbstractRecoveryNotificationInterface<ARMetaClass_PhmAbstractRecoveryNotificationInterface>`, PlatformHealthManagementInterface,   |
   |               |                                                                                                                                             |
   |               | PortInterface, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +---------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------+
   | **Attribute** | **Type**  | **Mult.** | **Kind** | **Note**                                                                                                 |
   +---------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------+
   | --            | --        | --        | --       | --                                                                                                       |
   +---------------+-----------+-----------+----------+----------------------------------------------------------------------------------------------------------+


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

.. figure:: img/AR_Metamodel_DOC_AdaptiveModuleImplementation.png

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



9.3 Platform Health Management Deployment
=========================================


.. _chap_3a_PhmDeploymentOverview:

9.3.1 Overview
--------------

This chapter explains the interaction of application software with the Platform Health
Management [`DOC_SWS_2d_PlatformHealthManagement`_].

.. _`Modeling of PlatformHealthManagementContribution`:

.. figure:: img/AR_MetaModel_DOC_Phm.png

   Modeling of PlatformHealthManagementContribution

The PlatformHealthManagementContribution allows describing aspects for the deployment of configuration how the Platform
Health Management shall behave during runtime.

.. sw_req:: Definition of PlatformHealthManagementContribution
   :id: TPS_MANI_03544
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_FACTORY

   The meta-class PlatformHealthManagementContribution allows to define a set of configuration entities for the Platform
   Health Management.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: PlatformHealthManagementContribution verification criteria
      :id: VC_TPS_MANI_03544

      1. Create configuration for PlatformHealthManagementContribution
      2. Configuration shall be loaded by the PHM daemon with all it's child elements

The PlatformHealthManagementContribution is structured into several aspects which will be described in the following
sections:

- Supervision (section `9.3.3 Supervision deployment`_\ )
- Health channels (section `9.3.4 Health channel deployment`_\ )
- Recovery Notification (section `9.3.5 Recovery Notification`_\ )

.. _Table__AR_MetaModel_PlatformHealthManagementContribution:

   +------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                    | **PlatformHealthManagementContribution**\ _`ARMetaClass_PlatformHealthManagementContribution`                                                                                                      |
   +==============================================================================+====================================================================================================================================================================================================+
   | **Package**                                                                  | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                         |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                     | This element defines a contribution to the Platform Health Management.                                                                                                                             |
   |                                                                              |                                                                                                                                                                                                    |
   |                                                                              | **Tags:**                                                                                                                                                                                          |
   |                                                                              |                                                                                                                                                                                                    |
   |                                                                              | atp.Status=draft                                                                                                                                                                                   |
   |                                                                              |                                                                                                                                                                                                    |
   |                                                                              | atp.recommendedPackage=PlatformHealthManagementContributions                                                                                                                                       |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                     | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                     |
   |                                                                              |                                                                                                                                                                                                    |
   |                                                                              | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement                                                                     |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                | **Type**                                                                   | **Mult.** | **Kind** | **Note**                                                                                       |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | .. _`PlatformHealthManagementContribution.checkpoint`:                       | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`            | \*        | aggr     | Collection of checkpoints in the context of a PlatformHealthManagementContribution.            |
   |                                                                              |                                                                            |           |          |                                                                                                |
   | checkpoint                                                                   |                                                                            |           |          | **Stereotypes:** atpSplitable                                                                  |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | \ **Tags:**                                                                                    |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Splitkey=checkpoint.shortName                                                              |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Status=draft                                                                               |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | xml.sequenceOffset=10                                                                          |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | .. _`PlatformHealthManagementContribution.globalSupervision`:                | :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>`                    | \*        | aggr     | Collection of GlobalSupervisions in the context of a PlatformHealthManagementContribution.     |
   |                                                                              |                                                                            |           |          |                                                                                                |
   | globalSupervision                                                            |                                                                            |           |          | **Stereotypes:** atpSplitable                                                                  |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | \ **Tags:**                                                                                    |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Splitkey=globalSupervision.shortName                                                       |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Status=draft                                                                               |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | xml.sequenceOffset=30                                                                          |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | .. _`PlatformHealthManagementContribution.healthChannel`:                    | :ref:`HealthChannel<ARMetaClass_HealthChannel>`                            | \*        | aggr     | Collection of HealthChannels in the context of a PlatformHealthManagementContribution.         |
   |                                                                              |                                                                            |           |          |                                                                                                |
   | healthChannel                                                                |                                                                            |           |          | **Stereotypes:** atpSplitable                                                                  |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | \ **Tags:**                                                                                    |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Splitkey=healthChannel.shortName                                                           |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Status=draft                                                                               |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | xml.sequenceOffset=40                                                                          |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+
   | .. _`PlatformHealthManagementContribution.SupervisionModeCondition`:         | :ref:`SupervisionModeCondition<ARMetaClass_SupervisionModeCondition>`      | \*        | aggr     | Collection of SupervisionModeConditions in the context of a                                    |
   |                                                                              |                                                                            |           |          | PlatformHealthManagementContribution.                                                          |
   | SupervisionModeCondition                                                     |                                                                            |           |          | **Stereotypes:** atpSplitable                                                                  |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | \ **Tags:**                                                                                    |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Splitkey=SupervisionModeCondition.shortName                                                |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | atp.Status=draft                                                                               |
   |                                                                              |                                                                            |           |          |                                                                                                |
   |                                                                              |                                                                            |           |          | xml.sequenceOffset=20                                                                          |
   +------------------------------------------------------------------------------+----------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------+

.. sw_req:: Enabling of PlatformHealthManagementContribution on a Machine
   :id: TPS_MANI_03502
   :status: rejected
   :reject_reason: requirement is valid, but will be covered in tooling

   To enable an instance of PlatformHealthManagementContribution on a specific Machine the
   PlatformHealthManagementContribution shall be mapped to the Machine via a PhmContributionToMachineMapping.

   (RS_MANI_00023, RS_MANI_00032)


.. sw_req:: No support for cross PlatformHealthManagementContribution references
   :id: CONSTR_3568
   :status: rejected
   :reject_reason: requirement is valid, but will be covered in tooling

   All references originating on elements aggregated by one PlatformHealthManagementContribution shall only refer to
   elements that are part of the same PlatformHealthManagementContribution aggregation chain.

.. _Table__AR_MetaModel_PhmContributionToMachineMapping:

   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                           | **PhmContributionToMachineMapping**\ _`ARMetaClass_PhmContributionToMachineMapping`                                                                                                                                                                      |
   +=====================================================================+==========================================================================================================================================================================================================================================================+
   | **Package**                                                         | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                                                               |
   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                            | This element associates one or more PlatformHealthManagementContributions with a Machine.                                                                                                                                                                |
   |                                                                     |                                                                                                                                                                                                                                                          |
   |                                                                     | **Tags:**                                                                                                                                                                                                                                                |
   |                                                                     |                                                                                                                                                                                                                                                          |
   |                                                                     | atp.Status=draft                                                                                                                                                                                                                                         |
   |                                                                     |                                                                                                                                                                                                                                                          |
   |                                                                     | atp.recommendedPackage=PhmContributionToMachineMappings                                                                                                                                                                                                  |
   +---------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                            | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`      |
   +---------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                       | **Type**                                                                                       | **Mult.** | **Kind** | **Note**                                                                                                                         |
   +---------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`PhmContributionToMachineMapping.machine`:                      | Machine                                                                                        | 0..1      | ref      | This reference identifies the Machine in the context of the PhmContributionToMachineMapping.                                     |
   |                                                                     |                                                                                                |           |          |                                                                                                                                  |
   | machine                                                             |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`PhmContributionToMachineMapping.phmContribution`:              | :ref:`PlatformHealthManagementContribution<ARMetaClass_PlatformHealthManagementContribution>`  | \*        | ref      | This reference identifies one or more PlatformHealthManagementContributions in the context of a PhmContributionToMachineMapping. |
   |                                                                     |                                                                                                |           |          |                                                                                                                                  |
   | phmContribution                                                     |                                                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------+------------------------------------------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+

An application software can define the usage of several Platform Health Management supervisions (see chapter
`3.9.2 Supervised Entities and Checkpoints`_\ ) and health channels (see chapter `3.9.3 Health Channels`_\ ).

In order to define the interaction between the application software and the Platform Health Management the
PlatformHealthManagementContribution creates its own representations of the RPortPrototypes typed by the
PhmSupervisedEntityInterface and PhmHealthChannelInterface and creates relations to the application software
RPortPrototypes (see figure **Interaction of application software with the platform health manager** ).

In chapter `3.9.2 Supervised Entities and Checkpoints`_ it is explained that the application software just calls methods in
the context of the respective RPortPrototypes to interact with the Platform Health Management. From the application
developer these methods have no addressing information, because the identity of the RPortPrototype is the
identification in the scope of the application software.

The deployed structure (according to figure **Modeling of PlatformHealthManagementContribution** ) however requires
more information when an *API* at the Platform Health Manager is called, namely:

- RPortPrototype.Referrable.shortName i.e. *InstanceSpecifier*
- Process identification during runtime.

.. _`Interaction of application software with the platform health manager`:

.. figure:: img/PhmComponentConnection.png

   Interaction of application software with the platform health manager

These additional arguments have to be injected to the *API* by the implementation of the interaction between the
software component and the Platform Health Management (which implements the relations from figure `Modeling of
PlatformHealthManagementContribution`_\ ). The order of this argument injection is determined by the specification of
the Platform Health Management APIs.


.. _chap_3a_PhmDesignDeployment:

9.3.2 Relation between design and deployment
--------------------------------------------

The application design in chapters `3.9.2 Supervised Entities and Checkpoints`_ and `3.9.3 Health Channels`_ uses the declarations
provided in the Interface definitions for PhmSupervisedEntityInterface and PhmHealthChannelInterface. Specifically the
handling of ids (PhmCheckpoint.checkpointId and PhmHealthChannelStatus.statusId) requires a synchronized usage with the
respective Interface definition.

It is required to establish a contract between the application code and the Phm deployment. The application code shall
only use such id values which are declared at the respective Interface definitions (see [:need:`TPS_MANI_03623`] and
[:need:`TPS_MANI_03624`]).

During the configuration of the PHM the PHM artifacts are created. At deployment state there is no access to the design
model available, thus the numeric values used for PhmCheckpoint.checkpointId and PhmHealthChannelStatus.statusId at the
Interface definition (PhmSupervisedEntityInterface and PhmHealthChannelInterface) are not available to the Phm.

Therefore the numeric values for PhmCheckpoint.checkpointId and PhmHealthChannelStatus.statusId are replicated in the
deployment model of the PHM:

- SupervisionCheckpoint.SupervisionCheckpoint.checkpointId replicates PhmCheckpoint.PhmCheckpoint.checkpointId
- HealthChannelExternalReportedStatus.HealthChannelExternalReportedStatus.statusId replicates
  PhmHealthChannelStatus.PhmHealthChannelStatus.statusId

It is a methodological task to make sure that the Ids correspond to each other and match in value. This consistency can
be checked using specific tooling on the deployment model and the design model (see also [:need:`TPS_MANI_03623`] and
[:need:`TPS_MANI_03624`]).

.. _`Example how IDs have to be in sync`:

.. figure:: img/PhmIdSync.png

   Example how IDs have to be in sync

The example in Figure `Example how IDs have to be in sync`_ illustrates that the used IDs have to in sync in order to
let design, code, and configuration work together.


9.3.3 Supervision deployment
----------------------------

In the application design chapter of this document the declaration of supervised entities and checkpoints has been
described (see section `3.9.2 Supervised Entities and Checkpoints`_\ ). These declarations provide the view on supervision
from the application software code point. Since the application Executable can be started multiple times (via
individual Processes), the configuration of the Platform Health Management needs to cope with these individual
Executable instances.

.. sw_req:: Applicability of checkpoints to a specific Process
   :id: TPS_MANI_03503
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY

   The reference SupervisionCheckpoint.process defines to which specific Process this
   SupervisionCheckpoint definition shall be applied to.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Applicability of checkpoints to a specific Process verification criteria
      :id: VC_TPS_MANI_03503

      - In Configuration:

        1. Create two SupervisionCheckpoint containers and select the referenced processes (SupervisionCheckpoint_1
           referencing Process_1 and SupervisionCheckpoint_2 referencing Process_2)
        2. Configure the instance references from the SupervisionCheckpoint containers to PhmCheckpoint containers

      - In Test Code:

        1. From a supervised entity of Process_1, report SupervisionCheckpoint_1 such that there are supervision failures.
        2. Verify that the local supervision status of the supervised entity in Process_1 is updated (verify using DLT logs)
        3. From another supervised entity of Process_1, report SupervisionCheckpoint_2 such that there are supervision failures.
        4. Verify that there are no supervision failures reported by PHM daemon for the second supervised entity
        5. From a supervised entity of Process_2, report SupervisionCheckpoint_2 such that there are supervision failures.
        6. Verify that the local supervision status of the supervised entity in Process_2 is updated (verify using DLT logs)
        7. From another supervised entity of Process_2, report SupervisionCheckpoint_1 such that there are supervision failures.
        8. Verify that there are no supervision failures reported by PHM daemon for the second supervised entity


This means that only if a PhmCheckpoint is reported from the context of this Process it is considered to be this
SupervisionCheckpoint.

Note: If the SupervisionCheckpoint represents the supervision of the *Execution Management* process, it will not be
possible to configure SupervisionCheckpoint.SupervisionCheckpoint.process (unless there is a dummy configuration of
*Execution Management* process) as the process for Execution Management is not a modeled Process.

It is up to the Adaptive Platform Stack Vendor to define the mechanism how to identify the SupervisionCheckpoint
(thereby the supervisions AliveSupervision, DeadlineSupervision, and LogicalSupervision) corresponding to the
*Execution Management*.

.. _`Modeling of SupervisionCheckpoint`:

.. figure:: img/AR_MetaModel_DOC_PhmSupervisionCheckpointRef.png

   Modeling of SupervisionCheckpoint

For the Platform Health Management supervision to take effect it is required to define the instance the application is
executed in, thus the reference to a Process has to be taken into account. In the model the Process also defines under
which conditions (StateDependentStartupConfig) and with which arguments (ProcessArgument) the Executable will be
started.

To also define the conditions for the supervision the state dependency is defined at the supervisions as well, see
chapter `9.3.3.2 Supervision Mode`_.

For the configuration of the Platform Health Management the definition of SupervisionCheckpoint is used to stand in for
the corresponding PhmCheckpoint including the execution context of the respective Process.

The attribute SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint replicates the value of the referenced
PhmCheckpoint.PhmCheckpoint.checkpointId. During deployment the PhmSupervisedEntityInterface and its content is no
longer available and therefore needs to be made available to the Phm.

.. sw_req:: Consistency of SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint and PhmCheckpoint.PhmCheckpoint.checkpointId
   :id: TPS_MANI_03626
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by VRTE tooling (vrte_fs)

   The value of SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint shall be identical to the value of
   PhmCheckpoint.PhmCheckpoint.checkpointId which is referenced in
   SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint.

   (RS_MANI_00023, RS_MANI_00032)


.. sw_req:: Existence of SupervisionCheckpoint
   :id: TPS_MANI_03505
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For each PhmCheckpoint in the scope of a RPortPrototype typed by a PhmSupervisedEntityInterface in the application
   definition there may be a SupervisionCheckpoint defined. The correspondence of the two is defined by the instance
   reference SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint

   (RS_MANI_00023, RS_MANI_00032)

.. sw_req:: Optionality of SupervisionCheckpoint
   :id: TPS_MANI_03506
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   It is not required that every PhmSupervisedEntityInterface or PhmCheckpoint used in the context of the application
   definition eventually has a corresponding SupervisionCheckpoint defined. There may be cases where the application
   software reports some checkpoints, but they are not considered for a specific supervision.

   (RS_MANI_00023, RS_MANI_00032)

.. _Table__AR_MetaModel_SupervisionCheckpoint:

   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                             | **SupervisionCheckpoint** _`ARMetaClass_SupervisionCheckpoint`                                                                                                                                               |
   +=======================================================+==============================================================================================================================================================================================================+
   | **Package**                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                   |
   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                              | This element contains an instance reference to a RPortPrototype representing a checkpoint for Platform Health Management.                                                                                    |
   |                                                       |                                                                                                                                                                                                              |
   |                                                       | **Tags:**\ atp.Status=draft                                                                                                                                                                                  |
   +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                              | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                  |
   +-------------------------------------------------------+--------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                         | **Type**                                         | **Mult.** | **Kind** | **Note**                                                                                                                           |
   +-------------------------------------------------------+--------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionCheckpoint.checkpointId`:             | PositiveInteger                                  | 0..1      | attr     | Defines the numeric value which is used to identify the reporting of this SupervisionCheckpoint to the Phm.                        |
   |                                                       |                                                  |           |          |                                                                                                                                    |
   | checkpointId                                          |                                                  |           |          |                                                                                                                                    |
   |                                                       |                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                                        |
   +-------------------------------------------------------+--------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionCheckpoint.phmCheckpoint`:            | `PhmCheckpoint`_                                 | 0..1      | iref     | Instance reference to the PhmCheckpoint defined in the context of a PortInterface.                                                 |
   |                                                       |                                                  |           |          |                                                                                                                                    |
   | phmCheckpoint                                         |                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                                        |
   |                                                       |                                                  |           |          |                                                                                                                                    |
   |                                                       |                                                  |           |          | \ **InstanceRef implemented by:**\ \ PhmCheckpointInExecutableInstanceRef                                                          |
   +-------------------------------------------------------+--------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionCheckpoint.process`:                  | `Process`_                                       | 0..1      | ref      | Reference to the Process this checkoint shall be monitored.                                                                        |
   |                                                       |                                                  |           |          |                                                                                                                                    |
   | process                                               |                                                  |           |          | **Tags:**\ atp.Status=draft                                                                                                        |
   +-------------------------------------------------------+--------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Mandatory SupervisionCheckpoint.SupervisionCheckpoint.process reference
   :id: TPS_MANI_03651
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   Unless the SupervisionCheckpoint refers to a PhmCheckpoint which is defined in the scope of the *Execution Management*,
   each SupervisionCheckpoint shall define a process reference **at the time when the integration into a SoftwareCluster
   is finished**.

   (RS_MANI_00023, RS_MANI_00032)

.. sw_req:: Consistent SupervisionCheckpoint.SupervisionCheckpoint.process reference
   :id: CONSTR_3649
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   If a SupervisionCheckpoint refers to a Process in the role SupervisionCheckpoint.process, then

   - the SupervisionCheckpoint shall refer to a PhmCheckpoint which is defined in a PhmSupervisedEntityInterface and
   - that PhmSupervisedEntityInterface types an RPortPrototype of an AdaptiveApplicationSwComponentType and
   - that AdaptiveApplicationSwComponentType is used in the scope of an Executable and
   - that Executable is referenced by the same Process as SupervisionCheckpoint.SupervisionCheckpoint.process.


.. sw_req:: Multiplicity of reference SupervisionCheckpoint.SupervisionCheckpoint.phmCheckpoint
   :id: CONSTR_1742
   :status: rejected
   :reject_reason: Requirement should be implemented by tooling

   At the time of deployment of a SupervisionCheckpoint, one reference to meta-class PhmCheckpoint in the role
   SupervisionCheckpoint.phmCheckpoint shall exist.


.. sw_req:: Counterpart of PhmCheckpoint
   :id: CONSTR_1764
   :status: rejected
   :reject_reason: requirement is valid, but must be covered in safety manual

   Each PhmCheckpoint shall be referenced once and only once in the role
   PhmCheckpointInExecutableInstanceRef.targetPhmCheckpoint by a PhmCheckpointInExecutableInstanceRef with the same
   Executable and chain of PhmCheckpointInExecutableInstanceRef.contextComponentPrototype and
   PhmCheckpointInExecutableInstanceRef.contextRPortPrototype that is aggregated by a SupervisionCheckpoint in combination
   with a specific Process. This reference shall exist **at the time when the integration into a SoftwareCluster is
   finished**.


This means that each SupervisionCheckpoint is the unique representation of the corresponding PhmCheckpoint instance in
the context of a PhmCheckpointInExecutableInstanceRef and one Process.

Please note that the detailed modeling of the «InstanceRef» from SupervisionCheckpoint to PhmCheckpoint is documented
in section `Modeling of PHM-related InstanceRefs`_.


9.3.3.1 Global supervision
^^^^^^^^^^^^^^^^^^^^^^^^^^

The GlobalSupervision collects AliveSupervisions, LogicalSupervisions, and DeadlineSupervisions and aggregates the
individual states of these supervisions into one GlobalSupervision status (see also figure `Modeling of
GlobalSupervision`_\ ).

.. _`Modeling of GlobalSupervision`:

.. figure:: img/AR_MetaModel_DOC_PhmSupervision.png

   Modeling of GlobalSupervision

.. sw_req:: SupervisionCheckpoints in the context of a GlobalSupervision
   :id: CONSTR_3623
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   All SupervisionCheckpoints belonging to the same PhmSupervisedEntityInterface instance (SupervisionCheckpoints with
   identical PhmCheckpointInExecutableInstanceRef.PhmCheckpointInExecutableInstanceRef.contextRootSwComponentPrototype,
   PhmCheckpointInExecutableInstanceRef.contextComponentPrototype,
   PhmCheckpointInExecutableInstanceRef.contextRPortPrototype, and SupervisionCheckpoint.process references) shall only be
   referenced by PhmSupervisions which are aggregated by the same GlobalSupervision.

.. sw_req:: At least one Supervision defined in the context of a GlobalSupervision
   :id: CONSTR_3624
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   At least one AliveSupervision, LogicalSupervision, or DeadlineSupervision shall be defined in the scope of a
   GlobalSupervision **at the time when the integration into a SoftwareCluster is finished**.

.. sw_req:: Applicability of global supervision without Process context
   :id: TPS_MANI_03512
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY

   The aggregated AliveSupervisions, LogicalSupervisions, and DeadlineSupervisions contributing to a specific
   GlobalSupervision may refer to SupervisionCheckpoints where each SupervisionCheckpoint may refer to a different Process.

   (RS_MANI_00023, RS_MANI_00032)


   .. verify:: global supervision without Process verification criteria
      :id: VC_TPS_MANI_03512

      1. Configure a Global Supervision with elementary supervisions in 3 different processes
      2. Verify the status of Global is OK when checkpoints are reported to satisfy all elementary supervisions across all 3 processes
      3. Verify that when one alive, deadline, logical supervision in any of the three processes fails, Global supervision expires

With [:need:`TPS_MANI_03512`] the GlobalSupervision and the aggregation AliveSupervisions, LogicalSupervisions, and
DeadlineSupervisions can be used to establish three use-cases:

- compose the status of one Executable instance (Process) in case all aggregated PhmSupervisions are defined with the
  same Process context.
- compose the status of several Executable instances (Processes) of a *FunctionGroup* in case the aggregated
  PhmSupervisions are defined with (partially) different Process contexts within a *FunctionGroup* context.
- compose the status of all Executable instances (Processes) of a *FunctionGroup* in case the aggregated PhmSupervisions
  are defined with (all) different Process contexts within a *FunctionGroup* context.

.. sw_req:: DeadlineSupervision referencing CheckpointTransition in the context of a GlobalSupervision
   :id: CONSTR_3625
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   DeadlineSupervision aggregated in a GlobalSupervision shall only refer to a CheckpointTransition which is aggregated by
   the same GlobalSupervision.


.. sw_req:: LogicalSupervision referencing CheckpointTransition in the context of a GlobalSupervision
   :id: CONSTR_3626
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   LogicalSupervision aggregated in a GlobalSupervision shall only refer to CheckpointTransitions that are aggregated by
   the same GlobalSupervision.

.. _Table__AR_MetaModel_GlobalSupervision:

   +----------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                              | **GlobalSupervision**\ _`ARMetaClass_GlobalSupervision`                                                                                                                                                                  |
   +========================================================================================+==========================================================================================================================================================================================================================+
   | **Package**                                                                            | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                               |
   +----------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                               | This element defines a collection of AliveSupervisions, DeadlineSupervisions, and LogicalSupervisions in order to provide an aggregated supervision state.                                                               |
   |                                                                                        |                                                                                                                                                                                                                          |
   |                                                                                        | **Tags:**\ atp.Status=draft                                                                                                                                                                                              |
   +----------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                               | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                              |
   |                                                                                        |                                                                                                                                                                                                                          |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                          | **Type**                                                       | **Mult.** | **Kind** | **Note**                                                                                                                         |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.aliveSupervision`:                                              | :ref:`AliveSupervision<ARMetaClass_AliveSupervision>`          | \*        | aggr     | Collection of AliveSupervisions in the context of this GlobalSupervision.                                                        |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | aliveSupervision                                                                       |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.deadlineSupervision`:                                           | :ref:`DeadlineSupervision<ARMetaClass_DeadlineSupervision>`    | \*        | aggr     | Collection of DeadlineSupervisions in the context of this GlobalSupervision.                                                     |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | deadlineSupervision                                                                    |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.logicalSupervision`:                                            | :ref:`LogicalSupervision<ARMetaClass_LogicalSupervision>`      | \*        | aggr     | Collection of LogicalSupervisions in the context of this GlobalSupervision.                                                      |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | logicalSupervision                                                                     |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.noSupervision`:                                                 | :ref:`NoSupervision<ARMetaClass_NoSupervision>`                | \*        | aggr     | Collection of NoSupervisions in the context of this GlobalSupervision.                                                           |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | noSupervision                                                                          |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.supervisionMode`:                                               | :ref:`SupervisionMode<ARMetaClass_SupervisionMode>`            | \*        | aggr     | Collection of SupervisionModes in the context of this GlobalSupervision.                                                         |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | supervisionMode                                                                        |                                                                |           |          | **Stereotypes:**\ atpSplitable                                                                                                   |
   |                                                                                        |                                                                |           |          | **Tags:**\                                                                                                                       |
   |                                                                                        |                                                                |           |          | atp.Splitkey=supervisionMode.shortName                                                                                           |
   |                                                                                        |                                                                |           |          | atp.Status=draft                                                                                                                 |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+
   | .. _`GlobalSupervision.transition`:                                                    | :ref:`CheckpointTransition<ARMetaClass_CheckpointTransition>`  | \*        | aggr     | Collection of CheckpointTransitions in the context of this GlobalSupervision.                                                    |
   |                                                                                        |                                                                |           |          |                                                                                                                                  |
   | transition                                                                             |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                                                      |
   +----------------------------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------+

9.3.3.2 Supervision Mode
^^^^^^^^^^^^^^^^^^^^^^^^

Expected execution (timing or sequence) of the Software can change based on certain conditions. Hence, the value of the
Supervision attributes might have to be changed based on conditions as well. SupervisionMode defines the Supervision
attributes which change based on the referenced SupervisionMode.modeCondition.

The Execution Management may use *Function Group*\ s and *Function Group State*\ s to define the startup conditions of
application software. The behavior of the application software can change based on the *Function Group State*. Hence
the monitoring shall also be configurable based on *Function Group State* changes.

.. _`Mode dependent supervision`:

.. figure:: img/AR_MetaModel_DOC_PhmModeDependentSupervision.png

   Mode dependent supervision

A SupervisionMode does define a set of PhmSupervisions in the role SupervisionMode.activeSupervision which shall be
active while this SupervisionMode is active. This modeling allows for one specific PhmSupervision to be defined as
active in several SupervisionModes.

.. sw_req:: Collection of supervisions into a GlobalSupervision
   :id: TPS_MANI_03513
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY

   The PhmSupervisions referenced from a SupervisionMode in the role SupervisionMode.activeSupervision are taken into
   account to evaluate the supervision status of the GlobalSupervision in that particular SupervisionMode.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Collection of supervisions into a global supervision verification criteria
      :id: VC_TPS_MANI_03513

      1. Configure 2 alive supervisions, each active in a different SupervisionMode
      2. Verify that the GlobalSupervision state shall be determined only by active alive supervision in the corresponding mode.

.. sw_req:: Semantics of several supervisionMode references for one supervision
   :id: TPS_MANI_03633
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY

   If a PhmSupervision is referenced in the role SupervisionMode.activeSupervision then this PhmSupervision will be active
   while the referencing SupervisionMode is active.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Several supervisionMode references for one supervision
      :id: VC_TPS_MANI_03633

      1. Configure a supervision mode containing several alive, deadline and logical supervisions and defined as active.
      2. During evaluation of supervision status, check if the alive, deadline and logical supervisions are performed and supervision results are updated based on the same.

.. _Table__AR_MetaModel_SupervisionMode:

   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                 | **SupervisionMode**\ _`ARMetaClass_SupervisionMode`                                                                                                                                                                                |
   +===========================================================================================+====================================================================================================================================================================================================================================+
   | **Package**                                                                               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                                         |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                  | This element defines a SupervisionMode.                                                                                                                                                                                            |
   |                                                                                           |                                                                                                                                                                                                                                    |
   |                                                                                           | **Tags:**\ atp.Status=draft                                                                                                                                                                                                        |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                  | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                        |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                             | **Type**                                                               | **Mult.** | **Kind** | **Note**                                                                                                                           |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionMode.activeSupervision`:                                                  | :ref:`PhmSupervision<ARMetaClass_PhmSupervision>`                      | *         | ref      | The reference defines which PhmSupervisions shall be active in this specific SupervisionMode.                                      |
   |                                                                                           |                                                                        |           |          |                                                                                                                                    |
   | activeSupervision                                                                         |                                                                        |           |          | **Tags:**\ atp.Status=draft                                                                                                        |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionMode.expiredSupervisionTolerance`:                                        | TimeValue                                                              | 0..1      | attr     | Defines in this SupervisionMode the acceptable amount of time with EXPIRED supervision status of the enclosing GlobalSupervision   |
   |                                                                                           |                                                                        |           |          | before it is considered STOPPED.                                                                                                   |
   |                                                                                           |                                                                        |           |          |                                                                                                                                    |
   | expiredSupervisionTolerance                                                               |                                                                        |           |          | **Tags:**\ atp.Status=draft                                                                                                        |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`SupervisionMode.modeCondition`:                                                      | :ref:`SupervisionModeCondition<ARMetaClass_SupervisionModeCondition>`  | 0..1      | ref      | Reference to SupervisionModeCondition (Condition under which the configuration made under this SupervisionMode are to              |
   |                                                                                           |                                                                        |           |          | be applied).                                                                                                                       |
   | modeCondition                                                                             |                                                                        |           |          |                                                                                                                                    |
   +-------------------------------------------------------------------------------------------+------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Expiration tolerance for SupervisionMode
   :id: TPS_MANI_03514
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SB_EXE_RB-PHMD

   The attribute SupervisionMode.expiredSupervisionTolerance defines the time which a GlobalSupervision is
   maintained in the state *expired* before it is considered *stopped* in that particular SupervisionMode.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Expiration tolerance for SupervisionMode verification criteria
      :id: VC_TPS_MANI_03514

      1. Configure the Global supervision for a specific SupervisionMode and set
         SupervisionMode.expiredSupervisionTolerance to a defined value (>0)
      2. Verify that, once the Global Supervision status is set to "EXPIRED", verify if Global supervision is set to "STOPPED" after
         the supervision cycles "expiredSupervisionTolerance" for this specific mode.
      3. Repeat same steps with same global supervision but in different SupervisionMode and different value.

.. sw_req:: Existence of SupervisionMode.expiredSupervisionTolerance
   :id: CONSTR_3639
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For each SupervisionMode the attribute SupervisionMode.expiredSupervisionTolerance shall exist **at the time when the
   integration into a SoftwareCluster is finished**.


.. sw_req:: Existence of SupervisionMode.SupervisionMode.modeCondition
   :id: CONSTR_3640
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For each SupervisionMode the attribute SupervisionMode.modeCondition shall exist **at the time when the integration
   into a SoftwareCluster is finished**.


.. sw_req:: Supervision cycle for GlobalSupervision
   :id: TPS_MANI_03552
   :status: obsolete
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SB_EXE_RB-PHMD
   :reject_reason:
       This requirement is removed in AUTOSAR 21-11

   The attribute `GlobalSupervision.supervisionCycle` defines at which rate the GlobalSupervision shall be monitored.

   (RS_MANI_00023, RS_MANI_00032)

9.3.3.3 Supervision Mode condition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Each SupervisionMode refers to exactly one SupervisionModeCondition in the role SupervisionMode.modeCondition. The
SupervisionModeCondition defines an collection of one or several SupervisionModeCondition.stateReferences which are
combined to provide a single logical state.

The reference to *Function Group*\ s and their *Function Group State*\ s is essential for the definition of
SupervisionModeConditions as the supervised Processes are started and stopped according to changes in *Function Group
State*\ s.

.. _`Modeling of SupervisionMode`:

.. figure:: img/AR_MetaModel_DOC_PhmSupervisionMode.png

   Modeling of SupervisionMode

.. _Table__AR_MetaModel_SupervisionModeCondition:

   +--------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                        | **SupervisionModeCondition**\ _`ARMetaClass_SupervisionModeCondition`                                                                                                        |
   +==================================================+==============================================================================================================================================================================+
   | **Package**                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                   |
   +--------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                         | This element defines a SupervisionModeCondition in the context of platform health management contribution.                                                                   |
   |                                                  |                                                                                                                                                                              |
   |                                                  | **Tags:**\ atp.Status=draft                                                                                                                                                  |
   +--------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                         | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                  |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | **Attribute**                                    | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                        |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+
   | .. _`SupervisionModeCondition.stateReference`:   | :ref:`PhmStateReference<ARMetaClass_PhmStateReference>`             | \*        | aggr     | Collection of stateReferences.                                                  |
   |                                                  |                                                                     |           |          |                                                                                 |
   | stateReference                                   |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                     |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------+

.. sw_req:: Existence of SupervisionModeCondition.SupervisionModeCondition.stateReference
   :id: CONSTR_3627
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   At the time of deployment of SupervisionModeCondition, at least one aggregation of PhmStateReference in the role
   SupervisionModeCondition.SupervisionModeCondition.stateReference shall exist.

_Table__AR_MetaModel_FunctionGroupPhmStateReference:

   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **FunctionGroupPhmStateReference**\ _`ARMetaClass_FunctionGroupPhmStateReference`                                                                                                  |
   +============================================================+====================================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                         |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | Function Group state dependency.                                                                                                                                                   |
   |                                                            |                                                                                                                                                                                    |
   |                                                            | **Tags:**\ atp.Status=draft                                                                                                                                                        |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARObject, :ref:`PhmStateReference<ARMetaClass_PhmStateReference>`                                                                                                                  |
   +------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                              |
   +------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------+
   | .. _`FunctionGroupPhmStateReference.functionGroupState`:   | **ModeDeclaration**                                                 | 0..1      | iref     | This represent the applicable functionGroupState.                                     |
   |                                                            |                                                                     |           |          |                                                                                       |
   | functionGroupState                                         |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                           |
   |                                                            |                                                                     |           |          | \ **InstanceRef implemented by:**\ \ FunctionGroupStateInFunctionGroupSetInstanceRef  |
   +------------------------------------------------------------+---------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------+

.. sw_req:: Reference to Function Group State from a SupervisionModeCondition
   :id: CONSTR_3628
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   If a *Function Group State* is referenced by a SupervisionModeCondition in the scope of one GlobalSupervision, then
   that same *Function Group State* shall NOT be referenced by any other SupervisionModeCondition in the scope of the same
   GlobalSupervision.

Rational for [:need:`CONSTR_3628`]: It is guaranteed that only one of the SupervisionModes is active at any point in
time. The SupervisionModeConditions referenced under a GlobalSupervision in the context of SupervisionMode shall be
mutually exclusive.

E.g. Following SupervisionModeConditions referenced under the same GlobalSupervision in the context of SupervisionMode
is not allowed:

- SupervisionModeCondition_1:

  (FunctionGroup_X in State 'a') or (FunctionGroup_X in State 'b')
- SupervisionModeCondition_2:

  (FunctionGroup_X in State 'a') or (FunctionGroup_X in State 'c')

In the above example, (FunctionGroup_X in State 'a') is common between the 2 SupervisionModeConditions.

.. sw_req:: Identical Function Group in the scope of a GlobalSupervision
   :id: CONSTR_3629
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   Within the context of one GlobalSupervision, all SupervisionMode.SupervisionMode.modeCondition shall only aggregate
   FunctionGroupPhmStateReferences in the role SupervisionModeCondition.stateReference where the reference
   FunctionGroupPhmStateReference.FunctionGroupPhmStateReference.functionGroupState.FunctionGroupStateInFunctionGroupSetInstanceRef.contextModeDeclarationGroupPrototype
   refers to the identical ModeDeclarationGroupPrototype (that implements the *Function Group*, as far as state management
   is concerned).

That is, within the context of one GlobalSupervision, all
SupervisionMode.SupervisionMode.modeCondition.SupervisionModeCondition.stateReference shall reference states(modes) of
the same *Function Group*.

.. sw_req:: GlobalSupervision and Process relation
   :id: CONSTR_3630
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   Within the context of one GlobalSupervision, all aggregated PhmSupervisions shall refer to SupervisionCheckpoints where
   the referenced Process aggregates a Process.stateDependentStartupConfig that in turn refers to a
   StateDependentStartupConfig.functionGroupState where the
   FunctionGroupStateInFunctionGroupSetInstanceRef.contextModeDeclarationGroupPrototype refers to the identical
   ModeDeclarationGroupPrototype (that implements the *Function Group*, as far as state management is concerned).

That is, all PhmSupervisions aggregated in a GlobalSupervision are referencing SupervisionCheckpoints corresponding to
Processes that are configured to be executed in state/s of the same *Function Group*.

.. sw_req:: Global supervision restricted to one Function Group
   :id: CONSTR_3631
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   The *Function Group* (ModeDeclarationGroupPrototype) referenced in [:need:`CONSTR_3629`] and [:need:`CONSTR_3630`]
   shall be identical for one particular GlobalSupervision.

.. _`Modeling of FunctionGroupPhmStateReference`:

.. figure:: img/AR_MetaModel_DOC_PhmSupervisionModeDetails.png

   Modeling of FunctionGroupPhmStateReference

.. sw_req:: Supervision of a Supervised Entity Instance in the scope of a Function Group State
   :id: CONSTR_3632
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   If a Supervised Entity Instance is configured to be supervised (has AliveSupervision / DeadlineSupervision /
   LogicalSupervision configured) in at least one *Function Group State*, then it shall be configured to be supervised or
   not supervised (NoSupervision configured) in all *Function Group state*\ s in which the corresponding Process is
   configured to be executed.

Rationale for [:need:`CONSTR_3632`]: The configuration of supervision for a specific Supervised Entity Instance is not
missed unintentionally in a *Function Group state*.

Note that [:need:`CONSTR_3632`] requires for the Supervised Entity Instance to be part of the supervision definition in
all *Function Group state*\ s if the Supervised Entity Instance is configured to be supervised in at least one
*Function Group state*. In case there is no supervision required in a specific *Function Group state* (because the
Supervised Entity Instance does not need to be supervised in that specific *Function Group state*\ ) then NoSupervision
can be configured for that Supervised Entity Instance.

Note: If a Process survives a *Function Group State* change running (because the Process is defined to be running in
two consecutive *Function Group States*\ ), then it is important that the configuration of the
SupervisionMode.activeSupervision for the Supervised Entity Instances corresponding to the Process is identical for the
SupervisionModes that corresponds to the affected *Function Group States*. This relations can not be formally expressed
(because the possible *Function Group State* transitions are not formalized) and therefore this restriction can not be
defined as a constraint.

A possible mitigation strategy is to define different Process arguments and therefore force a re-start of the Process,
even if the *Function Group States* have been switched consecutively.


9.3.3.4 NoSupervision definition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In the scope of a GlobalSupervision, a NoSupervision can be defined for a Supervised Entity Instance as a whole. A
NoSupervision can be configured to indicate that this Supervised Entity Instance shall not be monitored by the Phm in a
specific SupervisionMode.

The Supervised Entity Instance is identified using the NoSupervision.NoSupervision.targetPhmSupervisedEntity instance
ref and NoSupervision.NoSupervision.process reference.

   .. _Table__AR_MetaModel_NoSupervision:

   +--------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                        | **NoSupervision**\ _`ARMetaClass_NoSupervision`                                                                                                                                                         |
   +==================================================+=========================================================================================================================================================================================================+
   | **Package**                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                              |
   +--------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                         | This element defines a SupervisionModeCondition in the context of platform health management contribution.                                                                                              |
   |                                                  |                                                                                                                                                                                                         |
   |                                                  | **Tags:**\ atp.Status=draft                                                                                                                                                                             |
   +--------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                         | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                             |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                    | **Type**                                                            | **Mult.** | **Kind** | **Note**                                                                                                   |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | .. _`NoSupervision.process`:                     | **Process**                                                         | 0..1      | ref      | Reference to the Process this NoSupervision applies to.                                                    |
   |                                                  |                                                                     |           |          |                                                                                                            |
   | process                                          |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+
   | .. _`NoSupervision.targetPhmSupervisedEntity`:   | :ref:`RPortPrototype<ARMetaClass_RPortPrototype>`                   | 0..1      | iref     | Instance reference to the RPortPrototype which represents the Supervised Entity instance.                  |
   |                                                  |                                                                     |           |          |                                                                                                            |
   | targetPhmSupervisedEntity                        |                                                                     |           |          | **Tags:**\ atp.Status=draft                                                                                |
   +--------------------------------------------------+---------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------+

.. sw_req:: Existence of NoSupervision.NoSupervision.targetPhmSupervisedEntity
   :id: CONSTR_3674
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For each NoSupervision the attribute NoSupervision.targetPhmSupervisedEntity shall exist **at the time when the
   integration into a SoftwareCluster is finished**.

.. sw_req:: Existence of NoSupervision.NoSupervision.process
   :id: CONSTR_3675
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For each NoSupervision the attribute NoSupervision.process shall exist **at the time when the integration into a
   SoftwareCluster is finished**.

.. sw_req:: Exclusive usage of NoSupervision
   :id: CONSTR_3676
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   For a *Supervised Entity Instance*, in a given SupervisionMode, either *Supervision* (AliveSupervision,
   DeadlineSupervision, and/or LogicalSupervision referencing SupervisionCheckpoint corresponding to the *Supervised
   Entity Instance*\ ) or NoSupervision shall be configured, but not both.


AliveSupervision definition
^^^^^^^^^^^^^^^^^^^^^^^^^^^

In the scope of a GlobalSupervision an AliveSupervision can be defined for a specific SupervisionCheckpoint.
AliveSupervision can be used to define in which timing boundaries one specific checkpoint shall be monitored.

.. sw_req:: Definition of an AliveSupervision for a SupervisionCheckpoint
   :id: TPS_MANI_03508
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_HEAL_CP_SUPERVISION,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   An AliveSupervision definition provides attributes to configure the supervision of the referenced SupervisionCheckpoint.

   - AliveSupervision.aliveReferenceCycle defines the time base used to monitor the reporting of this specific
     SupervisionCheckpoint
   - AliveSupervision.expectedAliveIndications defines the number of indications which shall be observed during the time
     period defined by AliveSupervision.aliveReferenceCycle
   - AliveSupervision.minMargin and AliveSupervision.maxMargin define the acceptable deviation from the
     AliveSupervision.expectedAliveIndications within the time period defined by AliveSupervision.aliveReferenceCycle

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Definition of an AliveSupervision verification criteria
      :id: VC_TPS_MANI_03508

      - In Configuration:

        1. Configure AliveSupervision for LocalSupervision container
        2. Configure aliveReferenceCycle,Checkpoint,expectedAliveIndications,minMargin and maxMargin.
        3. Make reference to the above localsupervision in one of the globalsupervisions

      - In Test Code:

        1. Call ReportCheckpoint from the process configured for the above aliveSupervision.
        2. Verify the supervision status expires only in case of deviation from min-max margins (DLT error/warning
           messages related to Alive supervision failures).

.. sw_req:: Definition of no minimum alive supervision
   :id: TPS_MANI_03575
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   If the value AliveSupervision.AliveSupervision.minMargin equals 0, this defines that no minimum alive supervision shall
   be performed.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: no minimum alive supervision verification criteria
      :id: VC_TPS_MANI_03575

      - In Configuration:

        1. Configure AliveSupervision for LocalSupervision container
        2. Configure aliverReferenceCycle,Checkpoint,expectedAliveIndications,maxMargin and minMargin as 0
        3. Make reference to the above localsupervision in one of the globalsupervisions

      - In Test Code:

        1. Call ReportCheckpoint from the process configured for the above aliveSupervision.
        2. Verify the supervision status doesn't expire when number of reported checkpoints is less than the expectedAliveIndications value
           (no DLT error/warning messages related to alive supervision failures)


.. sw_req:: Definition of no maximum alive supervision
   :id: TPS_MANI_03576
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   If the value AliveSupervision.AliveSupervision.maxMargin equals INF, this defines that no maximum alive supervision
   shall be performed.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Definition of no maximum alive supervision Verification Criteria
      :id: VC_TPS_MANI_03576

      - In Configuration:

        1. Configure AliveSupervision for LocalSupervision container
        2. Configure aliveReferenceCycle,Checkpoint,expectedAliveIndications,minMargin and maxMargin as INF
        3. Make reference to the above localsupervision in one of the globalsupervisions

      - In Test Code:

        1. Call ReportCheckpoint from the process configured for the above aliveSupervision.
        2. Verify the supervision status doesn't expire when number of reported checkpoints is greater than the expectedAliveIndications value
           (no DLT error/warning messages related to alive supervision failures).
        3. Verify by reporting checkpoints in an infinite loop

.. sw_req:: Only one AliveSupervision per SupervisionCheckpoint
   :id: CONSTR_3539
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte_fs tooling

   A SupervisionCheckpoint shall only be referenced up to once by an AliveSupervision in the role
   AliveSupervision.checkpoint in the context of an identical SupervisionMode.

.. sw_req:: Failure tolerance for AliveSupervision
   :id: TPS_MANI_03515
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_HEAL_CP_SUPERVISION,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   The attribute AliveSupervision.AliveSupervision.failedReferenceCyclesTolerance defines the acceptable amount of
   AliveSupervision.AliveSupervision.aliveReferenceCycles with incorrect/failed AliveSupervision.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Expiration tolerance for AliveSupervision verification criteria
      :id: VC_TPS_MANI_03515

      - In Configuration:
         1. Configure AliveSupervision with failedReferenceCyclesTolerance defined.
         2. The AliveSupervision belongs to a GlobalSupervision
      - In Test Code:
         1. Verify that the Alive Supervision Status is updated to Expired after the defined number of failedReferenceCyclesTolerance

.. _Table__AR_MetaModel_AliveSupervision:

   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                              | **AliveSupervision**\ _`ARMetaClass_AliveSupervision`                                                                                                            |
   +========================================================================+==================================================================================================================================================================+
   | **Package**                                                            | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                       |
   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                               | Defines an AliveSupervision for one checkpoint.                                                                                                                  |
   |                                                                        |                                                                                                                                                                  |
   |                                                                        | **Tags:**\ atp.Status=draft                                                                                                                                      |
   +------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                               | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PhmSupervision, :ref:`Referrable<ARMetaClass_Referrable>`                      |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | **Attribute**                                                          | **Type**                                                         | **Mult.** | **Kind** | **Note**                                                               |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.aliveReferenceCycle`:                            | TimeValue                                                        | 0..1      | attr     | Time period at which the Alive Supervision mechanism compares the      |
   |                                                                        |                                                                  |           |          | against the expectedAliveIndications.                                  |
   | aliveReferenceCycle                                                    |                                                                  |           |          |                                                                        |
   |                                                                        |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.checkpoint`:                                     | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`  | 0..1      | ref      | Reference to a checkpoint in the context of AliveSupervision.          |
   |                                                                        |                                                                  |           |          |                                                                        |
   | checkpoint                                                             |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.expectedAliveIndications`:                       | PositiveInteger                                                  | 0..1      | attr     | Defines the amount of expected Alive Indications of the                |
   |                                                                        |                                                                  |           |          | SupervisionCheckpoint within the aliveReferenceCycle.                  |
   | expectedAliveIndications                                               |                                                                  |           |          |                                                                        |
   |                                                                        |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.failedReferenceCyclesTolerance`:                 | PositiveInteger                                                  | 0..1      | attr     | This attribute defines the acceptable amount of alive                  |
   |                                                                        |                                                                  |           |          | ReferenceCycles with incorrect/failed AliveSupervision.                |
   | failedReferenceCyclesTolerance                                         |                                                                  |           |          |                                                                        |
   |                                                                        |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.maxMargin`:                                      | PositiveInteger                                                  | 0..1      | attr     | Defines the amount of Alive Indications of the SupervisionCheckpoint   |
   |                                                                        |                                                                  |           |          | that are acceptable to be additional to the expectedAliveIndications   |
   | maxMargin                                                              |                                                                  |           |          | within the aliveReferenceCycle.                                        |
   |                                                                        |                                                                  |           |          |                                                                        |
   |                                                                        |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+
   | .. _`AliveSupervision.minMargin`:                                      | PositiveInteger                                                  | 0..1      | attr     | Defines the amount of Alive Indications of the SupervisionCheckpoint   |
   |                                                                        |                                                                  |           |          | that are acceptable to be missing to the expectedAliveIndications      |
   | minMargin                                                              |                                                                  |           |          | within the aliveReferenceCycle.                                        |
   |                                                                        |                                                                  |           |          |                                                                        |
   |                                                                        |                                                                  |           |          | **Tags:**\ atp.Status=draft                                            |
   +------------------------------------------------------------------------+------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------+

.. sw_req:: Mandatory attributes of AliveSupervision
   :id: CONSTR_3633
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   The following attributes of AliveSupervision shall be defined **at the time when the integration into a SoftwareCluster
   is finished**:

   - AliveSupervision.aliveReferenceCycle
   - AliveSupervision.checkpoint
   - AliveSupervision.expectedAliveIndications
   - AliveSupervision.failedReferenceCyclesTolerance
   - AliveSupervision.minMargin
   - AliveSupervision.maxMargin


9.3.3.6 CheckpointTransition definition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For the definition of further supervision strategies the need to first define possible CheckpointTransitions between
SupervisionCheckpoints arises. Since the application software design does not provide any transition definition between
checkpoints, it is essential to define possible CheckpointTransitions.

The definition of CheckpointTransitions is done in the scope of the GlobalSupervision and can be used by the
LogicalSupervision and DeadlineSupervision of the same GlobalSupervision.

.. sw_req:: Definition of a CheckpointTransition
   :id: TPS_MANI_03509
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-DEADLINE

   A CheckpointTransition defines one possible transition from the CheckpointTransition.source SupervisionCheckpoint to
   the CheckpointTransition.target SupervisionCheckpoint.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Definition of a CheckpointTransition verification criteria
      :id: VC_TPS_MANI_03509

      - In Configuration:

        1. Configure LocalSupervision container with deadline and/or logical supervisions
        2. Create CheckpointTransition child under the LocalSupervision
        3. Configure source and target checkpoints under the CheckpointTransition
        4. Reference the CheckpointTransition container in deadline or logical supervision

      - In Test Code

        1. Call ReportCheckpoint from the above configured process source followed by target checkpoints
        2. Verify the update of deadline supervision status using DLT logs
        3. Call ReportCheckpoint from the above configured process target followed by source checkpoints
        4. Verify that there was no effect to the deadline supervision status (no new error/warning logs in DLT)


.. sw_req:: Multiplicity of CheckpointTransition.CheckpointTransition.source and CheckpointTransition.CheckpointTransition.target
   :id: CONSTR_3634
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   Each CheckpointTransition shall define exactly one CheckpointTransition.source reference and one
   CheckpointTransition.target reference **at the time when the integration into a SoftwareCluster is finished**.

.. _Table__AR_MetaModel_CheckpointTransition:

   +----------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                              | **CheckpointTransition**\ _`ARMetaClass_CheckpointTransition`                                                                                      |
   +========================================+====================================================================================================================================================+
   | **Package**                            | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                         |
   +----------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                               | Defines one transition between two checkpoints.                                                                                                    |
   |                                        |                                                                                                                                                    |
   |                                        | **Tags:**\ atp.Status=draft                                                                                                                        |
   +----------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                               | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                        |
   +----------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | **Attribute**                          | **Type**                                                          | **Mult.** | **Kind** | **Note**                                                |
   +----------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | .. _`CheckpointTransition.source`:     | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`   | 0..1      | ref      | Reference to the source checkpoint for this transition. |
   |                                        |                                                                   |           |          |                                                         |
   | source                                 |                                                                   |           |          | **Tags:**\ atp.Status=draft                             |
   +----------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+
   | .. _`CheckpointTransition.target`:     | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`   | 0..1      | ref      | Reference to the target checkpoint for this transition. |
   |                                        |                                                                   |           |          |                                                         |
   | target                                 |                                                                   |           |          | **Tags:**\ atp.Status=draft                             |
   +----------------------------------------+-------------------------------------------------------------------+-----------+----------+---------------------------------------------------------+

9.3.3.7 LogicalSupervision definition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The LogicalSupervision defines a supervision graph of allowed CheckpointTransitions which is monitored by the Platform
Health Management without any timing considerations, just the order of reported checkpoints is considered for the
monitoring.

.. sw_req:: SupervisionCheckpoint in supervision graph
   :id: CONSTR_3540
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   Each SupervisionCheckpoint shall only be part of one supervision graph in the context of an identical SupervisionMode.


When a SupervisionCheckpoint belonging to the supervision graph is reported to the Platform Health Management where
there is no CheckpointTransition defined from the last reported SupervisionCheckpoint as CheckpointTransition.source to
the current reported SupervisionCheckpoint as CheckpointTransition.target, this situation violates the
LogicalSupervision.

.. sw_req:: Definition of Logical Supervision
   :id: TPS_MANI_03510
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOGICAL

   A LogicalSupervision defines relations between SupervisionCheckpoints which form a directed graph from one or more
   LogicalSupervision.initialCheckpoint SupervisionCheckpoints through a set of CheckpointTransitions defined by
   collection of LogicalSupervision.transitions to one or more LogicalSupervision.finalCheckpoint SupervisionCheckpoints.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Definition of Logical Supervision Verification Criteria
      :id: VC_TPS_MANI_03510


      - In Configuration

        1. Create LogicalSupervision child under the GlobalSupervision, map the reference checkpoint Transition

      - In Test Code:

        2. Call ReportCheckpoint from the process configured for the above Logical Supervision.
        3. Verify the supervision status expires when the reported checkpoints deviates from the graph configured
           (DLT error/warning messages related to Logical Supervision failures).


.. _Table__AR_MetaModel_LogicalSupervision:

   +------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **LogicalSupervision**\ _`ARMetaClass_LogicalSupervision`                                                                                                    |
   +============================================================+==============================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                   |
   +------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | Defines a LogicalSupervision graph consisting of transitions, initial- and final checkpoints.                                                                |
   |                                                            |                                                                                                                                                              |
   |                                                            | **Tags:**\ atp.Status=draft                                                                                                                                  |
   +------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                  |
   |                                                            |                                                                                                                                                              |
   |                                                            | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PhmSupervision, :ref:`Referrable<ARMetaClass_Referrable>`                  |
   +------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                        | **Mult.** | **Kind** | **Note**                                                            |
   +------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | .. _`LogicalSupervision.finalCheckpoint`:                  | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>` | \*        | ref      | Reference to the final Checkpoint(s) for this LogicalSupervision.   |
   |                                                            |                                                                 |           |          |                                                                     |
   | finalCheckpoint                                            |                                                                 |           |          | **Tags:**                                                           |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | atp.Status=draft                                                    |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | xml.sequenceOffset=20                                               |
   +------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | .. _`LogicalSupervision.initialCheckpoint`:                | :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>` | \*        | ref      | Reference to the initial Checkpoint(s) for this LogicalSupervision. |
   |                                                            |                                                                 |           |          |                                                                     |
   | initialCheckpoint                                          |                                                                 |           |          | **Tags:**                                                           |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | atp.Status=draft                                                    |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | xml.sequenceOffset=10                                               |
   +------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | .. _`LogicalSupervision.transition`:                       | :ref:`CheckpointTransition<ARMetaClass_CheckpointTransition>`   | \*        | ref      | Reference to the transitions for this LogicalSupervision.           |
   |                                                            |                                                                 |           |          |                                                                     |
   | transition                                                 |                                                                 |           |          | **Tags:**                                                           |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | atp.Status=draft                                                    |
   |                                                            |                                                                 |           |          |                                                                     |
   |                                                            |                                                                 |           |          | xml.sequenceOffset=30                                               |
   +------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+

.. sw_req:: Multiplicity of reference LogicalSupervision.LogicalSupervision.initialCheckpoint
   :id: CONSTR_1736
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte tooling (vrte_fs)

   At the time of deployment of a LogicalSupervision, at least one reference to meta-class SupervisionCheckpoint in the
   role LogicalSupervision.initialCheckpoint shall exist.


.. sw_req:: Multiplicity of reference LogicalSupervision.LogicalSupervision.finalCheckpoint
   :id: CONSTR_1737
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte tooling (vrte_fs)

   At the time of deployment of a LogicalSupervision, at least one reference to meta-class SupervisionCheckpoint in the
   role LogicalSupervision.finalCheckpoint shall exist.


.. sw_req:: Multiplicity of reference LogicalSupervision.LogicalSupervision.transition
   :id: CONSTR_1740
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte tooling (vrte_fs)

   At the time of deployment of a LogicalSupervision, at least one reference to meta-class CheckpointTransition in the
   role LogicalSupervision.LogicalSupervision.transition shall exist.

9.3.3.8 DeadlineSupervision definition
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The DeadlineSupervision defines timing attributes for one specific CheckpointTransition.

.. sw_req:: Definition of DeadlineSupervision
   :id: TPS_MANI_03511
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-DEADLINE

   A DeadlineSupervision defines timing attributes which are monitored by the Platform Health Management for one specific
   CheckpointTransition.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Deadline Supervision verification criteria
      :id: VC_TPS_MANI_03511

      - In Configuration:

        1. Create DeadlineSupervision child under the GlobalSupervision, map the reference checkpoint Transition and
           configure min and max deadline values.

      - In Test Code:

        1. Call ReportCheckpoint from the process configured for the above DeadlineSupervision.
        2. Verify if the deadline supervision is incorrect when the reported checkpoints deviates from the configured
           min and max deadline limit (DLT error/warning messages related to deadline supervision failures)

.. sw_req:: Mandatory attributes of DeadlineSupervision
   :id: CONSTR_3635
   :status: rejected
   :reject_reason:
      This requirement should be implemented by tooling

   The following attributes of DeadlineSupervision shall be defined **at the time when the integration into a
   SoftwareCluster is finished**:

   - DeadlineSupervision.transition
   - DeadlineSupervision.minDeadline
   - DeadlineSupervision.maxDeadline

.. sw_req:: Definition of no minimum deadline supervision
   :id: TPS_MANI_03573
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-DEADLINE

   If the value DeadlineSupervision.DeadlineSupervision.minDeadline equals 0, this defines that no minimum deadline
   supervision shall be performed.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: No minimum deadline supervision
      :id: VC_TPS_MANI_03573

      Configure a deadline supervision with minDeadline set to 0 and maxDeadline as N ms,
      Verify the supervision status doesn't fail at all  even if the target checkpoint is reported immediately after the source checkpoint.

.. sw_req:: Definition of no maximum deadline supervision
   :id: TPS_MANI_03574
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-DEADLINE

   If the value DeadlineSupervision.DeadlineSupervision.maxDeadline equals INF, this defines that no maximum deadline
   supervision shall be performed.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: No maximum deadline supervision
      :id: VC_TPS_MANI_03574

      Configure a deadline supervision with minDeadline set to N ms and maxDeadline as INF.
      verify that supervision is successful if all checkpoints reported after N ms.

.. _Table__AR_MetaModel_DeadlineSupervision:

   +-------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                         | **DeadlineSupervision**\ _`ARMetaClass_DeadlineSupervision`                                                                                                                             |
   +===================================================================+=========================================================================================================================================================================================+
   | **Package**                                                       | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                              |
   +-------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                          | Defines an DeadlineSupervision for one transition.                                                                                                                                      |
   |                                                                   |                                                                                                                                                                                         |
   |                                                                   | **Tags:**\ atp.Status=draft                                                                                                                                                             |
   +-------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                          | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                             |
   |                                                                   |                                                                                                                                                                                         |
   |                                                                   | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, PhmSupervision, :ref:`Referrable<ARMetaClass_Referrable>`                                             |
   +-------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | **Attribute**                                                     | **Type**                                                       | **Mult.** | **Kind** | **Note**                                                                                        |
   +-------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | .. _`DeadlineSupervision.checkpointTransition`:                   | :ref:`CheckpointTransition<ARMetaClass_CheckpointTransition>`  | 1         | ref      | Reference to the transition in the context of a DeadlineSupervision.                            |
   |                                                                   |                                                                |           |          |                                                                                                 |
   | checkpointTransition                                              |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +-------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | .. _`DeadlineSupervision.maxDeadline`:                            | TimeValue                                                      | 1         | attr     | Defines the longest time span before which the deadline is considered to be met for transition. |
   |                                                                   |                                                                |           |          |                                                                                                 |
   | maxDeadline                                                       |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +-------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | .. _`DeadlineSupervision.minDeadline`:                            | TimeValue                                                      | 1         | attr     | Defines the shortest time span after which the deadline is considered to be met for transition. |
   |                                                                   |                                                                |           |          |                                                                                                 |
   | minDeadline                                                       |                                                                |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +-------------------------------------------------------------------+----------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+

9.3.4 Health channel deployment
-------------------------------

The HealthChannel is used as an abstraction to the Platform Health Management input for the RecoveryNotification.

.. _`Modeling of HealthChannel`:

.. figure:: img/AR_MetaModel_DOC_PhmHealthChannelConfig.png

   Modeling of HealthChannel

.. _Table__AR_MetaModel_HealthChannel:

   +-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **HealthChannel**\ _`ARMetaClass_HealthChannel` (abstract)                                                                                         |
   +=============================================================+====================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                         |
   +-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | This element defines the source of a health channel.                                                                                               |
   |                                                             |                                                                                                                                                    |
   |                                                             | **Tags:**\ atp.Status=draft                                                                                                                        |
   +-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                        |
   +-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                              |                                                                                                                                                    |
   |                                                             |                                                                                                                                                    |
   |                                                             | :ref:`HealthChannelExternalStatus<ARMetaClass_HealthChannelExternalStatus>`, :ref:`HealthChannelSupervision<ARMetaClass_HealthChannelSupervision>` |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------+
   | **Attribute**                                               | **Type**                                                      | **Mult.** | **Kind** | **Note**                                                    |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------+
   | .. _`HealthChannel.recoveryNotification`:                   | :ref:`RecoveryNotification<ARMetaClass_RecoveryNotification>` | 0..1      | aggr     | Defines the RecoveryNotification.                           |
   |                                                             |                                                               |           |          |                                                             |
   | recoveryNotification                                        |                                                               |           |          | **Tags:**\ atp.Status=draft                                 |
   +-------------------------------------------------------------+---------------------------------------------------------------+-----------+----------+-------------------------------------------------------------+

The specialized use-cases for HealthChannels are described in the following sections. A HealthChannel can either
represent

- the status of a GlobalSupervision using the HealthChannelSupervision or
- the status of a reported PhmHealthChannelInterface using the HealthChannelExternalStatus


9.3.4.1 Supervision health channel deployment
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The HealthChannelSupervision is used to take the status of a GlobalSupervision trigger the RecoveryNotification in case
a violation is detected by the Phm.

.. sw_req:: Status for HealthChannelSupervision
   :id: TPS_MANI_03516
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SC_BOSCH_VRTE_SAF_RECOVERY

   The status of the GlobalSupervision which is referenced in the role HealthChannelSupervision.supervision is taken as
   the trigger for the RecoveryNotification.

   (RS_MANI_00023, RS_MANI_00032)

   .. verify:: Supervision health channel deployment verification criteria
      :id: VC_TPS_MANI_03516

      When a checkpoint report leads to a violation of the configured monitoring and a recovery notification is also
      configured, the recovery notification shall be triggered immediately after the error was detected by phm.

.. _Table__AR_MetaModel_HealthChannelSupervision:

   +------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                            | **HealthChannelSupervision**\ _`ARMetaClass_HealthChannelSupervision`                                                                                                         |
   +======================================================+===============================================================================================================================================================================+
   | **Package**                                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                    |
   +------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                             | This element defines a health channel representing the status of a PhmSupervision.                                                                                            |
   |                                                      |                                                                                                                                                                               |
   |                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                   |
   +------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                             | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                   |
   |                                                      |                                                                                                                                                                               |
   |                                                      | ARObject, :ref:`HealthChannel<ARMetaClass_HealthChannel>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`  |
   +------------------------------------------------------+---------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+
   | **Attribute**                                        | **Type**                                                | **Mult.** | **Kind** | **Note**                                                                                     |
   +------------------------------------------------------+---------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+
   | .. _`HealthChannelSupervision.supervision`:          | :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>` | 0..1      | ref      | Reference to the GlobalSupervision as source for the health channel.                         |
   |                                                      |                                                         |           |          |                                                                                              |
   | supervision                                          |                                                         |           |          | **Tags:**\ atp.Status=draft                                                                  |
   +------------------------------------------------------+---------------------------------------------------------+-----------+----------+----------------------------------------------------------------------------------------------+

9.3.4.2 External health channel deployment
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The HealthChannelExternalStatus is used to define a list of HealthChannelExternalReportedStatus in the role
HealthChannelExternalStatus.healthChannel. If for this HealthChannelExternalStatus and the referenced Process a status
is reported which is part of the list in HealthChannelExternalStatus.healthChannel then this
HealthChannelExternalStatus is considered violated and a notification to the respective RecoveryNotification is
performed.

.. sw_req:: Existence of HealthChannelExternalStatus
   :id: TPS_MANI_03545
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   For each RPortPrototype typed by a PhmHealthChannelInterface there may be a HealthChannelExternalStatus defined.

   (RS_MANI_00023, RS_MANI_00032)


The attribute HealthChannelExternalReportedStatus.HealthChannelExternalReportedStatus.statusId replicates the value of
the referenced PhmHealthChannelStatus.PhmHealthChannelStatus.statusId. During deployment the PhmHealthChannelInterface
and its content is no longer available and therefore needs to be made available to the Phm.

.. sw_req:: Consistency of HealthChannelExternalReportedStatus.HealthChannelExternalReportedStatus.statusId and PhmHealthChannelStatus.PhmHealthChannelStatus.statusId
   :id: TPS_MANI_03625
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The value of HealthChannelExternalReportedStatus.HealthChannelExternalReportedStatus.statusId shall be identical to the
   value of PhmHealthChannelStatus.PhmHealthChannelStatus.statusId which is referenced in
   HealthChannelExternalReportedStatus.HealthChannelExternalReportedStatus.status.

   (RS_MANI_00023, RS_MANI_00032)


.. sw_req:: Definition of reported health status RPortPrototype
   :id: TPS_MANI_03546
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The RPortPrototype typed by a PhmHealthChannelInterface is used to report the status of a health channel by the
   application software. This specific RPortPrototype is defined as the
   PhmHealthChannelInExecutableInstanceRef.contextRPortPrototype of the instance reference
   HealthChannelExternalStatus.HealthChannelExternalStatus.healthChannel.

.. sw_req:: Evaluation of HealthChannelExternalStatus
   :id: TPS_MANI_03517
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The reported value of the HealthChannelExternalStatus according to [:need:`TPS_MANI_03546`] will be compared to the
   list of statuses provided in HealthChannelExternalStatus.notifiedStatus. If the reported status value matches one of
   the listed HealthChannelExternalReportedStatus.statusIds then this HealthChannelExternalStatus is considered violated
   and the respective RecoveryNotification is issued.

   (RS_MANI_00023, RS_MANI_00032)

.. sw_req:: Applicability of health channel to a specific Process
   :id: TPS_MANI_03553
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   The reference HealthChannelExternalStatus.HealthChannelExternalStatus.process defines to which specific Process this
   HealthChannelExternalStatus definition shall be applied to.

   (RS_MANI_00023, RS_MANI_00032)


This means that only if a PhmHealthChannelStatus is reported from the context of this Process it is considered to be
this HealthChannelExternalStatus.

.. _`Modeling of HealthChannelExternalStatus`:

.. figure:: img/AR_MetaModel_DOC_PhmHealthChannelExternalStatus.png

   Modeling of HealthChannelExternalStatus

.. _Table__AR_MetaModel_HealthChannelExternalStatus:

   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                     | **HealthChannelExternalStatus** _`ARMetaClass_HealthChannelExternalStatus`                                                                                                                                                                                    |
   +===============================================================+===============================================================================================================================================================================================================================================================+
   | **Package**                                                   | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                                                                    |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                      | This element defines a health channel representing the status of an external health channel.                                                                                                                                                                  |
   |                                                               |                                                                                                                                                                                                                                                               |
   |                                                               | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                   |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                      | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                   |
   |                                                               |                                                                                                                                                                                                                                                               |
   |                                                               | ARObject, :ref:`HealthChannel<ARMetaClass_HealthChannel>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                  |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                 | **Type**                                                                                    | **Mult.** | **Kind** | **Note**                                                                                                                                 |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`HealthChannelExternalStatus.healthChannel`:              | :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`                     | 0..1      | iref     | Refers to the HealthChannel.                                                                                                             |
   |                                                               |                                                                                             |           |          |                                                                                                                                          |
   | healthChannel                                                 |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                              |
   |                                                               |                                                                                             |           |          |                                                                                                                                          |
   |                                                               |                                                                                             |           |          | \ **InstanceRef implemented by:**\ \ :ref:`PhmHealthChannelInExecutableInstanceRef<ARMetaClass_PhmHealthChannelInExecutableInstanceRef>` |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`HealthChannelExternalStatus.notifiedStatus`:             | :ref:`HealthChannelExternalReportedStatus<ARMetaClass_HealthChannelExternalReportedStatus>` | \*        | aggr     | This is a list of statuses which shall trigger the RecoveryNotification of this HealthChannelExternalStatus.                             |
   |                                                               |                                                                                             |           |          |                                                                                                                                          |
   | notifiedStatus                                                |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                              |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`HealthChannelExternalStatus.process`:                    | Process                                                                                     | 0..1      | ref      | Defines the Process this Health Channel shall be monitored.                                                                              |
   |                                                               |                                                                                             |           |          |                                                                                                                                          |
   | process                                                       |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                              |
   +---------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_HealthChannelExternalReportedStatus:

   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                 | **HealthChannelExternalReportedStatus**\ _`ARMetaClass_HealthChannelExternalReportedStatus`                                                                                                                                                     |
   +===========================================================+=================================================================================================================================================================================================================================================+
   | **Package**                                               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                                                      |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                  | This element defines a health channel representing the status of an external health channel.                                                                                                                                                    |
   |                                                           |                                                                                                                                                                                                                                                 |
   |                                                           | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                     |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                  | ARObject                                                                                                                                                                                                                                        |
   +-----------------------------------------------------------+----------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                             | **Type**                                                                                     | **Mult.** | **Kind** | **Note**                                                                                                                  |
   +-----------------------------------------------------------+----------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------+
   | .. _`HealthChannelExternalReportedStatus.status`:         | :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`                            | 0..1      | ref      | Reference to one status of a PhmHealthChannel.                                                                            |
   |                                                           |                                                                                              |           |          |                                                                                                                           |
   | status                                                    |                                                                                              |           |          | **Stereotypes:** atpUriDef                                                                                                |
   |                                                           |                                                                                              |           |          |                                                                                                                           |
   |                                                           |                                                                                              |           |          | \ **Tags:**\ atp.Status=draft                                                                                             |
   +-----------------------------------------------------------+----------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------+
   | .. _`HealthChannelExternalReportedStatus.statusId`:       | PositiveInteger                                                                              | 0..1      | attr     | Defines the numeric value which is used to identify the reporting of this HealthChannelExternalReportedStatus to the Phm. |
   |                                                           |                                                                                              |           |          |                                                                                                                           |
   | statusId                                                  |                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                               |
   +-----------------------------------------------------------+----------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------+



9.3.5 Recovery Notification
---------------------------

If Phm detects a Supervision violation or Health Channel violation then the associated RecoveryNotification at the
HealthChannel is activated. This general setup is illustrated in figure `Example of a Phm monitoring and recovery
setup`_. Via the RecoveryNotificationToPPortPrototypeMapping this RecoveryNotification is mapped to a dedicated
PPortPrototype in the context of a dedicated Process implementing the State Management functionality.

.. sw_req:: Multiplicity of references RecoveryNotificationToPPortPrototypeMapping.recoveryNotification, RecoveryNotificationToPPortPrototypeMapping.recoveryAction, and RecoveryNotificationToPPortPrototypeMapping.process at RecoveryNotificationToPPortPrototypeMapping
   :id: CONSTR_3612
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte tooling (vrte_fs)

   The references RecoveryNotificationToPPortPrototypeMapping.recoveryNotification,
   RecoveryNotificationToPPortPrototypeMapping.recoveryAction, and RecoveryNotificationToPPortPrototypeMapping.process
   shall be defined for each RecoveryNotificationToPPortPrototypeMapping **at the time when manifest creation is
   finished**.


.. sw_req:: Reference to a PhmSupervisionRecoveryNotificationInterface in the context of a HealthChannelSupervision
   :id: CONSTR_3613
   :status: rejected
   :reject_reason: requirement is valid, but will be covered by vrte tooling (vrte_fs)

   If the RecoveryNotification is aggregated by a HealthChannelSupervision then the
   RecoveryNotificationToPPortPrototypeMapping shall refer to a PPortPrototype in the role
   RecoveryNotificationToPPortPrototypeMapping.recoveryAction typed by PhmSupervisionRecoveryNotificationInterface.


.. _`Modeling of RecoveryNotification`:

.. figure:: img/AR_MetaModel_DOC_PhmRecoveryNotification.png

   Modeling of RecoveryNotification

.. sw_req:: Reference to a PhmHealthChannelRecoveryNotificationInterface in the context of a HealthChannelExternalStatus
   :id: CONSTR_3614
   :status: rejected
   :reject_reason: VRTE will not support ExternalHealthChannel interface, because it will be removed from future Autosar specifications of PHM

   If the RecoveryNotification is aggregated by a HealthChannelExternalStatus then the
   RecoveryNotificationToPPortPrototypeMapping shall refer to a PPortPrototype in the role
   RecoveryNotificationToPPortPrototypeMapping.recoveryAction typed by PhmHealthChannelRecoveryNotificationInterface.


.. _Table__AR_MetaModel_RecoveryNotification:

   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                        | **RecoveryNotification**\ _`ARMetaClass_RecoveryNotification`                                                                                                                                            |
   +==================================================================================+==========================================================================================================================================================================================================+
   | **Package**                                                                      | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                               |
   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                         | This meta-class represents a PHM action that can trigger a recovery operation inside a piece of StateManagement software.                                                                                |
   |                                                                                  |                                                                                                                                                                                                          |
   |                                                                                  | **Tags:**\ atp.Status=draft                                                                                                                                                                              |
   +----------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                         | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                                              |
   +----------------------------------------------------------------------------------+------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                    | **Type**         | **Mult.** | **Kind** | **Note**                                                                                                                                                       |
   +----------------------------------------------------------------------------------+------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | .. _`RecoveryNotification.recoveryNotificationTimeout`:                          | TimeValue        | 0..1      | attr     | The maximum acceptable amount of time (in seconds), Platform Health Management waits for an acknowledgment by State Management after sending the notification. |
   |                                                                                  |                  |           |          |                                                                                                                                                                |
   | recoveryNotificationTimeout                                                      |                  |           |          | **Tags:**\ atp.Status=draft                                                                                                                                    |
   +----------------------------------------------------------------------------------+------------------+-----------+----------+----------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_RecoveryNotificationToPPortPrototypeMapping:

   +---------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                 | **RecoveryNotificationToPPortPrototypeMapping**\ _`ARMetaClass_RecoveryNotificationToPPortPrototypeMapping`                                                                                                        |
   +===========================+====================================================================================================================================================================================================================+
   | **Package**               | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::PlatformHealthManagement                                                                                                                         |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                  | This meta-class represents the ability to associate a RecoveryNotification to a PPortPrototype while also being able to identify the respective Process in which the actual recovery executes.                     |
   |                           |                                                                                                                                                                                                                    |
   |                           | **Tags:**                                                                                                                                                                                                          |
   |                           |                                                                                                                                                                                                                    |
   |                           | atp.Status=draft                                                                                                                                                                                                   |
   |                           |                                                                                                                                                                                                                    |
   |                           | atp.recommendedPackage=RecoveryNotificationMappings                                                                                                                                                                |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                  | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`PackageableElement<ARMetaClass_PackageableElement>`,          |
   |                           | :ref:`Referrable<ARMetaClass_Referrable>`, UploadablePackageElement                                                                                                                                                |
   +---------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**             | **Type**                                                      | **Mult.** | **Kind** | **Note**                                                                                                                    |
   +---------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | _`process`                | Process                                                       | 0..1      | ref      | Reference to the process which represents the State Management instance that the revovery notification shall be applied to. |
   |                           |                                                               |           |          |                                                                                                                             |
   |                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +---------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   | _`recoveryAction`         | :ref:`PPortPrototype<ARMetaClass_PPortPrototype>`             | 0..1      | iref     | This reference identifies the PortPrototype to be addressed as part of a PHM recovery.                                      |
   |                           |                                                               |           |          |                                                                                                                             |
   |                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   |                           |                                                               |           |          |                                                                                                                             |
   |                           |                                                               |           |          | \ **InstanceRef implemented by:**\ \ PPortPrototypeInExecutableInstanceRef                                                  |
   +---------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+
   |  _`recoveryNotification`  | :ref:`RecoveryNotification<ARMetaClass_RecoveryNotification>` | 0..1      | ref      | This reference identifies the applicable RecoveryNotification to be mapped.                                                 |
   |                           |                                                               |           |          |                                                                                                                             |
   |                           |                                                               |           |          | **Tags:**\ atp.Status=draft                                                                                                 |
   +---------------------------+---------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------+


.. include:: _A_Appendix.rst



*********
Footnotes
*********


   .. [#d1e1242] The description of the design elements may be moved to other model-related documents in the future. But for the time being, there is a coexistence of manifest-related and design-related model elements in this document.
