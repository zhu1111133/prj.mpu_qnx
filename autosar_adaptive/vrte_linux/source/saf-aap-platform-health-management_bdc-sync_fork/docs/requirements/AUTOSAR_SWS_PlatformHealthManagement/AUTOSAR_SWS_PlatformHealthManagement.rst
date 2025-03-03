.. sectnum::

.. _SWS_PlatformHealthManagement:

   ========================== ===========================================
   Document Title             Specification of Platform Health Management
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 851
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== ===========================================
   
   +---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                                                   |
   +============+=========+============================+=======================================================================================================================+
   | Date       | Release | Changed by                 | Description                                                                                                           |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2021-11-30 | R21-11  | AUTOSAR Release Management | - Introduction of WatchdogInterface                                                                                   |
   |            |         |                            | - Health Channels are set to obsolete                                                                                 |
   |            |         |                            | - Removed retry after failed notification to State Management, including parameter recoveryNotificationRetry and      |
   |            |         |                            |   SWS_PHM_00103                                                                                                       |
   |            |         |                            | - Removed GetLocalSupervisionStatus() and GetGlobalSupervisionStatus() APIs from SupervisedEntity class               |
   |            |         |                            | - Adding Determination of Supervision Status from Foundation                                                          |
   |            |         |                            | - Adding Mode Dependent Configuration: Changes of Supervision Mode, additional State Transitions for Local and Global |
   |            |         |                            |   Supervision Status                                                                                                  |
   |            |         |                            | - Alignment of Enumeration Literal Indices of SupervisionStatus with Classic Platform WdgM types                      |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Changed role of PHM to a monitor who notifies State Management, thus rework of logic and interfaces.                |
   |            |         |                            | - Integration of Identity and Access Management for PHM                                                               |
   |            |         |                            | - Moving specification of Health Channel Supervision from Foundation to Adaptive Platform                             |
   |            |         |                            | - Reintroduced Enum for Checkpoints and Health Status                                                                 |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Added recovery action via application                                                                               |
   |            |         |                            | - Usage of ``ara::core``  types in PHM APIs                                                                           |
   |            |         |                            | - Set data types to uint32_t by default                                                                               |
   |            |         |                            | - Editorial rework of chapters 7 and 8                                                                                |
   |            |         |                            | - Changed Document Status from Final to published                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Modified the API for Supervised Entity and Health Channel                                                           |
   |            |         |                            | - Modified the interface with the Execution Manager                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Described the interfaces with functional clusters execution management and state management                         |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - Initial release                                                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+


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


.. include:: Chapter4_Constraints_and_Assumptions.rst.inc


.. include:: Chapter5_Dependencies_to_other_Functional_Clusters.rst.inc


.. include:: Chapter6_Requirements_Tracing.rst.inc


.. include:: Chapter7_Functional_specification.rst.inc


.. include:: Chapter8_API_specification.rst.inc


.. include:: Chapter9_Service_Interfaces.rst.inc


.. include:: Chapter10_Appendix.rst.inc

