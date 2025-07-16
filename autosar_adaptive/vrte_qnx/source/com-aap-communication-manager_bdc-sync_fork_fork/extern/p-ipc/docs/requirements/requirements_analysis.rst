.. _Analysis_SWS_PIPC:

####################
Requirement Analysis
####################

**********
Statistics
**********

.. needpie:: Analysis state
   :labels: TODO, IMPLEMENTED_BY_MISSING, ANALYZED
   :colors: orange, yellow, green

   type == 'analyze' and 'TODO' in tags
   type == 'analyze' and 'IMPLEMENTED_BY_MISSING' in tags
   type == 'analyze' and not ('TODO' in tags or 'IMPLEMENTED_BY_MISSING' in tags)

.. needpie:: Analysis overview
   :labels: NOCHANGE, OBSOLETE, NEW, MODIFIED, no tag

   type == 'analyze' and 'NOCHANGE' in tags
   type == 'analyze' and 'OBSOLETE' in tags
   type == 'analyze' and 'NEW' in tags
   type == 'analyze' and 'MODIFIED' in tags
   type == 'analyze' and not tags

.. needpie:: Requirement overview
   :labels: Verified, Implemented, Accepted, in_clarification, new/changed, other
   :colors:  #7cef25, #77ff44, #f7ff00, #ffd022, #ff8844, #ff6060

   type == 'sw_req' and status == 'verified'
   type == 'sw_req' and status == 'implemented'
   type == 'sw_req' and status == 'accepted'
   type == 'sw_req' and status == 'in clarification'
   type == 'sw_req' and status == 'new/changed'
   type == 'sw_req' and not (status == 'verified' or status == 'implemented' or status == 'accepted' or status == 'in clarification' or status == 'new/changed')


Tagged with TODO
================

Analysis elements tagged with TODO. That means, these have still to be analyzed (this tag may also be set if the analyzed requirement is set to "in clarification")

.. needtable::
   :columns: ID, Title, Tags, relates_to
   :types: analyze
   :style: table
   :tags: TODO


Tagged with IMPLEMENTED_BY_MISSING
==================================

Analysis elements that do not have a work item linked. (Marked with the tag "IMPLEMENTED_BY_MISSING")

.. needtable::
   :columns: ID, Title, Tags, relates_to
   :types: analyze
   :style: table
   :tags: IMPLEMENTED_BY_MISSING


Requirements "IN CLARIFICATION"
==================================

Requirements that still need to be clarified

.. needtable::
   :filter: status == 'in clarification'
   :types: sw_req
   :style: table
   :columns: id;title;status,relates_to_back


*************************************************
Specification of PIPC-SA
*************************************************

.. analyze:: Analysis of SWS_PIPC_SA_00001
   :id: AY_SWS_PIPC_SA_00001
   :relates_to: SWS_PIPC_SA_00001
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00002
   :id: AY_SWS_PIPC_SA_00002
   :relates_to: SWS_PIPC_SA_00002
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00003
   :id: AY_SWS_PIPC_SA_00003
   :relates_to: SWS_PIPC_SA_00003
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00004
   :id: AY_SWS_PIPC_SA_00004
   :relates_to: SWS_PIPC_SA_00004
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00005
   :id: AY_SWS_PIPC_SA_00005
   :relates_to: SWS_PIPC_SA_00005
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00006
   :id: AY_SWS_PIPC_SA_00006
   :relates_to: SWS_PIPC_SA_00006
   :tags: MODIFIED

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  Changed status to verified.
   Reason for new "state"       Requirement is tested and linked to the tests.
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00007
   :id: AY_SWS_PIPC_SA_00007
   :relates_to: SWS_PIPC_SA_00007
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00008
   :id: AY_SWS_PIPC_SA_00008
   :relates_to: SWS_PIPC_SA_00008
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00009
   :id: AY_SWS_PIPC_SA_00009
   :relates_to: SWS_PIPC_SA_00009
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00011
   :id: AY_SWS_PIPC_SA_00011
   :relates_to: SWS_PIPC_SA_00011
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  Changed safety level to QM
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to QM, since this requirement is only UX relevant.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00012
   :id: AY_SWS_PIPC_SA_00012
   :relates_to: SWS_PIPC_SA_00012
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00013
   :id: AY_SWS_PIPC_SA_00013
   :relates_to: SWS_PIPC_SA_00013
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00015
   :id: AY_SWS_PIPC_SA_00015
   :relates_to: SWS_PIPC_SA_00015
   :tags: MODIFIED

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  State changed to "verified"
   Reason for new "state"       Requirement fully implemented and tested.
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00016
   :id: AY_SWS_PIPC_SA_00016
   :relates_to: SWS_PIPC_SA_00016
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00017
   :id: AY_SWS_PIPC_SA_00017
   :relates_to: SWS_PIPC_SA_00017
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00018
   :id: AY_SWS_PIPC_SA_00018
   :relates_to: SWS_PIPC_SA_00018
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00019
   :id: AY_SWS_PIPC_SA_00019
   :relates_to: SWS_PIPC_SA_00019
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00021
   :id: AY_SWS_PIPC_SA_00021
   :relates_to: SWS_PIPC_SA_00021
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00022
   :id: AY_SWS_PIPC_SA_00022
   :relates_to: SWS_PIPC_SA_00022
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00025
   :id: AY_SWS_PIPC_SA_00025
   :relates_to: SWS_PIPC_SA_00025
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00028
   :id: AY_SWS_PIPC_SA_00028
   :relates_to: SWS_PIPC_SA_00028
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00030
   :id: AY_SWS_PIPC_SA_00030
   :relates_to: SWS_PIPC_SA_00030
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00031
   :id: AY_SWS_PIPC_SA_00031
   :relates_to: SWS_PIPC_SA_00031
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00032
   :id: AY_SWS_PIPC_SA_00032
   :relates_to: SWS_PIPC_SA_00032
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00033
   :id: AY_SWS_PIPC_SA_00033
   :relates_to: SWS_PIPC_SA_00033
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00034
   :id: AY_SWS_PIPC_SA_00034
   :relates_to: SWS_PIPC_SA_00034
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00035
   :id: AY_SWS_PIPC_SA_00035
   :relates_to: SWS_PIPC_SA_00035
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00036
   :id: AY_SWS_PIPC_SA_00036
   :relates_to: SWS_PIPC_SA_00036
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00037
   :id: AY_SWS_PIPC_SA_00037
   :relates_to: SWS_PIPC_SA_00037
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00038
   :id: AY_SWS_PIPC_SA_00038
   :relates_to: SWS_PIPC_SA_00038
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00039
   :id: AY_SWS_PIPC_SA_00039
   :relates_to: SWS_PIPC_SA_00039
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00040
   :id: AY_SWS_PIPC_SA_00040
   :relates_to: SWS_PIPC_SA_00040
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00041
   :id: AY_SWS_PIPC_SA_00041
   :relates_to: SWS_PIPC_SA_00041
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00042
   :id: AY_SWS_PIPC_SA_00042
   :relates_to: SWS_PIPC_SA_00042
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00043
   :id: AY_SWS_PIPC_SA_00043
   :relates_to: SWS_PIPC_SA_00043
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00044
   :id: AY_SWS_PIPC_SA_00044
   :relates_to: SWS_PIPC_SA_00044
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00045
   :id: AY_SWS_PIPC_SA_00045
   :relates_to: SWS_PIPC_SA_00045
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  Changed safety level to QM
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to QM, since this requirement is related only to portability/maintainability.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00046
   :id: AY_SWS_PIPC_SA_00046
   :relates_to: SWS_PIPC_SA_00046
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00047
   :id: AY_SWS_PIPC_SA_00047
   :relates_to: SWS_PIPC_SA_00047
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00048
   :id: AY_SWS_PIPC_SA_00048
   :relates_to: SWS_PIPC_SA_00048
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_PIPC_SA_00050
   :id: AY_SWS_PIPC_SA_00050
   :relates_to: SWS_PIPC_SA_00050
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00051
   :id: AY_SWS_PIPC_SA_00051
   :relates_to: SWS_PIPC_SA_00051
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00052
   :id: AY_SWS_PIPC_SA_00052
   :relates_to: SWS_PIPC_SA_00052
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  changed, status updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00053
   :id: AY_SWS_PIPC_SA_00053
   :relates_to: SWS_PIPC_SA_00053
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  changed, status updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00054
   :id: AY_SWS_PIPC_SA_00054
   :relates_to: SWS_PIPC_SA_00054
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00060
   :id: AY_SWS_PIPC_SA_00060
   :relates_to: SWS_PIPC_SA_00060
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00061
   :id: AY_SWS_PIPC_SA_00061
   :relates_to: SWS_PIPC_SA_00061
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00062
   :id: AY_SWS_PIPC_SA_00062
   :relates_to: SWS_PIPC_SA_00062
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00063
   :id: AY_SWS_PIPC_SA_00063
   :relates_to: SWS_PIPC_SA_00063
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00064
   :id: AY_SWS_PIPC_SA_00064
   :relates_to: SWS_PIPC_SA_00064
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================

.. analyze:: Analysis of SWS_PIPC_SA_00065
   :id: AY_SWS_PIPC_SA_00065
   :relates_to: SWS_PIPC_SA_00065
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    Safety level set to ASIL-B, since PIPC-SA shall provide safe communication with ASIL-B quality.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================
