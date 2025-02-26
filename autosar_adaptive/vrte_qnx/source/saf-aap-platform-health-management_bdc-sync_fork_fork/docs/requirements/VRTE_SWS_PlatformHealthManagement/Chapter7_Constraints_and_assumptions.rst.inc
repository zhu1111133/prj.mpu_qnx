***************************
Constraints and assumptions
***************************

Generic
=======

.. need:: Single PHM daemon config per machine
   :id: CONSTR_SAF_SINGLE_PHM_DAEMON_CONFIG_PER_MACHINE_00022
   :status: verified

   There shall be at most one `PhmConfig` element per `Machine`.

   .. verify:: Invalid number of `PhmConfigs` per `Machine`
      :id: VC_CONSTR_SAF_SINGLE_PHM_DAEMON_CONFIG_PER_MACHINE_00022

      #. Configure more than one `PhmConfig` for the same `Machine`
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure only a single `PhmConfig` for the same `Machine`
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Platform Health Management - Maximum configurable time accuracy
   :id: CONSTR_PHM_MAX_TIME_ACCURACY
   :status: accepted

   The Platform Health Management configuration shall round time values to 1 nanosecond accuracy.

   .. verify:: Maximum configurable time accuracy
      :id: VC_CONSTR_PHM_MAX_TIME_ACCURACY

      #. Configure a time value with a nanosecond accuracy
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a time value with a sub-nanosecond accuracy
      #. Verify that a precision loss warning is displayed when generating the flatcfg.bin file
      #. Verify that the value is rounded to the nearest nanosecond value and stored in the generated flatcfg.bin file

.. need:: Platform Health Management - Expected time accuracy
   :id: CONSTR_PHM_EXPECTED_TIME_ACCURACY
   :status: accepted

   The user shall be warned when configuring Platform Health Management time values with a sub-millisecond accuracy.

   .. verify:: Expected time accuracy
      :id: VC_CONSTR_PHM_EXPECTED_TIME_ACCURACY

      #. Configure a time value with a sub-millisecond accuracy
      #. Verify that a warning is displayed when generating the flatcfg.bin file

.. need:: Platform Health Management - Daemon periodicity range
   :id: CONSTR_PHM_DAEMON_CYCLE_TIME_RANGE
   :status: verified

   The Platform Health Management daemon periodicity shall be limited to a range from 10ms to 1min (60.000ms).

   .. verify:: Platform Health Management - Daemon periodicity range - Violation
      :id: VC_CONSTR_PHM_DAEMON_CYCLE_TIME_RANGE_VIOLATION

      #. Configure a Platform Health Management daemon periodicity value of 9ms (PhmConfig_valuesTooLow)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a Platform Health Management daemon periodicity value of 60.001ms (PhmConfig_valuesTooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Platform Health Management - Daemon periodicity range - Tolerated
      :id: VC_CONSTR_PHM_DAEMON_CYCLE_TIME_RANGE_TOLERATED

      #. Configure a Platform Health Management daemon periodicity value of 10ms (PhmConfig0)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Supervision timings should be aligned to PHM daemon cycle
   :id: CONSTR_SAF_SUPERVISION_TIMINGS_ALIGNED_TO_PHM_DAEMON_CYCLE_00027
   :status: verified

   A warning shall be displayed for supervision timings (min/max deadline, alive reference cycle, expiration tolerance and recovery notification timeout), which are not aligned to PHM daemon cycle

   .. verify:: Supervision timings should be aligned to PHM daemon cycle
      :id: VC_CONSTR_SAF_SUPERVISION_TIMINGS_ALIGNED_TO_PHM_DAEMON_CYCLE_00027

      #. Configure a phm config containing a deadline supervision with min and max deadline be at least 50% shorter than PHM daemon cycle
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Enlarge min and max deadline to be under 50% shorter than PHM daemon cycle
      #. Verify that no warning is displayed when generating the flatcfg.bin file
      #. Configure a phm config containing an alive supervision with alive reference cycle be at least 50% shorter than PHM daemon cycle
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Enlarge alive reference cycle to be under 50% shorter than PHM daemon cycle
      #. Verify that no warning is displayed when generating the flatcfg.bin file
      #. Configure a phm config containing a supervision mode with an expired supervision tolerance be at least 50% shorter than PHM daemon cycle
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Enlarge expired supervision tolerance to be under 50% shorter than PHM daemon cycle
      #. Verify that no warning is displayed when generating the flatcfg.bin file
      #. Configure a phm config containing a recovery notification with a recovery notification timeout be at least 50% shorter than PHM daemon cycle
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Enlarge recovery notification timeout to be under 50% shorter than PHM daemon cycle
      #. Verify that no warning is displayed when generating the flatcfg.bin file

.. need:: Single software cluster per PhmContribution
   :id: CONSTR_SAF_SINGLE_PHM_SWCLUSTER_PER_PHMCONTRIBUTION_00031
   :status: verified

   Process references of a specific PhmContribution shall refer to single software cluster only.

   .. verify:: Verify number of `SwCluster` per `PhmContribution`
      :id: VC_CONSTR_SAF_SINGLE_PHM_SWCLUSTER_PER_PHMCONTRIBUTION_00031

      #. Configure more than one `SwCluster` for the same `PhmContribution`
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure only a single `SwCluster` for the same `PhmContribution`
      #. Verify that this configuration is successfully generated as flatcfg.bin file

Elementary Supervision
======================

.. need:: Exm Supervision - ModeDeclaration
   :id: CONSTR_SAF_EXM_SUPERVISION_ModeDeclaration
   :status: verified

    At the time of deployment a process with function cluster affiliation "EXECUTION_MANAGEMENT" shall affiliate to ModeDeclaration group with short name "MachineFG" containing a ModeDeclaration with short name "Startup".

   .. verify:: Exm Supervision - ModeDeclaration
      :id: VC_CONSTR_SAF_EXM_SUPERVISION_ModeDeclaration

      #. Configure a exm process and is not affiliate to ModeDeclaration group "MachineFG"
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a exm process which is affiliate to ModeDeclaration group "MachineFG" with the ModeDeclaration as "Startup" for "MachineFG"
      #. Verify that no error is displayed when generating the flatcfg.bin file

Alive Supervision
=================

.. need:: Alive Supervision - Allowed alive reference cycle range
   :id: CONSTR_SAF_ALIVE_SUPERVISION_REF_CYCLE_RANGE
   :status: verified

   The AliveSupervision.aliveReferenceCycle shall be limited to a range from 1ns to 10min (600.000.000.000ns).

   .. verify:: Alive Supervision - Allowed alive reference cycle range - Violation
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_REF_CYCLE_RANGE_VIOLATION

      #. Configure an AliveSupervision.aliveReferenceCycle value of 0ns (AliveSupervision_RefCycleTooLow)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.aliveReferenceCycle value of 600.000.000.001ns (AliveSupervision_RefCycleTooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Alive Supervision - Allowed alive reference cycle range - Tolerated
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_REF_CYCLE_RANGE_TOLERATED

      #. Configure an AliveSupervision.aliveReferenceCycle value of 1ns (AliveSupervision_se1a_port0_CP_4_minCycle)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.aliveReferenceCycle value of 600.000.000.000ns (AliveSupervision_se1a_port0_CP_3_maxCycleMinMargin)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Alive Supervision - Allowed minimum alive indication range
   :id: CONSTR_SAF_ALIVE_SUPERVISION_MIN_INDICATION_RANGE
   :status: verified

   The subtraction of AliveSupervision.minMargin from AliveSupervision.expectedAliveIndications shall be limited to a range from 0 to UINT32_MAX-1.

   .. verify:: Alive Supervision - Allowed minimum alive indication range - Violation
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_MIN_INDICATION_RANGE_VIOLATION

      #. Configure an AliveSupervision.expectedAliveIndications of 10 and AliveSupervision.minMargin value of UINT32_MAX (AliveSupervision_MinMaxMargin_TooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.expectedAliveIndications of UINT32_MAX and AliveSupervision.minMargin value of UINT32_MAX
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Alive Supervision - Allowed minimum alive indication range - Tolerated
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_MIN_INDICATION_RANGE_TOLERATED

      #. Configure an AliveSupervision.expectedAliveIndications of 10 and AliveSupervision.minMargin value of 0 (AliveSupervision_se1a_port0_CP_1_min_disabled)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.expectedAliveIndications of 10 and AliveSupervision.minMargin value of 9 (AliveSupervision_se1a_port0_CP_0_maxDisabledminIndicationMin)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.expectedAliveIndications of UINT32_MAX and AliveSupervision.minMargin value of 1 (AliveSupervision_se1a_port0_CP_3_maxCycleMinIndicationMax)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. note:: 
   Setting AliveSupervision.minMargin to 0 disables the minimum check (refer to :need:`TPS_MANI_03575`) and sets the minimum alive indication value to 0.

.. need:: Alive Supervision - Allowed maximum alive indication range
   :id: CONSTR_SAF_ALIVE_SUPERVISION_MAX_INDICATION_RANGE
   :status: verified

   The addition of AliveSupervision.maxMargin and AliveSupervision.expectedAliveIndications shall be limited to a range from 1 to UINT32_MAX.

   .. verify:: Alive Supervision - Allowed maximum alive indication range - Violation
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_MAX_INDICATION_RANGE_VIOLATION

      #. Configure an AliveSupervision.expectedAliveIndications of 10 and AliveSupervision.maxMargin value of UINT32_MAX-1 (AliveSupervision_MinMaxMargin_TooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Alive Supervision - Allowed maximum alive indication range - Tolerated
      :id: VC_CONSTR_SAF_ALIVE_SUPERVISION_MAX_INDICATION_RANGE_TOLERATED

      #. Configure an AliveSupervision.expectedAliveIndications of 1 and AliveSupervision.maxMargin value of 0 (AliveSupervision_se1a_port0_CP_5_maxIndicationMin)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure an AliveSupervision.expectedAliveIndications of 1 and AliveSupervision.maxMargin value of UINT32_MAX-1 (AliveSupervision_se1a_port0_CP_4_maxIndicationMax)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. note::
   Setting AliveSupervision.maxMargin to UINT32_MAX disables the maximum check refer to :need:`TPS_MANI_03576`.

.. note::
   The configuration value AliveSupervision.failedReferenceCyclesTolerance can use the full range from 0 to UINT32_MAX.

Deadline Supervision
====================

.. need:: Deadline Supervision - Maximum Deadline
   :id: CONSTR_SAF_DEADLINE_SUPERVISION_MAX_DEADLINE
   :status: verified

   The DeadlineSupervision.maxDeadline shall be limited to a range from 1ns to 10min (600.000.000.000ns), with the exception
   of the ``infinity`` value, which is used for disable the maximum deadline check.

   .. verify:: Deadline Supervision - Maximum Deadline - Violation
      :id: VC_CONSTR_SAF_DEADLINE_SUPERVISION_MAX_DEADLINE_VIOLATION

      #. Configure a DeadlineSupervision.maxDeadline value of 0ns (DeadlineSupervision_MinMaxTooLow)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.maxDeadline value of 600.000.000.001ns (DeadlineSupervision_MinMaxTooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Deadline Supervision - Maximum Deadline - Tolerated
      :id: VC_CONSTR_SAF_DEADLINE_SUPERVISION_MAX_DEADLINE_TOLERATED

      #. Configure a DeadlineSupervision.maxDeadline value of 1ns (DeadlineSupervision_se0a_port1_CP_1_2_maxDeadlineMin_minDisabled)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.maxDeadline value of 600.000.000.000ns (DeadlineSupervision_se0a_port1_CP_1_2_maxDeadline)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.maxDeadline value of Infinity (DeadlineSupervision_se0b_port0_CP_0_1_maxDisabled)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. note::
   Setting DeadlineSupervision.maxDeadline to Infinity disables the maximum check refer to :need:`TPS_MANI_03574`.

.. need:: Deadline Supervision - Minimum Deadline
   :id: CONSTR_SAF_DEADLINE_SUPERVISION_MIN_DEADLINE
   :status: verified

   The DeadlineSupervision.minDeadline shall be limited to a range from 0ns to 10min (600.000.000.000ns).

   .. verify:: Deadline Supervision - Minimum Deadline - Violation
      :id: VC_CONSTR_SAF_DEADLINE_SUPERVISION_MIN_DEADLINE_VIOLATION

      #. Configure a DeadlineSupervision.minDeadline value of -1ns (DeadlineSupervision_MinMaxTooLow)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.minDeadline value of 600.000.000.001ns (DeadlineSupervision_MinMaxTooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Deadline Supervision - Minimum Deadline - Tolerated
      :id: VC_CONSTR_SAF_DEADLINE_SUPERVISION_MIN_DEADLINE_TOLERATED

      #. Configure a DeadlineSupervision.minDeadline value of 0ns (DeadlineSupervision_se0a_port1_CP_1_2_maxDeadlineMin_minDisabled)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.minDeadline value of 1ns (DeadlineSupervision_se0a_port1_CP_1_2_minDeadlineMin)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a DeadlineSupervision.minDeadline value of 600.000.000.000ns (DeadlineSupervision_se0b_port0_CP_0_1_maxDisabled)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. note::
   Setting DeadlineSupervision.minDeadline to 0 disables the maximum check refer to :need:`TPS_MANI_03573`.

Logical Supervision
===================

.. need:: Reference of LogicalSupervision.initialCheckpoint and LogicalSupervision.finalCheckpoint
   :id: CONSTR_SAF_LOGICAL_SUPERVISION_CHECKPOINT_ID_00020
   :status: accepted

   At the time of deployment of a LogicalSupervision, reference to the LogicalSupervision.initialCheckpoint and 
   LogicalSupervision.finalCheckpoint shall use a different checkpointId.

   .. verify:: Logical supervision different initial and final checkpoints
      :id: VC_CONSTR_SAF_LOGICAL_SUPERVISION_CHECKPOINT_ID_00020

      #. Try to configure logical supervision with both initial and final checkpoints references same checkpoint.
      #. Verify that, this configuration can't be successfully generated as flatcfg.bin file

Global Supervision
==================

.. need:: Global Supervision - Expired Supervision Tolerance
   :id: CONSTR_SAF_GLOBAL_SUPERVISION_EXPIRED_SUPERVISION_TOLERANCE
   :status: verified

   The GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance shall be limited to a range from 0ns to 10min (600.000.000.000ns).

   .. verify:: Global Supervision - Expired Supervision Tolerance - Violation
      :id: VC_CONSTR_SAF_GLOBAL_SUPERVISION_EXPIRED_SUPERVISION_TOLERANCE_VIOLATION

      #. Configure a GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance value of -1ns (GlobalSupervision_Errors.SupervisionMode_Errors_State_AB)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance value of 600.000.000.001ns (GlobalSupervision_Errors.SupervisionMode_Errors_State_C)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: Global Supervision - Expired Supervision Tolerance - Tolerated
      :id: VC_CONSTR_SAF_GLOBAL_SUPERVISION_EXPIRED_SUPERVISION_TOLERANCE_TOLERATED

      #. Configure a GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance value of 0ns (GlobalSupervision_0.SupervisionMode_FG0_State2)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance value of 1ns (GlobalSupervision_2.SupervisionMode_FG0_State2)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a GlobalSupervision.SupervisionMode.ExpiredSupervisionTolerance value of 600.000.000.000ns (GlobalSupervision_3.SupervisionMode_FG0_State2)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Global Supervisions which are not affiliated to Watchdog should have a recovery action configured
   :id: CONSTR_SAF_RECOVERY_ACTION_CONFIGURED_ON_SUPERVISION_WHICH_IS_NOT_AFFILIATED_TO_WATCHDOG_00026
   :status: verified

   A warning shall be displayed for Global Supervisions, which are not affiliated to Watchdog (process != EXM or STM) and do not have any recovery action configured

   .. verify:: Global Supervisions which are not affiliated to Watchdog should have an recovery action configured
      :id: VC_CONSTR_SAF_RECOVERY_ACTION_CONFIGURED_ON_SUPERVISION_WHICH_IS_NOT_AFFILIATED_TO_WATCHDOG_00026

      #. Configure a phm config with a Global Supervision which is not affiliated to watchdog and does not have a recovery action configured
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Configure a recovery action for this Global Supervision configuration
      #. Verify that no warning is displayed when generating the flatcfg.bin file

Recovery Notification
=====================

.. need:: RecoveryNotification - Timeout
   :id: CONSTR_SAF_RECOVERY_NOTIFICATION_TIMEOUT_TOLERANCE
   :status: verified

   The RecoveryNotification.recoveryNotificationTimeout shall be limited to a range from 1ns to 1min (60.000.000.000ns).

   .. verify:: RecoveryNotification - Timeout - Violation
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_TIMEOUT_TOLERANCE_VIOLATION

      #. Configure a RecoveryNotification.recoveryNotificationTimeout value of 0ns (RecoveryNotification_TimeoutTooLow)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure a RecoveryNotification.recoveryNotificationTimeout value of 60.000.000.001ns (RecoveryNotification_TimeoutTooHigh)
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file

   .. verify:: RecoveryNotification - Timeout - Tolerated
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_TIMEOUT_TOLERANCE_TOLERATED

      #. Configure a RecoveryNotification.recoveryNotificationTimeout value of 1ns (RecoveryNotification_minTimeout)
      #. Verify that this configuration is successfully generated as flatcfg.bin file
      #. Configure a RecoveryNotification.recoveryNotificationTimeout value of 60.000.000.000ns (RecoveryNotification_maxTimeout)
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: RecoveryNotification should be mapped to StateManagement process
   :id: CONSTR_SAF_RECOVERY_NOTIFICATION_PROCESS_AFFILIATION_00028
   :status: verified

   A warning shall be displayed if a RecoveryNotification is mapped to a process which does not have functionClusterAffiliation set to StateManagement.

   .. verify:: RecoveryNotification should be mapped to StateManagement process
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_PROCESS_AFFILIATION_00028

      #. Configure a phm configuration where RecoveryNotification is mapped to a process with functionClusterAffiliation not set to StateManagement
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Configure a phm configuration where RecoveryNotification is mapped to a process with functionClusterAffiliation set to StateManagement
      #. Verify that no warning is displayed when generating the flatcfg.bin file

.. need:: Limited Function Group path length
   :id: CONSTR_SAF_RECOVERY_NOTIFICATION_LIMITED_FG_LENGTH_00029
   :status: verified

   The meta model identifier (AUTOSAR path) of a function group shall be limited to 1024 characters if referenced by a RecoveryNotification.

   .. verify:: Limited Function Group path length
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_LIMITED_FG_LENGTH_00029

      #. Configure a phm configuration where RecoveryNotification for a function group with AUTOSAR path size > 1024
      #. Verify that an error is displayed when generating the flatcfg.bin file
      #. Configure a phm configuration where RecoveryNotification for a function group with AUTOSAR path size <= 1024
      #. Verify that no error is displayed when generating the flatcfg.bin file

.. need:: Convert instanceSpecifierPath of RecoveryNotification to 32-bit hash value
   :id: CONSTR_SAF_RECOVERY_NOTIFICATION_INSTANCESPECIFIER_HASHVALUE_00030
   :status: verified

   Every Instance Specifier of a RecoveryNotification shall be hashable to a unique 32-bit value.

   .. verify:: Convert instanceSpecifierPath of RecoveryNotification to 32-bit hash value
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_INSTANCESPECIFIER_HASHVALUE_00030

      #. Configure two recovery notifications whose instance specifiers results in the same hash value
      #. Verify that an error is displayed when generating the flatcfg.bin file
      #. Configure two recovery notifications whose instance specifiers results in the unique hash value
      #. Verify that no error is displayed when generating the flatcfg.bin file

.. need:: RecoveryNotification should be mapped in a single RecoveryNotificationToPPortPrototypeMapping element
   :id: CONSTR_SAF_RECOVERY_NOTIFICATION_MAPPING_MULTIPLICITY_00031
   :status: verified

   An error shall be displayed if a RecoveryNotification is referenced by more than one RecoveryNotificationToPPortPrototypeMapping element.

   .. verify:: RecoveryNotification should be mapped in a single RecoveryNotificationToPPortPrototypeMapping element
      :id: VC_CONSTR_SAF_RECOVERY_NOTIFICATION_MAPPING_MULTIPLICITY_00031

      #. Configure a phm configuration where RecoveryNotification is mapped with a single RecoveryNotificationToPPortPrototypeMapping
      #. Verify that no error is displayed when generating the flatcfg.bin file
      #. Configure a phm configuration where RecoveryNotification is mapped with multiple RecoveryNotificationToPPortPrototypeMapping elements
      #. Verify that an error is displayed when generating the flatcfg.bin file

Watchdog
========

.. need:: Relation of Watchdog timeout and daemon periodicity
   :id: CONSTR_SAF_WATCHDOG_TIMEOUT_DAEMON_PERIODICITY_00021
   :status: rejected
   :reject_reason: Constraint is implemented by configuration tool, see VRTE_AS_225.

   The maximum timeout of any configured watchdog shall not be less than the daemon periodicity.

   .. verify:: Invalid watchdog timeout and daemon periodicity combination
      :id: VC_CONSTR_SAF_WATCHDOG_TIMEOUT_DAEMON_PERIODICITY_00021

      #. Configure a watchdog device with maximum timeout less than the configured daemon periodicity
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Change the maximum timeout to be larger than or equal to the periodicity
      #. Verify that configuration is now successfully generated

.. need:: Watchdog device file needs to be an absolute path
   :id: CONSTR_SAF_WATCHDOG_DEVICE_FILE_PATH_PATTERN_00023
   :status: verified

   The device file path of a configured watchdog device shall start with a slash ("/").

   .. verify:: Watchdog device file needs to be an absolute path
      :id: VC_CONSTR_SAF_WATCHDOG_DEVICE_FILE_PATH_PATTERN_000023

      #. Configure a watchdog device with an invalid device file path that does not start with a "/"
      #. Verify that this configuration can't be successfully generated as flatcfg.bin file
      #. Configure the watchdog device with a valid device file path
      #. Verify that this configuration is successfully generated as flatcfg.bin file

.. need:: Deactivation of Watchdog when daemon shutdown is disabled
   :id: CONSTR_SAF_WATCHDOG_DEACTIVATION_DAEMON_SHUTDOWN_DISABLED_00024
   :status: rejected
   :reject_reason: Constraint is implemented by configuration tool, see VRTE_AS_224.

   A warning shall be displayed when configuring PHM daemon to deactivate a watchdog device on shutdown while also disabling the PHM daemon shutdown. 

   .. verify:: Deactivation of Watchdog when daemon shutdown is disabled
      :id: VC_CONSTR_SAF_WATCHDOG_DEACTIVATION_DAEMON_SHUTDOWN_DISABLED_00024

      #. Configure a phm machine config with a watchdog device that should be deactivated on shutdown
      #. For the same machine, configure phm daemon with disabled shutdown
      #. Verify that a warning is displayed when generating the flatcfg.bin file
      #. Change the phm daemon configuration to enable shutdown
      #. Verify that no warning is displayed when generating the flatcfg.bin file

.. need:: Watchdog device with magic close and disabled deactivation
   :id: CONSTR_SAF_WATCHDOG_MAGIC_CLOSE_DISABLED_DEACTIVATION_00025
   :status: obsolete
   :reject_reason: Constraint was taken over by Studio, see VRTE_AS_229.

   A warning shall be displayed when configuring PHM daemon not to deactivate a watchdog device, yet the watchdog device is configured with a magic close operation.

   .. verify:: Watchdog device with magic close and disabled deactivation
      :id: VC_CONSTR_SAF_WATCHDOG_MAGIC_CLOSE_DISABLED_DEACTIVATION_00025

      #. Configure a phm machine config with a watchdog device that should not be deactivated on shutdown but that does require a magic close operation
      #. Verify that for a warning is displayed when generating the flatcfg.bin file
      #. Change the watchdog device configuration to deactivate the watchdog device on shutdown
      #. Verify that no warning is displayed when generating the flatcfg.bin file
