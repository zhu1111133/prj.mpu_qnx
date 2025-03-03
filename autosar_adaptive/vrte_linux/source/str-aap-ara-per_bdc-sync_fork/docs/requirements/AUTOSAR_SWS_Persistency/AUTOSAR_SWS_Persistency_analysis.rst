.. _Analysis_SWS_Persistency:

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


*************************************
Specification of Persistency (R21-11)
*************************************

.. analyze:: Analysis of SWS_PER_00002
   :id: AY_SWS_PER_00002
   :relates_to: SWS_PER_00002
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   No change to the requirement but moved from chapter "API Specification" to "General Features of Persistency"


.. analyze:: Analysis of SWS_PER_00408
   :id: AY_SWS_PER_00408
   :relates_to: SWS_PER_00408
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00409
   :id: AY_SWS_PER_00409
   :relates_to: SWS_PER_00409
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00410
   :id: AY_SWS_PER_00410
   :relates_to: SWS_PER_00410
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Instead of returning an error (kNotInitialized) now ara::core::Abort has to be called.
   Reason for "Safety level"    No change as returning an error or calling Abort does not affect Safety.
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   This causes a major rework of all! public interfaces, their documentation and the tests.


.. analyze:: Analysis of SWS_PER_00472
   :id: AY_SWS_PER_00472
   :relates_to: SWS_PER_00472
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17527
   =========================== =============


.. analyze:: Analysis of SWS_PER_00473
   :id: AY_SWS_PER_00473
   :relates_to: SWS_PER_00473
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17527
   =========================== =============


.. analyze:: Analysis of SWS_PER_00474
   :id: AY_SWS_PER_00474
   :relates_to: SWS_PER_00474
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17527
   =========================== =============


.. analyze:: Analysis of SWS_PER_00353
   :id: AY_SWS_PER_00353
   :relates_to: SWS_PER_00353
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   No change to the requirement but moved from chapter "PerErrorDomain::Name" to "Error Handling"


.. analyze:: Analysis of SWS_PER_00475
   :id: AY_SWS_PER_00475
   :relates_to: SWS_PER_00475
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17527
   =========================== =============


.. analyze:: Analysis of SWS_PER_00476
   :id: AY_SWS_PER_00476
   :relates_to: SWS_PER_00476
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17527
   =========================== =============


.. analyze:: Analysis of SWS_PER_00309
   :id: AY_SWS_PER_00309
   :relates_to: SWS_PER_00309
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00425
   :id: AY_SWS_PER_00425
   :relates_to: SWS_PER_00425
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00210
   :id: AY_SWS_PER_00210
   :relates_to: SWS_PER_00210
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00210` into two requirements (:need:`SWS_PER_00210` and :need:`SWS_PER_00464`)


.. analyze:: Analysis of SWS_PER_00464
   :id: AY_SWS_PER_00464
   :relates_to: SWS_PER_00464
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00210` into two requirements (:need:`SWS_PER_00210` and :need:`SWS_PER_00464`)


.. analyze:: Analysis of SWS_PER_00211
   :id: AY_SWS_PER_00211
   :relates_to: SWS_PER_00211
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00211` into two requirements (:need:`SWS_PER_00211` and :need:`SWS_PER_00465`)


.. analyze:: Analysis of SWS_PER_00465
   :id: AY_SWS_PER_00465
   :relates_to: SWS_PER_00465
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00211` into two requirements (:need:`SWS_PER_00211` and :need:`SWS_PER_00465`)


.. analyze:: Analysis of SWS_PER_00449
   :id: AY_SWS_PER_00449
   :relates_to: SWS_PER_00449
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00449` into two requirements (:need:`SWS_PER_00449` and :need:`SWS_PER_00466`)


.. analyze:: Analysis of SWS_PER_00466
   :id: AY_SWS_PER_00466
   :relates_to: SWS_PER_00466
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00449` into two requirements (:need:`SWS_PER_00449` and :need:`SWS_PER_00466`)


.. analyze:: Analysis of SWS_PER_00450
   :id: AY_SWS_PER_00450
   :relates_to: SWS_PER_00450
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00450` into two requirements (:need:`SWS_PER_00450` and :need:`SWS_PER_00467`)


.. analyze:: Analysis of SWS_PER_00467
   :id: AY_SWS_PER_00467
   :relates_to: SWS_PER_00467
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00450` into two requirements (:need:`SWS_PER_00450` and :need:`SWS_PER_00467`)


.. analyze:: Analysis of SWS_PER_00451
   :id: AY_SWS_PER_00451
   :relates_to: SWS_PER_00451
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00451` into two requirements (:need:`SWS_PER_00451` and :need:`SWS_PER_00468`)


.. analyze:: Analysis of SWS_PER_00468
   :id: AY_SWS_PER_00468
   :relates_to: SWS_PER_00468
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17555
   =========================== =============

   Split of :need:`SWS_PER_00451` into two requirements (:need:`SWS_PER_00451` and :need:`SWS_PER_00468`)


.. analyze:: Analysis of SWS_PER_00317
   :id: AY_SWS_PER_00317
   :relates_to: SWS_PER_00317
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Configuration elements changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         13405
   =========================== =============

   Requirement is reformulated - configuration elements are now different (no more PersistencyInterface)
   (Possibly only a minor change)


.. analyze:: Analysis of SWS_PER_00221
   :id: AY_SWS_PER_00221
   :relates_to: SWS_PER_00221
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Requirement was extended -> back to accepted
   Reason for "Safety level"    no change
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24702
   =========================== =============

   Requirement is reformulated and contains new information (restore!)


.. analyze:: Analysis of SWS_PER_00222
   :id: AY_SWS_PER_00222
   :tags: OBSOLETE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  obsolete
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         24702
   =========================== =============

   Implementation, etc. has to be removed


.. analyze:: Analysis of SWS_PER_00452
   :id: AY_SWS_PER_00452
   :relates_to: SWS_PER_00452
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         10270
   =========================== =============

   New requirement with specification how recovery shall work.


.. analyze:: Analysis of SWS_PER_00453
   :id: AY_SWS_PER_00453
   :relates_to: SWS_PER_00453
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         10270
   =========================== =============

   New requirement with specification how recovery shall work.


.. analyze:: Analysis of SWS_PER_00454
   :id: AY_SWS_PER_00454
   :relates_to: SWS_PER_00454
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24702
   =========================== =============

   New requirement with specification how recovery shall work.


.. analyze:: Analysis of SWS_PER_00455
   :id: AY_SWS_PER_00455
   :relates_to: SWS_PER_00455
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24702
   =========================== =============

   New requirement with specification how recovery shall work.


.. analyze:: Analysis of SWS_PER_00456
   :id: AY_SWS_PER_00456
   :relates_to: SWS_PER_00456
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24704
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00477
   :id: AY_SWS_PER_00477
   :relates_to: SWS_PER_00477
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24704
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00478
   :id: AY_SWS_PER_00478
   :relates_to: SWS_PER_00478
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24704
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00479
   :id: AY_SWS_PER_00479
   :relates_to: SWS_PER_00479
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24704
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00480
   :id: AY_SWS_PER_00480
   :relates_to: SWS_PER_00480
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00481
   :id: AY_SWS_PER_00481
   :relates_to: SWS_PER_00481
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: Redundancy has been analyzed, and a modification to the AR requirement has been made.


.. analyze:: Analysis of SWS_PER_00482
   :id: AY_SWS_PER_00482
   :relates_to: SWS_PER_00482
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.


.. analyze:: Analysis of SWS_PER_00483
   :id: AY_SWS_PER_00483
   :relates_to: SWS_PER_00483
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: Redundancy has been analyzed, and a modification to the AR requirement has been made.


.. analyze:: Analysis of SWS_PER_00484
   :id: AY_SWS_PER_00484
   :relates_to: SWS_PER_00484
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.


.. analyze:: Analysis of SWS_PER_00485
   :id: AY_SWS_PER_00485
   :relates_to: SWS_PER_00485
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: Redundancy has been analyzed, and a note has been added to clarify limitations


.. analyze:: Analysis of SWS_PER_00486
   :id: AY_SWS_PER_00486
   :relates_to: SWS_PER_00486
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: Redundancy has been analyzed, and a note has been added to clarify limitations


.. analyze:: Analysis of SWS_PER_00487
   :id: AY_SWS_PER_00487
   :relates_to: SWS_PER_00487
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Rejected as it is not technically feasible
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         \-
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: MOutOfN redundancy is not implemented on a key-value pair level


.. analyze:: Analysis of SWS_PER_00488
   :id: AY_SWS_PER_00488
   :relates_to: SWS_PER_00488
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: Redundancy has been analyzed, and a modification to the AR requirement has been made.


.. analyze:: Analysis of SWS_PER_00489
   :id: AY_SWS_PER_00489
   :relates_to: SWS_PER_00489
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.


.. analyze:: Analysis of SWS_PER_00490
   :id: AY_SWS_PER_00490
   :relates_to: SWS_PER_00490
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   New requirement with specification how the functionality "redundancy problem" shall work.

   State: The optimization is not done, as it does not make sense due to added complexity.


.. analyze:: Analysis of SWS_PER_00318
   :id: AY_SWS_PER_00318
   :relates_to: SWS_PER_00318
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00439
   :id: AY_SWS_PER_00439
   :relates_to: SWS_PER_00439
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only linebreak changes, same content


.. analyze:: Analysis of SWS_PER_00319
   :id: AY_SWS_PER_00319
   :relates_to: SWS_PER_00319
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00447
   :id: AY_SWS_PER_00447
   :relates_to: SWS_PER_00447
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       Open points clarified (Hash algorithm now in TPS manifest)
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         17551
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00448
   :id: AY_SWS_PER_00448
   :relates_to: SWS_PER_00448
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       Open points clarified (Hash algorithm now in TPS manifest)
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         17551
   =========================== =============

   Only linebreak changes, same content


.. analyze:: Analysis of SWS_PER_00463
   :id: AY_SWS_PER_00463
   :relates_to: SWS_PER_00463
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         18020
   =========================== =============


.. analyze:: Analysis of SWS_PER_00469
   :id: AY_SWS_PER_00469
   :relates_to: SWS_PER_00469
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24752
   =========================== =============


.. analyze:: Analysis of SWS_PER_00470
   :id: AY_SWS_PER_00470
   :relates_to: SWS_PER_00470
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24752
   =========================== =============


.. analyze:: Analysis of SWS_PER_00471
   :id: AY_SWS_PER_00471
   :relates_to: SWS_PER_00471
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    No safety relevance
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24752
   =========================== =============


.. analyze:: Analysis of SWS_PER_00378
   :id: AY_SWS_PER_00378
   :relates_to: SWS_PER_00378
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       new location & version name
   Reason for "Safety level"    QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24756
   =========================== =============

   Name of the SoftwareCluster version and location of both versions changed.


.. analyze:: Analysis of SWS_PER_CONSTR_00001
   :id: AY_SWS_PER_CONSTR_00001
   :relates_to: SWS_PER_CONSTR_00001
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Rejected as it is not relevant for the lib
   Reason for "Safety level"    QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         \-
   =========================== =============

   New requirement but was there as simple sentence before.


.. analyze:: Analysis of SWS_PER_CONSTR_00002
   :id: AY_SWS_PER_CONSTR_00002
   :relates_to: SWS_PER_CONSTR_00002
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Rejected as it is not relevant for the lib
   Reason for "Safety level"    QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         \-
   =========================== =============

   New requirement but was there as simple sentence before.


.. analyze:: Analysis of SWS_PER_00379
   :id: AY_SWS_PER_00379
   :relates_to: SWS_PER_00379
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00251
   :id: AY_SWS_PER_00251
   :relates_to: SWS_PER_00251
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Update strategy now only for elements
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24752
   =========================== =============

   **Important:** Handling of *PersistencyInterface.updateStrategy* shall be removed as it is only for information.
      It can also be removed from the configuration DSL.


.. analyze:: Analysis of SWS_PER_00380
   :id: AY_SWS_PER_00380
   :relates_to: SWS_PER_00380
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00382
   :id: AY_SWS_PER_00382
   :relates_to: SWS_PER_00382
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00383
   :id: AY_SWS_PER_00383
   :relates_to: SWS_PER_00383
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Part of the requirement was converted to simple text.
   This is not relevant as the information is contained in the interface definition.


.. analyze:: Analysis of SWS_PER_00252
   :id: AY_SWS_PER_00252
   :relates_to: SWS_PER_00252
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00253
   :id: AY_SWS_PER_00253
   :relates_to: SWS_PER_00253
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00254
   :id: AY_SWS_PER_00254
   :relates_to: SWS_PER_00254
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00384
   :id: AY_SWS_PER_00384
   :relates_to: SWS_PER_00384
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_CONSTR_00003
   :id: AY_SWS_PER_CONSTR_00003
   :relates_to: SWS_PER_CONSTR_00003
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00385
   :id: AY_SWS_PER_00385
   :relates_to: SWS_PER_00385
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Part of the requirement was converted to simple text.
   This is not relevant as the information is contained in the interface definition.


.. analyze:: Analysis of SWS_PER_00265
   :id: AY_SWS_PER_00265
   :relates_to: SWS_PER_00265
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was simplified but meaning is identical.


.. analyze:: Analysis of SWS_PER_00266
   :id: AY_SWS_PER_00266
   :relates_to: SWS_PER_00266
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00267
   :id: AY_SWS_PER_00267
   :relates_to: SWS_PER_00267
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_CONSTR_00004
   :id: AY_SWS_PER_CONSTR_00004
   :relates_to: SWS_PER_CONSTR_00004
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00386
   :id: AY_SWS_PER_00386
   :relates_to: SWS_PER_00386
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24756
   =========================== =============

   Name of the version changed:

   - Change the name in software
   - Change the name in the configuration
   - Update tests
   - Tooling needs to create new field for the version


.. analyze:: Analysis of SWS_PER_00387
   :id: AY_SWS_PER_00387
   :relates_to: SWS_PER_00387
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement was rewritten to be more clear. Meaning was not changed.


.. analyze:: Analysis of SWS_PER_00388
   :id: AY_SWS_PER_00388
   :relates_to: SWS_PER_00388
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00389
   :id: AY_SWS_PER_00389
   :relates_to: SWS_PER_00389
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00390
   :id: AY_SWS_PER_00390
   :relates_to: SWS_PER_00390
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00391
   :id: AY_SWS_PER_00391
   :relates_to: SWS_PER_00391
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00275
   :id: AY_SWS_PER_00275
   :relates_to: SWS_PER_00275
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00277
   :id: AY_SWS_PER_00277
   :relates_to: SWS_PER_00277
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00392
   :id: AY_SWS_PER_00392
   :relates_to: SWS_PER_00392
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00393
   :id: AY_SWS_PER_00393
   :relates_to: SWS_PER_00393
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00394
   :id: AY_SWS_PER_00394
   :relates_to: SWS_PER_00394
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00395
   :id: AY_SWS_PER_00395
   :relates_to: SWS_PER_00395
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00281
   :id: AY_SWS_PER_00281
   :relates_to: SWS_PER_00281
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00283
   :id: AY_SWS_PER_00283
   :relates_to: SWS_PER_00283
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00446
   :id: AY_SWS_PER_00446
   :relates_to: SWS_PER_00446
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       SoftwareCluster.version was renamed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24756
   =========================== =============

   Name of the version changed


.. analyze:: Analysis of SWS_PER_00396
   :id: AY_SWS_PER_00396
   :relates_to: SWS_PER_00396
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       SoftwareCluster.version was renamed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24756
   =========================== =============

   Name of the version changed


.. analyze:: Analysis of SWS_PER_00397
   :id: AY_SWS_PER_00397
   :tags: OBSOLETE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  obsolete
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         24767
   =========================== =============

   Implementation, etc. has to be removed


.. analyze:: Analysis of SWS_PER_00320
   :id: AY_SWS_PER_00320
   :relates_to: SWS_PER_00320
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00321
   :id: AY_SWS_PER_00321
   :relates_to: SWS_PER_00321
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00491
   :id: AY_SWS_PER_00491
   :relates_to: SWS_PER_00491
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       already implemented with Feature 17540
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17540
   =========================== =============

   New requirement (GetCurrentKeyValueStorageSize: Size + admin data)


.. analyze:: Analysis of SWS_PER_00492
   :id: AY_SWS_PER_00492
   :relates_to: SWS_PER_00492
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       already implemented with Feature 17540
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17540
   =========================== =============

   New requirement (GetCurrentFileStorageSize: Size + admin data)


.. analyze:: Analysis of SWS_PER_00493
   :id: AY_SWS_PER_00493
   :relates_to: SWS_PER_00493
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       already implemented with Feature 17540
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17540
   =========================== =============

   New requirement (GetCurrentFileSize: Size)


.. analyze:: Analysis of SWS_PER_00506
   :id: AY_SWS_PER_00506
   :relates_to: SWS_PER_00506
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.
   What is meant with "temporary storage"?


.. analyze:: Analysis of SWS_PER_00331
   :id: AY_SWS_PER_00331
   :relates_to: SWS_PER_00331
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         \-
   =========================== =============

   Moved from chapter "KeyValueStorage Class" to "Key-Value Storage specific Features".
   Reformulated for better clarity but meaning is identical.


.. analyze:: Analysis of SWS_PER_00494
   :id: AY_SWS_PER_00494
   :relates_to: SWS_PER_00494
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00495
   :id: AY_SWS_PER_00495
   :relates_to: SWS_PER_00495
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00496
   :id: AY_SWS_PER_00496
   :relates_to: SWS_PER_00496
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00497
   :id: AY_SWS_PER_00497
   :relates_to: SWS_PER_00497
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00498
   :id: AY_SWS_PER_00498
   :relates_to: SWS_PER_00498
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (good case).


.. analyze:: Analysis of SWS_PER_00499
   :id: AY_SWS_PER_00499
   :relates_to: SWS_PER_00499
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00534
   :id: AY_SWS_PER_00534
   :relates_to: SWS_PER_00534
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (good case).


.. analyze:: Analysis of SWS_PER_00501
   :id: AY_SWS_PER_00501
   :relates_to: SWS_PER_00501
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (new case).


.. analyze:: Analysis of SWS_PER_00502
   :id: AY_SWS_PER_00502
   :relates_to: SWS_PER_00502
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00535
   :id: AY_SWS_PER_00535
   :relates_to: SWS_PER_00535
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work (good case).


.. analyze:: Analysis of SWS_PER_00503
   :id: AY_SWS_PER_00503
   :relates_to: SWS_PER_00503
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00504
   :id: AY_SWS_PER_00504
   :relates_to: SWS_PER_00504
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00505
   :id: AY_SWS_PER_00505
   :relates_to: SWS_PER_00505
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24761
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00302
   :id: AY_SWS_PER_00302
   :relates_to: SWS_PER_00302
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00303
   :id: AY_SWS_PER_00303
   :relates_to: SWS_PER_00303
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00304
   :id: AY_SWS_PER_00304
   :relates_to: SWS_PER_00304
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00507
   :id: AY_SWS_PER_00507
   :relates_to: SWS_PER_00507
   :tags: NEW
   
   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00508
   :id: AY_SWS_PER_00508
   :relates_to: SWS_PER_00508
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00509
   :id: AY_SWS_PER_00509
   :relates_to: SWS_PER_00509
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00510
   :id: AY_SWS_PER_00510
   :relates_to: SWS_PER_00510
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00511
   :id: AY_SWS_PER_00511
   :relates_to: SWS_PER_00511
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00512
   :id: AY_SWS_PER_00512
   :relates_to: SWS_PER_00512
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00513
   :id: AY_SWS_PER_00513
   :relates_to: SWS_PER_00513
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00457
   :id: AY_SWS_PER_00457
   :relates_to: SWS_PER_00457
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the functionality shall work.


.. analyze:: Analysis of SWS_PER_00514
   :id: AY_SWS_PER_00514
   :relates_to: SWS_PER_00514
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the functionality shall work.


.. analyze:: Analysis of SWS_PER_00515
   :id: AY_SWS_PER_00515
   :relates_to: SWS_PER_00515
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00516
   :id: AY_SWS_PER_00516
   :relates_to: SWS_PER_00516
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work (error case).


.. analyze:: Analysis of SWS_PER_00517
   :id: AY_SWS_PER_00517
   :relates_to: SWS_PER_00517
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00518
   :id: AY_SWS_PER_00518
   :relates_to: SWS_PER_00518
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Return value unclear
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   !!!Return values are not correct!!! (true, false, 0)
   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00519
   :id: AY_SWS_PER_00519
   :relates_to: SWS_PER_00519
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00520
   :id: AY_SWS_PER_00520
   :relates_to: SWS_PER_00520
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00521
   :id: AY_SWS_PER_00521
   :relates_to: SWS_PER_00521
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00522
   :id: AY_SWS_PER_00522
   :relates_to: SWS_PER_00522
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00523
   :id: AY_SWS_PER_00523
   :relates_to: SWS_PER_00523
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00524
   :id: AY_SWS_PER_00524
   :relates_to: SWS_PER_00524
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00525
   :id: AY_SWS_PER_00525
   :relates_to: SWS_PER_00525
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00526
   :id: AY_SWS_PER_00526
   :relates_to: SWS_PER_00526
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00527
   :id: AY_SWS_PER_00527
   :relates_to: SWS_PER_00527
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00528
   :id: AY_SWS_PER_00528
   :relates_to: SWS_PER_00528
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00529
   :id: AY_SWS_PER_00529
   :relates_to: SWS_PER_00529
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00530
   :id: AY_SWS_PER_00530
   :relates_to: SWS_PER_00530
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00531
   :id: AY_SWS_PER_00531
   :relates_to: SWS_PER_00531
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00532
   :id: AY_SWS_PER_00532
   :relates_to: SWS_PER_00532
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technically feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00533
   :id: AY_SWS_PER_00533
   :relates_to: SWS_PER_00533
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Implementation/Testability unclear
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24766
   =========================== =============

   New requirement with specification how the function shall work.
   
   It is not clear how this req can be implemented wrt. the second sentence.
   This also poses the question how to test the specified operation as it is not
   defined when it is completed.


.. analyze:: Analysis of SWS_PER_00440
   :id: AY_SWS_PER_00440
   :relates_to: SWS_PER_00440
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Formatting changes only.


.. analyze:: Analysis of SWS_PER_00458
   :id: AY_SWS_PER_00458
   :relates_to: SWS_PER_00458
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Technical feasibility given
   Reason for "Safety level"    currently always QM
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         7814
   =========================== =============

   New requirement with specification how the function shall work.


.. analyze:: Analysis of SWS_PER_00356
   :id: AY_SWS_PER_00356
   :relates_to: SWS_PER_00356
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00357
   :id: AY_SWS_PER_00357
   :relates_to: SWS_PER_00357
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   Requirement moved in document.
   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00358
   :id: AY_SWS_PER_00358
   :relates_to: SWS_PER_00358
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   Requirement moved in document.
   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00432
   :id: AY_SWS_PER_00432
   :relates_to: SWS_PER_00432
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Datatype changed, possible change in return values
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   Requirement moved in document.
   Datatype changed.
   Description of multiple keys changed, this might lead to implementation changes.


.. analyze:: Analysis of SWS_PER_00433
   :id: AY_SWS_PER_00433
   :relates_to: SWS_PER_00433
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         4163
   =========================== =============

   Requirement moved in document.
   Datatypes changed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00362
   :id: AY_SWS_PER_00362
   :relates_to: SWS_PER_00362
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00367
   :id: AY_SWS_PER_00367
   :relates_to: SWS_PER_00367
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00369
   :id: AY_SWS_PER_00369
   :relates_to: SWS_PER_00369
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00368
   :id: AY_SWS_PER_00368
   :relates_to: SWS_PER_00368
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00370
   :id: AY_SWS_PER_00370
   :relates_to: SWS_PER_00370
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00398
   :id: AY_SWS_PER_00398
   :relates_to: SWS_PER_00398
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00363
   :id: AY_SWS_PER_00363
   :relates_to: SWS_PER_00363
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00364
   :id: AY_SWS_PER_00364
   :relates_to: SWS_PER_00364
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00402
   :id: AY_SWS_PER_00402
   :relates_to: SWS_PER_00402
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00403
   :id: AY_SWS_PER_00403
   :relates_to: SWS_PER_00403
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00359
   :id: AY_SWS_PER_00359
   :relates_to: SWS_PER_00359
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00371
   :id: AY_SWS_PER_00371
   :relates_to: SWS_PER_00371
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00373
   :id: AY_SWS_PER_00373
   :relates_to: SWS_PER_00373
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00372
   :id: AY_SWS_PER_00372
   :relates_to: SWS_PER_00372
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00374
   :id: AY_SWS_PER_00374
   :relates_to: SWS_PER_00374
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00399
   :id: AY_SWS_PER_00399
   :relates_to: SWS_PER_00399
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00360
   :id: AY_SWS_PER_00360
   :relates_to: SWS_PER_00360
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00361
   :id: AY_SWS_PER_00361
   :relates_to: SWS_PER_00361
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00400
   :id: AY_SWS_PER_00400
   :relates_to: SWS_PER_00400
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00401
   :id: AY_SWS_PER_00401
   :relates_to: SWS_PER_00401
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00311
   :id: AY_SWS_PER_00311
   :relates_to: SWS_PER_00311
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   Requirement moved in document.
   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00352
   :id: AY_SWS_PER_00352
   :relates_to: SWS_PER_00352
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace of PerErrc is already implicitly ara::per)


.. analyze:: Analysis of SWS_PER_00351
   :id: AY_SWS_PER_00351
   :relates_to: SWS_PER_00351
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace of PerErrc is already implicitly ara::per)


.. analyze:: Analysis of SWS_PER_00354
   :id: AY_SWS_PER_00354
   :relates_to: SWS_PER_00354
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.
   Only improved notation of the syntax, no change in meaning.
   (Namespace of PerErrc is already implicitly ara::per)


.. analyze:: Analysis of SWS_PER_00355
   :id: AY_SWS_PER_00355
   :relates_to: SWS_PER_00355
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00312
   :id: AY_SWS_PER_00312
   :relates_to: SWS_PER_00312
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00411
   :id: AY_SWS_PER_00411
   :relates_to: SWS_PER_00411
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00412
   :id: AY_SWS_PER_00412
   :relates_to: SWS_PER_00412
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00313
   :id: AY_SWS_PER_00313
   :relates_to: SWS_PER_00313
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00314
   :id: AY_SWS_PER_00314
   :relates_to: SWS_PER_00314
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00315
   :id: AY_SWS_PER_00315
   :relates_to: SWS_PER_00315
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00350
   :id: AY_SWS_PER_00350
   :relates_to: SWS_PER_00350
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Requirement moved in document.


.. analyze:: Analysis of SWS_PER_00052
   :id: AY_SWS_PER_00052
   :relates_to: SWS_PER_00052
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00333
   :id: AY_SWS_PER_00333
   :relates_to: SWS_PER_00333
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       not changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00334
   :id: AY_SWS_PER_00334
   :relates_to: SWS_PER_00334
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00405
   :id: AY_SWS_PER_00405
   :relates_to: SWS_PER_00405
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test.
   Modified signature needs to be implemented.


.. analyze:: Analysis of SWS_PER_00339
   :id: AY_SWS_PER_00339
   :relates_to: SWS_PER_00339
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00459
   :id: AY_SWS_PER_00459
   :relates_to: SWS_PER_00459
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Requirement is plausible and can be implemented
   Reason for "Safety level"    No Safety requirements for this function
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         8154
   =========================== =============


.. analyze:: Analysis of SWS_PER_00322
   :id: AY_SWS_PER_00322
   :relates_to: SWS_PER_00322
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         8154
   =========================== =============

   Requirement now is the inverse of the old req!


.. analyze:: Analysis of SWS_PER_00324
   :id: AY_SWS_PER_00324
   :relates_to: SWS_PER_00324
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00323
   :id: AY_SWS_PER_00323
   :relates_to: SWS_PER_00323
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted but already updated
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Requirement now is the inverse of the old req!
   Already updated, so state remains "implemented"


.. analyze:: Analysis of SWS_PER_00325
   :id: AY_SWS_PER_00325
   :relates_to: SWS_PER_00325
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00050
   :id: AY_SWS_PER_00050
   :relates_to: SWS_PER_00050
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00042
   :id: AY_SWS_PER_00042
   :relates_to: SWS_PER_00042
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00043
   :id: AY_SWS_PER_00043
   :relates_to: SWS_PER_00043
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00332
   :id: AY_SWS_PER_00332
   :relates_to: SWS_PER_00332
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00046
   :id: AY_SWS_PER_00046
   :relates_to: SWS_PER_00046
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00047
   :id: AY_SWS_PER_00047
   :relates_to: SWS_PER_00047
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00427
   :id: AY_SWS_PER_00427
   :relates_to: SWS_PER_00427
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       not changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00426
   :id: AY_SWS_PER_00426
   :relates_to: SWS_PER_00426
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       not changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24479
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00048
   :id: AY_SWS_PER_00048
   :relates_to: SWS_PER_00048
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00049
   :id: AY_SWS_PER_00049
   :relates_to: SWS_PER_00049
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00365
   :id: AY_SWS_PER_00365
   :relates_to: SWS_PER_00365
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00116
   :id: AY_SWS_PER_00116
   :relates_to: SWS_PER_00116
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00335
   :id: AY_SWS_PER_00335
   :relates_to: SWS_PER_00335
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00336
   :id: AY_SWS_PER_00336
   :relates_to: SWS_PER_00336
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00406
   :id: AY_SWS_PER_00406
   :relates_to: SWS_PER_00406
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00147
   :id: AY_SWS_PER_00147
   :relates_to: SWS_PER_00147
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Prototype changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Datatypes need to be adapted


.. analyze:: Analysis of SWS_PER_00144
   :id: AY_SWS_PER_00144
   :relates_to: SWS_PER_00144
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00434
   :id: AY_SWS_PER_00434
   :relates_to: SWS_PER_00434
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00435
   :id: AY_SWS_PER_00435
   :relates_to: SWS_PER_00435
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00436
   :id: AY_SWS_PER_00436
   :relates_to: SWS_PER_00436
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00437
   :id: AY_SWS_PER_00437
   :relates_to: SWS_PER_00437
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00441
   :id: AY_SWS_PER_00441
   :relates_to: SWS_PER_00441
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00442
   :id: AY_SWS_PER_00442
   :relates_to: SWS_PER_00442
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00443
   :id: AY_SWS_PER_00443
   :relates_to: SWS_PER_00443
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.


.. analyze:: Analysis of SWS_PER_00444
   :id: AY_SWS_PER_00444
   :relates_to: SWS_PER_00444
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00445
   :id: AY_SWS_PER_00445
   :relates_to: SWS_PER_00445
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00340
   :id: AY_SWS_PER_00340
   :relates_to: SWS_PER_00340
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00460
   :id: AY_SWS_PER_00460
   :relates_to: SWS_PER_00460
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Requirement is plausible and can be implemented
   Reason for "Safety level"    No Safety requirements for this function
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         8154
   =========================== =============


.. analyze:: Analysis of SWS_PER_00326
   :id: AY_SWS_PER_00326
   :relates_to: SWS_PER_00326
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted but already updated
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Requirement now is the inverse of the old req!
   Already updated, so state remains "implemented"


.. analyze:: Analysis of SWS_PER_00328
   :id: AY_SWS_PER_00328
   :relates_to: SWS_PER_00328
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00327
   :id: AY_SWS_PER_00327
   :relates_to: SWS_PER_00327
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted but already updated
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Requirement now is the inverse of the old req!
   Already updated, so state remains "implemented"


.. analyze:: Analysis of SWS_PER_00329
   :id: AY_SWS_PER_00329
   :relates_to: SWS_PER_00329
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00330
   :id: AY_SWS_PER_00330
   :relates_to: SWS_PER_00330
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00110
   :id: AY_SWS_PER_00110
   :relates_to: SWS_PER_00110
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00111
   :id: AY_SWS_PER_00111
   :relates_to: SWS_PER_00111
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00112
   :id: AY_SWS_PER_00112
   :relates_to: SWS_PER_00112
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00337
   :id: AY_SWS_PER_00337
   :relates_to: SWS_PER_00337
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00338
   :id: AY_SWS_PER_00338
   :relates_to: SWS_PER_00338
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00407
   :id: AY_SWS_PER_00407
   :relates_to: SWS_PER_00407
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00438
   :id: AY_SWS_PER_00438
   :relates_to: SWS_PER_00438
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00375
   :id: AY_SWS_PER_00375
   :relates_to: SWS_PER_00375
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00113
   :id: AY_SWS_PER_00113
   :relates_to: SWS_PER_00113
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00429
   :id: AY_SWS_PER_00429
   :relates_to: SWS_PER_00429
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00376
   :id: AY_SWS_PER_00376
   :relates_to: SWS_PER_00376
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00114
   :id: AY_SWS_PER_00114
   :relates_to: SWS_PER_00114
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00430
   :id: AY_SWS_PER_00430
   :relates_to: SWS_PER_00430
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00377
   :id: AY_SWS_PER_00377
   :relates_to: SWS_PER_00377
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00115
   :id: AY_SWS_PER_00115
   :relates_to: SWS_PER_00115
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00431
   :id: AY_SWS_PER_00431
   :relates_to: SWS_PER_00431
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         7646
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00146
   :id: AY_SWS_PER_00146
   :relates_to: SWS_PER_00146
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Prototype changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Datatypes need to be adapted


.. analyze:: Analysis of SWS_PER_00342
   :id: AY_SWS_PER_00342
   :relates_to: SWS_PER_00342
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00461
   :id: AY_SWS_PER_00461
   :relates_to: SWS_PER_00461
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Requirement is plausible and can be implemented
   Reason for "Safety level"    No Safety requirements for this function
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         8154
   =========================== =============


.. analyze:: Analysis of SWS_PER_00413
   :id: AY_SWS_PER_00413
   :relates_to: SWS_PER_00413
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted but already updated
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Requirement now is the inverse of the old req!
   Already implemented, so state goes to "implemented"


.. analyze:: Analysis of SWS_PER_00415
   :id: AY_SWS_PER_00415
   :relates_to: SWS_PER_00415
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_00414
   :id: AY_SWS_PER_00414
   :relates_to: SWS_PER_00414
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Operator now deleted but already updated
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Requirement now is the inverse of the old req!
   Already implemented, so state goes to "implemented"


.. analyze:: Analysis of SWS_PER_00416
   :id: AY_SWS_PER_00416
   :relates_to: SWS_PER_00416
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace of PerErrc is already implicitly ara::per)


.. analyze:: Analysis of SWS_PER_00417
   :id: AY_SWS_PER_00417
   :relates_to: SWS_PER_00417
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00167
   :id: AY_SWS_PER_00167
   :relates_to: SWS_PER_00167
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00418
   :id: AY_SWS_PER_00418
   :relates_to: SWS_PER_00418
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00168
   :id: AY_SWS_PER_00168
   :relates_to: SWS_PER_00168
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00419
   :id: AY_SWS_PER_00419
   :relates_to: SWS_PER_00419
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00420
   :id: AY_SWS_PER_00420
   :relates_to: SWS_PER_00420
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00165
   :id: AY_SWS_PER_00165
   :relates_to: SWS_PER_00165
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00421
   :id: AY_SWS_PER_00421
   :relates_to: SWS_PER_00421
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00422
   :id: AY_SWS_PER_00422
   :relates_to: SWS_PER_00422
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00119
   :id: AY_SWS_PER_00119
   :relates_to: SWS_PER_00119
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00424
   :id: AY_SWS_PER_00424
   :relates_to: SWS_PER_00424
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         18631
   =========================== =============

   Datatypes changed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00162
   :id: AY_SWS_PER_00162
   :relates_to: SWS_PER_00162
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       Prototype changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17011
   =========================== =============

   Datatypes need to be adapted


.. analyze:: Analysis of SWS_PER_00163
   :id: AY_SWS_PER_00163
   :relates_to: SWS_PER_00163
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00164
   :id: AY_SWS_PER_00164
   :relates_to: SWS_PER_00164
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       not changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17535
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00107
   :id: AY_SWS_PER_00107
   :relates_to: SWS_PER_00107
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00343
   :id: AY_SWS_PER_00343
   :relates_to: SWS_PER_00343
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============


.. analyze:: Analysis of SWS_PER_00462
   :id: AY_SWS_PER_00462
   :relates_to: SWS_PER_00462
   :tags: NEW

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  new
   Reason for new "state"       Requirement is plausible and can be implemented
   Reason for "Safety level"    No Safety requirements for this function
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         8154
   =========================== =============

   #Further comments#


.. analyze:: Analysis of SWS_PER_00122
   :id: AY_SWS_PER_00122
   :relates_to: SWS_PER_00122
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00428
   :id: AY_SWS_PER_00428
   :relates_to: SWS_PER_00428
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       not changed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         24757
   =========================== =============

   PerErrc::kNotInitialized removed but requirement was not yet implemented.


.. analyze:: Analysis of SWS_PER_00166
   :id: AY_SWS_PER_00166
   :relates_to: SWS_PER_00166
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00423
   :id: AY_SWS_PER_00423
   :relates_to: SWS_PER_00423
   :tags: MODIFIED

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  modified
   Reason for new "state"       PerErrc::kNotInitialized was removed
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  No TARA until now
   Implementing Feature         17523
   =========================== =============

   PerErrc::kNotInitialized needs to be removed from implementation and test


.. analyze:: Analysis of SWS_PER_00125
   :id: AY_SWS_PER_00125
   :relates_to: SWS_PER_00125
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Feature         \-
   =========================== =============

   Only improved notation of the syntax, no change in meaning.
   (Namespace was already defined via 'Scope')


.. analyze:: Analysis of SWS_PER_NA
   :id: AY_SWS_PER_NA
   :relates_to: SWS_PER_NA
   :tags: NOCHANGE

   =========================== =============
   Field                        Value
   =========================== =============
   Change type                  nochange
   Reason for new "state"       \-
   Reason for "Safety level"    \-
   Reason for "Sec. relevance"  \-
   Implementing Features        \-
   =========================== =============
