.. sectnum::

.. _ASWS_HealthMonitoring:

   ========================== ==================================
   Document Title             Specification of Health Monitoring
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 850
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Foundation
   Part of Standard Release   R21-11
   ========================== ==================================
   
   +------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                  |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                                          |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Add Application Interfaces for SystemHealthMonitoring                              |
   |            |         |                            | - Add Mode Dependent Configuration                                                   |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Change document type from SWS to ASWS                                              |
   |            |         |                            | - Remove arbitration rules and actions                                               |
   |            |         |                            | - Remove HealthChannel supervision                                                   |
   |            |         |                            | - Add SystemHealthMonitoring                                                         |
   |            |         |                            | - Remove spec item numbers from API chapter                                          |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Clarifications in specification of supervisions                                    |
   |            |         |                            | - Deleted parameter "\`number of instances"' from HealthChannel and SupervisedEntity |
   |            |         |                            | - Removed SWS_HM_00071                                                               |
   |            |         |                            | - Changed Document Status from Final to published                                    |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2019-03-29 | 1.5.1   | AUTOSAR Release Management | - Updated acronyms table                                                             |
   |            |         |                            | - Added chapter with not applicable requirements                                     |
   |            |         |                            | - Added SWS_HM_00460 and SWS_HM_00461                                                |
   |            |         |                            | - Updated traceability to requirements of RS Health Monitoring                       |
   |            |         |                            | - Moved figures out of requirement trace items                                       |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2018-10-29 | 1.5.0   | AUTOSAR Release Management | - Added API for retrieving supervision status                                        |
   |            |         |                            | - Clarified error recovery actions                                                   |
   |            |         |                            | - Modified parameter configuration                                                   |
   |            |         |                            | - Several editorial changes                                                          |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+
   | 2018-03-29 | 1.4.0   | AUTOSAR Release Management | - Initial release as "draft"                                                         |
   +------------+---------+----------------------------+--------------------------------------------------------------------------------------+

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


.. include:: Chapter1_Introduction_and_functional_overview.rst.inc


.. include:: Chapter2_Acronyms_and_Abbreviations.rst.inc


.. include:: Chapter3_Related_documentation.rst.inc


.. include:: Chapter4_Constraints_and_assumptions.rst.inc


.. include:: Chapter5_Requirements_Tracing.rst.inc


.. include:: Chapter6_Functional_specification.rst.inc


.. include:: Chapter7_Health_Monitoring_API_specification.rst.inc


.. include:: Chapter8_Configuration_Parameters.rst.inc


.. include:: Chapter9_Service_Interfaces.rst.inc


.. include:: Chapter10_Appendix.rst.inc

