************************
Functional specification
************************


Functional Overview
===================

This section presents black-box functional overview of the `Health Monitoring`_. It does not define any requirements
nor details on the functionality.


Functional Interfaces
---------------------

The `Health Monitoring`_ supervises the execution of a configurable number of `Supervised Entity`_ and it also
supervises their `Health Status`_. When it detects a violation of the configured temporal and/or logical constraints on
program execution or a violation of the configured health constraints, it triggers the appropriate error handlers.
`Health Monitoring`_ controls also the Watchdogs correspondingly, see Figure `Scope of Health Monitoring`_.

.. _`Scope of Health Monitoring`:

.. figure:: img/HM_OverallFlow.png

   Scope of `Health Monitoring`_

The `Health Monitoring`_ function can be split as a daisy chain. Each `Health Monitoring`_ instance has the same
interface to `Supervised Entity`_, Error handling and Watchdog. In addition, the interface between the instances of
`Health Monitoring`_ is standardized as well - it carries the results of `Health Monitoring`_ as well as "raw data"
(Checkpoint IDs, Health Status together with necessary context information). Each instance adds some context-specific
data to `Checkpoint`_ (e.g. process/task id).

In the example below (Figure `Scope of Health Monitoring Daisy Chain example`_\ ), there are three instances of `Health
Monitoring`_, each having different usage scenarios.

.. _`Scope of Health Monitoring Daisy Chain example`:

.. figure:: img/HM_OverallFlowDaisyChain.png

   Scope of `Health Monitoring`_ Daisy Chain example

The data exchanged between `Health Monitoring`_ instances is configurable.

These are known use cases for `Health Monitoring`_ instances:

- The first instance is typically the same process/executable/application as the `Supervised Entity`_.
- Further instance(s) can be realized as services/daemons on the microcontroller
- Further or final instance can be realized on a remote machine.

A `SystemHealthMonitor`_ is responsible for combining health information of different platforms and calculate `Health
Indicator`_\ s on different abstraction levels. These `Health Indicator`_\ s can then be used within the platform for
stabilizing the system or enhancing services with some kind of Health of Service. The `SystemHealthMonitor`_ is defined
as a platform agnostic component which could be deployed anywhere in the system.


Basic concepts - `Supervised Entity`_, `Checkpoint`_, `Graph`_, `Supervision Mode`_
-----------------------------------------------------------------------------------

The `Health Monitoring`_ supervises the execution of software. The logical units of supervision are `Checkpoint`_ that
belong to `Supervised Entity`_. There is no fixed relationship between `Supervised Entity`_ and the architectural
building blocks software, but typically a `Supervised Entity`_ may represent one software component.

The `Checkpoint`_ and transitions between the `Checkpoint`_ form a Graph. The `Checkpoint`_ of a graph can belong to
the same `Supervised Entity`_ or to different `Supervised Entity`_.

.. sw_req:: Supervision across supervised entities
   :id: ASWS_HM_00460
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The `Health Monitoring`_ shall supervise graphs with checkpoints belonging to the same or different `Supervised
   Entity`_.

   (`RS_HM_09242`_, `RS_HM_09249`_)

   .. verify:: Supervision within different supervised entities
      :id: VC_ASWS_HM_00460

      1. Configure initial, transition and final checkpoints in 2 different supervised entities.
      2. Configure a Logical Supervision using the configured checkpoints.
      3. Verify that logical transition can be supervised normally.

.. sw_req:: Supervision across preempted supervised entities
   :id: ASWS_HM_00461
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      DD_SUPERVISED_ENTITY_BUFFERS,
      SC_BOSCH_VRTE_SAF_IFAPPL

   The `Health Monitoring`_ shall simultaneously supervise graphs of `Supervised Entity`_ preempted by other `Supervised
   Entity`_.

   (`RS_HM_09243`_, `RS_HM_09249`_)

   .. verify:: Supervision within different priorities
      :id: VC_ASWS_HM_00461

      1. Configure initial, final and transition checkpoints in 2 supervised entities running on the same cpu core.
      2. Configure a logical supervision for each SupervisedEntity.
      3. Report checkpoints to satisfy each logical supervision simultaneously to trigger preemption of the two processes.
      4. Verify that both graphs are correctly supervised despite the preemption.

A `Graph`_ may have one or more initial `Checkpoint`_ and one or more final `Checkpoint`_. Any sequence of starting
with any `Initial Checkpoint`_ and finishing with any `Final Checkpoint`_ is correct (assuming that the checkpoints
belong to the same `Graph`_\ ). After the final `Checkpoint`_, any initial `Checkpoint`_ can be reported.

At runtime, `Health Monitoring`_ verifies if the configured Graphs are executed. This is called `Logical Supervision`_.
`Health Monitoring`_ verifies also the timing of `Checkpoint`_ and transitions. The mechanism for periodic
`Checkpoint`_ is called `Alive Supervision`_ and for aperiodic `Checkpoint`_ it is called `Deadline Supervision`_.

The granularity of `Checkpoint`_ is not fixed by the `Health Monitoring`_. Few coarse-grained `Checkpoint`_ limit the
detection abilities of the `Health Monitoring`_. For example, for an application with only one `Checkpoint`_ the
`Health Monitoring`_ is only capable of detecting that this application (or one part of this application) is cyclically
running and check the timing constraints. In contrast, if that application has `Checkpoint`_ at each block and branch,
the `Health Monitoring`_ may also detect failures in the control flow of that application. Fine granularity of
`Checkpoint`_ causes a complex and large configuration of the `Health Monitoring`_.

`Health Monitoring`_ allows the definition of different `Supervision Mode`_\ s. Different behavior of supervision
functions can be configured for each `Supervision Mode`_.


Execution of Supervision Functions
----------------------------------

`Health Monitoring`_ offers `Alive Supervision`_, `Deadline Supervision`_, `Logical Supervision`_ and `Health Channel
Supervision`_. All supervision functions can be invoked independently.


.. _chap_3a_Alive_Supion__955657ec:

`Alive Supervision`_
^^^^^^^^^^^^^^^^^^^^

Periodic `Supervised Entity`_ have constraints on the number of times they are executed within a given time span. By
means of `Alive Supervision`_, The `Health Monitoring`_ checks periodically if the `Checkpoint`_ of a `Supervised
Entity`_ have been reached within the given limits. This means that `Health Monitoring`_ checks if a `Supervised
Entity`_ is run not too frequently or not too rarely.


.. _chap_3a_Deaine_Supion__d8b8b144:

`Deadline Supervision`_
^^^^^^^^^^^^^^^^^^^^^^^

Non-cyclic `Supervised Entity`_ have individual constraints on the timing between two `Checkpoint`_. By means of
`Deadline Supervision`_, `Health Monitoring`_ checks the time span of transitions between two Checkpoints (one Source
Checkpoint and one Target Checkpoint) of a Supervised Entity (for detection of early arrivals and delays), and elapsed
time after the Source Checkpoints (for detection of timeouts). This means that `Health Monitoring`_ checks if some
steps in a `Supervised Entity`_ take a time that is within the configured minimum and maximum limits.


.. _chap_3a_Logcal_Supion__91da44de:

`Logical Supervision`_
^^^^^^^^^^^^^^^^^^^^^^

`Logical Supervision`_ is a fundamental technique for checking the correct execution of embedded system software.
Please refer to the safety standards (IEC 61508 or ISO26262) when `Logical Supervision`_ is required. `Logical
Supervision`_ focuses on control flow errors, which cause a divergence from the valid (i.e. coded/compiled) program
sequence during the error-free execution of the application. An incorrect control flow occurs if one or more program
instructions are processed either in the incorrect sequence or are not even processed at all. Control flow errors can
lead to data corruption, microcontroller resets, or fail-silence violations.

For the control flow graph this implies that every time the `Supervised Entity`_ reports a new `Checkpoint`_, it must
be verified that there is a transition configured between the previous `Checkpoint`_ and the reported one.


.. _chap_3a_Detion_of_Supion_Status__1616e013:

Determination of Supervision Status
-----------------------------------

Based on the results of the Alive, Deadline and Logical Supervision functions, the `Local Supervision Status`_ of
`Supervised Entity`_ and a `Global Supervision Status`_ is calculated. Each status is determined by a state machine.

The `Local Supervision Status`_ is calculated for each `Supervised Entity`_ and a `Global Supervision Status`_ is
calculated based on the `Local Supervision Status`_ of all `Supervised Entity`_.


Rule Processing
^^^^^^^^^^^^^^^

Based on the results of supervision functions, `Health Monitoring`_ determines the corresponding reaction.


Watchdog Control
^^^^^^^^^^^^^^^^

`Health Monitoring`_ controls the hardware watchdog. When the `Supervised Entity`_ are not correctly evaluated due to a
programming error or memory failure in the watchdog protocol itself, it may still happen that the watchdog protocol
erroneously sets the triggering condition and no watchdog reset will be caused. Therefore, it may be needed to use
`Supervised Entity`_ and `Checkpoint`_ (or some other internal supervision mechanism) within watchdog protocol itself,
while avoiding recursion in watchdog protocol.


Error Handling
^^^^^^^^^^^^^^

Depending on the `Local Supervision Status`_ of each `Supervised Entity`_ and on the `Global Supervision Status`_, the
`Health Monitoring`_ initiates mechanisms to recover from supervision failures. These range from notifying a central
error handler to a global reset of the ECU.


Functional Decomposition
------------------------

The `Health Monitoring`_ has the following logical steps:

#. Execution of all Supervision Functions - see `Execution of Supervision Functions and Determination of Supervision
   Results`_
#. Determination of Supervision Status - see :ref:`Determination of Supervision
   Status<sec_3a_determination_2d_of_2d_supervision_2d_status>`

The behavior of `Health Monitoring`_ is mode-dependent (see description of supervision mode in `Basic concepts -
Supervised Entity, Checkpoint, Graph, Supervision Mode`_ and [`DOC_RS_2d_RSHealthMonitoring`_]).

.. _`Main functions of Health Monitoring`:

.. figure:: img/HM_InternalFlow.png

   Main functions of `Health Monitoring`_

The Alive, Deadline and Logical Supervision mechanisms supervise each `Supervised Entity`_. A `Supervised Entity`_ may
have between one and three mechanisms enabled. Based on the results from each of enabled mechanisms, the status of the
`Supervised Entity`_ (called Local Status) is computed.

When the status of each `Supervised Entity`_ is determined, then based on each `Local Supervision Status`_, the status
of all `Supervised Entity`_ is determined (called `Global Supervision Status`_\ ).

Based on the results of Supervisions Functions (correct/incorrect), the Local Status of each `Supervised Entity`_ is
determined by means of the `Local Supervision Status`_ state machine.

Based on `Local Supervision Status`_ of each `Supervised Entity`_, the `Global Supervision Status`_ is determined by
means of `Global Supervision Status`_ state machine.

Based on the `Global Supervision Status`_, the error handling and watchdog handling take place.


Execution of Supervision Functions and Determination of Supervision Results
===========================================================================

`Supervised Entity`_ are the units of supervision for the `Health Monitoring`_. Each `Supervised Entity`_ (\
`SupervisedEntity`_\ ) can be supervised by a different supervision function or a combination of them.

The following three supervision functions are executed at this stage:

- `Alive Supervision`_ (see `sec_3a_AliveSupervision`_\ )
- `Deadline Supervision`_ (see `sec_3a_DeadlineSupervision`_\ )
- `Logical Supervision`_ (see `sec_3a_LogicalSupervision`_\ )

Each of three Supervision Functions results with a list of Results of Supervision Function for each `Supervised
Entity`_ (\ `SupervisedEntity`_\ ) (highlighted in Blue on Figure `Main functions of Health Monitoring`_\ ), where each
Result is either correct or incorrect.

At `Health Monitoring`_ initialization, all the Results are set to correct. This means that for every `Supervised
Entity`_ (\ `SupervisedEntity`_\ ) there are three partial results (one from `Alive Supervision`_, one from `Deadline
Supervision`_ and one from `Logical Supervision`_\ ).

In a given mode, each `Supervised Entity`_ (\ `SupervisedEntity`_\ ) may have zero, one or more `Alive Supervision`_ (\
`AliveSupervision`_\ ), each having one correct/incorrect result.

In a given mode, each `Supervised Entity`_ (\ `SupervisedEntity`_\ ) may have zero, one or more `Deadline
Supervision`_\ s (\ `DeadlineSupervision`_\ ), each having one correct/incorrect result.

In a given mode, each `Supervised Entity`_ (\ `SupervisedEntity`_\ ) may have zero, one or more `Logical Supervision`_\
s (\ `LogicalSupervision`_\ ) (i.e. graphs) configured, each having one correct/incorrect result.

In case there are zero active supervisions in a given mode, then Health Monitoring sees no EXPIRED local stati, so the
watchdog trigger condition can be invoked.


.. _chap_3a_Alive_Supion__5502e591:

`Alive Supervision`_
--------------------

The `Alive Supervision`_ (\ `AliveSupervision`_\ ) offers a mechanism to periodically check the execution reliability
of one or several `Supervised Entity`_. This mechanism supports a check of cyclic timing constraints of independent
`Supervised Entity`_.


`Alive Supervision`_ Configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`sec_3a_AliveSupervision`\ To provide `Alive Supervision`_ (\ `AliveSupervision`_\ ), the `Checkpoint`_\ s and their
timing constraints need to be configured. The simplest configuration for `AliveSupervision`_ is one `Checkpoint`_
without any transitions, as shown in Figure `Simplest Alive Supervision Checkpoint Configuration for a given
Supervision Mode`_\ )

.. _`Simplest Alive Supervision Checkpoint Configuration for a given Supervision Mode`:

.. figure:: img/AliveSingle.png

   Simplest `Alive Supervision`_ `Checkpoint`_ Configuration for a given Supervision Mode

Moreover, it is also possible to have more than one `Checkpoint`_ as shown in Figure `Multiple Checkpoint for Alive
Supervision in one SupervisedEntity for a given Supervision Mode`_\ )

.. _`Multiple Checkpoint for Alive Supervision in one SupervisedEntity for a given Supervision Mode`:

.. figure:: img/AliveMultiple.png

   Multiple `Checkpoint`_ for `Alive Supervision`_ in one `SupervisedEntity`_ for a given Supervision Mode

Each `Checkpoint`_ can have its own set of `AliveSupervision`_ Parameters. Transitions are not used by
`AliveSupervision`_. Although each `Checkpoint`_ has its own parameters, it is the `SupervisedEntity`_ for which status
is determined based on the frequency of `Checkpoint`_\ s.

The parameters of the `AliveSupervision`_ depend on the `Supervision Mode`_ and are defined per `Checkpoint`_ (and not
globally for the whole `SupervisedEntity`_\ ).

None, some, or all of the\ `Checkpoint`_\ s of a `SupervisedEntity`_ can be configured for `AliveSupervision`_ in a
given Mode. Moreover, in each Mode the `AliveSupervision`_ options of `Checkpoint`_\ s can be different.

The `ExpectedAliveIndications`_ (EAI) specifies the amount of expected alive indications from a given `Checkpoint`_,
within a fixed period of supervision cycles. The period length is defined by `AliveReferenceCycle`_.

An acceptable negative variation (\ `MinMargin`_\ ) and acceptable positive variation (\ `MaxMargin`_\ ) can be
configured.

The `Health Monitoring`_ has to support a configurable amount of independent `Supervised Entity`_.


`Alive Supervision`_ Algorithm
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

To send an Alive Indication, a `Supervised Entity`_ (\ `SupervisedEntity`_\ ) invokes the function `ReportCheckpoint`_,
which results with increment of an Alive Counter for the `Checkpoint`_.

The periodic examination of the Counter of each `Checkpoint`_ of a `SupervisedEntity`_ by the Health Monitoring happens
at every `AliveReferenceCycle`_.

The Alive Reference Cycle (see `AliveReferenceCycle`_\ ) is the property of an `AliveSupervision`_ of a `Checkpoint`_
in a given `Supervision Mode`_.

.. sw_req:: Examination of Alive Counter
   :id: ASWS_HM_00098
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      SC_BOSCH_VRTE_SAF_IFEXM
   :tags:
      UT_SUPERVISION-ALIVE

   The Health Monitoring shall perform for each `Alive Supervision`_ (\ `AliveSupervision`_\ ) configured in the active
   Mode, the examination of the Alive Counter of each `Checkpoint`_ of the `SupervisedEntity`_. The examination shall be
   done at the period `AliveReferenceCycle`_ of the corresponding `Alive Supervision`_ (\ `AliveSupervision`_\ ).

   (`RS_HM_09125`_, `RS_HM_09249`_)

   .. verify:: Alive Counter examination
      :id: VC_ASWS_HM_00098

      Unittest: Verify that alive supervision is evaluated at the of `AliveReferenceCycle` and alive counter reflects the correct number of reported checkpoints.
      Binary test: Verify that the evaluation of alive supervision is done at the `AliveReferenceCycle` that was configured for the active mode.
      Note: Mode Dependency aspect of the requirement is already verified by :need:`SWS_PHM_00241`

.. sw_req:: Alive Counter tolerance
   :id: ASWS_HM_00074
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_HEAL_CP_SUPERVISION,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   The Health Monitoring shall examine an Alive Counter by checking if it is within the allowed tolerance (Expected - Min
   Margin; Expected + Max Margin) (see `ExpectedAliveIndications`_, `MinMargin`_, `MaxMargin`_\ ).

   (`RS_HM_09125`_, `RS_HM_09249`_)

   .. verify:: Alive Counter tolerance
      :id: VC_ASWS_HM_00074

      1. For a supervised entity which has Alive Supervision configured, report the corresponding checkpoint
         for the configured AliveReferenceCycle.
      2. Check the reported alive counter against the configured Alive counter(ExpectedAliveIndications).
      3. If the counted Alive Indications is within the allowed tolerance(Expected - Min Margin; Expected + Max Margin),
         verify the Alive Supervision is set to correct (OK)".
      4. If the counted Alive Indications is not within the allowed tolerance(Expected - Min Margin; Expected + Max Margin),
         verify the Alive Supervision is set to incorrect-debouncing (FAILED).


If any `Checkpoint`_ of a `SupervisedEntity`_ fails the examination, then the result of `Alive Supervision`_ at this
`AliveReferenceCycle`_ for the `SupervisedEntity`_ is set to incorrect. Otherwise, it is set to correct.

.. sw_req:: Increment of Alive Counter
   :id: ASWS_HM_00075
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_DATA_LOSS_EVENT,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   On examination of the Alive Counter, if the result of Alive Supervision is determined to be incorrect then, counter for
   failed Alive Supervision reference cycles shall be incremented unless it exceeds (is not greater than) configured
   Failure Tolerance (see configuration parameter `FailedReferenceCyclesTolerance`_\ ).

   (`RS_HM_09163`_)

   .. verify:: Alive Counter maximum value
      :id: VC_ASWS_HM_00075

       1. At initialization, verify that Alive Supervision state is correct.
       2. Inject an Alive Supervision fault.
       3. Verify that Alive Supervision state is moved to incorrect-debouncing (FAILED).
       4. Repeat fault until the configured failure tolerance is reached.
       5. Verify that Alive Supervision state is still set to incorrect-debouncing (FAILED).
       6. Repeat fault one more time.
       7. Verify that Alive Supervision state is set to incorrect tolerance exceeded (EXPIRED).


.. sw_req:: Decrement of Alive Counter
   :id: ASWS_HM_00079
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_HEAL_CP_SUPERVISION,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-ALIVE

   On examination of the Alive Counter, if the result of Alive Supervision is determined to be correct then, counter for
   failed Alive Supervision reference cycles shall be decremented unless it is zero.

   (`RS_HM_09163`_)

   .. verify:: Alive Counter decrement
      :id: VC_ASWS_HM_00079

       1. At initialization, verify that Alive Supervision state is correct.
       2. Inject an Alive Supervision fault in 2 supervision cycles.
       3. Verify that Alive Supervision state is moved to incorrect-debouncing (FAILED).
       4. In next 2 supervision cycles ensure a correct Alive Supervision report.
       5. Verify Alive Supervision state debouncing to FAILED then to correct.

Health Monitoring only checks the Checkpoints that are configured for the current `Supervision Mode`_.

.. sw_req:: Ignore Alive Counter
   :id: ASWS_HM_00083
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_IFEXM

   The Health Monitoring shall not perform the examination of the Alive Counter of a `Checkpoint`_ if no corresponding
   `Alive Supervision`_ (\ `AliveSupervision`_\ ) is defined in the current `Supervision Mode`_.

   (`RS_HM_09125`_, `RS_HM_09249`_)

   .. verify:: Alive counter check only if configured
      :id: VC_ASWS_HM_00083

      1. For one supervised entity configure two Alive Supervisions: A1, A2.
      2. Configure 2 supervision modes:
         - Mode 1: Configure A1 to be active
         - Mode 2: Configure A2 to be active
      3. In mode 1 force A1 to fail.
      4. Verify that Alive Supervision A1 in state incorrect (EXPIRED).
      5. Restart the process in mode 2
      6. In mode 2 ensure that Alive Supervision A2 is correct (OK).
      7. Force the inactive Alive Supervision A1 to fail.
      8. Verify that inactive Alive Supervision A1 is in state DEACTIVATED.


.. _chap_3a_Deaine_Supion__e0739fe0:

`Deadline Supervision`_
-----------------------

`Deadline Supervision`_ (\ `DeadlineSupervision`_\ ) checks the timing constraints of non-cyclic `Supervised Entity`_.
In these `Supervised Entity`_, a certain event happens and a following event happens within a given time span. This
time span can have a maximum and minimum deadline (time window).


`Deadline Supervision`_ Configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`sec_3a_DeadlineSupervision`\ For every `DeadlineSupervision`_, two `Checkpoint`_\ s connected by a transition are
configured. The Deadline is attached to the transition from the Source `Checkpoint`_ to the Target `Checkpoint`_. The
simplest `DeadlineSupervision`_ configuration contains two `Checkpoint`_\ s and one transition, as shown in
Figure `Simplest Deadline Supervision Configuration for a given Supervision Mode`_\ )

.. _`Simplest Deadline Supervision Configuration for a given Supervision Mode`:

.. figure:: img/image010.png

   Simplest `Deadline Supervision`_ Configuration for a given Supervision Mode

More than one transition can be defined in a `SupervisedEntity`_. The transitions and the `Checkpoint`_\ s do not have
to form a closed graph. Since only the Source and the Target `Checkpoint`_\ s are considered by this Supervision
Function, there can be independent graphs, as shown in Figure `Multiple transitions for Deadline Supervision in one
Supervised Entity for a given Supervision Mode`_\ ). Moreover, the `Checkpoint`_\ s can be chained.

.. _`Multiple transitions for Deadline Supervision in one Supervised Entity for a given Supervision Mode`:

.. figure:: img/image011.png

   Multiple transitions for `Deadline Supervision`_ in one `Supervised Entity`_ for a given Supervision Mode

The configuration of `DeadlineSupervision`_ is similar to the one of `AliveSupervision`_.

The parameters of the `Deadline Supervision`_ (see `DeadlineSupervision`_\ ) depend on the Supervision Mode (\
`ModeDependentSettings`_\ ) and are defined for per a set of two `Checkpoint`_\ s. None, some, or all of the
`Checkpoint`_\ s of a `SupervisedEntity`_ can be configured for `DeadlineSupervision`_ in a given Mode.

A `DeadlineSupervision`_ is defined as a set of transitions with time constraints. A transition is defined as two
references to two `Checkpoint`_\ s, called Source `Checkpoint`_ and Target `Checkpoint`_ (see `DeadlineSupervision`_\
). A transition has minimum and maximum time `MinDeadline`_, `MaxDeadline`_.


`Deadline Supervision`_ Algorithm
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

When a Source `Checkpoint`_ (i.e. the Source `Checkpoint`_ referenced by the `CheckpointTransition`_, see
`DeadlineSupervision`_\ ) or a Target `Checkpoint`_ is reached, a `SupervisedEntity`_ invokes the function
`ReportCheckpoint`_, which will calculate the time expired between the Source Checkpoint and the Target Checkpoint.

The calculation is performed either at the occurrence of the Target `Checkpoint`_ or at the moment the elapsed time
after Source `Checkpoint`_ is above the maximum limit (\ `MaxDeadline`_\ ).

.. sw_req:: Min and MaxDeadline tolerance
   :id: ASWS_HM_00294
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS,
      DD_HEAL_CP_SUPERVISION,
      DD_SUPERVISION_EVALUATION
   :tags:
      UT_SUPERVISION-DEADLINE

   If the time difference between the Target `Checkpoint`_ and the Source `Checkpoint`_ is not within the minimum and the
   maximum limits (that is, the time difference is either less than `MinDeadline`_ or greater than `MaxDeadline`_\ ), then
   the result of `DeadlineSupervision`_ for this `SupervisedEntity`_ shall be defined as incorrect. Otherwise, it shall be
   defined as correct.

   (`RS_HM_09235`_, `RS_HM_09249`_)

   .. verify:: Min and MaxDeadline tolerance
      :id: VC_ASWS_HM_00294

      1. For a supervised entity which has Deadline Supervision configured, report its target checkpoint between the
         configured minimum and maximum deadlines (+/- tolerance defined in user manual), after reporting of source checkpoint.
      2. Verify that the Deadline Supervision status is set to correct.
      3. For a supervised entity which has Deadline Supervision configured, report its target checkpoint either before its
         minimum deadline OR after its maximum deadline (+/- tolerance defined in user manual), after reporting of source checkpoint.
      4. Verify that the Deadline Supervision status is set to incorrect.


.. sw_req:: Target checkpoint is not reached
   :id: ASWS_HM_00228
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      DD_CHECKPOINT_TIMESTAMPS
   :tags:
      UT_SUPERVISION-DEADLINE

   If the Target `Checkpoint`_ is not reached even though the time since reaching the Source Checkpoint has crossed the
   maximum limit (that is, the time elapsed since reaching Source Checkpoint is greater than `MaxDeadline`_\ ), then the
   result of `DeadlineSupervision`_ for this `SupervisedEntity`_ shall be defined as incorrect.

   (`RS_HM_09235`_, `RS_HM_09249`_)

   .. verify:: Target Checkpoint MaxDeadline
      :id: VC_ASWS_HM_00228

      1. For a supervised entity which has Deadline Supervision configured, report its target checkpoint after its
         maximum deadline period (+/- tolerance defined in user manual), after reporting of source checkpoint.
      2. Verify that the Deadline Supervision status is set to incorrect.


.. sw_req:: Source checkpoint reached twice
   :id: ASWS_HM_00229
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS
   :tags:
      UT_SUPERVISION-DEADLINE

   When a given Source `Checkpoint`_ is reached two or more times on or before the expiration of the maximum limit without
   reaching the corresponding Target `Checkpoint`_, this shall be considered as an error and the result of the
   `DeadlineSupervision`_ for this `SupervisedEntity`_ shall be considered as incorrect.

   (`RS_HM_09235`_, `RS_HM_09249`_)

   .. verify:: Source checkpoint reached twice
      :id: VC_ASWS_HM_00229

      1. For a supervised entity which has Deadline Supervision configured, report its source checkpoint consecutively
         for 2 or more times before its maximum deadline period.
      2. Verify that the Deadline Supervision status is set to incorrect.


.. sw_req:: Target checkpoint before source checkpoint
   :id: ASWS_HM_00354
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-DEADLINE

   When a given Target `Checkpoint`_ is reached before the occurrence of the corresponding Source `Checkpoint`_, the
   function ``ReportCheckpoint`` [SWS_HM_00447] shall ignore this `Checkpoint`_ and not update the result of the Deadline
   Supervision for the Supervised Entity.

   (`RS_HM_09235`_, `RS_HM_09249`_)

   .. verify:: Ignore target without source checkpoint
      :id: VC_ASWS_HM_00354

      1. For a supervised entity which has Deadline Supervision configured, report its target checkpoint before reporting
         its source checkpoint.
      2. Verify if the Deadline Supervision status is still correct.


This means also that it is not considered as an error by `DeadlineSupervision`_ if a given Target `Checkpoint`_ is
reached several times in a sequence.

.. sw_req:: Checkpoint is neither target nor source checkpoint
   :id: ASWS_HM_00299
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-DEADLINE

   For any reported `Checkpoint`_ that is neither a Source `Checkpoint`_ nor a Target `Checkpoint`_ , the function
   `ReportCheckpoint`_ shall ignore this `Checkpoint`_ and not update the result of the Deadline Supervision for the
   Supervised Entity.

   (`RS_HM_09235`_, `RS_HM_09249`_)

   .. verify:: deadline ignores irrelevant checkpoints
      :id: VC_ASWS_HM_00299

      1. For a supervised entity which has Deadline Supervision configured, ensure Deadline Supervision status is correct.
      2. For same supervised entity report any checkpoint which is not part of this Deadline Supervision.
      3. Verify that the Deadline Supervision status is not changed.
      4. Repeat same steps with Deadline Supervision is in status incorrect.


.. _chap_3a_Logcal_Supion__c859364e:

`Logical Supervision`_
----------------------

`Logical Supervision`_ checks if the code of `Supervised Entity`_ is executed in the correct sequence.


`Logical Supervision`_ Configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`sec_3a_LogicalSupervision`\ For every `Logical Supervision`_ (\ `LogicalSupervision`_\ ), there is a `Graph`_ of
`Checkpoint`_\ s connected by transitions. The `Graph`_ abstracts the behavior of the `SupervisedEntity`_. There is a 1
to 1 correspondence between a `Graph`_ and the `LogicalSupervision`_ container.

In addition, a `Checkpoint`_ shall belong to maximum one `Graph`_, overlapping `Graph`_ are not possible.

As an example for a `SupervisedEntity`_, let us consider the following code fragment, which contains the `Checkpoint`_\
s CP0-0 to CP0-6.

.. _`Example of Checkpoint`:

.. figure:: img/Checkpoints.png

   Example of `Checkpoint`_

This `SupervisedEntity`_ can be represented by the `Graph`_ shown in Figure `Example Control Flow Graph`_.

.. _`Example Control Flow Graph`:

.. figure:: img/WdgM_Example_Control_Flow_Graph.png

   Example Control Flow Graph

A more abstract view of the `SupervisedEntity`_ is given by the `Graph`_ shown in Figure `Abstracted Example Control
Flow Graph`_\ ), where the `Checkpoint`_ CP0-1 represents the complete while loop.

.. _`Abstracted Example Control Flow Graph`:

.. figure:: img/WdgM_Example_Control_Flow_Graph_Abstracted.png

   Abstracted Example Control Flow Graph

In a `Graph`_\ s, `Checkpoint`_\ s can belong to the same `SupervisedEntity`_ or to different `Supervised Entity`_, no
restriction is imposed. The transitions between `Checkpoint`_\ s in a `Graph`_ are dependent on the Supervision Mode.

The parameters of the `Graph`_\ s (see `LogicalSupervision`_\ ) are the transitions that are contained in a Supervision
Mode (see `ModeDependentSettings`_\ ). Each transition connects two `Checkpoint`_\ s. The `Checkpoint`_\ s exist
irrespective if they are connected by any transitions.


`Logical Supervision`_ Algorithm
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Immediately after initialization of the Health Monitoring, there has not yet been a `Checkpoint`_ reported, i.e. all
the `Supervised Entity`_ are passive. Each `Graph`_ is considered as inactive.

Each `Graph`_ represents one `LogicalSupervision`_, but it may spans across possibly several `Supervised Entity`_.
Assuming N `Graph`_\ s that cross a `Supervised Entity`_, this implies N results from the `LogicalSupervision`_ for the
`SupervisedEntity`_

.. sw_req:: Activity graph status is independent
   :id: ASWS_HM_00271
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The `Health Monitoring`_ shall maintain the activity status of each `Graph`_.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: Each graph status is independent from other graphs
      :id: VC_ASWS_HM_00271

      1. Configure 3 Logical Supervisions within same supervised entity.
      2. Force one Logical Supervision (= LS1) to fail.
      3. Verify that the status of LS1 is set to FAILED and others are still OK.
      4. Force another Logical Supervision (= LS2) to fail.
      5. Verify that the status of LS2 is set to FAILED, status of LS1 remain FAILED and the status of the 3rd is OK.


.. sw_req:: Logical Supervision initial status
   :id: ASWS_HM_00296
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOGICAL

   At the initialization, the Health Monitoring shall consider each `Graph`_ as inactive.

   .. verify:: Logical Supervision initial report can only be initial checkpoint.
      :id: VC_ASWS_HM_00296

      1. Configure Logical Supervision for a supervised entity.
      2. Initialize, verify that Logical Supervision status is correct.
      3. Report other checkpoint than initial checkpoint.
      4. Verify that Logical Supervision status is set to incorrect.
      5. Initialize again ensuring Logical Supervision status is correct.
      6. Report initial checkpoint.
      7. Verify that Logical Supervision status is still correct.


   (`RS_HM_09222`_, `RS_HM_09249`_)


Each `Graph`_ may have one or more Initial `Checkpoint`_\ s. Initial `Checkpoint`_\ s are `Checkpoint`_\ s with which a
`Graph`_ can start.

To notify reaching a `Checkpoint`_, a `SupervisedEntity`_ invokes the function `ReportCheckpoint`_, which results with
execution of `Logical Supervision`_ algorithm.

Because a `Checkpoint`_ can belong to only one `Graph`_, the function `ReportCheckpoint`_ is able to identify to which
`Graph`_ a `Checkpoint`_ belongs.

.. sw_req:: Function ReportCheckpoint identifies the graph
   :id: ASWS_HM_00295
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The function `ReportCheckpoint`_ shall identify to which one `Graph`_ a reached `Checkpoint`_ belongs.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: Graph can be identified by a reported checkpoint
      :id: VC_ASWS_HM_00295

      1. Configure 2 different Logical Supervisions for same supervised entity and running in parallel.
      2. Manipulate the status of every checkpoint individually.
      3. Check status if the Logical Supervisions individually.
      4. Verify that, ReportCheckpoint call only affects graph corresponding to reported checkpoint.


If a `Graph`_ is active, the function `ReportCheckpoint`_ checks for each new `Checkpoint`_ if the transition between
the stored `Checkpoint`_ and the newly reported `Checkpoint`_ is allowed.

.. sw_req:: Check if reported checkpoint belongs to a graph
   :id: ASWS_HM_00252
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      DD_SUPERVISED_ENTITY_BUFFERS,
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The function `ReportCheckpoint`_ shall verify if the reported `Checkpoint`_ belonging to a `Graph`_ is a correct one by
   the following checks:

   #. If the `Graph`_ of the reported `Checkpoint`_ is inactive, then:
      a. If the `Checkpoint`_ is an Initial `Checkpoint`_ (see `LogicalSupervision`_\ ), then the result of this `Logical
      Supervision`_ within the `SupervisedEntity`_ of the reported `Checkpoint`_ is correct, otherwise incorrect.

   #. Else if the `Graph`_ is active and all previously called Checkpoints of this `Graph`_ were called in the right
      sequence, then:
      a. If the reported `Checkpoint`_ is a successor of the stored `Checkpoint`_ within the `Graph`_ of the reported
      `Checkpoint`_ (this means there is a transition with `Source`_ and `Target`_\ ), then the result of this `Logical
      Supervision`_ for `SupervisedEntity`_ of the reported `Checkpoint`_ is correct, otherwise incorrect.

   #. Else (i.e. the `Graph`_ is active, but at least one Checkpoint in this `Graph`_ was previously called in a wrong
      sequence):
      a. The result of this Logical Supervision of the Supervised Entity keeps incorrect.

      The above requirement means that in case of an incorrect transition, the `SupervisedEntity`_ that is considered as
      erroneous is the one that reported the incorrect `Checkpoint`_.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: Reported checkpoint belongs to a graph
      :id: VC_ASWS_HM_00252

      1. Configure a Logical Supervision for a supervised entity.
      2. Report a checkpoint which is not an initial checkpoint.
      3. Check Logical Supervision to be incorrect.
      4. Reset the system.
      5. Report an initial checkpoints and n checkpoints in a correct sequence.
      6. Check Logical Supervision to be correct.
      7. Report a checkpoint different than all the next expected one.
      8. Check Logical Supervision to be incorrect.


If a `Checkpoint`_ is one of the initial `Checkpoint`_\ s of a `Graph`_, then the `Graph`_ is set as active.

Note that if a `Graph`_ contains multiple initial `Checkpoint`_\ s, either of them are allowed to be entered when the
`Graph`_ is inactive: when an initial Checkpoint is reported, the corresponding `Graph`_ becomes active, so another
initial Checkpoint is allowed only if a transition is configured from the first Checkpoint to the second one as a
`Graph`_ can have only one active checkpoint at a specific time.

.. sw_req:: Graph set as inactive after final checkpoint reported
   :id: ASWS_HM_00331
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOGICAL

   If the result of the `Logical Supervision`_ triggered by `ReportCheckpoint`_ is correct and the `Checkpoint`_ is
   defined as a final one, then the function `ReportCheckpoint`_ shall set `Graph`_ as inactive. After a final checkpoint,
   only initial checkpoints are possible.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: After final checkpoint only initial checkpoint possible
      :id: VC_ASWS_HM_00331

      Configure the Logical Supervision for a supervised entity.

      1. Report all graph checkpoints in correct sequence till final checkpoint.
      2. Ensure that Logical Supervision is in status correct.
      3. Report initial checkpoint.
      4. Verify that supervision status is still set to correct.
      5. Report initial checkpoint again.
      6. Verify that Logical Supervision status is set to incorrect.


.. sw_req:: Ignore not configured checkpoint
   :id: ASWS_HM_00297
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   For any reported `Checkpoint`_ that does not belong to any `Graph`_, the function `ReportCheckpoint`_ shall ignore it
   and not update the result of the `Logical Supervision`_ for the `SupervisedEntity`_.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: Checkpoints not in any graph are ignored
      :id: VC_ASWS_HM_00297

      1. Configure the Logical Supervision for a supervised entity.
      2. If the reported checkpoint does not belong to any graph, invoke the function ReportCheckpoint and
         verify if the result of the Logical Supervision for the SupervisedEntity is not updated.


This is because the checkpoint may be used by other Supervision Functions (Alive or Deadline).

.. sw_req:: Graph set as active by reported initial checkpoint
   :id: ASWS_HM_00273
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_SUPERVISION
   :tags:
      UT_SUPERVISION-LOGICAL

   If the function `ReportCheckpoint`_ determines that the result of the `Logical Supervision`_ for the given
   `Checkpoint`_ is true, and the `Checkpoint`_ is the initial one (see `LogicalSupervision`_\ ), then the `Graph`_
   corresponding to the `Checkpoint`_ shall be considered as active.

   (`RS_HM_09222`_, `RS_HM_09249`_)

   .. verify:: Graph activated by initial checkpoint
      :id: VC_ASWS_HM_00273

      Configure the Logical Supervision for a supervised entity.

      1. Report all graph checkpoints in correct sequence till final checkpoint.
      2. Verify that Logical Supervision status is correct.
      3. report checkpoint other than initial checkpoint.
      4. Verify that supervision status is incorrect.
      5. Ensure that supervision is set back to correct status and last checkpoint reported is final checkpoint.
      6. Report all graph checkpoints in correct sequence till final checkpoint.
      7. Report initial checkpoint.
      8. Verify that Logical Supervision status is correct.


.. _sec_3a_determination_2d_of_2d_supervision_2d_status:

Determination of Supervision Status
===================================

Based on the Supervision Results determined in section `Execution of Supervision Functions and Determination of
Supervision Results`_, the `Local Supervision Status`_ and `Global Supervision Status`_ (see `LocalSupervision`_ and
`GlobalSupervision`_\ ) is determined.


Determination of `Local Supervision Status`_
--------------------------------------------

The `Local Supervision Status`_ state machine determines the status of the `SupervisedEntity`_. This is done based on
the following:

#. Previous value of the `Local Supervision Status`_,
#. Current values of: result of `AliveSupervision`_\ s, result of `DeadlineSupervision`_\ s, result of
   `LogicalSupervision`_\ s involving `Checkpoint`_ corresponding to the `Supervised Entity`_.

Details of determination of Local Supervision status is Platform Specific. Hence, it is not described in this document.


Determination of `Global Supervision Status`_
---------------------------------------------

Based on the `Local Supervision Status`_ of all `Supervised Entity`_ of a software subsystem, the `Global Supervision
Status`_ is computed.

Details of determination of Global Supervision status is Platform Specific. Hence, it is not described in this document.


System Health Monitoring
========================

The previous chapters described Health Monitoring on platform level. In a distributed system using different platforms
AP, CP, Non-AUTOSAR, a global monitor is necessary for evaluating and sharing health information on a vehicle level.

A standardized format for `Health Indicator`_ will be introduced for sharing health information of platforms, features,
domains or even vehicles. These `Health Indicator`_ can either be used for platform level recovery actions, or to
enhance services with a Health of Service, similar to Quality of Service (QoS).

Abstract interfaces for System Health Monitor to local health monitors shall be specified, allowing platform agnostic
health management of several Adaptive, Classic and third-party platforms.


System Health Monitoring Architecture
-------------------------------------

The `SystemHealthMonitor`_ is intended for platform agnostic safety monitoring. For this reason the
`SystemHealthMonitor`_ is introduced as an abstract component according to AUTOSAR_TPS_AbstractPlatformSpecification. A
`SystemHealthMonitor`_ gathers health information of abstract `LocalHealthMonitor`_. These `LocalHealthMonitor`_ are
deployed on platform level and collect the health information of the platform itself. The `LocalHealthMonitor`_ on
platform level might be implemented as a client `SystemHealthMonitor`_ as seen in the
[`DOC_EXP_2d_SystemHealthMonitoring`_], or some functional cluster. The local information might include monitoring
results of Platform Health Monitor(in AP)/Watchdog Manager(in CP), State Manager(in AP)/Basic Software Mode Manager(in
CP) or hardware information e.g highTemp. Components like the State Manager are highly project specific and it can thus
not be fully standardized which information the `LocalHealthMonitor`_ reports.

.. _`Overview of Health Information exchange between different platforms`:

.. figure:: img/SHM_Overview.png

   Overview of Health Information exchange between different platforms

The collected information can be used to create a platform `Health Indicator`_, giving an overall estimation of the
platform health.

.. sw_req:: Local Health Indicator
   :id: ASWS_HM_00501
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   The `LocalHealthMonitor`_ shall create a platform `Health Indicator`_, based on the locally reported health information.

   (`RS_HM_09301`_, `RS_HM_09304`_, `RS_HM_09303`_)

   .. verify:: Health indicator status
      :id: VC_ASWS_HM_00501

      1. Configure system with multi global supervisions.
      2. Manipulate the global supervisions status by reportCheckpoint calls.
      3. Verify Health indicator reports corresponding status.

Information exchanged with SHM is considered safety relevant. Therefore, communication between SHM instance and local
monitors and between multiple SHM instances shall be cyclic. Safety mechanisms like E2E protection shall be used to
detect possible message loss, delay, alteration etc. The detectable errors depend on the chosen E2E profile and are
project specific. Cycle exchange of Health Indicators can be used as periodical heart beat, giving an indication on the
availability of the platforms and of SHM. A missed message means no confidence of correct behavior and should be
considered in `Health Indicator`_ determination on SHM side and for recovery action on platform level.

.. sw_req:: Cyclic health indicator
   :id: ASWS_HM_00502
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   The platform `Health Indicator`_ and the local health information shall be cyclically reported to the
   `SystemHealthMonitor`_.

   (`RS_HM_09309`_, `RS_HM_09303`_)

   .. verify:: Local health information are reported cyclically
      :id: VC_ASWS_HM_00502

      1. Using Binary test verify that Health indicator can reported cyclically.
      2. Ensure local health status is changed.
      3. Verify that local health status is updated in the next report cycle.


.. sw_req:: Local Health information updated cyclically
   :id: ASWS_HM_00509
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   The `Health Indicator`_ calculated by SHM shall be reported cyclically to subscribers.

   (`RS_HM_09309`_, `RS_HM_09310`_, `RS_HM_09303`_)

   .. verify:: Local health information are Updated cyclically
      :id: VC_ASWS_HM_00509

      1. Using Binary test verify that Health indicator can reported cyclically.
      2. Ensure local health status is changed.
      3. verify that local health status is updated in the next report cycle.

.. sw_req:: Local Health Indicator is E2E protected
   :id: ASWS_HM_00503
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   Information exchange between `LocalHealthMonitor`_ and `SystemHealthMonitor`_ shall be E2E protected.

   (`RS_HM_09302`_, `RS_HM_09303`_)

   .. verify:: E2E protection in HealthIndicator communication
      :id: VC_ASWS_HM_00503

      1. Emulate a Health indicator subscriber.
      2. Verify that Health indicator information are received by the subscribers.
      3. Ensure a data corruption for the exchanged information.
      4. Verify that fault is detected at receiver side.
      5. Ensure a data loss for exchanged information.
      6. Verify that data loss was detected at sender side.

.. sw_req:: System Health Indicator consolidates subsystems statuses
   :id: ASWS_HM_00504
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   The `SystemHealthMonitor`_ shall gather and evaluate health information of all `LocalHealthMonitor`_\ s in its
   subsystem. Together with `Health Indicator`_\ s of other `SystemHealthMonitor`_ the subsystem information can be used
   to create `Health Indicator`_ at a higher level of abstraction.

   (`RS_HM_09305`_, `RS_HM_09304`_, `RS_HM_09303`_)

   .. verify:: System Health Indicator evaluates subsystems' health status
      :id: VC_ASWS_HM_00504

      1. Configure system health monitor with multi subsystems.
      2. Report local health status of every subsystem.
      3. Ensure that SystemHealthIndicator evaluates according to reported statuses.
      4. Manipulate the reported local health indicators.
      5. Ensure that System Health Indicator changes accordingly.

As one `SystemHealthMonitor`_ poses the threat of a single point of failure for its subsystem, multiple
`SystemHealthMonitor`_ might receive the local health information, but only one of them should be actively calculating
and providing the `Health Indicator`_.

.. sw_req:: One Health Indicator per SystemHealthMonitor
   :id: ASWS_HM_00505
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   A dedicated/particular `Health Indicator`_ shall be provided by only one `SystemHealthMonitor`_ at a given point of
   time.

   (`RS_HM_09305`_, `RS_HM_09303`_)

   .. verify:: HealthIndicator corresponds to only one SystemHealthMonitor
      :id: VC_ASWS_HM_00505

      1. Configure system where same Local Health Indicator is reported to multiple System Health Monitors.
      2. Change the status of this Local Health Indicator.
      3. Ensure that only one System Health Monitor indicator changed accordingly.


Concept of Health Indicator
---------------------------

`Health Indicator`_\ s provide an evaluation metric of current system performance with regard to safety requirements.
Health information of safety monitors is analyzed and used to determine `Health Indicator`_\ s on different abstraction
levels. The `Health Indicator`_ is defined as a tuple of ID, Performance, Reliability, Timestamp and SubsystemState.
The Performance rates the performance with respect to malfunctioning behavior. Reliability evaluates how much to trust
the system due to uncertainties. SubsystemState is a system specific Health status of the Subsystem Sub = {sub\
:sub:`1`,..., sub\ :sub:`n`\ }. Different SubsystemStates are based on availability and availability requirements.
Health Indicators can be results of supervisions on hardware, software, user, or the vehicle's environment. Combining
monitoring results with well-defined safety properties, a corresponding health triple is determined. The three core
parameters of the Health Indicator are supposed to capture different safety aspects required by different safety
standards. The Degradation parameter is operating at the most abstract level. Only based on binary availability
indications an overall degradation state is determined. ISO-26262 [`DOC_ISO_2d_26262_2d_2_2e_0`_] and ISO-21448
[`DOC_ISO_2d_21448_2d_1`_] take further aspects into consideration than just the availability. ISO-26262 focuses on
hazards arising from malfunctioning of E/E Systems whereas SOTIF refers to hazards caused by performance limitations.
To this end, the scope of SOTIF demands including the vehicle's interaction with its environment, users, and other cars
to capture uncertainties introduced by them. To include ISO-26262 and SOTIF into the Health Indicator, the Performance
and Reliability parameters are used.

The timestamp can be used to store information when the HealthIndicator was created. A unique HealthIndicatorID shall
be used to distinguish `Health Indicator`_\ s and assign them to a specific subsystem (e.g feature,platform,domain).

`SystemHealthMonitor`_\ s can operate on different abstraction levels. Monitoring results on platform level can be
grouped on the level of functional features. Functional features might then be grouped in domains and all of this might
give an health indication for the vehicle. These abstraction levels are not standardized and just given as an example.
Each SystemHealthMonitor can handle multiple subsystems at different abstraction levels and thus provides multiple
HealthIndicators.

.. _`Example abstraction levels for Health Indicators`:

.. figure:: img/abstraction_levels.png

   Example abstraction levels for Health Indicators

`Health Indicator`_\ s of subsystems can be used to build `Health Indicator`_ on feature level. These can then be
combined to build `Health Indicator`_ on domain level and finally on vehicle level. Further explanation how these
`Health Indicator`_ could look like for their respective domain can be found in the EXP_SHM.

.. sw_req:: System Health Indicator is E2E protected
   :id: ASWS_HM_00506
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False

   Reporting of `Health Indicator`_ from SHM to subscribers shall be E2E protected.

   (`RS_HM_09308`_, `RS_HM_09303`_)

   .. verify:: E2E protection in system HealthIndicator communication
      :id: VC_ASWS_HM_00506

      1. Emulate a system Health indicator subscribers.
      2. Verify that Health indicator information are received by the subscribers.
      3. Ensure a data corruption for the exchanged information.
      4. Verify that fault is detected at receiver side.
      5. Ensure a data loss for exchanged information.
      6. Verify that data loss was detected at sender side.


Application interfaces
----------------------

For reporting the actual health information a standardized interface shall be used. The platform HealthIndicator can be
provided over the `HealthIndicatorInterface`_ and local health information over the `HealthInfoInterface`_. Local
health information can contain health information from functional clusters e.g. supervision results from PHM/SM or
external monitors (e.g voltage monitor). These interfaces are described as service interfaces in `Service Interfaces`_


Usage of HealthIndicators
-------------------------

`Health Indicator`_\ s can be used for directly exchanging health information of subsystems. Each consumer interested
in a specific `Health Indicator`_ can access it over the `HealthIndicatorInterface`_. Local platform managers (State
Manager/Basic Software Mode Manager) could use the HIs of other platforms to degrade their own platform or activate
backup functions, for platforms with bad health. This would allow decentralized system degradation across multiple
platforms. Similarly applications might want to know the HI of features providing them with input, in order to decide
whether to trust this information.
