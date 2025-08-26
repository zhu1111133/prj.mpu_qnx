##############################
Supervision
##############################

*********************
Alive Timing Diagrams
*********************

   .. _alive-timing-evaluation-normal-ref-cycle:

   Normal reference cycle:

   .. uml:: alive-timing-evaluation-normal-ref-cycle.puml

   .. _alive-timing-evaluation-small-ref-cycle:

   Small reference cycle:

   .. uml:: alive-timing-evaluation-small-ref-cycle.puml

   .. _alive-timing-evaluation-large-ref-cycle:

   Large reference cycle:

   .. uml:: alive-timing-evaluation-large-ref-cycle.puml

************************
Deadline Timing Diagrams
************************

   .. _deadline-timing-evaluation-process-running:

   Running process:

   .. uml:: deadline-timing-evaluation-process-running.puml

   .. _deadline-timing-evaluation-process-restart-error:

   Restarted process with error:

   .. uml:: deadline-timing-evaluation-process-restart-error.puml

   .. _deadline-timing-evaluation-process-restart-ok:

   Restarted process with ok:

   .. uml:: deadline-timing-evaluation-process-restart-ok.puml

   .. _deadline-timing-evaluation-multi-process:

   Checkpoints in multiple processes:

   .. uml:: deadline-timing-evaluation-multi-process.puml

***********************
Logical Timing Diagrams
***********************

   .. _logical-timing-evaluation-process-running:

   Running process:

   .. uml:: logical-timing-evaluation-process-running.puml

   .. _logical-timing-evaluation-process-restart:

   Restarted process:

   .. uml:: logical-timing-evaluation-process-restart.puml

   .. _logical-timing-evaluation-multi-process:

   Checkpoints in multiple processes:

   .. uml:: logical-timing-evaluation-multi-process.puml

*********************
Global Timing Diagram
*********************

   .. _global-timing-evaluation-no-fun-grp-change:

   Single function group state:

   .. uml:: global-timing-evaluation-no-fun-grp-change.puml

   .. _global-timing-evaluation-fun-grp-change:

   Changed function group state:

   .. uml:: global-timing-evaluation-fun-grp-change.puml

*************
Logical Graph
*************

   .. _logical-graph-example:

   .. uml:: logical-graph-example.puml


***************************
ISupervision
***************************
ISupervision inheritance diagram:

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1ISupervision__inherit__graph.png

ISupervision collaboration diagram:

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1ISupervision__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::ISupervision
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

***********************************
ICheckpointSupervision  
***********************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1ICheckpointSupervision__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::ICheckpointSupervision
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


***************************
Alive   
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1Alive__coll__graph.png

Implemented requirements:

.. needlist::
   :types: sw_req
   :tags: UT_SUPERVISION-ALIVE

.. doxygenclass:: bosch::vrte::saf::supervision::Alive
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


***************************
Deadline
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1Deadline__coll__graph.png

Implemented requirements:

.. needlist::
   :types: sw_req
   :tags: UT_SUPERVISION-DEADLINE

.. doxygenclass:: bosch::vrte::saf::supervision::Deadline
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


***************************
Logical
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1Logical__coll__graph.png

Implemented requirements:

.. needlist::
   :types: sw_req
   :tags: UT_SUPERVISION-LOGICAL

.. doxygenclass:: bosch::vrte::saf::supervision::Logical
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management


***************************
Local
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1Local__coll__graph.png

Implemented requirements:

.. needlist::
   :types: sw_req
   :tags: UT_SUPERVISION-LOCAL

.. doxygenclass:: bosch::vrte::saf::supervision::Local
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

***************************
Global
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1Global__coll__graph.png

Implemented requirements:

.. needlist::
   :types: sw_req
   :tags: UT_SUPERVISION-GLOBAL

.. doxygenclass:: bosch::vrte::saf::supervision::Global
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

***************************
ProcessStateTracker
***************************

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1ProcessStateTracker__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::ProcessStateTracker
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

***************************
Type Classes/Structs
***************************

AliveSupervisionCfg 
=================================

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1AliveSupervisionCfg__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::AliveSupervisionCfg 
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

DeadlineSupervisionCfg
=================================

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1DeadlineSupervisionCfg__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::DeadlineSupervisionCfg
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

LogicalSupervisionCfg
=================================

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1LogicalSupervisionCfg__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::LogicalSupervisionCfg
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

LocalSupervisionCfg
=================================

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1LocalSupervisionCfg__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::LocalSupervisionCfg
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management

GlobalSupervisionCfg
=================================

.. image:: ../../../../../../_doc/doxygen/html/classbosch_1_1vrte_1_1saf_1_1supervision_1_1GlobalSupervisionCfg__coll__graph.png

.. doxygenclass:: bosch::vrte::saf::supervision::GlobalSupervisionCfg
   :members:
   :protected-members:
   :private-members:
   :project: Platform_Health_Management
