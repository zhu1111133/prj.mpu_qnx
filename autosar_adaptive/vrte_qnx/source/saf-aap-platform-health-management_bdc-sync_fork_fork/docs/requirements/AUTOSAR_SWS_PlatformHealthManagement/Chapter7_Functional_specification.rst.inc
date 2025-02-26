************************
Functional specification
************************


General description
===================

The `Platform Health Management`_ monitors applications with respect to timing constraints (\ `Alive Supervision`_ and
`Deadline Supervision`_\ ) and logical program sequence (\ `Logical Supervision`_\ ) as well as platform health (\
`Health Channel Supervision`_\ ). In case of a detected failure, `Platform Health Management`_ notifies State
Management. As coordinator of the platform, State Management can decide how to handle the error and trigger a suitable
recovery action.

Platform Health Management has also an interface to the hardware watchdog and can trigger a watchdog reaction in case
of a critical failure where a notification to State Management is not sufficient.

All the algorithms and the procedures for the `Platform Health Management`_ are described in the Autosar Foundation
document [`DOC_ASWS_2d_HealthMonitoring`_] and are not specified here: only the Autosar Adaptive specificities, including
the interfaces with the other functional clusters, are shown here below.

The interfaces of Health Management to other Functional Clusters are only informative and are not standardized.


Supervision of Supervised Entities
==================================

State Management coordinates the platform through Function Groups [`DOC_SWS_2d_StateManagement`_]. Within a Function
Group, there may be multiple `Process`_ running.

`Platform Health Management`_ monitors `Supervised Entity`_. Each `Supervised Entity`_ maps to whole or part of a
`Process`_. The monitoring is active as long as the corresponding `Process`_ is active.

The details of the supervisions are described in [`DOC_ASWS_2d_HealthMonitoring`_]. The results of the supervisions of a
`Supervised Entity`_ Instance are reflected in the `Local Supervision Status`_.

The status of local Supervisions within a `Function Group`_ is conglomerated in the corresponding `Global Supervision
Status`_.

.. sw_req:: Scope of Global Supervision
   :id: SWS_PHM_00100
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The Platform Health Management shall support one or a few :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>` for a
   `Function Group`_.

   (`RS_HM_09237`_, `RS_HM_09249`_)

   .. verify:: Global Supervision - state definitions
      :id: VC_SWS_PHM_00100

      1. Create a configuration which defines and uses at least one supervised entity with
         at least one global supervision for a function group
      2. Verify that Global Supervision status to "OK"


As described in [`DOC_ASWS_2d_HealthMonitoring`_], the supervisions are based on checkpoints which are reported by the
`Supervised Entity`_ Instance.

.. sw_req:: Consistency of Checkpoint Identifier
   :id: SWS_PHM_01227
   :status: rejected
   :reject_reason: planned to be removed in next AUTOSAR release
   :tags: AR-109896

   The value of
   :ref:`SWS_PHM_01127.ara::phm::SupervisedEntity::ReportCheckpoint.checkpointId<ARCppParam_SWS_PHM_01127.ara::phm::SupervisedEntity::ReportCheckpoint.checkpointId>`
   reported via `SupervisedEntity.ReportCheckpoint`_ shall match the declared `PhmCheckpoint.checkpointId`_ of the
   respective :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`.\
   `PhmSupervisedEntityInterface.checkpoint`_.

   (`RS_PHM_00101`_, `RS_HM_09254`_)


.. sw_req:: Reporting of undefined Checkpoint Identifier
   :id: SWS_PHM_01228
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_IFAPPL

   If a `PhmCheckpoint.checkpointId`_ is reported to `Platform Health Management`_ via
   `SupervisedEntity.ReportCheckpoint`_ which is not configured in the context of the reporting
   `ara::phm::SupervisedEntity`_, PHM shall ignore the checkpoint for evaluation of supervisions.

   (`RS_PHM_00101`_, `RS_HM_09254`_)

   .. verify:: Ignore unknown checkpoint identifiers
      :id: VC_SWS_PHM_01228

      1. Configure at least one Alive, Deadline and Logical Supervision with at least 3 checkpoints in a supervised entity
      2. Deadline monitoring: When various checkpoint-ids are reported that are different from the configured source checkpoint, the deadline monitoring shall not start,
         it shall stay in OK state although the deadline would be missed
      3. Alive monitoring: Verify that reporting undefined checkpoint ids is ignored by looking at the alive supervision status which
         should transition automatically to FAILED and EXPIRED
      4. Logical flow monitoring: Verify that undefined checkpoints are ignored by looking at the still OK local supervision state

.. sw_req:: Restricted access on reporting of checkpoints
   :id: SWS_PHM_01229
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_FACTORY

   The `Platform Health Management`_ shall ignore the execution of `SupervisedEntity.ReportCheckpoint`_ for evaluation of
   Alive, Deadline and Logical Supervision unless the calling Adaptive Application is associated with the reported
   `Checkpoint`_ instance by modelling, i.e., there exists a
   :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>` with
   :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`.\ `SupervisionCheckpoint.process`_ referencing the
   requesting reporting application process and :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`.\
   `SupervisionCheckpoint.phmCheckpoint`_ referencing the reported `Checkpoint`_.

   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_IAM_00002`_, `RS_IAM_00010`_)

   .. verify:: Ignoring all checkpoint reports for an unknown process
      :id: VC_SWS_PHM_01229

      1. Make an application process report checkpoints that have been configured for a different process.
      2. Verify that the phm daemon behaves as no checkpoint would be reported (e.g. Alive Supervision expires,
         deadline monitoring never active, logical flow state stays in starting state)


Supervision of processes started before Platform Health Management
------------------------------------------------------------------

Start of Supervision (\ `Alive Supervision`_/`Deadline Supervision`_/`Logical Supervision`_\ ) in case of processes
that are started before `Platform Health Management`_ process (e.g, process corresponding to Execution Management) is
not standardized. It is up to Adaptive Platform Vendor specific decision.


.. _chap_3a_Health_Chael_Supion__2317ffc7:

Health Channel Supervision
==========================

Using `Health Channel Supervision`_ the system integrator can hook external supervision results to the `Platform Health
Management`_. External supervision can be routines like RAM test, ROM test, kernel status, voltage monitoring etc. The
external supervision performs the monitoring and debouncing. The determined result is classified according to the
possible `Health Status`_ values and sent to `Platform Health Management`_.

A `Health Channel`_ can be

- the Global supervision status of the software under supervision.
- the result of an environment monitoring algorithm. e.g. Voltage Monitoring, Temperature Monitoring.
- the result of a memory integrity test routine, e.g. RAM test, ROM test.
- the status of the operating system or Kernel. e.g. OS Status, Kernel Status.
- the status of another platform instance or Virtual Machine or ECU.

The various external monitoring routines shall report their result or status in the form of defined `Health Status`_ to
the `Platform Health Management`_. The `Health Status`_ of a `Health Channel`_ is the abstract format of the
information that a `Health Channel`_ provides to the `Platform Health Management`_. Two different `Health Channel`_ may
have same `Health Status`_ names to represent its result, e.g. high, low, normal.

If a reaction on a determined `Health Status`_ is necessary, `Platform Health Management`_ reports the status to State
Management.


Health Status after Initialization
----------------------------------

The `Health Status`_ after initialization is controlled by the configuration container `HealthStatusInitValue`_. This
parameter may be configured once for each `Health Channel`_ in the configuration.

.. sw_req:: Not initialized Health Channel
   :id: SWS_PHM_00010
   :status: obsolete
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   If the container `HealthStatusInitValue`_ does not exist or the `Health Channel`_ does not already have an initial
   value, the `Platform Health Management`_ shall treat the corresponding `Health Status`_ as undefined and not use it
   until the corresponding `Health Channel`_ has been updated for the first time.

   (`RS_PHM_09255`_, `RS_HM_09249`_)


Configuration of Health Channel
-------------------------------

A `Health Channel`_ has the following configuration options:

#. ``Name`` : Globally unique name identifier, used by Applications.
#. ``ID`` : Globally unique identifier (number)
#. _`HealthStatusInitValue`\ ``HealthStatusInitValue`` : Initial value of the corresponding Health Status.

A `Health Status`_ represents a possible value of the `Health Channel`_ and has the following options:

#. ``Name`` : used by Applications, unique within the `Health Channel`_
#. ``ID`` : Identifier of the `Health Status`_, unique within the `Health Channel`_.

.. _`Health Channel configuration`:

.. figure:: img/phm_HealthChannel.png

   `Health Channel`_ configuration


Reporting of Health Channel
---------------------------

The current `Health Status`_ is reported to `Platform Health Management`_ via the method
`HealthChannel.ReportHealthStatus`_.

.. sw_req:: Consistency of Health Status Identifier
   :id: SWS_PHM_01328
   :status: obsolete
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   The value of
   :ref:`SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus.healthStatusId<ARCppParam_SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus.healthStatusId>`
   reported via `HealthChannel.ReportHealthStatus`_ shall match the declared `PhmHealthChannelStatus.statusId`_ of the
   respective :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`.\
   `PhmHealthChannelInterface.status`_.

   (`RS_PHM_00102`_, `RS_PHM_09257`_)

.. sw_req:: Reporting of undefined Health Status Identifier
   :id: SWS_PHM_01329
   :status: obsolete
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   If a
   :ref:`SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus.healthStatusId<ARCppParam_SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus.healthStatusId>`
   is reported to `Platform Health Management`_ and no corresponding
   :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>` is configured in the context of the reporting
   :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`, PHM shall ignore the reporting of healthStatus.

   (`RS_PHM_00102`_, `RS_PHM_09257`_)

.. sw_req:: Restricted access on reporting of Health Status
   :id: SWS_PHM_01330
   :status: obsolete
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec
   :tags: azb-14985

   The execution of `HealthChannel.ReportHealthStatus`_ shall be prevented (i.e, shall not be considered for evaluation)
   unless the calling Adaptive Application is associated with the reported `Health Status`_ instance by modelling, i.e.,
   there exists a :ref:`HealthChannelExternalStatus<ARMetaClass_HealthChannelExternalStatus>` with
   :ref:`HealthChannelExternalStatus<ARMetaClass_HealthChannelExternalStatus>`.\ `HealthChannelExternalStatus.process`_
   referencing the requesting reporting application process and
   :ref:`HealthChannelExternalStatus<ARMetaClass_HealthChannelExternalStatus>`.\
   `HealthChannelExternalStatus.notifiedStatus`_ referencing the reported `Health Status`_ instance.

   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_IAM_00002`_, `RS_IAM_00010`_)


Supervision Modes
=================

Expected execution (timing or sequence) of the Software can change based on certain conditions. Hence, the value of the
Supervision (Alive/Deadline/Logical) parameters might have to be changed based on conditions. For each such condition a
mode called a `Supervision Mode`_ can be configured. Currently, this condition can be configured based on `Function
Group`_ State.

Note: It is possible to exclude (disable) Supervision for a `Supervised Entity`_ Instance in a `Supervision Mode`_.
This can be achieved by configuring :ref:`NoSupervision<ARMetaClass_NoSupervision>` for the `Supervised Entity`_
Instance in the `Supervision Mode`_.


Effect of changing Mode
-----------------------

In `AUTOSAR Adaptive Platform`_, `Supervision Mode`_ changes on `Function Group`_ State change.

Function Group State change has following impact on processes:

- Certain processes are terminated.
- Certain processes are newly started.
- Certain processes are restarted.
- Remaining processes continue to execute.

Supervisions (Alive, Deadline and Logical) of the `Supervised Entity`_ corresponding to the processes shall be handled
as follows.

.. sw_req:: Supervisions on termination of process
   :id: SWS_PHM_00240
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-ALIVE,
      UT_SUPERVISION-DEADLINE,
      UT_SUPERVISION-LOGICAL

   `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_ shall be stopped on termination of the
   corresponding process. Results of Alive, Deadline and Logical Supervision shall be set to correct.

   (`RS_PHM_00104`_)

   .. verify:: Process termination leads to reset of internal error states and counters
      :id: VC_SWS_PHM_00240

      1. Configure at least one Alive, Deadline and Logical Supervision
      2. Intentionally fail all 3 supervisions
      3. Terminate the process (e.g. by switching function groups)
      4. Verify that supervisions are set to status DEACTIVATED

The termination of the process could be due to various reasons. It could be due to change in `Function Group`_ State
(the process is not configured to be executed in the new `Function Group`_ State), a self-terminating process is
terminating on its own or abrupt termination of a process (e.g. due to out of bound memory access).

Note:

#. On termination of process, `Local Supervision Status`_ of the corresponding `Supervised Entity`_ Instance will be set
   to LOCAL_STATUS_DEACTIVATED.
#. For a process, monitoring is active when the process is executing (that is, when the Execution state of the process is
   "Initializing" or "Running" or "Terminating"). It is deactivated (stopped) when the process is terminated.

.. sw_req:: Supervisions on start of process
   :id: SWS_PHM_00241
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM,
      DD_SUPERVISION_START
   :tags:
      UT_SUPERVISION-ALIVE,
      UT_SUPERVISION-DEADLINE,
      UT_SUPERVISION-LOGICAL

   On start of the process for which a Supervision (\ `Alive Supervision`_, `Deadline Supervision`_ and/or `Logical
   Supervision`_\ ) is configured in the new `Function Group`_ State, the Supervision (\ `Alive Supervision`_, `Deadline
   Supervision`_ and/or `Logical Supervision`_\ ) shall be performed as per the configured Supervision parameter values in
   the `Supervision Mode`_ corresponding to new `Function Group`_ State.

   (`RS_PHM_00104`_)

   .. verify:: Supervisions depend on function group state
      :id: VC_SWS_PHM_00241

      1. Configure at least one Alive, Deadline and Logical Supervision
      2. Configure at least 2 function group states for this supervised entity with different configuration parameters in each group states
      3. Switch between states and verify that the local supervision is configured according to corresponding configuration parameters in every mode

.. sw_req:: NoSupervision on start of process
   :id: SWS_PHM_00244
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: azb-15776
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM

   On start of the process in the new `Function Group`_ State, if :ref:`NoSupervision<ARMetaClass_NoSupervision>` is
   configured for a `Supervised Entity`_ Instance corresponding to the process in the `Supervision Mode`_ corresponding to
   the new `Function Group`_ State, then no Supervision (no `Alive Supervision`_, `Deadline Supervision`_ or `Logical
   Supervision`_\ ) shall be performed for the `Supervised Entity`_ Instance in the `Supervision Mode`_ corresponding to
   new `Function Group`_ State.

   (`RS_PHM_00104`_)

   .. verify:: NoSupervision support in function group states
      :id: VC_SWS_PHM_00244

      1. Configure at least one Alive, Deadline and Logical Supervision
      2. Configure at least 2 function group states for this supervised entity - one which uses the supervisions and
         one which does use the NoSupervision configuration
      3. Switch between states and verify that the local supervision states switches between DEACTIVATED and OK accordingly

Note: Even though it is supported to exclude (disable) Supervision in a particular `Supervision Mode`_, dynamic change
between Supervision inclusion (enable) and exclusion (disable) during execution of Process is not supported.
Supervision exclusion can be applied starting from the `Supervision Mode`_ corresponding to the `Function Group`_ state
in which the execution of the process is started. Supervision exclusion continues until the termination of the process.
The same principle applies to a change in supervision parameters.

.. _`Supervision Exclusion and change of Function Group State`:

.. figure:: img/SupervisionExclusion.png

   Supervision Exclusion and change of Function Group State

Figure `Supervision Exclusion and change of Function Group State`_ shows an example: If Supervision is excluded in
`Function Group`_ state-A, same will continue in `Function Group`_ state-B. Supervision can be applied again in state-C
wherein the process is restarted (but not in state-B).

.. sw_req:: Supervisions on restart of process
   :id: SWS_PHM_00242
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-ALIVE,
      UT_SUPERVISION-DEADLINE,
      UT_SUPERVISION-LOGICAL

   Supervisions on restart of a process due to `Function Group`_ State change shall be handled as termination of process
   (see [:need:`SWS_PHM_00240`]) followed by start of process (see [:need:`SWS_PHM_00241`]).

   (`RS_PHM_00104`_)

   .. verify:: Restart of process leads to reset of internal error states and counters of supervision
      :id: VC_SWS_PHM_00242

      1. Configure at least one Alive, Deadline and Logical Supervision for each function group state.
      2. Configure at least 2 function group states for this supervised entity.
      3. Intentionally trigger failure for all 3 supervisions.
      4. Restart the process (by triggering function group state change).
      5. Verify that supervisions are set to status DEACTIVATED and correct supervisions for new function group state
         are activated (OK state).

.. sw_req:: Continuation of supervisions
   :id: SWS_PHM_00243
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-ALIVE,
      UT_SUPERVISION-DEADLINE,
      UT_SUPERVISION-LOGICAL

   Supervisions (Alive, Deadline and Logical) shall be continued with same values of Supervision parameters if the
   corresponding process continues to execute on `Function Group`_ State change.

   (`RS_PHM_00104`_)

   .. verify:: Function Group state changes shall not affect supervisions
      :id: VC_SWS_PHM_00243

      1. Configure at least one Deadline, Logical and Alive Supervision with failed reference cycle tolerance > 0
      2. Configure 2 function groups, in both the supervision should be active
      3. Intentionally misreport checkpoints, so that the Logical Supervision goes to "FAILED" state
      4. Switch the function group and verify that the local supervision state does NOT change and stays in "FAILED"
      5. Repeat for all states (OK, EXPIRED, DEACTIVATED) for all supervision types

.. sw_req:: Continuation of NoSupervision (Supervision Exclusion)
   :id: SWS_PHM_00245
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :reject_reason:
      Requirement is partially valid. There are three cases that can be differentiated:
      1. FG state transition with configured NoSupervision (state A) to NoSupervision (state B) without process restart.
      2. FG state transition with configured NoSupervision (state A) to some Alive, Deadline, Logical supervision (state B) without process restart.
      3. FG state transition with configured NoSupervision (state A) to some Alive, Deadline, Logical supervision (state B) with process restart.
      For case 1. and 2., no supervision is performed in state B. Only for case 3. supervision is performed in state B.
      While 1. is valid and phm-supported behavior it cannot be fully tested on BT level and needs to be tested on system test level.
      Phm is oblivious to FG state changes were the processes continues running. What can be verified on BT level is already covered by SWS_PHM_00244.
      Case 2. describes an error-prone behavior that may be misleading to the user. Tooling constraint shall be introduced to prevent this configuration (delegated to tooling team).
      Case 3. is already covered by SWS_PHM_00242.
   :tags:
      DELEGATED,
      SPLIT

   If :ref:`NoSupervision<ARMetaClass_NoSupervision>` is configured for a `Supervised Entity`_ Instance in the
   `Supervision Mode`_ corresponding to the `Function Group`_ State, in which the execution of the corresponding process
   starts, then no Supervision (no `Alive Supervision`_, `Deadline Supervision`_ or `Logical Supervision`_\ ) shall be
   continued on change in `Function Group`_ State to a new state if the process continues to execute on `Function Group`_
   State change.

   (`RS_PHM_00104`_)

Determination of Supervision Status
===================================

Based on the results of `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_ the Local Supervision
Status and `Global Supervision Status`_ are determined. Please refer [`DOC_ASWS_2d_HealthMonitoring`_] for details of
these Supervisions.


Determination of Local Supervision Status
-----------------------------------------

The `Local Supervision Status`_ state machine determines the status of the `Supervised Entity`_ Instance. This is done
based on the following:

#. Previous value of the `Local Supervision Status`_,
#. Current values of: result of `Alive Supervision`_, result of `Deadline Supervision`_, result of `Logical Supervision`_
   involving :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>`\ s corresponding to the `Supervised Entity`_
   Instance.

The state machine is initialized at the initialization of the `Platform Health Management`_.

.. sw_req:: Tracking of Local Supervision states
   :id: SWS_PHM_00201
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The `Platform Health Management`_ shall track the `Local Supervision Status`_ of each `Supervised Entity`_ Instance,
   see `ara::phm::LocalSupervisionStatus`_.

   (`RS_PHM_00111`_)

   .. verify:: PHM shall track local supervision states of the supervised entity instances
      :id: VC_SWS_PHM_00201

      1. Configure different supervised entity instances, instantiated within a single process
      2. Configure different supervised entity instances, instantiated in two processes
      3. Verify the existence of a local supervision for each supervised entity instance
      4. Verify that each local supervision tracks the status of the associated supervised entity instance

Figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>` shows the state machine for `Local Supervision
Status`_ of a `Supervised Entity`_ Instance with all possible states.

.. sw_req:: Local supervision status
   :id: SWS_PHM_00202
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOCAL

   The `Platform Health Management`_ shall have the local statuses LOCAL_STATUS_OK, LOCAL_STATUS_DEACTIVATED,
   LOCAL_STATUS_EXPIRED and LOCAL_STATUS_FAILED, see `ara::phm::LocalSupervisionStatus`_.

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision State Machine - State definition
      :id: VC_SWS_PHM_00202

      Unittest: Verify that ara::phm::LocalSupervisionStatus type is used within LocalSupervision class.

See also figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. _fig_3a_LocalSupervisionStatus:

.. figure:: img/LSS.png

   Local Supervision Status

For the transitions between the states of the `Local Supervision Status`_ the following rules apply:

.. sw_req:: Initialization of local supervision
   :id: SWS_PHM_00203
   :status: rejected
   :reject_reason: In 22-11, initialization phase is not considered.  Initialization with LOCAL_STATUS_OK is rejected because initialization with LOCAL_STATUS_DEACTIVATED is accepted. Only one initialization state is considered.

   If the `Supervised Entity`_ Instance is configured to be monitored in the current `Supervision Mode`_ (that is, at
   least one `Alive Supervision`_ / `Deadline Supervision`_ / `Logical Supervision`_ referencing
   :ref:`SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>` corresponding to the `Supervised Entity`_ Instance is
   configured in the current `Supervision Mode`_\ ), once the process corresponding to the `Supervised Entity`_ Instance
   is started, the `Platform Health Management`_ shall set the `Local Supervision Status`_ for this `Supervised Entity`_
   Instance to LOCAL_STATUS_OK and the counter for failed Alive Supervision reference cycles shall be set to zero (0).

   (`RS_PHM_00111`_)


See transition (1) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: Deactivation of local supervision
   :id: SWS_PHM_00204
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance is not configured to be monitored in the current `Supervision Mode`_ (that is
   :ref:`NoSupervision<ARMetaClass_NoSupervision>` is configured for the `Supervised Entity`_ Instance in the current
   `Supervision Mode`_\ ) or if the `Supervised Entity`_ Instance is configured to be monitored in the current
   `Supervision Mode`_ but the process corresponding to the `Supervised Entity`_ Instance is not yet started, then the
   `Platform Health Management`_ shall set the `Local Supervision Status`_ for this `Supervised Entity`_ Instance to
   LOCAL_STATUS_DEACTIVATED and the counter for failed Alive Supervision reference cycles shall be set to zero (0).

   (`RS_PHM_00111`_)

   .. verify:: NoSupervision impact on Local Supervision
      :id: VC_SWS_PHM_00204

      1. Configure at least one Alive, Deadline and Logical Supervision
      2. Connect them to a global supervision, but also configure a "NoSupervision"
      3. Verify that local supervision state machine stays in DEACTIVATED
      4. Start the process in configured supervision mode and terminate the process in same supervision mode.
      5. Verify that local supervision state machine reaches DEACTIVATED and alive counter is reset.

See transition (8) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00205
   :id: SWS_PHM_00205
   :status: rejected
   :reject_reason: redundant requirement - LS state machine: "self-transitions" were removed in R21-11. Expected to be removed in next release.

   If all results of `Deadline Supervision`_ and `Logical Supervision`_ for the `Supervised Entity`_ Instance are correct,
   there is no failure in any `Alive Supervision`_ (counter for failed Alive Supervision reference cycles is zero) of the
   `Supervised Entity`_ Instance and the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_OK,
   then the `Platform Health Management`_ shall keep the `Supervised Entity`_ Instance in the `Local Supervision Status`_
   LOCAL_STATUS_OK.

   (`RS_PHM_00111`_)

.. sw_req:: Transition of local supervision status from OK to EXPIRED
   :id: SWS_PHM_00206
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_OK AND:

   #. At least one `Alive Supervision`_ of the `Supervised Entity`_ Instance has permanent failure (counter for failed Alive
      Supervision reference cycles exceeds failure tolerance `AliveSupervision.failedReferenceCyclesTolerance`_\ ) OR
   #. If the result of at least one `Deadline Supervision`_ of the `Supervised Entity`_ Instance or the result of at least
      one `Logical Supervision`_ of the `Supervised Entity`_ Instance is incorrect,

   THEN the `Platform Health Management`_ shall change the `Local Supervision Status`_ to LOCAL_STATUS_EXPIRED.
   Supervisions (\ `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_\ ) shall be stopped on
   reaching state LOCAL_STATUS_EXPIRED. Supervisions shall be restarted only on reaching state LOCAL_STATUS_OK.

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision state machine - transition (2) from OK to EXPIRED
      :id: VC_SWS_PHM_00206

      - Verify that failure of Logical or Deadline Supervision directly leads to transition from OK to EXPIRED of related local supervision
      - Verify that debounced failure of Alive Supervision leads to EXPIRED state for related local supervision

See transition (2) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

The below requirements shows the important difference of `Alive Supervision`_ versus `Deadline Supervision`_ and
`Logical Supervision`_: the `Alive Supervision`_ has an error tolerance for failed reference cycles.

.. sw_req:: Transition of local supervision status from OK to FAILED
   :id: SWS_PHM_00207
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_OK AND:

   #. At least one `Alive Supervision`_ of the `Supervised Entity`_ Instance has temporary failure (counter for failed Alive
      Supervision reference cycles is greater than zero but does not exceed failure tolerance
      `AliveSupervision.failedReferenceCyclesTolerance`_\ ) AND
   #. None of the `Alive Supervision`_ of the `Supervised Entity`_ Instance has permanent failure (counter for failed Alive
      Supervision reference cycles exceeds failure tolerance `AliveSupervision.failedReferenceCyclesTolerance`_\ ) AND
   #. If all the results of `Deadline Supervision`_ and `Logical Supervision`_ of the `Supervised Entity`_ Instance are
      correct,

   THEN the `Platform Health Management`_ shall change the `Local Supervision Status`_ to LOCAL_STATUS_FAILED.

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision State Machine - transition (3) from OK to FAILED
      :id: VC_SWS_PHM_00207

      1. Configure an Alive Supervision with "failedReferenceCyclesTolerance" > 0 (e.g. 10), at least one Deadline
         Supervision and at least one Logical Supervision in the same supervised entity
      2. Fail intentionally to report the Alive Supervision correctly
      3. Verify that if local supervision is LOCAL_STATUS_OK and the Alive Supervision cycle passed the corresponding
         local supervision state machine transitions to LOCAL_STATUS_FAILED
      4. Verify that if Deadline and Alive Supervision fail in same cycle, that deadline takes precedence and the
         state machine transitions from LOCAL_STATUS_OK to LOCAL_STATUS_EXPIRED
      5. Verify that if Alive and Logical Supervision fail in same cycle, that logical takes precedence and the
         state machine transitions from LOCAL_STATUS_OK to LOCAL_STATUS_EXPIRED

See transition (3) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00208
   :id: SWS_PHM_00208
   :status: rejected
   :reject_reason: redundant requirement - LS state machine: "self-transition" were removed in R21-11. Expected to be removed in next release.

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_FAILED AND:

   #. At least one `Alive Supervision`_ of the `Supervised Entity`_ Instance has temporary failure (counter for failed Alive
      Supervision reference cycles is greater than zero but does not exceed failure tolerance
      `AliveSupervision.failedReferenceCyclesTolerance`_\ ) AND
   #. None of the `Alive Supervision`_ of the `Supervised Entity`_ Instance has permanent failure (counter for failed Alive
      Supervision reference cycles exceeds failure tolerance `AliveSupervision.failedReferenceCyclesTolerance`_\ ) AND
   #. If all the results of `Deadline Supervision`_ and `Logical Supervision`_ of the `Supervised Entity`_ Instance are
      correct,

   THEN the `Platform Health Management`_ shall keep the `Local Supervision Status`_ in LOCAL_STATUS_FAILED.

.. sw_req:: Transition of local supervision status from FAILED to OK
   :id: SWS_PHM_00209
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_FAILED AND:

   #. If there is no failure (counter for failed Alive Supervision reference cycles is zero) in any `Alive Supervision`_ of
      the `Supervised Entity`_ Instance AND
   #. If all the results of `Deadline Supervision`_ and `Logical Supervision`_ of the `Supervised Entity`_ Instance are
      correct,

   THEN the `Platform Health Management`_ shall change the `Local Supervision Status`_ to LOCAL_STATUS_OK.

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision State Machine - transition (5) from FAILED to OK
      :id: VC_SWS_PHM_00209

      1. Configure Deadline, Logical and Alive Supervision with failedReferenceCyclesTolerance > 0
      2. Fail intentionally in one reference cycle and assert that local supervision state is now failed
      3. Report correctly the Alive Supervision in the next reference cycle
      4. Verify that the local supervision state goes to OK
      5. Repeat step 2 AND fail intentionally Deadline Supervision
      6. In the next cycle fail intentionally Deadline Supervision AND report correctly the Alive Supervision.
      7. Verify that the local supervision state goes to EXPIRED
      8. Repeat 5-7 for Logical Supervision

See transition (5) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: Transition of local supervision status from FAILED to EXPIRED
   :id: SWS_PHM_00210
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_FAILED AND:

   #. If at least one `Alive Supervision`_ of the `Supervised Entity`_ Instance has permanent failure (counter for failed
      Alive Supervision reference cycles exceeds failure tolerance `AliveSupervision.failedReferenceCyclesTolerance`_\ ) OR
   #. If at least one result of `Deadline Supervision`_ or `Logical Supervision`_ of the `Supervised Entity`_ Instance is
      incorrect,

   THEN the `Platform Health Management`_ shall change the `Local Supervision Status`_ to LOCAL_STATUS_EXPIRED.
   Supervisions (\ `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_\ ) shall be stopped on
   reaching state LOCAL_STATUS_EXPIRED. Supervisions shall be restarted only on reaching state LOCAL_STATUS_OK.

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision State Machine - transition (6) from FAILED to EXPIRED
      :id: VC_SWS_PHM_00210

      1. Configure Deadline, Logical and Alive Supervision with failedReferenceCyclesTolerance > 1 for same Supervised Entity
      2. Fail intentionally alive in one reference cycle and assert that local supervision state is now FAILED
      3. Fail intentionally alive in the next 2 reference cycles
      4. Verify that the local supervision state goes to EXPIRED
      5. Set supervision back to state OK then repeat step 2
      6. Fail intentionally the Deadline Supervision in the next reference cycle
      7. Verify that local supervision goes to EXPIRED
      8. Repeat 5-7 for Logical Supervision

See transition (6) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: Transition of local supervision status from OK to DEACTIVATED
   :id: SWS_PHM_00211
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_OK and if the process
   corresponding to the `Supervised Entity`_ Instance is terminated, then the `Platform Health Management`_ shall change
   the `Local Supervision Status`_ to LOCAL_STATUS_DEACTIVATED and the counter for failed Alive Supervision reference
   cycles shall be set to zero (0).

   (`RS_PHM_00111`_, `RS_PHM_00104`_)

   .. verify:: Local Supervision State Machine - transition (7) from OK to DEACTIVATED
      :id: VC_SWS_PHM_00211

      1. Configure an Alive Supervision with failedReferenceCyclesTolerance > 0
      2. Report checkpoints correctly and assert that local supervision state is OK
      3. Switch mode to terminate process
      4. Verify that local supervision state transitions from OK to Deactivated.
            - Note: Failed Alive Supervision reference cycle is already 0 in state OK.

See transition (7) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: Transition of local supervision status from FAILED to DEACTIVATED
   :id: SWS_PHM_00212
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_FAILED and if the process
   corresponding to the `Supervised Entity`_ Instance is terminated, then the `Platform Health Management`_ shall change
   the `Local Supervision Status`_ to LOCAL_STATUS_DEACTIVATED and the counter for failed Alive Supervision reference
   cycles shall be set to zero (0).

   (`RS_PHM_00111`_, `RS_PHM_00104`_)

   .. verify:: Local Supervision State Machine - transition (7) from FAILED to DEACTIVATED
      :id: VC_SWS_PHM_00212

      1. Configure an Alive Supervision with failedReferenceCyclesTolerance > 0
      2. Fail intentionally in one reference cycle and assert that local supervision state is now FAILED
      3. Switch mode to terminate process
      4. Verify that local supervision state transitions from OK to DEACTIVATED and filedReferenceCyclesTolerance is set to 0

See transition (10) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00213
   :id: SWS_PHM_00213
   :status: rejected
   :reject_reason: redundant requirement - LS state machine: "self-transition" were removed in R21-11. Expected to be removed in next release.

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_DEACTIVATED then, unless

   - there is a switch to a `Supervision Mode`_ wherein the `Supervised Entity`_ Instance is configured to be monitored AND
   - the execution of the corresponding process is started,

   the `Platform Health Management`_ shall not perform any Supervisions for this `Supervised Entity`_ and keep the `Local
   Supervision Status`_ in the state LOCAL_STATUS_DEACTIVATED.

   (`RS_PHM_00111`_, `RS_PHM_00104`_)


.. sw_req:: Transition of local supervision status from DEACTIVATED to OK
   :id: SWS_PHM_00214
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_DEACTIVATED and there is a switch
   to a `Supervision Mode`_ (due to change in corresponding `Function Group`_ State) in which the `Supervised Entity`_
   Instance is configured to be monitored, once the execution of the process corresponding to the `Supervised Entity`_
   Instance starts in the new `Supervision Mode`_, the `Platform Health Management`_ shall change the `Local Supervision
   Status`_ to LOCAL_STATUS_OK.

   (`RS_PHM_00111`_, `RS_PHM_00104`_)

   .. verify:: Local Supervision State Machine - transition (9) from DEACTIVATED to OK
      :id: VC_SWS_PHM_00214

      1. Configure two FG States:
            - FGState A: No supervision configured
            - FGState B: One or more supervisions configured
      2. Start the process in a FGState A where no supervision is configured
      3. Verify that Local Supervision is in state DEACTIVATED
      4. Change the FGState to B where supervision is configured
            - Note: This will require a restart of the processes. 
            - Restart of a process is required whenever supervision configuration changes between FG States.
      5. Verify that Local Supervision switches from DEACTIVATED to OK

See transition (9) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.

.. sw_req:: Transition of local supervision status from EXPIRED to DEACTIVATED
   :id: SWS_PHM_00215
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-LOCAL

   If the `Supervised Entity`_ Instance was in `Local Supervision Status`_ LOCAL_STATUS_EXPIRED and the corresponding
   process is terminated (this could be due to recovery action of change in `Function Group`_ State which terminates the
   faulty process), then the `Platform Health Management`_ shall change the `Local Supervision Status`_ to
   LOCAL_STATUS_DEACTIVATED and the counter for failed Alive Supervision reference cycles shall be set to zero (0).

   (`RS_PHM_00111`_)

   .. verify:: Local Supervision State Machine - transition (4) from EXPIRED to DEACTIVATED
      :id: VC_SWS_PHM_00215

      1. Configure an Alive Supervision
      2. Intentionally report checkpoints incorrectly, so that local supervision goes to EXPIRED state
      3. Terminate the process by changing function groups
      4. Verify that the local supervision state goes into DEACTIVATED state and failed Alive Supervision reference cycle is set to 0


See transition (4) in figure :ref:`Local Supervision Status<fig_3a_LocalSupervisionStatus>`.


Determination of Global Supervision Status
------------------------------------------

Based on the `Local Supervision Status`_ of all `Supervised Entity`_ Instances of a software subsystem, the `Global
Supervision Status`_ is computed. Part/whole of a `Function Group`_ is considered as a subsystem.

The `Global Supervision Status`_ has similar values as the `Local Supervision Status`_. The main differences are the
addition of the GLOBAL_STATUS_STOPPED value. Figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`
shows the values and transitions between them.

A change in `Global Supervision Status`_ can be logged by Platform Health Management for test/debugging purposes.

`Global Supervision Status`_ is "worst-of" all included `Local Supervision Status`_.

.. sw_req:: Global supervision status
   :id: SWS_PHM_00219
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The `Platform Health Management`_ shall calculate the `Global Supervision Status`_ of each configured
   :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>`.

   (`RS_PHM_00111`_)

   .. verify:: Support of global supervision
      :id: VC_SWS_PHM_00219

      1. Create a configuration and example app which defines and uses at least one supervised entity with
         multiple global supervisions
      2. Verify that the PHM daemon updates global supervision status for each global supervision individually

Whether the evaluation of `Global Supervision Status`_ and the `Local Supervision Status`_ that it aggregates is time
triggered (periodic evaluation) or event triggered (on availability of a new result for `Alive Supervision`_ /
`Deadline Supervision`_ / `Logical Supervision`_\ ) is up to Adaptive Platform Vendor's decision.

.. sw_req:: State values of global supervision
   :id: SWS_PHM_00216
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   The `Platform Health Management`_ shall have the `Global Supervision Status`_ GLOBAL_STATUS_OK,
   GLOBAL_STATUS_DEACTIVATED, GLOBAL_STATUS_FAILED, GLOBAL_STATUS_EXPIRED and GLOBAL_STATUS_STOPPED, see
   `ara::phm::GlobalSupervisionStatus`_.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - state definitions
      :id: VC_SWS_PHM_00216

      Unittest: Verify that ara::phm::GlobalSupervisionStatus type is used for state variable in global supervision class.

See also figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. _fig_3a_GlobalSupervisionStatus:

.. figure:: img/GSS.png

   Global Supervision Status

.. sw_req:: One Global Supervision per software cluster
   :id: SWS_PHM_00217
   :status: rejected
   :reject_reason: Requirement is not valid, as multiple global supervisions per software subsystem are allowed. Requirement was corrected in R22-11.

   The `Platform Health Management`_ shall have one `Global Supervision Status`_ for a software subsystem.

   (`RS_PHM_00111`_)

   .. verify:: One Global Supervision per software cluster
      :id: VC_SWS_PHM_00217

      1. Configure supervised entities within at least 2 software clusters with at least one global supervisions
      2. Verify that both configurations are properly loaded by the phm daemon

Note: In `AUTOSAR Adaptive Platform`_ whole or part of a `Function Group`_ is considered as software subsystem.

.. sw_req:: Initialization of global supervision
   :id: SWS_PHM_00218
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SB_EXE_RB-PHMD
   :tags:
      UT_SUPERVISION-GLOBAL

   The `Global Supervision Status`_ shall be initialized with GLOBAL_STATUS_DEACTIVATED.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - Initialization with DEACTIVATED
      :id: VC_SWS_PHM_00218

      1. Configure a Global supervision for at least one supervised entity
      2. Verify that the Global Supervision Status in the phm daemon is initialized with "GLOBAL_STATUS_DEACTIVATED"

See transition (1) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

The `Platform Health Management`_ provides a feature to postpone the error reaction (the error reaction being not
setting a correct watchdog trigger condition) for a configurable amount of time, named
`SupervisionMode.expiredSupervisionTolerance`_.

The Expired Supervision Tolerance is implemented within the state machine of the `Global Supervision Status`_. The
defined state machine is in the state GLOBAL_STATUS_EXPIRED while the error reaction is postponed.

.. sw_req:: Transition of global supervision status from DEACTIVATED to OK
   :id: SWS_PHM_00220
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_DEACTIVATED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in `Local Supervision
   Status`_ LOCAL_STATUS_FAILED or LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global
   Supervision Status`_ to GLOBAL_STATUS_OK.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (2) from DEACTIVATED to OK
      :id: VC_SWS_PHM_00220

      1. Configure at least one supervision for at least 2 supervised entities
      2. Assert that the global supervision is DEACTIVATED
      3. Assert that one supervised entity changes the state to OK, the other supervised entity shall stay in DEACTIVATED
      4. Verify that the global supervision changes to OK state
      5. Repeat test with other Supervision in state EXPIRED & FAILED and verify that global supervision is NOT set to OK

See transition (2) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00221
   :id: SWS_PHM_00221
   :status: rejected
   :reject_reason: redundant requirement - GS state machine: "self-transitions" were removed in R21-11. Expected to be removed in next release.

   If the `Global Supervision Status`_ was GLOBAL_STATUS_OK, the `Local Supervision Status`_ of at least one `Supervised
   Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in `Local Supervision Status`_
   LOCAL_STATUS_FAILED or LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall keep the `Global Supervision
   Status`_ GLOBAL_STATUS_OK.

   (`RS_PHM_00111`_)


.. sw_req:: Transition of global supervision status to DEACTIVATED
   :id: SWS_PHM_00222
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_OK or GLOBAL_STATUS_FAILED or GLOBAL_STATUS_EXPIRED or
   GLOBAL_STATUS_STOPPED AND the `Local Supervision Status`_ of all `Supervised Entity`_ is LOCAL_STATUS_DEACTIVATED, then
   the `Platform Health Management`_ shall set the `Global Supervision Status`_ to GLOBAL_STATUS_DEACTIVATED and stop
   measuring Expired Supervision Time.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transitions (6, 14, 15, 16) - all states to GLOBAL_STATUS_DEACTIVATED
      :id: VC_SWS_PHM_00222

      1. Configure any supervision and use it in a local and global supervision
      2. Assert that the global supervision state is GLOBAL_STATUS_OK
      3. Switch a mode to terminate the test application
      4. Verify if the global supervision state in the daemon is set to "DEACTIVATED"
      5. Repeat steps starting from Global Supervision state FAILED, EXPIRED, STOPPED (for expired make sure to switch mode before expired supervision time elapse)

See transitions (6), (14), (15) and (16) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from OK to FAILED
   :id: SWS_PHM_00223
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_OK, the `Local Supervision Status`_ of at least one `Supervised
   Entity`_ Instance is LOCAL_STATUS_FAILED and no `Supervised Entity`_ Instance is in `Local Supervision Status`_
   LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_FAILED.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (7) from OK to FAILED
      :id: VC_SWS_PHM_00223

      1. Configure a Global supervision for a Supervised Entity
      2. Set the Global Supervision status to "OK"
      3. Intentionally report checkpoint incorrectly
      4. Assert that the local supervision status of at least one Supervised Entity is "FAILED"
      5. Assert that no other related local supervision is in state "EXPIRED"
      6. Verify that the global supervision status is set to "FAILED"
      7. Repeat with other local supervision in "EXPIRED" state
      8. Verify that global supervision does NOT go into "FAILED" state, but the "EXPIRED" state

See transition (7) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

The `Platform Health Management`_ supports a feature to delay the error reaction (switching to GLOBAL_STATUS_STOPPED)
for a configurable amount of time. This could be used to allow clean-up activities before a watchdog reset, e.g.
writing the error cause, writing NVRAM data.

.. sw_req:: Transition of global supervision status from OK to EXPIRED
   :id: SWS_PHM_00224
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      DD_DATA_LOSS_EVENT,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_OK, the `Local Supervision Status`_ of at least one `Supervised
   Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is configured to a
   value larger than zero, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_EXPIRED and start measuring Expired Supervision Time.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transitions (8) - OK to EXPIRED
      :id: VC_SWS_PHM_00224

      1. Configure a global supervision with "Expired Supervision Tolerance" > 0 (e.g. 5 sec)
      2. Assert that the global supervision state is GLOBAL_STATUS_OK
      3. Intentionally report a checkpoint incorrectly, assert that the local supervision transitions to "EXPIRED",
         e.g. via a failing Alive Supervision
      4. Verify if the global supervision status is set to "EXPIRED"
      5. Verify that the "expired supervision time" increases until tolerance value is reached

See transition (8) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from OK to STOPPED
   :id: SWS_PHM_00225
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      DD_DATA_LOSS_EVENT,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_OK, the `Local Supervision Status`_ of at least one `Supervised
   Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is configured to zero,
   then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to GLOBAL_STATUS_STOPPED.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transition (9) from OK to STOPPED
      :id: VC_SWS_PHM_00225

      1. Configure the Global supervision for a Supervised entity with Expired Supervision Cycles Tolerance is "0"..
      2. Set the Global Supervision status to "OK".
      3. Set the localsupervision status of atleast one Supervised Entity to "EXPIRED".
      4. Verify if the global supervision status is set to "STOPPED"

See transition (9) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00226
   :id: SWS_PHM_00226
   :status: rejected
   :reject_reason: redundant requirement - GS state machine: "self-transition" were removed in R21-11. Expected to be removed in next release.

   If the `Global Supervision Status`_ was GLOBAL_STATUS_FAILED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_FAILED and no `Supervised Entity`_ Instance is in `Local Supervision
   Status`_ LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall keep the `Global Supervision Status`_
   GLOBAL_STATUS_FAILED.

   (`RS_PHM_00111`_)


.. sw_req:: Transition of global supervision status from FAILED to OK
   :id: SWS_PHM_00227
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_FAILED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in `Local Supervision Status`_
   LOCAL_STATUS_FAILED or LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global
   Supervision Status`_ to GLOBAL_STATUS_OK.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transitions (10) - FAILED to OK
      :id: VC_SWS_PHM_00227

      1. Configure a global supervision with 2 local supervisions within it
      2. Intentionally report checkpoints incorrectly for the first local supervision and assert that the global supervision status is "FAILED".
      3. Assert that global supervision status moves back to OK under the following conditions:
            - local status (OK, OK)
            - local status (OK, DEACTIVATED)
      4. Assert that global supervision status does not move to OK when
            - local status (OK, EXPIRED)
            - local status (OK, FAILED)

See transition (10) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from FAILED to EXPIRED
   :id: SWS_PHM_00228
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_FAILED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is
   configured to a value larger than zero, then the `Platform Health Management`_ shall change the `Global Supervision
   Status`_ to GLOBAL_STATUS_EXPIRED and start measuring Expired Supervision Time.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transition (11) from FAILED to EXPIRED
      :id: VC_SWS_PHM_00228

      1. Configure the Global supervision for a Supervised Entity with Expired Supervision Tolerance value greater than "0"
      2. Set the Global Supervision status to "FAILED"
      3. Set the Local Supervision status of at least one Supervised Entity to "EXPIRED"
      4. Verify if the global supervision status is set to "EXPIRED" and the Expired Supervision Tolerance timer is started

See transition (11) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from FAILED to STOPPED
   :id: SWS_PHM_00229
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_FAILED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is
   configured to zero, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_STOPPED.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transition (12) from FAILED to STOPPED
      :id: VC_SWS_PHM_00229

      1. Configure the Global supervision for a Supervised Entity with ExpiredSupervisionCyclesTolerance is "0".
      2. Set the Global Supervision status to "FAILED".
      3. Set the local supervision status of at least one Supervised Entity to "EXPIRED".
      4. Verify if the global supervision status is set to "STOPPED".

See transition (12) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00230
   :id: SWS_PHM_00230
   :status: rejected
   :reject_reason: redundant requirement - GS state machine: "self-transition" were removed in R21-11. Expected to be removed in next release.

   If the `Global Supervision Status`_ was GLOBAL_STATUS_EXPIRED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the measured Expired Supervision Time is less than the
   configured `SupervisionMode.expiredSupervisionTolerance`_, then the `Platform Health Management`_ shall keep the
   `Global Supervision Status`_ GLOBAL_STATUS_EXPIRED.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)


.. sw_req:: Transition of global supervision status from EXPIRED to STOPPED
   :id: SWS_PHM_00231
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_EXPIRED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the measured Expired Supervision Time is equal to or greater
   than the configured `SupervisionMode.expiredSupervisionTolerance`_, then the `Platform Health Management`_ shall change
   the `Global Supervision Status`_ to GLOBAL_STATUS_STOPPED.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transitions (13) - EXPIRED to STOPPED
      :id: VC_SWS_PHM_00231

      1. Configure the Global supervision with expiredSupervisionTolerance > 0
      2. Incorrectly report checkpoints
      3. Once the Global Supervision status reaches "EXPIRED" and the local supervision status of at least one Supervised
         Entity is set to "EXPIRED", then verify if the global supervision is maintained at the status "EXPIRED" and the
         Expired Time increases until ExpiredSupervisionTolerance is reached.
      4. If the Expired Timer equals ExpiredSupervisionTolerance, then verify that the global supervision status changes to "STOPPED".

See transition (13) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: SWS_PHM_00232
   :id: SWS_PHM_00232
   :status: rejected
   :reject_reason: redundant requirement - GS state machine: "self-transition" were removed in R21-11. Expected to be removed in next release.

   If the `Global Supervision Status`_ was GLOBAL_STATUS_STOPPED and the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall keep the `Global
   Supervision Status`_ GLOBAL_STATUS_STOPPED.

   (`RS_PHM_00111`_)


.. sw_req:: Transition of global supervision status from EXPIRED to OK
   :id: SWS_PHM_00233
   :status: rejected
   :reject_reason: For switching global supervision from EXPIRED to OK, supervised entity should not be in FAILED or EXPIRED Local Supervision Status. Supervised entity can be in DEACTIVATED Local Supervision Status. These preconditions are currently missing in the requirement.

   If the `Global Supervision Status`_ was GLOBAL_STATUS_EXPIRED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in `Local Supervision Status`_
   LOCAL_STATUS_DEACTIVATED, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_OK and stop measuring Expired Supervision Time.

   (`RS_PHM_00111`_)

See transition (18) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from EXPIRED to FAILED
   :id: SWS_PHM_00234
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_EXPIRED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_FAILED and no `Supervised Entity`_ Instance is in `Local Supervision
   Status`_ LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_FAILED and stop measuring Expired Supervision Time.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (17) from EXPIRED to FAILED
      :id: VC_SWS_PHM_00234

      1. Configure multiple local supervisions being used within a global supervision
      2. Make one supervision OK and one in EXPIRED state
      3. Assert that the global supervision state goes to EXPIRED state
      4. Make the EXPIRED supervision go to FAILED
      5. Verify that the global supervision also goes to FAILED state

See transition (17) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from STOPPED to OK
   :id: SWS_PHM_00235
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL
      
   If the `Global Supervision Status`_ was GLOBAL_STATUS_STOPPED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_OK and no `Supervised Entity`_ Instance is in `Local Supervision Status`_
   LOCAL_STATUS_FAILED or LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global
   Supervision Status`_ to GLOBAL_STATUS_OK and stop measuring Expired Supervision Time.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (20) from STOPPED to OK
      :id: VC_SWS_PHM_00235

      1. Configure a global supervision across two different processes A, B
      2. Make the local supervision associated with process A OK and the local supervision associated with process B in EXPIRED state
      3. Assert that the global supervision state goes (possibly over EXPIRED) to STOPPED
      4. Terminate process B
      5. Verify that the global supervision goes from STOPPED directly to OK state

See transition (20) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from STOPPED to FAILED
   :id: SWS_PHM_00236
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_STOPPED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_FAILED and no `Supervised Entity`_ Instance is in `Local Supervision
   Status`_ LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_FAILED and stop measuring Expired Supervision Time.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (19) from STOPPED to FAILED
      :id: VC_SWS_PHM_00236

      1. Configure a global supervision across two processes A, B
      2. Make the local supervision associated with process A OK and the local supervision associated with process B EXPIRED
      3. Assert that the global supervision state goes (possibly over EXPIRED) to STOPPED
      4. Make the local supervision of process A FAILED
      5. Terminate process B
      6. Verify that the global supervision goes directly from STOPPED to FAILED state

See transition (19) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from DEACTIVATED to FAILED
   :id: SWS_PHM_00237
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM,
      DD_SUPERVISION_GLOBAL_TRANSITIONS
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_DEACTIVATED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_FAILED and no `Supervised Entity`_ Instance is in `Local Supervision
   Status`_ LOCAL_STATUS_EXPIRED, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_FAILED.

   (`RS_PHM_00111`_)

   .. verify:: Global Supervision State Machine - transition (3) from DEACTIVATED to FAILED
      :id: VC_SWS_PHM_00237

      1. Configure multiple local supervisions being used within a global supervision
      2. Assert that global supervision status is DEACTIVATED
      3. Make one local supervision FAILED and the other OK or DEACTIVATED
      4. Verify that the global supervision goes to FAILED state

See transition (3) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from DEACTIVATED to EXPIRED
   :id: SWS_PHM_00238
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      DD_SUPERVISION_GLOBAL_TRANSITIONS,
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_DEACTIVATED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is
   configured to a value larger than zero, then the `Platform Health Management`_ shall change the `Global Supervision
   Status`_ to GLOBAL_STATUS_EXPIRED and start measuring Expired Supervision Time.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transition (4) from DEACTIVATED to EXPIRED
      :id: VC_SWS_PHM_00238

      1. Configure multiple local supervisions being used within a global supervision
      2. Assert that global supervision status is DEACTIVATED
      3. Make one supervision EXPIRED and one in OK state
      4. Verify that the global supervision goes to EXPIRED state and start measuring expired supervision time

See transition (4) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.

.. sw_req:: Transition of global supervision status from DEACTIVATED to STOPPED
   :id: SWS_PHM_00239
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      DD_SUPERVISION_GLOBAL_TRANSITIONS,
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-GLOBAL

   If the `Global Supervision Status`_ was GLOBAL_STATUS_DEACTIVATED, the `Local Supervision Status`_ of at least one
   `Supervised Entity`_ Instance is LOCAL_STATUS_EXPIRED and the `SupervisionMode.expiredSupervisionTolerance`_ is
   configured to zero, then the `Platform Health Management`_ shall change the `Global Supervision Status`_ to
   GLOBAL_STATUS_STOPPED.

   (`RS_PHM_00111`_, `RS_PHM_00112`_)

   .. verify:: Global Supervision State Machine - transition (5) from DEACTIVATED to STOPPED
      :id: VC_SWS_PHM_00239

      1. Configure multiple local supervisions being used within a global supervision with expired supervision tolerance configured to 0.
      2. Assert that global supervision status is DEACTIVATED
      3. Make one supervision EXPIRED and one in OK state
      4. Verify that the global supervision immediately goes to STOPPED state

See transition (5) in figure :ref:`Global Supervision Status<fig_3a_GlobalSupervisionStatus>`.


Recovery actions
================

The scope of `Platform Health Management`_ is to monitor the safety relevant `Process`_ on the platform and report
detect failures to State Management. If a failure in State Management is detected, `Platform Health Management`_ can
trigger a reaction via hardware watchdog.

.. _`Platform Health Management and the environment`:

.. figure:: img/PHM_Interfaces.png

   Platform Health Management and the environment


Notification to State Management
--------------------------------

The `Platform Health Management`_ debounces the failures of `Supervised Entity`_, see the status LOCAL_STATUS_FAILED in
chapter `Determination of Supervision Status`_. After the debouncing, a recovery action is necessary. Thus, `Platform
Health Management`_ notifies State Management. State Management as a coordinator of the platform can decide how a
detected failure shall be handled and can trigger corresponding recovery actions. In most cases this might include
switching the faulty `Function Group`_ to another state.

According to ISO 26262, it has to be ensured that a reaction is triggered after a safety-relevant failure occurred.
Therefore, `Platform Health Management`_ has to make sure that State Management receives the notification on a detected
failure. The `Platform Health Management`_ monitors the return of the `RecoveryAction.RecoveryHandler`_ with a
configurable timeout. If State Management will not regularly return from the `RecoveryAction.RecoveryHandler`_ in time,
the PHM will do its own countermeasures by wrongly triggering or stop triggering the serviced watchdog.

.. sw_req:: Notification to State Management due to supervision failure
   :id: SWS_PHM_00101
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_RECOVERY
   :tags:
      UT_SUPERVISION-GLOBAL,
      UT_RECOVERY-NOTIFICATION

   If the status of the mapped :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>` via
   :ref:`RecoveryNotificationToPPortPrototypeMapping<ARMetaClass_RecoveryNotificationToPPortPrototypeMapping>` switches to
   state GLOBAL_STATUS_STOPPED, the Platform Health Management shall notify State Management via the method
   `RecoveryAction.RecoveryHandler`_. The parameter
   :ref:`SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.executionError<ARCppParam_SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.executionError>`
   shall contain the corresponding `Function Group`_ and the current
   :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>`. The parameter
   :ref:`SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.supervision<ARCppParam_SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.supervision>`
   shall contain the `ara::phm::TypeOfSupervision`_ which causes the transition to state GLOBAL_STATUS_STOPPED.

   (`RS_HM_09159`_, `RS_HM_09249`_)

   .. verify:: Verify Notification to STM due to supervision failure
      :id: VC_SWS_PHM_00101

      #. Configure RecoveryNotificationToPPortPrototypeMapping container for connecting a global supervision to a RecoveryNotification container and State Management process
      #. Ensure that the State Management process has offered the service of the RecoveryHandler method
      #. From a supervised entity which contributes to the configured global supervision, report one or more checkpoints such that there are failures (Deadline/Alive/Logical) detected by PHM daemon, leading to the transition of the Global supervision status from 'kOk' to 'kStopped'
      #. Verify that the RecoveryHandler API from the State Management process was invoked with the following arguments:

         - ExecutionErrorEvent.executionError = Process execution error configured for the failed supervised entity process
         - ExecutionErrorEvent.functionGroup = FunctionGroup instance containing the metamodel identifier of the failed function group
         - TypeOfSupervision = Deadline/Alive/Logical whose failure resulted in the transition of the global supervision status to kStopped

Note: A :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>` corresponds to whole or part of a `Function Group`_,
i.e. for each :ref:`GlobalSupervision<ARMetaClass_GlobalSupervision>` always the same `Function Group`_ is reported.
The :ref:`ProcessExecutionError<ARMetaClass_ProcessExecutionError>` is defined within the
:ref:`StartupConfig<ARMetaClass_StartupConfig>`, wherefore the executionError.executionError depends on the current
used :ref:`StartupConfig<ARMetaClass_StartupConfig>`.

.. sw_req:: Notification to State Management due to Health Status
   :id: SWS_PHM_00102
   :status: obsolete
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   If the `Health Status`_ of a `Health Channel`_ switches and a reaction of State Management is required, i.e.
   :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`.\
   `PhmHealthChannelStatus.triggersRecoveryNotification`_ equals true for the corresponding
   :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`.\ `PhmHealthChannelStatus.statusId`_, the Platform
   Health Management shall notify State Management via the method `HealthChannelAction.RecoveryHandler`_. The parameter
   :ref:`SWS_PHM_01237.ara::phm::HealthChannelAction::RecoveryHandler.healthStatusId<ARCppParam_SWS_PHM_01237.ara::phm::HealthChannelAction::RecoveryHandler.healthStatusId>`
   shall be passed from the method `HealthChannel.ReportHealthStatus`_.

   (`RS_HM_09159`_, `RS_HM_09249`_, `RS_PHM_09255`_)


This means that the information about whether a reaction is required has to be configured for `Platform Health
Management`_.

.. sw_req:: Reaction on timeout for notification to State Management
   :id: SWS_PHM_00104
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      SC_BOSCH_VRTE_SAF_WATCHDOG,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SC_BOSCH_VRTE_SAF_DAEMON
   :tags:
      UT_DAEMON-PHMDAEMON

   If after sending a notification on a failure to State Management via the method `RecoveryAction.RecoveryHandler`_ no
   acknowledgment by State Management is received before :ref:`RecoveryNotification<ARMetaClass_RecoveryNotification>`.\
   `RecoveryNotification.recoveryNotificationTimeout`_, `Platform Health Management`_ shall stop calling
   ``WatchdogInterface::AliveNotification`` and call ``WatchdogInterface::FireWatchdogReaction``.

   (`RS_HM_09159`_, `RS_HM_09249`_, `RS_HM_09226`_)

   .. verify:: Reaction on timeout for notification to State Management
      :id: VC_SWS_PHM_00104

      1. Configure a global supervision with a recovery notification
      2. Start the STM to offer the corresponding recovery action
      3. Make the global supervision fail such that recovery notification is sent to STM
      4. Make STM not answer the recovery notification within the configured notification timeout
      5. Verify that PHM stops servicing the watchdog and fires the watchdog

.. sw_req:: Enable recovery handler
   :id: SWS_PHM_01147
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_EXE_RB-PHMD,
      SB_PHM-RECOVERY-NOTIFICATION-LIB

   `Platform Health Management`_ shall enable potential invocations of `RecoveryAction.RecoveryHandler`_ when
   `RecoveryAction.Offer`_ is called.

   (`RS_HM_09159`_)

   .. verify:: Verify RecoveryAction.Offer
      :id: VC_SWS_PHM_01147

      #. Ensure that the State Management process has not offered the service of the RecoveryHandler method
      #. Verify that the trigger of RecoveryHandler method by PHM daemon fails as the service was not offered
      #. Ensure that the State Management process has now offered the service of the RecoveryHandler method
      #. Verify that the trigger of RecoveryHandler method by PHM daemon succeeds as the service was offered

.. sw_req:: Disable recovery handler
   :id: SWS_PHM_01148
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB

   `Platform Health Management`_ shall disable invocations of `RecoveryAction.RecoveryHandler`_ when
   `RecoveryAction.StopOffer`_ is called.

   (`RS_HM_09159`_)

   .. verify:: Verify RecoveryAction.StopOffer
      :id: VC_SWS_PHM_01148

      #. Ensure that the State Management process has stopped offering the service of the RecoveryHandler method,
         using the call to StopOffer() method
      #. Verify that the trigger of RecoveryHandler method by PHM daemon fails as the service was not offered



Handling of Hardware Watchdog
-----------------------------

The `Platform Health Management`_ is the only Functional Cluster with an interface to the hardware watchdog. Therefore,
the watchdog supervises `Platform Health Management`_ and PHM can initiate a reaction of the watchdog by stop
triggering or by sending a false trigger. Since this reaction means usually a reset of the machine, it has an impact on
all functions and should be used only as a last resort in order to ensure freedom from interference. Failures that
require a watchdog reaction are supervision failures in State Management and Execution Management since in these cases
a recovery action via State Management as described in section `Notification to State Management`_ is not possible.

`Platform Health Management`_ handles the hardware watchdog via the WatchdogInterface. PHM indicates aliveness to
WatchdogInterface cyclically. WatchdogInterface will trigger the hardware watchdog correctly as long as PHM indicates
aliveness. If PHM does not report aliveness in configured time, WatchdogInterface shall initiate watchdog reaction.

In case a critical failure is detected, PHM can trigger recovery action through WatchdogInterface.

.. sw_req:: Recovery action for failures in Execution Management or State Management
   :id: SWS_PHM_00106
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_DAEMON-PHMDAEMON

   As long as no `Global Supervision Status`_ corresponding to State Management or Execution Management has reached state
   GLOBAL_STATUS_STOPPED and Notification to State Management has not failed, `Platform Health Management`_ shall call
   ``WatchdogInterface::AliveNotification`` periodically.

   (`RS_HM_09249`_, `RS_HM_09226`_)

   .. verify:: Watchdog interface - call "AliveNotification" if not in STOPPED state
      :id: VC_SWS_PHM_00106

      Check OK state
      1. Configure/simulate global supervisions STM & EXM
      2. Configure and run a watchdog driver
      3. Verify that the watchdog is properly served as all global supervisions are in OK state

      Check FAILED state
      1. Assert global supervisions of EXM and/or STM to state FAILED
      2. Verify that the watchdog is still served properly as global supervision has (not yet) reached STOPPED state

      Check STOPPED state
      1. Assert global supervisions of EXM and/or STM to state STOPPED
      2. Verify that the watchdog is NOT served.

      Check STM Notification failure
      1. Configure/simulate global supervisions STM & EXM and another normal global supervision
      2. Assert that both global supervisions for STM & EXM are in status OK
      3. Assert the other global supervision to status EXPIRED.
      4. Simulate failure of STM notification and wait till configured Expired supervision time to elapse.
      5. Verify that the watchdog is NOT served.

.. sw_req:: Recovery action for failures in Execution Management or State Management
   :id: SWS_PHM_00105
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_WATCHDOG
   :tags:
      UT_DAEMON-PHMDAEMON

   If the `Global Supervision Status`_ corresponding to State Management or Execution Management switches to
   GLOBAL_STATUS_STOPPED, `Platform Health Management`_ shall stop calling ``WatchdogInterface::AliveNotification`` and
   call ``WatchdogInterface::FireWatchdogReaction``.

   (`RS_HM_09249`_, `RS_HM_09226`_)

   .. verify:: Recovery Action for Failures in Execution Management or State Management
      :id: VC_SWS_PHM_00105

      1. Report checkpoints from State Management process such that it leads to supervision failures detected by PHM daemon which should lead to transition of global supervision status of State Management to 'kStopped'
      2. Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in State Management process
      3. Report checkpoints from Execution Management process such that it leads to supervision failures detected by PHM daemon which should lead to transition of global supervision status of Execution Management to 'kStopped'
      4. Verify that the watchdog reaction was triggered by PHM daemon, due to supervision failures in Execution Management process


Configuration Parameters
------------------------

Configuration of recovery actions within `Platform Health Management`_ has one parameter:

`RecoveryNotification.recoveryNotificationTimeout`_: the maximum acceptable amount of time `Platform Health
Management`_ waits for an acknowledgment by State Management after sending the notification.


Multiple processes and multiple instances
=========================================

During the application deployment phase, a single `Supervised Entity`_ or a single `Health Channel`_ may be
instanciated several times: this happens for example when the same C++ object class representing a `Supervised Entity`_
or a `Health Channel`_ is explicitly instanciated inside the code or when the same executable containing the
`Supervised Entity`_ or the `Health Channel`_ is started/run multiple times. In such a case, each instance of the
`Supervised Entity`_ is individually supervised, each of them generating an instance of the `Local Supervision Status`_.

In order to identify the relevant instance of the `Supervised Entity`_ or `Health Channel`_, the reference to
meta-model name of the specific instance is used. This can be done by a call to the function


.. code-block::

   ara::core::InstanceSpecifier (StringView metaModelIdentifier);

that is defined in the `Autosar Adaptive Platform`_ Core specification [`DOC_SWS_2d_AdaptivePlatformCore`_]. The
parameter ``metaModelIdentifier``  is actually a meta-model related string in the syntax ``<shortname
context1>/<shortname context2>/.../<shortname contextN>/<shortname of PortPrototype>`` , where the shortname of the
Port Prototype corresponds to the Port representing the `Supervised Entity`_ or `Health Channel`_ in the meta-model.

.. _`Example of multiple instance of the same Supervised Entity`:

.. figure:: img/multi-instance.png

   Example of multiple instance of the same Supervised Entity

Figure `Example of multiple instance of the same Supervised Entity`_ shows an example of a single `Supervised Entity`_
(called ``SE_A`` \ ) belonging to a unique SW Component (\ ``SWCompontent_X``  in the example). ``SWComponent_X``  is
instanciated explicitly twice in the same process (\ ``Process 1`` \ ) and another time in a different
process/application (\ ``process 2`` \ ). In such a case, three instances of the Port Prototype representing the
`Supervised Entity`_ are created.

.. _`Example for Instance Specifier and context`:

.. figure:: img/InstanceSpecifier_example.png

   Example for Instance Specifier and context

Figure `Example for Instance Specifier and context`_ shows a more complex example to demonstrate multiple levels of
context. In the figure, all RPortPrototypes shown are referring to PHM `Supervised Entity`_ interface. ``<shortname
context1>``  is the short name of the executable. The other contexts, i.e. ``<shortname context2>``  to ``<shortname
contextN>`` , represent the different levels of composition. See [`DOC_SWS_2d_AdaptivePlatformCore`_] for details on the
syntax of Instance Specifier.

Using the naming and composition presented in figure `Example for Instance Specifier and context`_, the following
strings are possible instance specifiers:

- exe0/RootSWCP_0/SwComponentPrototype_10/SwComponentPrototype_0/RPort_0
- exe0/RootSWCP_0/SwComponentPrototype_10/SwComponentPrototype_0/RPort_1
- exe0/RootSWCP_0/SwComponentPrototype_10/SwComponentPrototype_1/Rport_y
- exe0/RootSWCP_0/SwComponentPrototype_10/SwComponentPrototype_2/RPort_0
- exe0/RootSWCP_0/SwComponentPrototype_10/SwComponentPrototype_2/RPort_1
- exe0/RootSWCP_0/SwComponentPrototype_3/RPort_0
- exe0/RootSWCP_0/SwComponentPrototype_3/RPort_1


Functional cluster life-cycle
=============================


Startup
-------

The startup behavior of `Platform Health Management`_ functional cluster will be specified in a future release.


Shutdown
--------

Using *ara::core::Deinitialize*, all functional clusters with direct ARA interfaces can be shut down. When `Platform
Health Management`_ functional cluster is shut down, all configured supervisions are terminated. It is the integrators
responsibility to make correct use of the shutdown mechanism. Details for ensuring safe execution are given in
[`DOC_EXP_2d_AdaptivePlatformInterfacesGuidelines`_].

