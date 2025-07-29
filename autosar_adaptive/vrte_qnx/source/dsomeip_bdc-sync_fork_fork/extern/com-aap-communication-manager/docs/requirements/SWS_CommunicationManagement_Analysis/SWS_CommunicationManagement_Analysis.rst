.. _Analysis_SWS_CommunicationManagement:

##################################
COM Software Requirements Analysis
##################################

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

*********************
Possible Field Values
*********************

+-----------------------------+----------------------------------------------------------------------+
| Field                       |  Possible Values                                                     |
+=============================+======================================================================+
| Change type                 | - nochange                                                           |
|                             | - changed, \<further_details\>                                       |
+-----------------------------+----------------------------------------------------------------------+
| Reason for new "state"      | Free text                                                            |
+-----------------------------+----------------------------------------------------------------------+
| Reason for "Safety level"   | Free text                                                            |
+-----------------------------+----------------------------------------------------------------------+
| Reason for "Sec. relevance" | Free text                                                            |
+-----------------------------+----------------------------------------------------------------------+
| Implementing Feature        | \<feature_WI_number\>                                                |
+-----------------------------+----------------------------------------------------------------------+
| Tooling impact              | - no                                                                 |
|                             | - yes, \<further_details\>                                           |
+-----------------------------+----------------------------------------------------------------------+
| Backward compatibility      | - binary: code which was compiled for Rxx-yy                         |
|                             |   can still be used with R(xx-yy)+1, users of                        |
|                             |   public APIs do not need to change any code.                        |
|                             | - source: users of public APIs do not need to change code,           |
|                             |   but need to recompile (or use latest codegen).                     |
|                             | - no: users have to update their code using the public API           |
|                             |   to avoid compiler/linker errors                                    |
|                             | - not applicable: this requirement has no impact on public           |
|                             |   APIs and therefore no backwards compatibility should be determined |
+-----------------------------+----------------------------------------------------------------------+



*************************************************
Specification of CommunicationManagement (R21-11)
*************************************************

.. analyze:: Analysis of SWS_CM_EXT_10412_1
   :id: AY_SWS_CM_EXT_10412_1
   :relates_to: SWS_CM_EXT_10412_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10413_1
   :id: AY_SWS_CM_EXT_10413_1
   :relates_to: SWS_CM_EXT_10413_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10415_1
   :id: AY_SWS_CM_EXT_10415_1
   :relates_to: SWS_CM_EXT_10415_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================
 

.. analyze:: Analysis of SWS_CM_EXT_00128_1
   :id: AY_SWS_CM_EXT_00128_1
   :relates_to: SWS_CM_EXT_00128_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_00129_1
   :id: AY_SWS_CM_EXT_00129_1
   :relates_to: SWS_CM_EXT_00129_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_00182_1
   :id: AY_SWS_CM_EXT_00182_1
   :relates_to: SWS_CM_EXT_00182_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_00711_1
   :id: AY_SWS_CM_EXT_00711_1
   :relates_to: SWS_CM_EXT_00711_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10414_1
   :id: AY_SWS_CM_EXT_10414_1
   :relates_to: SWS_CM_EXT_10414_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10452_1
   :id: AY_SWS_CM_EXT_10452_1
   :relates_to: SWS_CM_EXT_10452_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_90401
   :id: AY_SWS_CM_EXT_90401
   :relates_to: SWS_CM_EXT_90401
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via EventPublisherSerialized_UT
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =========================================================================


.. analyze:: Analysis of SWS_CM_EXT_90402_1
   :id: AY_SWS_CM_EXT_90402_1
   :relates_to: SWS_CM_EXT_90402_1
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               Yes. Tool uses the E2E Protection Props.
   Backward compatibility       \-
   =========================== =========================================================================


.. analyze:: Analysis of SWS_CM_EXT_90404_1
   :id: AY_SWS_CM_EXT_90404_1
   :relates_to: SWS_CM_EXT_90404_1
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================


.. analyze:: Analysis of SWS_CM_EXT_90404_2
   :id: AY_SWS_CM_EXT_90404_2
   :relates_to: SWS_CM_EXT_90404_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90404
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90406
   :id: AY_SWS_CM_EXT_90406
   :relates_to: SWS_CM_EXT_90406
   :tags: NEW

   =========================== =======================================
   Field                        Value
   =========================== =======================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via Proxy_CT
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =======================================


.. analyze:: Analysis of SWS_CM_EXT_90407
   :id: AY_SWS_CM_EXT_90407
   :relates_to: SWS_CM_EXT_90407
   :tags: NEW

   =========================== ======================================
   Field                        Value
   =========================== ======================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_E2E
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================


.. analyze:: Analysis of SWS_CM_EXT_90408_1
   :id: AY_SWS_CM_EXT_90408_1
   :relates_to: SWS_CM_EXT_90408_1
   :tags: NEW

   =========================== ========================================================
   Field                        Value
   =========================== ========================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via EventPublisherDelegate_UT
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ========================================================


.. analyze:: Analysis of SWS_CM_EXT_90408_2
   :id: AY_SWS_CM_EXT_90408_2
   :relates_to: SWS_CM_EXT_90408_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90408
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90411
   :id: AY_SWS_CM_EXT_90411
   :relates_to: SWS_CM_EXT_90411
   :tags: NEW

   =========================== ======================================
   Field                        Value
   =========================== ======================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_E2E
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================


.. analyze:: Analysis of SWS_CM_EXT_90412
   :id: AY_SWS_CM_EXT_90412
   :relates_to: SWS_CM_EXT_90412
   :tags: NEW

   =========================== =======================================
   Field                        Value
   =========================== =======================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via Proxy_CT
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =======================================


.. analyze:: Analysis of SWS_CM_EXT_90431_1
   :id: AY_SWS_CM_EXT_90431_1
   :relates_to: SWS_CM_EXT_90431_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10460_1
   :id: AY_SWS_CM_EXT_10460_1
   :relates_to: SWS_CM_EXT_10460_1
   :tags: NOCHANGE

   =========================== =========================================
   Field                        Value
   =========================== =========================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               Yes. Tool uses the E2E Protection Props.
   Backward compatibility       \-
   =========================== =========================================


.. analyze:: Analysis of SWS_CM_EXT_10462_1
   :id: AY_SWS_CM_EXT_10462_1
   :relates_to: SWS_CM_EXT_10462_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_90479_1
   :id: AY_SWS_CM_EXT_90479_1
   :relates_to: SWS_CM_EXT_90479_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10463
   :id: AY_SWS_CM_EXT_10463
   :relates_to: SWS_CM_EXT_10463
   :tags: MODIFIED

   =========================== =========================================================================================================================================================================================================================
   Field                        Value
   =========================== =========================================================================================================================================================================================================================
   Change type                  changed
   Reason for new "state"       The requirement is the SWS replacement of STK_CM_10463 because the dataID is passed as constructor argument and not as part of the e2e_protect function. From an behavior point of view, the requirements are identical.
   Reason for "Safety level"    Due to safety concept, which states that the SB_LIB_COM_MNGR shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =========================================================================================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10464_1
   :id: AY_SWS_CM_EXT_10464_1
   :relates_to: SWS_CM_EXT_10464_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10466_1
   :id: AY_SWS_CM_EXT_10466_1
   :relates_to: SWS_CM_EXT_10466_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10468_1
   :id: AY_SWS_CM_EXT_10468_1
   :relates_to: SWS_CM_EXT_10468_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_90459_1
   :id: AY_SWS_CM_EXT_90459_1
   :relates_to: SWS_CM_EXT_90459_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90480_1
   :id: AY_SWS_CM_EXT_90480_1
   :relates_to: SWS_CM_EXT_90480_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 

.. analyze:: Analysis of SWS_CM_EXT_90481_1
   :id: AY_SWS_CM_EXT_90481_1
   :relates_to: SWS_CM_EXT_90481_1
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA results available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ========================================================================= 

.. analyze:: Analysis of SWS_CM_EXT_90481_2
   :id: AY_SWS_CM_EXT_90481_2
   :relates_to: SWS_CM_EXT_90481_2
   :tags: NEW

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  new
   Reason for new "state"       Splitting of SWS_CM_EXT_90481.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA results available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ========================================================================= 

.. analyze:: Analysis of SWS_CM_EXT_90460_1
   :id: AY_SWS_CM_EXT_90460_1
   :relates_to: SWS_CM_EXT_90460_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA results available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90462_1
   :id: AY_SWS_CM_EXT_90462_1
   :relates_to: SWS_CM_EXT_90462_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90463_1
   :id: AY_SWS_CM_EXT_90463_1
   :relates_to: SWS_CM_EXT_90463_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10470_1
   :id: AY_SWS_CM_EXT_10470_1
   :relates_to: SWS_CM_EXT_10470_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10471_1
   :id: AY_SWS_CM_EXT_10471_1
   :relates_to: SWS_CM_EXT_10471_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 

.. analyze:: Analysis of SWS_CM_EXT_10472
   :id: AY_SWS_CM_EXT_10472
   :relates_to: SWS_CM_EXT_10472
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ========================================================================= 

.. analyze:: Analysis of SWS_CM_EXT_90464
   :id: AY_SWS_CM_EXT_90464
   :relates_to: SWS_CM_EXT_90464
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ========================================================================= 

.. analyze:: Analysis of SWS_CM_EXT_90465_1
   :id: AY_SWS_CM_EXT_90465_1
   :relates_to: SWS_CM_EXT_90465_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_90466
   :id: AY_SWS_CM_EXT_90466
   :relates_to: SWS_CM_EXT_90466
   :tags: MODIFIED

   =========================== =========================================================================
   Field                        Value
   =========================== =========================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ========================================================================= 

.. analyze:: Analysis of SWS_CM_EXT_90467_1
   :id: AY_SWS_CM_EXT_90467_1
   :relates_to: SWS_CM_EXT_90467_1
   :tags: NOCHANGE

   =========================== ======================================================================================================================================================
   Field                        Value
   =========================== ======================================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components (:need:`SC_COM_E2E`, :need:`SC_COM_BINDING`).
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ======================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90468_1
   :id: AY_SWS_CM_EXT_90468_1
   :relates_to: SWS_CM_EXT_90468_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10469
   :id: AY_SWS_CM_EXT_10469
   :relates_to: SWS_CM_EXT_10469
   :tags: NEW

   =========================== =========================================================================================================================================================================================================================
   Field                        Value
   =========================== =========================================================================================================================================================================================================================
   Change type                  nochange
   Reason for new "state"       The requirement is the SWS replacement of STK_CM_10469 because the dataID is passed as constructor argument and not as part of the e2e_protect function. From an behavior point of view, the requirements are identical.
   Reason for "Safety level"    Due to safety concept, which states that the SB_LIB_COM_MNGR shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =========================================================================================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90469_1
   :id: AY_SWS_CM_EXT_90469_1
   :relates_to: SWS_CM_EXT_90469_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90470_1
   :id: AY_SWS_CM_EXT_90470_1
   :relates_to: SWS_CM_EXT_90470_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90471_1
   :id: AY_SWS_CM_EXT_90471_1
   :relates_to: SWS_CM_EXT_90471_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90473_1
   :id: AY_SWS_CM_EXT_90473_1
   :relates_to: SWS_CM_EXT_90473_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90474_1
   :id: AY_SWS_CM_EXT_90474_1
   :relates_to: SWS_CM_EXT_90474_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10465_1
   :id: AY_SWS_CM_EXT_10465_1
   :relates_to: SWS_CM_EXT_10465_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90482_1
   :id: AY_SWS_CM_EXT_90482_1
   :relates_to: SWS_CM_EXT_90482_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90475_1
   :id: AY_SWS_CM_EXT_90475_1
   :relates_to: SWS_CM_EXT_90475_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90476_1
   :id: AY_SWS_CM_EXT_90476_1
   :relates_to: SWS_CM_EXT_90476_1
   :tags: NOCHANGE

   =========================== ======================================================================================================================================================
   Field                        Value
   =========================== ======================================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components (:need:`SC_COM_E2E`, :need:`SC_COM_BINDING`).
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ======================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90483_1
   :id: AY_SWS_CM_EXT_90483_1
   :relates_to: SWS_CM_EXT_90483_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_90484_1
   :id: AY_SWS_CM_EXT_90484_1
   :relates_to: SWS_CM_EXT_90484_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10416_1
   :id: AY_SWS_CM_EXT_10416_1
   :relates_to: SWS_CM_EXT_10416_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10446
   :id: AY_SWS_CM_EXT_10446
   :relates_to: SWS_CM_EXT_10446
   :tags: NEW

   =========================== ==========================================================================================
   Field                        Value
   =========================== ==========================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_Methods, BT_Fields, BT_IPC_Explicit and BT_IPC_Implicit.
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10447_1
   :id: AY_SWS_CM_EXT_10447_1
   :relates_to: SWS_CM_EXT_10447_1
   :tags: NOCHANGE

   =========================== =============================================================================================================================
   Field                        Value
   =========================== =============================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM library (:need:`SC_COM_BINDING`).
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== =============================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10308
   :id: AY_SWS_CM_EXT_10308
   :relates_to: SWS_CM_EXT_10308
   :tags: NOCHANGE

   =========================== =============================================================================================================================
   Field                        Value
   =========================== =============================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM library (:need:`SC_COM_BINDING`).
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== =============================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10312_1
   :id: AY_SWS_CM_EXT_10312_1
   :relates_to: SWS_CM_EXT_10312_1
   :tags: NOCHANGE

   =========================== =====================================================================================================================
   Field                        Value
   =========================== =====================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         17476
   Tooling impact               No.
   Backward compatibility       Not applicable
   =========================== =====================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10428_1
   :id: AY_SWS_CM_EXT_10428_1
   :relates_to: SWS_CM_EXT_10428_1
   :tags: NOCHANGE

   =========================== =============================================================================================================================
   Field                        Value
   =========================== =============================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM library (:need:`SC_COM_BINDING`).
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== =============================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10357_1
   :id: AY_SWS_CM_EXT_10357_1
   :relates_to: SWS_CM_EXT_10357_1
   :tags: NOCHANGE

   =========================== ====================================================================================================================================================
   Field                        Value
   =========================== ====================================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information". Requirement is allocated to :need:`SC_COM_SIPGW_GATEWAY` and errors will be detected with E2E.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ====================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10358
   :id: AY_SWS_CM_EXT_10358
   :relates_to: SWS_CM_EXT_10358
   :tags: NOCHANGE

   =========================== ============================================================================================================================
   Field                        Value
   =========================== ============================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    No support for classic AUTOSAR application errors for safety rated adaptive applications.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ============================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10430
   :id: AY_SWS_CM_EXT_10430
   :relates_to: SWS_CM_EXT_10430
   :tags: NOCHANGE

   =========================== =============================================================================================================================
   Field                        Value
   =========================== =============================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    E2E protection will be applied to application errors.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== =============================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10370
   :id: AY_SWS_CM_EXT_10370
   :relates_to: SWS_CM_EXT_10370
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and "safe internal exchange of information" and is implemented in generated user code.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================

.. analyze:: Analysis of SWS_CM_EXT_10382
   :id: AY_SWS_CM_EXT_10382
   :relates_to: SWS_CM_EXT_10382
   :tags: NEW

   =========================== ====================================================
   Field                        Value
   =========================== ====================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via Client_UT, BT_SD.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ====================================================


.. analyze:: Analysis of SWS_CM_EXT_10386_1
   :id: AY_SWS_CM_EXT_10386_1
   :relates_to: SWS_CM_EXT_10386_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of SWS_CM_EXT_10036_1
   :id: AY_SWS_CM_EXT_10036_1
   :relates_to: SWS_CM_EXT_10036_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10361_1
   :id: AY_SWS_CM_EXT_10361_1
   :relates_to: SWS_CM_EXT_10361_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10042_1
   :id: AY_SWS_CM_EXT_10042_1
   :relates_to: SWS_CM_EXT_10042_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 

.. analyze:: Analysis of SWS_CM_EXT_00253_1
   :id: AY_SWS_CM_EXT_00253_1
   :relates_to: SWS_CM_EXT_00253_1
   :tags: MODIFIED

   =========================== ============================================
   Field                        Value
   =========================== ============================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    ECU might misinterpret data send to/by COM.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ============================================ 

.. analyze:: Analysis of SWS_CM_EXT_00254_1
   :id: AY_SWS_CM_EXT_00254_1
   :relates_to: SWS_CM_EXT_00254_1
   :tags: MODIFIED

   =========================== ============================================
   Field                        Value
   =========================== ============================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    ECU might misinterpret data send to/by COM.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ============================================ 

.. analyze:: Analysis of SWS_CM_EXT_00255_1
   :id: AY_SWS_CM_EXT_00255_1
   :relates_to: SWS_CM_EXT_00255_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   


.. analyze:: Analysis of SWS_CM_EXT_00256_1
   :id: AY_SWS_CM_EXT_00256_1
   :relates_to: SWS_CM_EXT_00256_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10218_1
   :id: AY_SWS_CM_EXT_10218_1
   :relates_to: SWS_CM_EXT_10218_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10053_1
   :id: AY_SWS_CM_EXT_10053_1
   :relates_to: SWS_CM_EXT_10053_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10058_1
   :id: AY_SWS_CM_EXT_10058_1
   :relates_to: SWS_CM_EXT_10053_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10060_1
   :id: AY_SWS_CM_EXT_10060_1
   :relates_to: SWS_CM_EXT_10060_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10273_1
   :id: AY_SWS_CM_EXT_10273_1
   :relates_to: SWS_CM_EXT_10273_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10278_1
   :id: AY_SWS_CM_EXT_10278_1
   :relates_to: SWS_CM_EXT_10278_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_00258_1
   :id: AY_SWS_CM_EXT_00258_1
   :relates_to: SWS_CM_EXT_00258_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_00260_1
   :id: AY_SWS_CM_EXT_00260_1
   :relates_to: SWS_CM_EXT_00260_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 

.. analyze:: Analysis of SWS_CM_EXT_00264_1
   :id: AY_SWS_CM_EXT_00264_1
   :relates_to: SWS_CM_EXT_00264_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   


.. analyze:: Analysis of SWS_CM_EXT_10076_1
   :id: AY_SWS_CM_EXT_10076_1
   :relates_to: SWS_CM_EXT_10076_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 

.. analyze:: Analysis of SWS_CM_EXT_10088_1
   :id: AY_SWS_CM_EXT_10088_1
   :relates_to: SWS_CM_EXT_10088_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10088.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10088_2
   :id: AY_SWS_CM_EXT_10088_2
   :relates_to: SWS_CM_EXT_10088_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10088.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

   .. analyze:: Analysis of SWS_CM_EXT_10088_3
   :id: AY_SWS_CM_EXT_10088_3
   :relates_to: SWS_CM_EXT_10088_3
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10088.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10226_1
   :id: AY_SWS_CM_EXT_10226_1
   :relates_to: SWS_CM_EXT_10226_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10226.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10226_2
   :id: AY_SWS_CM_EXT_10226_2
   :relates_to: SWS_CM_EXT_10226_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10226.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10098_1
   :id: AY_SWS_CM_EXT_10098_1
   :relates_to: SWS_CM_EXT_10098_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10098.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10098_2
   :id: AY_SWS_CM_EXT_10098_2
   :relates_to: SWS_CM_EXT_10098_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10098.
   Reason for "Safety level"    Part of the data serialization.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_10234_1
   :id: AY_SWS_CM_EXT_10234_1
   :relates_to: SWS_CM_EXT_10234_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10235_1
   :id: AY_SWS_CM_EXT_10235_1
   :relates_to: SWS_CM_EXT_10235_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10222_1
   :id: AY_SWS_CM_EXT_10222_1
   :relates_to: SWS_CM_EXT_10222_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 



.. analyze:: Analysis of SWS_CM_EXT_10070_1
   :id: AY_SWS_CM_EXT_10070_1
   :relates_to: SWS_CM_EXT_10070_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10261_1
   :id: AY_SWS_CM_EXT_10261_1
   :relates_to: SWS_CM_EXT_10261_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_00265_1
   :id: AY_SWS_CM_EXT_00265_1
   :relates_to: SWS_CM_EXT_00265_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10265_1
   :id: AY_SWS_CM_EXT_10265_1
   :relates_to: SWS_CM_EXT_10265_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10254_1
   :id: AY_SWS_CM_EXT_10254_1
   :relates_to: SWS_CM_EXT_10254_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10255_1
   :id: AY_SWS_CM_EXT_10255_1
   :relates_to: SWS_CM_EXT_10255_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10227_1
   :id: AY_SWS_CM_EXT_10227_1
   :relates_to: SWS_CM_EXT_10227_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10251_1
   :id: AY_SWS_CM_EXT_10251_1
   :relates_to: SWS_CM_EXT_10251_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10230_1
   :id: AY_SWS_CM_EXT_10230_1
   :relates_to: SWS_CM_EXT_10230_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_10316_1
   :id: AY_SWS_CM_EXT_10316_1
   :relates_to: SWS_CM_EXT_10316_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_01002_1
   :id: AY_SWS_CM_EXT_01002_1
   :relates_to: SWS_CM_EXT_01002_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================  


.. analyze:: Analysis of SWS_CM_EXT_01004_1
   :id: AY_SWS_CM_EXT_01004_1
   :relates_to: SWS_CM_EXT_01004_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_01005_1
   :id: AY_SWS_CM_EXT_01005_1
   :relates_to: SWS_CM_EXT_01005_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_01006_1
   :id: AY_SWS_CM_EXT_01006_1
   :relates_to: SWS_CM_EXT_01006_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_01007_1
   :id: AY_SWS_CM_EXT_01007_1
   :relates_to: SWS_CM_EXT_01007_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================  


.. analyze:: Analysis of SWS_CM_EXT_01009_1
   :id: AY_SWS_CM_EXT_01009_1
   :relates_to: SWS_CM_EXT_01009_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================   


.. analyze:: Analysis of SWS_CM_EXT_01015_1
   :id: AY_SWS_CM_EXT_01015_1
   :relates_to: SWS_CM_EXT_01015_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================        


.. analyze:: Analysis of SWS_CM_EXT_01031_1
   :id: AY_SWS_CM_EXT_01031_1
   :relates_to: SWS_CM_EXT_01031_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_01012_1
   :id: AY_SWS_CM_EXT_01012_1
   :relates_to: SWS_CM_EXT_01012_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================   


.. analyze:: Analysis of SWS_CM_EXT_01001_1
   :id: AY_SWS_CM_EXT_01001_1
   :relates_to: SWS_CM_EXT_01001_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================   


.. analyze:: Analysis of SWS_CM_EXT_01013_1
   :id: AY_SWS_CM_EXT_01013_1
   :relates_to: SWS_CM_EXT_01013_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_01018_1
   :id: AY_SWS_CM_EXT_01018_1
   :relates_to: SWS_CM_EXT_01018_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================  


.. analyze:: Analysis of SWS_CM_EXT_00302_1
   :id: AY_SWS_CM_EXT_00302_1
   :relates_to: SWS_CM_EXT_00302_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00319_1
   :id: AY_SWS_CM_EXT_00319_1
   :relates_to: SWS_CM_EXT_00319_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================       


.. analyze:: Analysis of SWS_CM_EXT_00303_1
   :id: AY_SWS_CM_EXT_00303_1
   :relates_to: SWS_CM_EXT_00303_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00304_1
   :id: AY_SWS_CM_EXT_00304_1
   :relates_to: SWS_CM_EXT_00304_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00383_1
   :id: AY_SWS_CM_EXT_00383_1
   :relates_to: SWS_CM_EXT_00383_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================   


.. analyze:: Analysis of SWS_CM_EXT_90420_1
   :id: AY_SWS_CM_EXT_90420_1
   :relates_to: SWS_CM_EXT_90420_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================   


.. analyze:: Analysis of SWS_CM_EXT_00308_1
   :id: AY_SWS_CM_EXT_00308_1
   :relates_to: SWS_CM_EXT_00308_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================         


.. analyze:: Analysis of SWS_CM_EXT_00309_1
   :id: AY_SWS_CM_EXT_00309_1
   :relates_to: SWS_CM_EXT_00309_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00310_1
   :id: AY_SWS_CM_EXT_00310_1
   :relates_to: SWS_CM_EXT_00310_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00301_1
   :id: AY_SWS_CM_EXT_00301_1
   :relates_to: SWS_CM_EXT_00301_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_11264_1
   :id: AY_SWS_CM_EXT_11264_1
   :relates_to: SWS_CM_EXT_11264_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_11267_1
   :id: AY_SWS_CM_EXT_11267_1
   :relates_to: SWS_CM_EXT_11267_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_10432_1
   :id: AY_SWS_CM_EXT_10432_1
   :relates_to: SWS_CM_EXT_10432_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_11328_1
   :id: AY_SWS_CM_EXT_11328_1
   :relates_to: SWS_CM_EXT_11328_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_11329_1
   :id: AY_SWS_CM_EXT_11329_1
   :relates_to: SWS_CM_EXT_11329_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_11330_1
   :id: AY_SWS_CM_EXT_11330_1
   :relates_to: SWS_CM_EXT_11330_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_11331_1
   :id: AY_SWS_CM_EXT_11331_1
   :relates_to: SWS_CM_EXT_11331_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_11332_1
   :id: AY_SWS_CM_EXT_11332_1
   :relates_to: SWS_CM_EXT_11332_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_11333_1
   :id: AY_SWS_CM_EXT_11333_1
   :relates_to: SWS_CM_EXT_11333_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_11334_1
   :id: AY_SWS_CM_EXT_11334_1
   :relates_to: SWS_CM_EXT_11334_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_11335_1
   :id: AY_SWS_CM_EXT_11335_1
   :relates_to: SWS_CM_EXT_11335_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00002_1
   :id: AY_SWS_CM_EXT_00002_1
   :relates_to: SWS_CM_EXT_00002_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00003_1
   :id: AY_SWS_CM_EXT_00003_1
   :relates_to: SWS_CM_EXT_00003_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00007_1
   :id: AY_SWS_CM_EXT_00007_1
   :relates_to: SWS_CM_EXT_00007_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00004_1
   :id: AY_SWS_CM_EXT_00004_1
   :relates_to: SWS_CM_EXT_00004_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00005_1
   :id: AY_SWS_CM_EXT_00005_1
   :relates_to: SWS_CM_EXT_00005_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00006_1
   :id: AY_SWS_CM_EXT_00006_1
   :relates_to: SWS_CM_EXT_00006_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00008_1
   :id: AY_SWS_CM_EXT_00008_1
   :relates_to: SWS_CM_EXT_00008_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================       


.. analyze:: Analysis of SWS_CM_EXT_00101_1
   :id: AY_SWS_CM_EXT_00101_1
   :relates_to: SWS_CM_EXT_00101_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00111_1
   :id: AY_SWS_CM_EXT_00111_1
   :relates_to: SWS_CM_EXT_00111_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00130_1
   :id: AY_SWS_CM_EXT_00130_1
   :relates_to: SWS_CM_EXT_00130_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00152_1
   :id: AY_SWS_CM_EXT_00152_1
   :relates_to: SWS_CM_EXT_00152_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00153_1
   :id: AY_SWS_CM_EXT_00153_1
   :relates_to: SWS_CM_EXT_00153_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00191_1
   :id: AY_SWS_CM_EXT_00191_1
   :relates_to: SWS_CM_EXT_00191_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_90434_1
   :id: AY_SWS_CM_EXT_90434_1
   :relates_to: SWS_CM_EXT_90434_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00198_1
   :id: AY_SWS_CM_EXT_00198_1
   :relates_to: SWS_CM_EXT_00198_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00199_1
   :id: AY_SWS_CM_EXT_00199_1
   :relates_to: SWS_CM_EXT_00199_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_10362_1
   :id: AY_SWS_CM_EXT_10362_1
   :relates_to: SWS_CM_EXT_10362_1
   :tags: NOCHANGE

   =========================== ===================================================================================================================================================
   Field                        Value
   =========================== ===================================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to "safe external exchange of information" and "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00114_1
   :id: AY_SWS_CM_EXT_00114_1
   :relates_to: SWS_CM_EXT_00114_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00116_1
   :id: AY_SWS_CM_EXT_00116_1
   :relates_to: SWS_CM_EXT_00116_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00119_1
   :id: AY_SWS_CM_EXT_00119_1
   :relates_to: SWS_CM_EXT_00119_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_00119
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_00119_2
   :id: AY_SWS_CM_EXT_00119_2
   :relates_to: SWS_CM_EXT_00119_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_00119
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_00125_1
   :id: AY_SWS_CM_EXT_00125_1
   :relates_to: SWS_CM_EXT_00125_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_00131_1
   :id: AY_SWS_CM_EXT_00131_1
   :relates_to: SWS_CM_EXT_00131_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_00141_1
   :id: AY_SWS_CM_EXT_00141_1
   :relates_to: SWS_CM_EXT_00141_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================  


.. analyze:: Analysis of SWS_CM_EXT_00701_1
   :id: AY_SWS_CM_EXT_00701_1
   :relates_to: SWS_CM_EXT_00701_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_00703_1
   :id: AY_SWS_CM_EXT_00703_1
   :relates_to: SWS_CM_EXT_00703_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00704_1
   :id: AY_SWS_CM_EXT_00704_1
   :relates_to: SWS_CM_EXT_00704_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00705_1
   :id: AY_SWS_CM_EXT_00705_1
   :relates_to: SWS_CM_EXT_00705_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00706_1
   :id: AY_SWS_CM_EXT_00706_1
   :relates_to: SWS_CM_EXT_00706_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================= 


.. analyze:: Analysis of SWS_CM_EXT_00183_1
   :id: AY_SWS_CM_EXT_00183_1
   :relates_to: SWS_CM_EXT_00183_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_00196_1
   :id: AY_SWS_CM_EXT_00196_1
   :relates_to: SWS_CM_EXT_00196_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_00195_1
   :id: AY_SWS_CM_EXT_00195_1
   :relates_to: SWS_CM_EXT_00195_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================      


.. analyze:: Analysis of SWS_CM_EXT_00193_1
   :id: AY_SWS_CM_EXT_00193_1
   :relates_to: SWS_CM_EXT_00193_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================    


.. analyze:: Analysis of SWS_CM_EXT_90435_1
   :id: AY_SWS_CM_EXT_90435_1
   :relates_to: SWS_CM_EXT_90435_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00112_1
   :id: AY_SWS_CM_EXT_00112_1
   :relates_to: SWS_CM_EXT_00112_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00113_1
   :id: AY_SWS_CM_EXT_00113_1
   :relates_to: SWS_CM_EXT_00113_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00118_1
   :id: AY_SWS_CM_EXT_00118_1
   :relates_to: SWS_CM_EXT_00118_1
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================     


.. analyze:: Analysis of SWS_CM_EXT_00100
   :id: AY_SWS_CM_EXT_00100
   :relates_to: SWS_CM_EXT_00100
   :tags: MODIFIED

   =========================== ================================================================================================================================================
   Field                        Value
   =========================== ================================================================================================================================================
   Change type                  changed, updated the requirement to specify precisely the fields method implementation re-usage. Deleted the mentioning of proxy in this scope.
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ================================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00109
   :id: AY_SWS_CM_EXT_00109
   :relates_to: SWS_CM_EXT_00109
   :tags: MODIFIED

   =========================== ================================================================================================================================================
   Field                        Value
   =========================== ================================================================================================================================================
   Change type                  changed, updated the requirement to specify precisely the fields event implementation re-usage. Deleted the mentioning of proxy in this scope.
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ================================================================================================================================================
   

.. analyze:: Analysis of SWS_CM_EXT_00200
   :id: AY_SWS_CM_EXT_00200
   :relates_to: SWS_CM_EXT_00200
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00203
   :id: AY_SWS_CM_EXT_00203
   :relates_to: SWS_CM_EXT_00203
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00203_1
   :id: AY_SWS_CM_EXT_00203_1
   :relates_to: SWS_CM_EXT_00203_1
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00204
   :id: AY_SWS_CM_EXT_00204
   :relates_to: SWS_CM_EXT_00204
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00204_1
   :id: AY_SWS_CM_EXT_00204_1
   :relates_to: SWS_CM_EXT_00204_1
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00205
   :id: AY_SWS_CM_EXT_00205
   :relates_to: SWS_CM_EXT_00205
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00206
   :id: AY_SWS_CM_EXT_00206
   :relates_to: SWS_CM_EXT_00206
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00207
   :id: AY_SWS_CM_EXT_00207
   :relates_to: SWS_CM_EXT_00207
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00208
   :id: AY_SWS_CM_EXT_00208
   :relates_to: SWS_CM_EXT_00208
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00209
   :id: AY_SWS_CM_EXT_00209
   :relates_to: SWS_CM_EXT_00209
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00210
   :id: AY_SWS_CM_EXT_00210
   :relates_to: SWS_CM_EXT_00210
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00212
   :id: AY_SWS_CM_EXT_00212
   :relates_to: SWS_CM_EXT_00212
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00213
   :id: AY_SWS_CM_EXT_00213
   :relates_to: SWS_CM_EXT_00213
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00214
   :id: AY_SWS_CM_EXT_00214
   :relates_to: SWS_CM_EXT_00214
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00215
   :id: AY_SWS_CM_EXT_00215
   :relates_to: SWS_CM_EXT_00215
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00216
   :id: AY_SWS_CM_EXT_00216
   :relates_to: SWS_CM_EXT_00216
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00217
   :id: AY_SWS_CM_EXT_00217
   :relates_to: SWS_CM_EXT_00217
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00218
   :id: AY_SWS_CM_EXT_00218
   :relates_to: SWS_CM_EXT_00218
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00220
   :id: AY_SWS_CM_EXT_00220
   :relates_to: SWS_CM_EXT_00220
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00221
   :id: AY_SWS_CM_EXT_00221
   :relates_to: SWS_CM_EXT_00221
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_00405
   :id: AY_SWS_CM_EXT_00405
   :relates_to: SWS_CM_EXT_00405
   :tags: NEW

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================

.. analyze:: Analysis of SWS_CM_EXT_01001
   :id: AY_SWS_CM_EXT_01001
   :relates_to: SWS_CM_EXT_01001
   :tags: NOCHANGE

   =========================== =======================
   Field                        Value
   =========================== =======================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== =======================


.. analyze:: Analysis of PRS_SOMEIP_00190__COM
   :id: AY_PRS_SOMEIP_00190__COM
   :relates_to: PRS_SOMEIP_00190__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of PRS_SOMEIP_00901__COM
   :id: AY_PRS_SOMEIP_00901__COM
   :relates_to: PRS_SOMEIP_00901__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of PRS_SOMEIP_00902__COM
   :id: AY_PRS_SOMEIP_00902__COM
   :relates_to: PRS_SOMEIP_00902__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of PRS_SOMEIP_00903__COM
   :id: AY_PRS_SOMEIP_00903__COM
   :relates_to: PRS_SOMEIP_00903__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of PRS_SOMEIP_00904__COM
   :id: AY_PRS_SOMEIP_00904__COM
   :relates_to: PRS_SOMEIP_00904__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of PRS_SOMEIP_00905__COM
   :id: AY_PRS_SOMEIP_00905__COM
   :relates_to: PRS_SOMEIP_00905__COM
   :tags: NOCHANGE

   =========================== ===========================================================================================================================================
   Field                        Value
   =========================== ===========================================================================================================================================
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    Relates to external communication and additional protocol specific checks, but rated as QM as it is not related to E2E protection.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         1426
   Tooling impact               Yes, code generation templates must be updated.
   Backward compatibility       Source
   =========================== ===========================================================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10492
   :id: AY_SWS_CM_EXT_10492
   :relates_to: SWS_CM_EXT_10492
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10493
   :id: AY_SWS_CM_EXT_10493
   :relates_to: SWS_CM_EXT_10493
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10603
   :id: AY_SWS_CM_EXT_10603
   :relates_to: SWS_CM_EXT_10603
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10604
   :id: AY_SWS_CM_EXT_10604
   :relates_to: SWS_CM_EXT_10604
   :tags: NOCHANGE

   =========================== ====================================================================================================
   Field                        Value
   =========================== ====================================================================================================
   Change type                  changed, updated status to "verified" and enhanced the verify-part with (Start)FindService
   Reason for new "state"       Verifying the requirement via BT_IAM and BT_IAM_disabled
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ====================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10605
   :id: AY_SWS_CM_EXT_10605
   :relates_to: SWS_CM_EXT_10605
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90001
   :id: AY_SWS_CM_EXT_90001
   :relates_to: SWS_CM_EXT_90001
   :tags: NOCHANGE

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_IAM and BT_IAM_disabled
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90003
   :id: AY_SWS_CM_EXT_90003
   :relates_to: SWS_CM_EXT_90003
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_IAM and BT_IAM_disabled
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10606
   :id: AY_SWS_CM_EXT_10606
   :relates_to: SWS_CM_EXT_10606
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90005_1
   :id: AY_SWS_CM_EXT_90005_1
   :relates_to: SWS_CM_EXT_90005_1
   :tags: NOCHANGE

   =========================== ===================================================================================================
   Field                        Value
   =========================== ===================================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_IAM
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ===================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90005_2
   :id: AY_SWS_CM_EXT_90005_2
   :relates_to: SWS_CM_EXT_90005_2
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10607
   :id: AY_SWS_CM_EXT_10607
   :relates_to: SWS_CM_EXT_10607
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90006_1
   :id: AY_SWS_CM_EXT_90006_1
   :relates_to: SWS_CM_EXT_90006_1
   :tags: NOCHANGE
   
   =========================== ===================================================================================================
   Field                        Value
   =========================== ===================================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_IAM
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ===================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90006_2
   :id: AY_SWS_CM_EXT_90006_2
   :relates_to: SWS_CM_EXT_90006_2
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10600
   :id: AY_SWS_CM_EXT_10600
   :relates_to: SWS_CM_EXT_10600
   :tags: MODIFIED

   =========================== ===================================================================================================
   Field                        Value
   =========================== ===================================================================================================
   Change type                  changed, updated status to "verified" with wording modifications.
   Reason for new "state"       Requirement linked to tests
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ===================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10601
   :id: AY_SWS_CM_EXT_10601
   :relates_to: SWS_CM_EXT_10601
   :tags: NOCHANGE

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_IAM
   Reason for "Safety level"    Relates to "safe internal exchange of information" and is implemented in safety rated COM library.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         4117
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90458_1
   :id: AY_SWS_CM_EXT_90458_1
   :relates_to: SWS_CM_EXT_90458_1
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90458
   Reason for "Safety level"    due to safety concept
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90458_2
   :id: AY_SWS_CM_EXT_90458_2
   :relates_to: SWS_CM_EXT_90458_2
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90458
   Reason for "Safety level"    due to safety concept
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90458_3
   :id: AY_SWS_CM_EXT_90458_3
   :relates_to: SWS_CM_EXT_90458_3
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90458
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90486_1
   :id: AY_SWS_CM_EXT_90486_1
   :relates_to: SWS_CM_EXT_90486_1
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90486
   Reason for "Safety level"    due to safety concept
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90486_2
   :id: AY_SWS_CM_EXT_90486_2
   :relates_to: SWS_CM_EXT_90486_2
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90486
   Reason for "Safety level"    due to safety concept
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90486_3
   :id: AY_SWS_CM_EXT_90486_3
   :relates_to: SWS_CM_EXT_90486_3
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_90486
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_11284
   :id: AY_SWS_CM_EXT_11284
   :relates_to: SWS_CM_EXT_11284
   :tags: NEW

   =========================== ===============================
   Field                        Value
   =========================== ===============================
   Change type                  new
   Reason for new "state"       Test SecOC basic functionality
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ===============================


.. analyze:: Analysis of SWS_CM_EXT_10308_1
   :id: AY_SWS_CM_EXT_10308_1
   :relates_to: SWS_CM_EXT_10308_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10308
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_10308_2
   :id: AY_SWS_CM_EXT_10308_2
   :relates_to: SWS_CM_EXT_10308_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10308
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_10430_1
   :id: AY_SWS_CM_EXT_10430_1
   :relates_to: SWS_CM_EXT_10430_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10430
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_10430_2
   :id: AY_SWS_CM_EXT_10430_2
   :relates_to: SWS_CM_EXT_10430_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10430
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90437_1
   :id: AY_SWS_CM_EXT_90437_1
   :relates_to: SWS_CM_EXT_90437_1
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  nochange
   Reason for new "state"       Requirement was renamed to add extension SWS_CM_EXT_90437_2.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================


.. analyze:: Analysis of SWS_CM_EXT_90437_2
   :id: AY_SWS_CM_EXT_90437_2
   :relates_to: SWS_CM_EXT_90437_2
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  nochange
   Reason for new "state"       Due to no AUTOSAR description of this use case, a new requirement was added.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================


.. analyze:: Analysis of SWS_CM_EXT_90437_3
   :id: AY_SWS_CM_EXT_90437_3
   :relates_to: SWS_CM_EXT_90437_3
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90437
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================


.. analyze:: Analysis of SWS_CM_EXT_90438_1
   :id: AY_SWS_CM_EXT_90438_1
   :relates_to: SWS_CM_EXT_90438_1
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  nochange
   Reason for new "state"       Requirement was renamed to add extension SWS_CM_EXT_90438_2.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================


.. analyze:: Analysis of SWS_CM_EXT_90438_2
   :id: AY_SWS_CM_EXT_90438_2
   :relates_to: SWS_CM_EXT_90438_2
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90438
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================


.. analyze:: Analysis of SWS_CM_EXT_90487_1
   :id: AY_SWS_CM_EXT_90487_1
   :relates_to: SWS_CM_EXT_90487_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90487
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90487_2
   :id: AY_SWS_CM_EXT_90487_2
   :relates_to: SWS_CM_EXT_90487_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90487
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90488_1
   :id: AY_SWS_CM_EXT_90488_1
   :relates_to: SWS_CM_EXT_90488_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90488
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90488_2
   :id: AY_SWS_CM_EXT_90488_2
   :relates_to: SWS_CM_EXT_90488_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90488
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================

.. analyze:: Analysis of SWS_CM_EXT_90492_1
   :id: AY_SWS_CM_EXT_90492_1
   :relates_to: SWS_CM_EXT_90492_1
   :tags: MODIFIED

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================

.. analyze:: Analysis of SWS_CM_EXT_90492_2
   :id: AY_SWS_CM_EXT_90492_2
   :relates_to: SWS_CM_EXT_90492_2
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90492
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================

.. analyze:: Analysis of SWS_CM_EXT_90493_1
   :id: AY_SWS_CM_EXT_90493_1
   :relates_to: SWS_CM_EXT_90493_1
   :tags: MODIFIED

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================

.. analyze:: Analysis of SWS_CM_EXT_90493_2
   :id: AY_SWS_CM_EXT_90493_2
   :relates_to: SWS_CM_EXT_90493_2
   :tags: NEW

   =========================== =============================================================================
   Field                        Value
   =========================== =============================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90493
   Reason for "Safety level"    Due to safety concept, which states that the SC_COM_E2E shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               no
   Backward compatibility       source
   =========================== =============================================================================

.. analyze:: Analysis of SWS_CM_EXT_10467_1
   :id: AY_SWS_CM_EXT_10467_1
   :relates_to: SWS_CM_EXT_10467_1
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_10467
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10467_2
   :id: AY_SWS_CM_EXT_10467_2
   :relates_to: SWS_CM_EXT_10467_2
   :tags: NEW

   =========================== ================================================================================================
   Field                        Value
   =========================== ================================================================================================
   Change type                  new
   Reason for new "state"       split of SWS_CM_EXT_10467
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Backward compatibility       source
   =========================== ================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10410
   :id: AY_SWS_CM_EXT_10410
   :relates_to: SWS_CM_EXT_10410
   :tags: MODIFIED

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  Changed, added exact Error Code which shall be returned in case of a violation.
   Reason for new "state"       -
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         20237
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10411
   :id: AY_SWS_CM_EXT_10411
   :relates_to: SWS_CM_EXT_10411
   :tags: NEW

   =========================== =======================================================
   Field                        Value
   =========================== =======================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_Methods
   Reason for "Safety level"    Due to safety concept, SC_COM_ARA_COM shall be ASIL-B.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =======================================================


.. analyze:: Analysis of SWS_CM_EXT_90477_1
   :id: AY_SWS_CM_EXT_90477_1
   :relates_to: SWS_CM_EXT_90477_1
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90477
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90477_2
   :id: AY_SWS_CM_EXT_90477_2
   :relates_to: SWS_CM_EXT_90477_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90477
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90477_3
   :id: AY_SWS_CM_EXT_90477_3
   :relates_to: SWS_CM_EXT_90477_3
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90477
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90477_4
   :id: AY_SWS_CM_EXT_90477_4
   :relates_to: SWS_CM_EXT_90477_4
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90477
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_10240
   :id: AY_SWS_CM_EXT_10240
   :relates_to: SWS_CM_EXT_10240
   :tags: NEW

   =========================== ===============================
   Field                        Value
   =========================== ===============================
   Change type                  new
   Reason for new "state"       Changed, updated to "verified"
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ===============================


.. analyze:: Analysis of SWS_CM_EXT_10608
   :id: AY_SWS_CM_EXT_10608
   :relates_to: SWS_CM_EXT_10608
   :tags: MODIFIED

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  Changed, updated to "verified"
   Reason for new "state"       Added tests in BT_Slow_Event_Receivers
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================

   
.. analyze:: Analysis of SWS_CM_EXT_00700
   :id: AY_SWS_CM_EXT_00700
   :relates_to: SWS_CM_EXT_00700
   :tags: MODIFIED

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================


.. analyze:: Analysis of SWS_CM_EXT_90497_1
   :id: AY_SWS_CM_EXT_90497_1
   :relates_to: SWS_CM_EXT_90497_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90497
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================


.. analyze:: Analysis of SWS_CM_EXT_90497_2
   :id: AY_SWS_CM_EXT_90497_2
   :relates_to: SWS_CM_EXT_90497_2
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90497
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================


.. analyze:: Analysis of SWS_CM_EXT_90498_1
   :id: AY_SWS_CM_EXT_90498_1
   :relates_to: SWS_CM_EXT_90498_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90498
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================


.. analyze:: Analysis of SWS_CM_EXT_90498_2
   :id: AY_SWS_CM_EXT_90498_2
   :relates_to: SWS_CM_EXT_90498_2
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90498
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================   


.. analyze:: Analysis of SWS_CM_EXT_10473_1
   :id: AY_SWS_CM_EXT_10473_1
   :relates_to: SWS_CM_EXT_10473_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10473
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================


.. analyze:: Analysis of SWS_CM_EXT_10473_2
   :id: AY_SWS_CM_EXT_10473_2
   :relates_to: SWS_CM_EXT_10473_2
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10473
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================   


.. analyze:: Analysis of SWS_CM_EXT_10473_3
   :id: AY_SWS_CM_EXT_10473_3
   :relates_to: SWS_CM_EXT_10473_3
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10473
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================    


.. analyze:: Analysis of SWS_CM_EXT_10475
   :id: AY_SWS_CM_EXT_10475
   :relates_to: SWS_CM_EXT_10475
   :tags: NEW

   =========================== ================================================
   Field                        Value
   =========================== ================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_E2E and BT_S2S
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ================================================    


.. analyze:: Analysis of SWS_CM_EXT_90494_1
   :id: AY_SWS_CM_EXT_90494_1
   :relates_to: SWS_CM_EXT_90494_1
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90494 and test exists.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90494_2
   :id: AY_SWS_CM_EXT_90494_2
   :relates_to: SWS_CM_EXT_90494_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90494.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90472_1
   :id: AY_SWS_CM_EXT_90472_1
   :relates_to: SWS_CM_EXT_90472_1
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90472 and test exists.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90472_2
   :id: AY_SWS_CM_EXT_90472_2
   :relates_to: SWS_CM_EXT_90472_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90472 and test exists.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90496_2
   :id: AY_SWS_CM_EXT_90496_2
   :relates_to: SWS_CM_EXT_90496_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90496 and test exists.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90496_3
   :id: AY_SWS_CM_EXT_90496_3
   :relates_to: SWS_CM_EXT_90496_3
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90496.
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================

.. analyze:: Analysis of SWS_CM_EXT_10262_1
   :id: AY_SWS_CM_EXT_10262_1
   :relates_to: SWS_CM_EXT_10262_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   

.. analyze:: Analysis of SWS_CM_EXT_10267_1
   :id: AY_SWS_CM_EXT_10267_1
   :relates_to: SWS_CM_EXT_10267_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10267
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================       


.. analyze:: Analysis of SWS_CM_EXT_10267_2
   :id: AY_SWS_CM_EXT_10267_2
   :relates_to: SWS_CM_EXT_10267_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10267
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================   

.. analyze:: Analysis of SWS_CM_EXT_10269_1
   :id: AY_SWS_CM_EXT_10269_1
   :relates_to: SWS_CM_EXT_10269_1
   :tags: MODIFIED

   =========================== ============================================
   Field                        Value
   =========================== ============================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    ECU might misinterpret data send to/by COM.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ============================================    

.. analyze:: Analysis of SWS_CM_EXT_10270_1
   :id: AY_SWS_CM_EXT_10270_1
   :relates_to: SWS_CM_EXT_10270_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   

.. analyze:: Analysis of SWS_CM_EXT_10274_1
   :id: AY_SWS_CM_EXT_10274_1
   :relates_to: SWS_CM_EXT_10274_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   

.. analyze:: Analysis of SWS_CM_EXT_10283_1
   :id: AY_SWS_CM_EXT_10283_1
   :relates_to: SWS_CM_EXT_10283_1
   :tags: MODIFIED

   =========================== =================================================================================
   Field                        Value
   =========================== =================================================================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept, which states that SC_COM_GEN_SERIALIZERS shall be ASIL-B.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =================================================================================   

.. analyze:: Analysis of SWS_CM_EXT_10284_1
   :id: AY_SWS_CM_EXT_10284_1
   :relates_to: SWS_CM_EXT_10284_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10284
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================       


.. analyze:: Analysis of SWS_CM_EXT_10284_2
   :id: AY_SWS_CM_EXT_10284_2
   :relates_to: SWS_CM_EXT_10284_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10284
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================    
   

.. analyze:: Analysis of SWS_CM_EXT_10444
   :id: AY_SWS_CM_EXT_10444
   :relates_to: SWS_CM_EXT_10444
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Implementation and test exist
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10315
   :id: AY_SWS_CM_EXT_10315
   :relates_to: SWS_CM_EXT_10315
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Verification criteria exists
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10194
   :id: AY_SWS_CM_EXT_10194
   :relates_to: SWS_CM_EXT_10194
   :tags: MODIFIED

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  modified, security level changed
   Reason for new "state"       Verification criteria exists
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00312
   :id: AY_SWS_CM_EXT_00312
   :relates_to: SWS_CM_EXT_00312
   :tags: MODIFIED

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  modified state
   Reason for new "state"       Implementation and test exist
   Reason for "Safety level"    Not safety relevant
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00316
   :id: AY_SWS_CM_EXT_00316
   :relates_to: SWS_CM_EXT_00316
   :tags: MODIFIED

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  changed
   Reason for new "state"       Modified the safety level to ASIL-B
   Reason for "Safety level"    Relates to "Safety level"
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       \-
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00622_1
   :id: AY_SWS_CM_EXT_00622_1
   :relates_to: SWS_CM_EXT_00622_1
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new, split of SWS_CM_EXT_00622
   Reason for new "state"       Implementation and test exist
   Reason for "Safety level"    Relates to "failure handling during runtime" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00622_2
   :id: AY_SWS_CM_EXT_00622_2
   :relates_to: SWS_CM_EXT_00622_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new, split of SWS_CM_EXT_00622
   Reason for new "state"       Verification criteria exists
   Reason for "Safety level"    Relates to "failure handling during runtime" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90489_1
   :id: AY_SWS_CM_EXT_90489_1
   :relates_to: SWS_CM_EXT_90489_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90489
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================       


.. analyze:: Analysis of SWS_CM_EXT_90489_2
   :id: AY_SWS_CM_EXT_90489_2
   :relates_to: SWS_CM_EXT_90489_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90489
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================   


.. analyze:: Analysis of SWS_CM_EXT_90490_1
   :id: AY_SWS_CM_EXT_90490_1
   :relates_to: SWS_CM_EXT_90490_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90490
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================       


.. analyze:: Analysis of SWS_CM_EXT_90490_2
   :id: AY_SWS_CM_EXT_90490_2
   :relates_to: SWS_CM_EXT_90490_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90490
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================    


.. analyze:: Analysis of SWS_CM_EXT_90491_1
   :id: AY_SWS_CM_EXT_90491_1
   :relates_to: SWS_CM_EXT_90491_1
   :tags: NEW

   =========================== ==============================
   Field                        Value
   =========================== ==============================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90491
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==============================       


.. analyze:: Analysis of SWS_CM_EXT_90491_2
   :id: AY_SWS_CM_EXT_90491_2
   :relates_to: SWS_CM_EXT_90491_2
   :tags: NEW

   =========================== ==========================
   Field                        Value
   =========================== ==========================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90491
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ==========================    

.. analyze:: Analysis of PRS_SOMEIP_00201__COM
   :id: AY_PRS_SOMEIP_00201__COM
   :relates_to: PRS_SOMEIP_00201__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00202__COM
   :id: AY_PRS_SOMEIP_00202__COM
   :relates_to: PRS_SOMEIP_00202__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00203__COM
   :id: AY_PRS_SOMEIP_00203__COM
   :relates_to: PRS_SOMEIP_00203__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00205__COM
   :id: AY_PRS_SOMEIP_00205__COM
   :relates_to: PRS_SOMEIP_00205__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00206__COM
   :id: AY_PRS_SOMEIP_00206__COM
   :relates_to: PRS_SOMEIP_00206__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00212__COM
   :id: AY_PRS_SOMEIP_00212__COM
   :relates_to: PRS_SOMEIP_00212__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00213__COM
   :id: AY_PRS_SOMEIP_00213__COM
   :relates_to: PRS_SOMEIP_00213__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00214__COM
   :id: AY_PRS_SOMEIP_00214__COM
   :relates_to: PRS_SOMEIP_00214__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00221__COM
   :id: AY_PRS_SOMEIP_00221__COM
   :relates_to: PRS_SOMEIP_00221__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00208__COM
   :id: AY_PRS_SOMEIP_00208__COM
   :relates_to: PRS_SOMEIP_00208__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00225__COM
   :id: AY_PRS_SOMEIP_00225__COM
   :relates_to: PRS_SOMEIP_00225__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00224__COM
   :id: AY_PRS_SOMEIP_00224__COM
   :relates_to: PRS_SOMEIP_00224__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00227__COM
   :id: AY_PRS_SOMEIP_00227__COM
   :relates_to: PRS_SOMEIP_00227__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00226__COM
   :id: AY_PRS_SOMEIP_00226__COM
   :relates_to: PRS_SOMEIP_00226__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00228__COM
   :id: AY_PRS_SOMEIP_00228__COM
   :relates_to: PRS_SOMEIP_00228__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00229__COM
   :id: AY_PRS_SOMEIP_00229__COM
   :relates_to: PRS_SOMEIP_00229__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00241__COM
   :id: AY_PRS_SOMEIP_00241__COM
   :relates_to: PRS_SOMEIP_00241__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00242__COM
   :id: AY_PRS_SOMEIP_00242__COM
   :relates_to: PRS_SOMEIP_00242__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00243__COM
   :id: AY_PRS_SOMEIP_00243__COM
   :relates_to: PRS_SOMEIP_00243__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00216__COM
   :id: AY_PRS_SOMEIP_00216__COM
   :relates_to: PRS_SOMEIP_00216__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00223__COM
   :id: AY_PRS_SOMEIP_00223__COM
   :relates_to: PRS_SOMEIP_00223__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00217__COM
   :id: AY_PRS_SOMEIP_00217__COM
   :relates_to: PRS_SOMEIP_00217__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00218__COM
   :id: AY_PRS_SOMEIP_00218__COM
   :relates_to: PRS_SOMEIP_00218__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00220__COM
   :id: AY_PRS_SOMEIP_00220__COM
   :relates_to: PRS_SOMEIP_00220__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_ARA_01046_1
   :id: AY_SWS_CM_ARA_01046_1
   :relates_to: SWS_CM_ARA_01046_1
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_ARA_90443_1
   :id: AY_SWS_CM_ARA_90443_1
   :relates_to: SWS_CM_ARA_90443_1
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_ARA_90444_1
   :id: AY_SWS_CM_ARA_90444_1
   :relates_to: SWS_CM_ARA_90444_1
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_ARA_90445_1
   :id: AY_SWS_CM_ARA_90445_1
   :relates_to: SWS_CM_ARA_90445_1
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_ARA_90446_1
   :id: AY_SWS_CM_ARA_90446_1
   :relates_to: SWS_CM_ARA_90446_1
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of PRS_SOMEIP_00204__COM
   :id: AY_PRS_SOMEIP_00204__COM
   :relates_to: PRS_SOMEIP_00204__COM
   :tags: NEW

   =========================== ==========================================================================
   Field                        Value
   =========================== ==========================================================================
   Change type                  changed, updated to "verified"
   Reason for new "state"       \-
   Reason for "Safety level"    based on the safety impact analysis.
   Reason for "Sec. relevance"  no TARA result available yet.
   Implementing Feature         61754, 62592
   Tooling impact               yes, code generation templates must be updated.
   Backward compatibility       source
   =========================== ==========================================================================

.. analyze:: Analysis of SWS_CM_EXT_00162_1
   :id: AY_SWS_CM_EXT_00162_1
   :relates_to: SWS_CM_EXT_00162_1
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_00162, Implementation and test exist
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_00162_2
   :id: AY_SWS_CM_EXT_00162_2
   :relates_to: SWS_CM_EXT_00162_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_00162
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90422_1
   :id: AY_SWS_CM_EXT_90422_1
   :relates_to: SWS_CM_EXT_90422_1
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90422, Implementation and test exist
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_90422_2
   :id: AY_SWS_CM_EXT_90422_2
   :relates_to: SWS_CM_EXT_90422_2
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_90422
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================

.. analyze:: Analysis of SWS_CM_EXT_10363
   :id: AY_SWS_CM_EXT_10363
   :relates_to: SWS_CM_EXT_10363
   :tags: MODIFIED

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  Updated status to verified 
   Reason for new "state"       Implementation exists and UT exists
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10344_1
   :id: AY_SWS_CM_EXT_10344_1
   :relates_to: SWS_CM_EXT_10344_1
   :tags: NEW

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10344, implementation and test exists.
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10344_2
   :id: AY_SWS_CM_EXT_10344_2
   :relates_to: SWS_CM_EXT_10344_2
   :tags: NEW

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10344
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10263_1
   :id: AY_SWS_CM_EXT_10263_1
   :relates_to: SWS_CM_EXT_10263_1
   :tags: NEW

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10263, implementation and test exists. 
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10440
   :id: AY_SWS_CM_EXT_10440
   :relates_to: SWS_CM_EXT_10440
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  Changed, update of verification criteria to include SWS_CM_EXT_00100
   Reason for new "state"       Verified since existing tests in MethodClientSerialized_UT
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10441
   :id: AY_SWS_CM_EXT_10441
   :relates_to: SWS_CM_EXT_10441
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  Changed, removed outdated note about SWS_CM_EXT_10440
   Reason for new "state"       Verified since existing tests in BT_Methods
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10360
   :id: AY_SWS_CM_EXT_10360
   :relates_to: SWS_CM_EXT_10360
   :tags: NEW

   =========================== ======================================================================================================
   Field                        Value
   =========================== ======================================================================================================
   Change type                  Changed, removed outdated note about ara::core::ErrorCode
   Reason for new "state"       Verified since existing tests in EventPublisherSerialized_UT
   Reason for "Safety level"    Relates to "safe external exchange of information" and is implemented in safety rated COM components.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ======================================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10333_1
   :id: AY_SWS_CM_EXT_10333_1
   :relates_to: SWS_CM_EXT_10333_1
   :tags: NEW

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10333
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================


.. analyze:: Analysis of SWS_CM_EXT_10333_2
   :id: AY_SWS_CM_EXT_10333_2
   :relates_to: SWS_CM_EXT_10333_2
   :tags: NEW

   =========================== =========================================================================================
   Field                        Value
   =========================== =========================================================================================
   Change type                  new
   Reason for new "state"       Split of SWS_CM_EXT_10333
   Reason for "Safety level"    Relates to QM ethernet SOMEIP protocol, implemented in QM :need:`SB_EXE_SOMEIP_GATEWAY`.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =========================================================================================

.. analyze:: Analysis of SWS_CM_EXT_10275_1
   :id: AY_SWS_CM_EXT_10275_1
   :relates_to: SWS_CM_EXT_10275_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================       


.. analyze:: Analysis of SWS_CM_EXT_10276_1
   :id: AY_SWS_CM_EXT_10276_1
   :relates_to: SWS_CM_EXT_10276_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================       


.. analyze:: Analysis of SWS_CM_EXT_00259_1
   :id: AY_SWS_CM_EXT_00259_1
   :relates_to: SWS_CM_EXT_00259_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================       


.. analyze:: Analysis of SWS_CM_EXT_10280_1
   :id: AY_SWS_CM_EXT_10280_1
   :relates_to: SWS_CM_EXT_10280_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================       


.. analyze:: Analysis of SWS_CM_EXT_10258_1
   :id: AY_SWS_CM_EXT_10258_1
   :relates_to: SWS_CM_EXT_10258_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================       


.. analyze:: Analysis of SWS_CM_EXT_10281_1
   :id: AY_SWS_CM_EXT_10281_1
   :relates_to: SWS_CM_EXT_10281_1
   :tags: MODIFIED

   =========================== =====================================
   Field                        Value
   =========================== =====================================
   Change type                  modified
   Reason for new "state"       Modified the safety level to ASIL-B.
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  No TARA result available yet.
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =====================================   


.. analyze:: Analysis of SWS_CM_EXT_90461
   :id: AY_SWS_CM_EXT_90461
   :relates_to: SWS_CM_EXT_90461
   :tags: NEW

   =========================== ====================================================
   Field                        Value
   =========================== ====================================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via Profile04m_Checker_UT
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== ====================================================


.. analyze:: Analysis of SWS_CM_EXT_00124
   :id: AY_SWS_CM_EXT_00124
   :relates_to: SWS_CM_EXT_00124
   :tags: NEW

   =========================== =======================================
   Field                        Value
   =========================== =======================================
   Change type                  changed, updated status to "verified"
   Reason for new "state"       Verifying the requirement via BT_SD
   Reason for "Safety level"    Due to safety concept.
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   Tooling impact               \-
   Backward compatibility       source
   =========================== =======================================

