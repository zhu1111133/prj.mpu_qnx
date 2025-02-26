..
   # =================================================================================
   #  C O P Y R I G H T
   # ---------------------------------------------------------------------------------
   #  copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   #
   #  The reproduction, distribution and utilization of this file as
   #  well as the communication of its contents to others without express
   #  authorization is prohibited. Offenders will be held liable for the
   #  payment of damages. All rights reserved in the event of the grant
   #  of a patent, utility model or design.
   # =================================================================================

.. sectnum::

#############################################################################
PHM Recovery Notification Library (State Management) - PHM Daemon interaction
#############################################################################

.. _seq-phm-stm-recovery-notification:

*********************
Recovery notification
*********************

The following diagram shows how the State Management (SM) is offering the RecoveryHandler service.

.. uml:: seq-phm-stm-recovery-notification-stm-offer.puml

The following diagram shows how the SM is handling an incoming RecoveryHandler service request.

.. uml:: seq-phm-stm-recovery-notification-stm-handle.puml

