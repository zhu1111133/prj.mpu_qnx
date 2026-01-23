.. _dummy_requirement_template:

`Dummy Requirement Template`
----------------------------
The following chapter describes the dummy requirement template `Dummy Requirement Template`

.. req-sw:: REQ_SW_FV_IF_Dummy_01
   :id: REQ_SW_FV_IF_Dummy_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria:
      Make camera error free.
      Inject fault.
      Enter RBEOL session.
      Use Read DTC Service subfunction 0x02 of UDS service 0x19 to get the list of DTCs based on the failure mask.
   :da_cfr_index: Low

   The software shall provide the DADDY framework to allow the fv_dia component to request diagnostic failure memory information.
