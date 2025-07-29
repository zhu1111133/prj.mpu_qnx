.. sectnum::

.. _SWS_ExecutionManagement:

   ========================== =====================================
   Document Title             Specification of Execution Management
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 721
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== =====================================
   
   +-------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                 |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                         |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Clarified handling of unexpected Process termination              |
   |            |         |                            | - `ara::exec::StateClient`_ API updated (constructor token removed) |
   |            |         |                            | - Invalid state transitions identified and handling defined         |
   |            |         |                            | - `ara::exec::DeterministicClient`_ API and behaviour clarified     |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Further refinement of State Management API and semantics          |
   |            |         |                            | - Update process lifecycle (terminating report optional)            |
   |            |         |                            | - Added Deterministic Synchronization support                       |
   |            |         |                            | - EM-PHM interaction                                                |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release            | - Further refinement of State Management API and semantics          |
   |            |         |                            | - Introduced support for trusted platform                           |
   |            |         |                            | - Added support for non-reporting Processes                         |
   |            |         |                            | - Execution Management API uses Core types                          |
   |            |         |                            | - Changed Document Status from Final to published                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Refinement of State Management semantics                          |
   |            |         |                            | - Document structure modified to reflect current template           |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Refinement of Deterministic Execution                             |
   |            |         |                            | - Updated Process lifecycle to clarify Process and Execution States |
   |            |         |                            | - Updated Application Recovery Actions                              |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - Deterministic Execution                                           |
   |            |         |                            | - Resource Limitation                                               |
   |            |         |                            | - State Management                                                  |
   |            |         |                            | - Fault Tolerance elaboration                                       |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-10-27 | 17-10   | AUTOSAR Release Management | - State Management elaboration, introduction of Function Groups     |
   |            |         |                            | - Recovery actions for Platform Health Management                   |
   |            |         |                            | - Resource limitation and deterministic execution                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-03-31 | 17-03   | AUTOSAR Release Management | - Initial release                                                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means, without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.


.. _Requirement Levels:

**Requirement Levels**

The key words "MUST", "MUST NOT", "REQUIRED", "SHALL", "SHALL NOT", "SHOULD", "SHOULD NOT", "RECOMMENDED", "MAY", and "OPTIONAL" in this document are to be interpreted as follows.

Note that the requirement level of the document in which they are used modifies the force of these words.

- MUST: This word, or the adjective "LEGALLY REQUIRED", means that the definition is an absolute requirement of the specification due to legal issues.
- MUST NOT: This phrase, or the phrase "MUST NOT", means that the definition is an absolute prohibition of the specification due to legal issues.
- SHALL: This phrase, or the adjective "REQUIRED", means that the definition is an absolute requirement of the specification.
- SHALL NOT: This phrase means that the definition is an absolute prohibition of the specification.
- SHOULD: This word, or the adjective "RECOMMENDED", means that there may exist valid reasons in particular circumstances to ignore a particular item, but the full implications must be understood and carefully weighed before choosing a different course.
- SHOULD NOT: This phrase, or the phrase "NOT RECOMMENDED", means that there may exist valid reasons in particular circumstances when the particular behavior is acceptable or even useful, but the full implications should be understood and the case carefully weighed before implementing any behavior described with this label.
- MAY: This word, or the adjective "OPTIONAL", means that an item is truly optional. One vendor may choose to include the item because a particular marketplace requires it or because the vendor feels that it enhances the product while another vendor may omit the same item.

An implementation, which does not include a particular option, SHALL be prepared to interoperate with another implementation, which does include the option, though perhaps with reduced functionality. In the same vein an implementation, which does include a particular option, SHALL be prepared to interoperate with another implementation, which does not include the option (except, of course, for the feature the option provides.)


.. include:: SWS_ExecutionManagement__chap_3a_Introduction.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_Acronyms.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_RelatedDocumentation.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_Constraints.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_Dependencies.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_RequirementsTracing.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_EMFuncSpec.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_APISpec.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_ServiceInterfaces.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_Appdix__baafdab4.rst.inc

