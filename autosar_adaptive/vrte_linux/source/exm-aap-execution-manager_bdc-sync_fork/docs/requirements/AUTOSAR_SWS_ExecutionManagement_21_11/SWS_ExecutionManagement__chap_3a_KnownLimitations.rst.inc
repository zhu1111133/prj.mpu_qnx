Known Limitations
=================

_`sec_3a_Limitations`\ This chapter lists known limitations of `Execution Management`_ and their relation to this release of the `AUTOSAR Adaptive Platform`_ with the intent to provide an indication how `Execution Management`_ within the context of the `AUTOSAR Adaptive Platform`_ will evolve in future releases.

The following functionality is mentioned within this document but is not fully specified in this release:

   - **Section sect_3a_Resources Resource Limitation and Section sect_3a_EMFaultTolerance Fault Tolerance** 
      -- these sections have been expanded in this release but are not complete. In particular the contents will be expanded with more properties and formal requirements in the next release.
      

Section `Deterministic Synchronization`_ describes synchronization requirements for redundant deterministic execution that were required but not elaborated in `Deterministic Client`_. The interface of using communication APIs other than ``ara::com``  is not in the scope of the specification. We focus on the single domain synchronization for the current release, i.e. the redundant deterministic execution is in the same OS or ECU. The models and configuration for deterministic synchronization and the details of interaction with Software Lockstep will be specified in a later release.

Section `Not applicable requirements`_ details requirements from `Execution Management`_ Requirement Specification `DOC_RS_2d_RSExecutionManagement`_ that are not elaborated within this specification. The presence of these requirements in this document ensures that the requirement tracing is complete and also provides an indication of how `Execution Management`_ will evolve in future releases of the `AUTOSAR Adaptive Platform`_.

The functionality described above is subject to modification and will be considered for inclusion in a future release of this document.

