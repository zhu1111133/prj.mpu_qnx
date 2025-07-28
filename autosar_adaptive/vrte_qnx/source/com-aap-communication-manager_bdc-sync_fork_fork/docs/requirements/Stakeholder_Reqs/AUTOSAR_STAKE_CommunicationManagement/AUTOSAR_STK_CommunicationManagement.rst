.. _SWS_CommunicationManagement:

#################################################
AUTOSAR Specification of Communication Management
#################################################

   ========================== =========================================
   Document Title             Specification of Communication Management
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 717
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== =========================================
   
   +---------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                                             |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Specified use cases and endpoint configuration for RawDataStreams                     |
   |            |         |                            | - Added E2E communication protection for Fields                                         |
   |            |         |                            | - Added E2E profile P44m and P08m                                                       |
   |            |         |                            | - Added new ServiceInterface element Trigger                                            |
   |            |         |                            | - Extend DDS Serialization of Payload chapter                                           |
   |            |         |                            | - Extend DDS Network binding chapter                                                    |
   |            |         |                            | - Added Signal-Based Static Network binding                                             |
   |            |         |                            | - Added Freshness Value Management (FVM)                                                |
   |            |         |                            | - Minor vocabulary improvements and bugfixes                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Added SecOC Behavior, API and Freshness Value Management to specification             |
   |            |         |                            | - Standardized API Error Codes for ara::com API                                         |
   |            |         |                            | - Added unique ErrorDomain identifiers                                                  |
   |            |         |                            | - Added Named Constructor Approach                                                      |
   |            |         |                            | - Updated E2E Support for methods and events                                            |
   |            |         |                            | - Updated Raw Data Streaming chapters                                                   |
   |            |         |                            | - Introduced optional execution context parameter to APIs with an asynchronous callback |
   |            |         |                            | - Changed kCapabilityEnforcementError to kGrantEnforcementError                         |
   |            |         |                            | - Moved magic numbers for "entry type" field to PRS_SOMEIPServiceDiscovery              |
   |            |         |                            | - Editorial Changes                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Introduced                                                                            |
   |            |         |                            |                                                                                         |
   |            |         |                            |   - Signal2Service Translation Binding                                                  |
   |            |         |                            |   - Support for Invalid Values                                                          |
   |            |         |                            |   - Additional E2E support                                                              |
   |            |         |                            |   - Service Versioning                                                                  |
   |            |         |                            |   - Raw Data Streaming Interface                                                        |
   |            |         |                            |   - Changed Document Status from Final to published                                     |
   |            |         |                            |                                                                                         |
   |            |         |                            | - Minor changes and bugfixes                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Predictable Resource Allocation for Samples                                           |
   |            |         |                            | - Usage of Future::Get/Wait with an unreliable transport                                |
   |            |         |                            | - Removed exceptions on reception of malformed messages                                 |
   |            |         |                            | - Changes to Identity and Access Management to incorporate Grant design                 |
   |            |         |                            | - Minor changes and bugfixes                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Introduced Adaptive Core types                                                        |
   |            |         |                            | - Introduced exception-less API                                                         |
   |            |         |                            | - Refined DDS network binding                                                           |
   |            |         |                            | - Minor changes and bugfixes                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - DDS Network Binding                                                                   |
   |            |         |                            | - Datatype Namespaces changed                                                           |
   |            |         |                            | - E2E Protected Methods                                                                 |
   |            |         |                            | - Automatic Reconnection of Proxies                                                     |
   |            |         |                            | - Minor changes and bugfixes                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2017-10-27 | 17-10   | AUTOSAR Release Management | - Introduction of Fields                                                                |
   |            |         |                            | - Introduction of E2E protected communication                                           |
   |            |         |                            | - Introduction of TLV                                                                   |
   |            |         |                            | - Improved specification of SOME/IP functional behavior                                 |
   |            |         |                            | - Minor changes and bugfixes                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+
   | 2017-03-31 | 17-03   | AUTOSAR Release Management | - Initial release                                                                       |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------+


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means, without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.


.. include:: 1_introduction_and_functional_overview.rst.inc


.. include:: 2_acronyms_and_abbreviations.rst.inc


.. include:: 3_related_documentation.rst.inc


.. include:: 4_constraints_and_assumptions.rst.inc


.. include:: 5_dependencies_to_other_functional_clusters.rst.inc


.. include:: 6_requirements_tracing.rst.inc


.. include:: 7_functional_specification.rst.inc


.. include:: 8_communication_api_specification.rst.inc


.. include:: 9_service_interfaces.rst.inc


.. include:: 10_appendix.rst.inc

*********
Footnotes
*********


   .. [#d1e31066] Note that this is in fact an incompatibility with the AUTOSAR classic platform (i.e., in cases where an AUTOSAR adaptive platform server operates with an AUTOSAR classic platform client) which defines that a Message Type of *RESPONSE* (0x80) shall be used in case an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` is raised. -- Please consult the release notes of the AUTOSAR classic platform regarding details about this incompatibility issue and how to create a project specific work-around.
   .. [#d1e31738] The additional case of SOME/IP response messages with a Return Code (see [PRS_SOMEIP_00058] and [PRS_SOMEIP_00191]) set to a value different from 0x0 is in place for the sake of compatibility with the AUTOSAR classic platform (i.e., AUTOSAR adaptive platform client and AUTOSAR classic platform server) which defines that a Message Type of *RESPONSE* (0x80) shall be used even in case :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s are raised.
   .. [#d1e48409] The DDS APIs that provide the ability to find existing DomainParticipants search in the scope of the address space of the current process---only local DomainParticipants may be reused.
   .. [#d1e48412] The rules specified in this binding ensure the creation of only one DomainParticipant for a given Domain and set of QoS settings (\ `DdsQosProps.qosProfile`_\ ).
   .. [#d1e49706] These Publishers and Subscribers will be used to enclose all the DDS DataWriters and DataReaders, respectively, that will handle communication with the corresponding remote service instance's DDS DataReaders and DataWriters.
   .. [#d1e50002] Note that the syntax of *set_listener()* and *StatusMask* is described in terms of the DDS Platform-Independent Model specified in `DOC_DDS`_. Different Platform-Specific Mappings, such as the DDS-CPP-PSM specified in `DOC_DDS_2d_CPP_2d_PSM`_, map these concepts into more language-friendly constructs.
   .. [#d1e50085] Note that with the behavior specified for *FindService()* and *StartFindService()*---the only methods capable of creating DomainParticipants---guarantees that the DomainParticipant used by subsequent calls to *StartFindService()* and *StopFindService()* will be the same.
   .. [#d1e50384] The DDS APIs that provide the ability to find existing DomainParticipants search in the scope of the address space of the current process---only local DomainParticipants may be reused.
   .. [#d1e50387] The rules specified in this binding ensure the creation of only one DomainParticipant for a given Domain and set of QoS settings (\ `DdsQosProps.qosProfile`_\ ).
   .. [#d1e50837] DDS types are often defined in OMG IDL `DOC_OMG_2d_IDL42`_, which provides a standard language-independent format to represent data types and interfaces. Even though we use IDL throughout the specification to define data types, the use of IDL to is not mandated (i.e., a compliant implementation could choose to hand-craft these types, run code generation from an equivalent XML syntax, or run vendor-specific mechanisms to generate the actual data types).
   .. [#d1e56856] The RPC over DDS specification `DOC_DDS_2d_RPC`_ does not mandate a specific mechanism or context to invoke the *take()* operation on the DataReader that subscribes to method replies.Implementers of this specification may therefore follow different approaches to address this issue.
   .. [#d1e56866] For instance, a proxy could provide a *ara::core::Map<dds::SampleIdentity,ara::core::Promise<T> >* to hold the *ara::core::Promise*\ s assigned to every request (identified by their *dds::SampleIdentity requestId*\ ), and install a *DataReaderListener* (on the DataReader created in [:need:`STK_CM_11104`]) with an *on_data_available()* method that could call the setter of the corresponding *ara::core::Promise* using the *relatedRequestId* of the received Reply Topic sample to address it. Alternatively, a compliant solution could also call *take()* in the context of a *std::async* using a *dds::core::Waitset* `DOC_DDS`_ to block until the reception of the expected sample.
   .. [#d1e60243] See footnotes in [:need:`STK_CM_11108`].
   .. [#d1e60631] An internal lookup operation to retrieve the current value of a field.
   .. [#d1e65228] A standard TCP PSM for DDS-RTPS is under development, the RFP document is publicly available at the Object Management Group website: https://www.omg.org/cgi-bin/doc.cgi?mars/2017-9-24.
