.. _TPS_ManifestSpecification:

#########################
Specification of Manifest
#########################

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

_`DOC_EXP_2d_LayeredSoftwareArchitecture`: "Layered Software Architecture"; Publisher: AUTOSAR

_`DOC_TR_2d_Glossary`: "Glossary"; Publisher: AUTOSAR

_`DOC_SOA_2d_RM_2d_CS`: "Reference Model for Service Oriented Architecture 1.0"; Publisher: OASIS; URL:
https://www.oasis-open.org/committees/download.php/19679/soa-rm-cs.pdf

_`DOC_SWS_2d_Persistency`: "Specification of Persistency"; Publisher: AUTOSAR

_`DOC_IEEE1003_2e_13_2d_2003`: "IEEE Standard for Information Technology- Standardized Application Environment Profile
(AEP)-POSIX Realtime and Embedded Application Support"; Publisher: ; URL:
https://standards.ieee.org/findstds/standard/1003.13-2003.html

_`DOC_SWS_2d_IdentityAndAccessManagement`: "Specification of Identity and Access Management"; Publisher: AUTOSAR

_`DOC_EXP_2d_ARAComAPI`: "Explanation of ara::com API"; Publisher: AUTOSAR

_`DOC_ISO_2d_10646`: "Information technology -- Universal Coded Character Set (UCS)"; Publisher: ISO; URL:
http://www.iso.org

_`DOC_PRS_2d_SOMEIPProtocol`: "SOME/IP Protocol Specification"; Publisher: AUTOSAR

_`DOC_TPS_2d_DiagnosticExtractTemplate`: "Diagnostic Extract Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_Diagnostics`: "Specification of Diagnostics"; Publisher: AUTOSAR

_`DOC_SWS_2d_ExecutionManagement`: "Specification of Execution Management"; Publisher: AUTOSAR

_`DOC_TPS_2d_SecurityExtractTemplate`: "Security Extract Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_PlatformHealthManagement`: "Specification of Platform Health Management"; Publisher: AUTOSAR

_`DOC_SWS_2d_TimeSynchronization`: "Specification of Time Synchronization"; Publisher: AUTOSAR

_`DOC_ISO_2d_13400`: "Road vehicles -- Diagnostic communication over Internet Protocol (DoIP)"; Publisher: ISO; URL:
http://www.iso.org

_`DOC_PRS_2d_LogAndTraceProtocol`: "Log and Trace Protocol Specification"; Publisher: AUTOSAR

_`DOC_SWS_2d_Cryptography`: "Specification of Cryptography"; Publisher: AUTOSAR

_`DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`: "SOME/IP Service Discovery Protocol Specification"; Publisher: AUTOSAR

_`DOC_DDS_2d_RPC`: "RPC over DDS, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-RPC/1.0

_`DOC_DDS`: "Data Distribution Service (DDS), Version 1.4"; Publisher: OMG; URL: http://www.omg.org/spec/DDS/1.4

_`DOC_DDS_2d_XML`: "DDS Consolidated XML Syntax, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-XML

_`DOC_SWS_2d_E2ELibrary`: "Specification of SW-C End-to-End Communication Protection Library"; Publisher: AUTOSAR

_`DOC_PRS_2d_E2EProtocol`: "E2E Protocol Specification"; Publisher: AUTOSAR

_`DOC_DDS_2d_SECURITY`: "DDS Security, Version 1.1"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-SECURITY/1.1

_`DOC_SWS_2d_CommunicationManagement`: "Specification of Communication Management"; Publisher: AUTOSAR

_`DOC_TPS_2d_SoftwareComponentTemplate`: "Software Component Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_SecureOnboardCommunication`: "Specification of Secure Onboard Communication"; Publisher: AUTOSAR

_`DOC_TPS_2d_SystemTemplate`: "System Template"; Publisher: AUTOSAR

_`DOC_TPS_2d_GenericStructureTemplate`: "Generic Structure Template"; Publisher: AUTOSAR


.. .. include:: TPS_ManifestSpecification__chap_3a_Introduction.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_manifestBigPicture.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_applicationDesign.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_AdaptiveDiagnosticDesign.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_systemDesign.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_subSystemDesign.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_MachineManifest.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_executionManifest.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_PlatformModuleDevelopment.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_ServiceInstanceManifest.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_RawDataStreamingManifest.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_SignalbasedCommunication.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_CrossFunctionalClusterInteraction.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_SoftwareDistribution.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_InteroperabilityCPandAP.rst.inc


.. .. include:: TPS_ManifestSpecification__chap_3a_Appdix__0d3e336d.rst.inc

*********
Footnotes
*********


   .. [#d1e1242] The description of the design elements may be moved to other model-related documents in the future. But for the time being, there is a coexistence of manifest-related and design-related model elements in this document.
   .. [#d1e10824] On the other hand, both concepts of a \`\`map'' are justified in their respective \`\`community'' and choosing to name one of these very different in order so reduce overall potential confusion would probably not be applicable
   .. [#d1e13312] As explained in `DOC_TPS_2d_SoftwareComponentTemplate`_
   .. [#d1e13371] And even if it were possible to extend :ref:`ImplementationDataType<ARMetaClass_ImplementationDataType>` towards a more or less clean support for C++ it may happen that further language bindings are added to the *AUTOSAR adaptive platform* for which further and further extensions of :ref:`ImplementationDataType<ARMetaClass_ImplementationDataType>` would be required.
   .. [#d1e29590] This means that the definition of a namespace *a::b* is semantically different from the definition of a namespace *b::a*.
   .. [#d1e32169] For more background regarding the definition and use of meta-class :ref:`DataTypeMappingSet<ARMetaClass_DataTypeMappingSet>` please refer to `DOC_TPS_2d_SoftwareComponentTemplate`_.
   .. [#d1e78894] This abbreviation stands for tag-length-value
   .. [#d1e85289] For example, the usage of TLV encoding for `ClientServerOperation.argument`_\ s with attribute `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.in`_, but **not** for `ClientServerOperation.argument`_\ s with attribute `ArgumentDataPrototype.direction`_ set to `ArgumentDirectionEnum.out`_.
   .. [#d1e86773] If a structure consists only of optional elements, it would be hard to detect the case where an array element carries such a structure that happens to set all elements to non-available.
   .. [#d1e87135] i.e. during the creation of the execution manifest
   .. [#d1e87138] From the methodological point of view, the creation of the diagnostic mapping is typically considered a design-time activity.
   .. [#d1e87259] In other words, if references are needed between design-related and deployment-related meta-classes then the direction of these references shall always point from deployment to design.
   .. [#d1e96705] on the end of the application software
   .. [#d1e140031] For more information, please refer to section `Software Cluster`_.
   .. [#d1e165002] The characters \`\`x'' and \`\`X'' are not considered as identical characters for this purpose.
   .. [#d1e259640] In the explanations the direction `signal-service-translation`_ is usually used, the `service-signal-translation`_ direction is supported as well. For simplicity this is only mentioned explicitly if the mapping behavior is not symmetrical.
   .. [#d1e293043] As opposed to four :ref:`SoftwarePackageStep<ARMetaClass_SoftwarePackageStep>`\ s required to model the first example.
   .. [#d1e299379] Of course, this naming is also a hat tip to the meta-class *EcucForeignReferenceDef*
   .. [#d1e301655] Please note that this example represents an incomplete model that does not care about details of the actual configuration of the hypothetical IPC Channel and is entirely focused on the referencing topic.
