.. _SWS_CommunicationManagement:

#########################################
Specification of Communication Management
#########################################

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

.. include:: SWS_CommunicationManagement__chap_3a_RelatedDocumentation.rst.inc

.. include:: SWS_CommunicationManagement__chap_3a_Introduction.rst.inc


.. include:: SWS_CommunicationManagement__chap_3a_Acronyms.rst.inc

.. include:: SWS_CommunicationManagement__chap_3a_RequirementsTracing.rst.inc

.. include:: SWS_CommunicationManagement__chap_3a_FunctionalSpec.rst.inc


