.. _SWS_Diagnostics:

############################
Specification of Diagnostics
############################

   ========================== ============================
   Document Title             Specification of Diagnostics
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 723
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== ============================
   
   +-------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                                           |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Document quality improvement and fixing bugs                                        |
   |            |         |                            | - Incorporated Quality Scope Review Findings                                          |
   |            |         |                            | - Introduced UDS service 29                                                           |
   |            |         |                            | - Introduced Event Combination in chapter 7                                           |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Document quality improvement and fixing bugs                                        |
   |            |         |                            | - Incorporated Quality Scope Review Findings                                          |
   |            |         |                            | - Validated requirements from concept DoIPExtension                                   |
   |            |         |                            | - Introduced UDS services 2A & 2C                                                     |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Document quality improvement and fixing bugs                                        |
   |            |         |                            | - Incorporated Quality Scope Review Findings                                          |
   |            |         |                            | - Partly removed obsolete requirements                                                |
   |            |         |                            | - Removed obsolete service interfaces                                                 |
   |            |         |                            | - Changed Document Status from Final to published                                     |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Document quality improvement and fixing bugs                                        |
   |            |         |                            | - Introduced ara::diag interfaces in draft state                                      |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Diagnostic Protocol replaced by Diagnostic Conversations                            |
   |            |         |                            | - ResponseOnEvent, CommunicationControl, EcuReset added                               |
   |            |         |                            | - Chapter 7 overall rework and updates                                                |
   |            |         |                            | - Chapter 8 split into chapter 8 (C++ API) and chapter 9 (Service Interfaces)         |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - Chapter 7.1. Software Cluster added                                                 |
   |            |         |                            | - Chapter 7.2. Diagnostic Service Management, common parts for all services separated |
   |            |         |                            | - Chapter 7.3. Event Management, several additions and rework                         |
   |            |         |                            | - Chapter 8. API specification, complete rework                                       |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2017-10-27 | 17-10   | AUTOSAR Release Management | - General API rework                                                                  |
   |            |         |                            | - TP Plug-in interface                                                                |
   |            |         |                            | - Introduction of SoftwareCluster in APIs                                             |
   |            |         |                            | - Additional UDS services like SecurityAccess                                         |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+
   | 2017-03-31 | 17-03   | AUTOSAR Release Management | - Initial release                                                                     |
   +------------+---------+----------------------------+---------------------------------------------------------------------------------------+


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


.. include:: SWS_Diagnostics__chap_3a_Introduction.rst.inc


.. include:: SWS_Diagnostics__chap_3a_Acronyms.rst.inc


.. include:: SWS_Diagnostics__chap_3a_RelatedDocumentation.rst.inc


.. include:: SWS_Diagnostics__chap_3a_Connts_and_assons__5579ed35.rst.inc


.. include:: SWS_Diagnostics__chap_3a_Dependencies.rst.inc


.. include:: SWS_Diagnostics__chap_3a_RequirementsTracing.rst.inc


.. include:: SWS_Diagnostics__chap_3a_FunctionalSpec.rst.inc


.. include:: SWS_Diagnostics__chap_3a_APISpec.rst.inc


.. include:: SWS_Diagnostics__chap_3a_Appdix__7539679d.rst.inc

