..
   #=============================================================================
   # C O P Y R I G H T
   #-----------------------------------------------------------------------------
   # copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
   #
   # The reproduction, distribution and utilization of this file as
   # well as the communication of its contents to others without express
   # authorization is prohibited. Offenders will be held liable for the
   # payment of damages. All rights reserved in the event of the grant
   # of a patent, utility model or design.
   #=============================================================================

.. sectnum::

################################
PHM Library - Daemon interaction
################################

.. _seq-report-checkpoints:

**************************
Report Checkpoints
**************************

ToDo: Convert sequence diagram to PHM standard

.. uml:: seq-app-report-checkpoint-to-supervision.puml

References:
   - :ref:`cyclic() execution of PhmDaemon<seq-daemon-cyclic-triggers>`.
   - :ref:`Read all Supervised Entity Daemon Interfaces<seq-daemon-cyclic-triggers>`
   - :ref:`Read Supervised Entity Interface<seq-read-supervised-entity-interface>`
   - :ref:`Inform ICheckpointSupervision<seq-icheckpointsupervision-inform>`

#############################################################################
PHM Recovery Notification Library (State Management) - PHM Daemon interaction
#############################################################################

.. _seq-phm-stm-recovery-notification:

*********************
Recovery notification
*********************

The following diagram shows how the State Management (SM) is offering the RecoveryHandler service.

.. uml:: seq-phm-stm-recovery-notification-stm-offer.puml

The following diagram shows how the PHM is requesting the service RecoveryHandler from SM.

.. uml:: seq-phm-stm-recovery-notification.puml

The following diagram shows how the SM is handling an incoming RecoveryHandler service request.

.. uml:: seq-phm-stm-recovery-notification-stm-handle.puml

##########################
PHM Daemon
##########################

.. _seq-daemon-init:

**************
Initialization
**************

The following diagram depicts the coarse-grained view of the PHM daemon initialization
with first-level dependencies illustrated only.

.. uml:: seq-phm-daemon-init-coarse-grained.puml

References:
   - :ref:`Construct Workers<seq-construct-workers>`
   - :ref:`Phm Daemon detailed initialization<seq-daemon-parse-arguments>`
   - :ref:`Cyclic() execution of PhmDaemon<seq-daemon-cyclic-triggers>`

The following diagram depicts the fine-grained view of the PHM daemon initialization
of the PhmDaemon class with first-level dependencies illustrated only.

.. _seq-daemon-parse-arguments:

***************************
Fine-grained Initialization 
***************************

.. uml:: seq-phm-daemon-init-fine-grained.puml

.. _seq-construct-workers:

**************************
Construct workers
**************************

The following diagrams show how the workers are constructed by the factory.

.. uml:: seq-phm-daemon-flatcfg-construct-workers.puml

References:
   - :ref:`Initialize Process State Reader<initialize-process-state-reader>`
   - :ref:`Initialize FlatCfg Factory<factory-init-flatcfg>`
   - :ref:`Construct ProcessStates<seq-construct-workers-process-state>`
   - :ref:`Construct SharedMemory<seq-construct-workers-shared-memory>`
   - :ref:`Construct SupervisedEntityIfDaemon<seq-construct-workers-supervised-entity-if>`
   - :ref:`Construct Supervision Checkpoints<seq-construct-workers-checkpoints>`
   - :ref:`Construct Alive Supervisions<seq-construct-workers-alive>`
   - :ref:`Construct Logical Supervisions<seq-construct-workers-logical>`
   - :ref:`Construct Deadline Supervisions<seq-construct-workers-deadline>`
   - :ref:`Construct Local Supervisions<seq-construct-workers-local>`
   - :ref:`Construct Global Supervisions<seq-construct-workers-global>`
   - :ref:`Construct Recovery Notification<seq-construct-workers-recovery-notification>`
   - :ref:`Distribute Process State Information - Inform Supervisions<distribute-process-state-information>`

.. _seq-construct-workers-process-state:

Construct ProcessStates
=======================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-process-state.puml

.. _seq-construct-workers-shared-memory:

Construct Shared Memory
=======================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-shared-memory.puml

.. _seq-construct-workers-supervised-entity-if:

Construct Supervised Entity Interface
=====================================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-supervised-entity-if.puml

.. _seq-construct-workers-checkpoints:

Construct Supervision Checkpoint
================================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-checkpoints.puml

.. _seq-construct-workers-alive:

Construct Alive Supervisions
============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-alive.puml

.. _seq-construct-workers-logical:

Construct Logical Supervisions
==============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-logical.puml

.. _seq-construct-workers-deadline:

Construct Deadline Supervisions
===============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-deadline.puml

.. _seq-construct-workers-local:

Construct Local Supervisions
===============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-local.puml

.. _seq-construct-workers-global:

Construct Global Supervisions
===============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-global.puml

.. _seq-construct-workers-recovery-notification:

Construct Recovery Notification
===============================

.. uml:: seq-phm-daemon-flatcfg-construct-workers-recovery-notification.puml


.. _seq-daemon-cyclic-triggers:

****************
Cyclic execution
****************

.. uml:: seq-phm-daemon-cyclic-triggers.puml

References:
   - :ref:`Distribute Process State Information<distribute-process-state-information>`.
   - :ref:`Read Supervised Entity Interface<seq-read-supervised-entity-interface>`
   - :ref:`Inform ICheckpointSupervision<seq-icheckpointsupervision-inform>`
   - :ref:`Evaluate Checkpoint based Supervision<seq-icheckpointsupervision-evaluate>`
   - :ref:`Evaluate Local Supervision<seq-local-evaluate>`
   - :ref:`Evaluate Global Supervision<seq-global-evaluate>`
