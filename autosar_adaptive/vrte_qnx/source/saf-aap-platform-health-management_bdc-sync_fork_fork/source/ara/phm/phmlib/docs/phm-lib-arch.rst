#################################
PHM Library (PhmLib)
#################################

.. sw_comp:: PHM Library
   :id: SC_ARA_PHM_LIB
   :status: accepted

   The software component "Platform Health Management Library" is an abstraction layer for implementing a shared
   library. The main pattern of the software component is the Pimpl (Pointer to Implementation) pattern in order to
   hide any details required to implement the public interface provided by the shared library. It implements defined
   interfaces from the Adaptive Autosar Module Platform Health Management, refer to requirement links for details.
   The interface classes are pointing to implementation classes, which use other software components of this sub project
   to implement the interface.

   .. uml:: phm-lib.puml

   **Provided Interface**:

   - :cpp:class:`ara::phm::SupervisedEntity`
   - Types:
      - :cpp:type:`ara::phm::Checkpoint`
      - :cpp:enum:`ara::phm::LocalSupervisionStatus`
      - :cpp:enum:`ara::phm::GlobalSupervisionStatus`

   **Detailed Design**:

   - :cpp:class:`ara::phm::SupervisedEntity`
   - :cpp:class:`ara::phm::SupervisedEntityImpl`
   - Types:
      - :cpp:type:`ara::phm::Checkpoint`
      - :cpp:enum:`ara::phm::LocalSupervisionStatus`
      - :cpp:enum:`ara::phm::GlobalSupervisionStatus`
   - :c:func: `VersionInfo_LibrbPhm()`


   .. _seq-report-checkpoints:

   **************************
   Report Checkpoints
   **************************

   .. uml:: seq-app-report-checkpoint-to-supervision.puml

***************************
Design Decisions
***************************

.. des_dec:: ara_phm_lib_SupervisedEntity
   :id: DD_PHM_LIB_SUPERVISEDENTITY
   :status: accepted
   :relates_to: SC_ARA_PHM_LIB, PUB_ARA_PHM_SUPERVISEDENTITY

   The library software component shall expose the AUTOSAR SupervisedEntity interface to the users of PHM supervisions.

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_ARA_PHM_LIB" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_ARA_PHM_LIB" in tests
   :style: table
   :columns: id;status
