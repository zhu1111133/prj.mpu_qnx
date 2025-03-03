.. _sect_3a_EMMachineStateManagement:

State Management
================


Overview
--------

`State Management`_ functional cluster defines the operational state of an `AUTOSAR Adaptive Platform`_, while `Execution Management`_ performs the transitions between different states.

The `Execution Manifest`_ allows to define in which states the `Modelled Process`_ have to run (see `DOC_TPS_2d_ManifestSpecification`_\ ). As mentioned before, a `Modelled Process`_ is an instance of an `Executable`_, which is part of an `Application`_. `State Management`_ mechanisms grant full control over the set of `Application`_ to be executed and ensures that `process`_ are only executed (and hence resources allocated) when actually needed.

Four different states are relevant for `Execution Management`_:

   - **Execution State**
      -- An Execution States characterizes the internal lifecycle of each started `process`_, see Section `Execution State`_

   - **Process State**
      -- `Process State`_ are managed by an `Execution Management`_ internal state machine. For details see Section `Process States`_.

   - **Machine State**
      -- see Section :ref:`Machine State<sec_3a_MachineState>`

   - **Function Group State**
      -- see Section :ref:`Function Group State<sec_3a_EMFunctionGroupState>`


An example for the interaction between these states will be shown in section Section `State Interaction`_.


.. _sec_3a_MachineState:

Machine State
-------------

`Execution Management`_ requires that at least one `Function Group`_ with the name ``"MachineFG"``  is configured for each `Machine`_. This `Function Group`_ has several mandatory states (see [:need:`SWS_EM_02250`]). Additional `Machine State`_ can be defined on a machine specific basis and are therefore not standardized.

The `Execution Manifest`_ defines the relation between processes and `Function Group State`_. Therefore it is possible to determine the set of executed processes for each `Function Group State`_. A `Function Group State`_ is modeled by means of :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>`, see [TPS_MANI_01330] [TPS_MANI_03145] and [TPS_MANI_03194].

In the API, a `Function Group`_ is represented by the class `ara::exec::FunctionGroup`_, see [:need:`SWS_EM_02263`] and a `Function Group State`_ by the class `ara::exec::FunctionGroupState`_, see [:need:`SWS_EM_02269`]. Class `ara::exec::StateClient`_ performs state management during the lifetime of a `Machine`_, see [:need:`SWS_EM_02275`].

`Machine State`_ (as well as other `Function Group State`_\ ) are requested by `State Management`_. The set of active states is significantly influenced by vehicle-wide events and modes. For details on state change management see Section `State Transition`_.

.. sw_req:: Machine States configuration
   :id: SWS_EM_01032
   :dng_id: 153133
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG

   `Execution Management`_ shall obtain the configuration of `Machine State`_ from `Function Group`_ ``"MachineFG"``  within the :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` with category `PLATFORM_CORE`_.

   (`RS_EM_00101`_)

   .. verify:: MachineFG is provided by machine manifest, and is linked to a Software Cluster with category PLATFORM_CORE.
      :id: VC_SWS_EM_01032

      MachineFG is provided by machine manifest; it is linked to a Software Cluster with category PLATFORM_CORE.

Please note that according to [constr_1788] there must be exactly one :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` with category `PLATFORM_CORE`_ on each machine.

The start-up sequence from initial state ``Startup``  to the point where `State Management`_, ``SM`` , requests the initial running machine state ``StateXYZ``  is illustrated in Figure `Start-up Sequence -- from Startup to initial running state StateXYZ`_.

.. _`Start-up Sequence -- from Startup to initial running state StateXYZ`:

.. figure:: img/Sequence_Startup_to_Initial_Driving_State.png

   Start-up Sequence -- from ``Startup``  to initial running state ``StateXYZ``

An arbitrary state change sequence to machine state ``StateXYZ``  is illustrated in Figure `State Change Sequence -- Transition to machine state StateXYZ`_. Here, on receipt of the state change request, `Execution Management`_ terminates running `process`_ and then starts `process`_ active in the new state before confirming the state change to `State Management`_.

.. _`State Change Sequence -- Transition to machine state StateXYZ`:

.. figure:: img/Sequence_Transition_to_Machine_State_StateXYZ.png

   State Change Sequence -- Transition to machine state ``StateXYZ``


.. _sec_3a_MSStartup:

Startup
^^^^^^^

.. sw_req:: Machine State Startup
   :id: SWS_EM_02250
   :dng_id: 198923
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_EM_FULL

   `Execution Management`_ shall cease `AUTOSAR Adaptive Platform`_ startup if the *Startup* state is not configured for `Function Group`_ ``"MachineFG"`` .

   (`RS_EM_00101`_)

   .. verify:: The state manager is able to request MachineState::Startup.
      :id: VC_SWS_EM_02250

      The state manager is able to request MachineState::Startup.

      When the MachineState::Startup is not configured, then the exm will not startup succesfully.

There are multiple possible strategies after cessation; halting (e.g. in an endless loop), aborting (e.g. resetting ECU through watchdog), etc. The choice is implementation-specific.

.. sw_req:: Self initiation of Machine State Startup transition
   :id: SWS_EM_01023
   :dng_id: 153139
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   `Execution Management`_ shall self initiate the state transition to the *Startup* `Machine State`_.

   (`RS_EM_00101`_)

   .. verify:: all Processes configured into the MachineState::Startup state are auto-started at startup, after all internal resources are initialized; MachineState::Startup is reached after some time.
      :id: VC_SWS_EM_01023

      all Processes configured into the MachineState::Startup state are auto-started at startup, after all internal resources are initialized; MachineState::Startup is reached after some time.

Please note that for `Machine State`_ transitions, the requirements of section Section `State Transition`_ apply.

.. sw_req:: Machine State Startup Completion
   :id: SWS_EM_02241
   :dng_id: 153141
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   Upon conclusion of the initial (self initiated) `Machine State`_ transition to the *Startup* state, `Execution Management`_ shall notify `State Management`_ about the result of the initial transition (using `SWS_EM_02279.ara::exec::StateClient::GetInitialMachineStateTransitionResult`_\ )

   (`RS_EM_00101`_)

   .. verify:: ExM is started and notifies StM that Machine State has been reached.
      :id: VC_SWS_EM_02241

      ExM is started and notifies StM that Machine State has been reached.

Please note that the notification in [:need:`SWS_EM_02241`] is not done via broadcast message but has to be requested by `State Management`_ via the `SWS_EM_02279.ara::exec::StateClient::GetInitialMachineStateTransitionResult`_ API.

The function `SWS_EM_02279.ara::exec::StateClient::GetInitialMachineStateTransitionResult`_ retrieves the result of the Machine State's initial transition to the Startup state. After the Startup state is reached (as described by [:need:`SWS_EM_02241`]) `Execution Management`_ does not initiate any further `Function Group State`_ changes (this includes `Machine State`_\ ). Instead such changes are requested by `State Management`_ and then performed by `Execution Management`_.

`Execution Management`_ will be controlled by other software entities and should not execute any `Function Group State`_ changes on its own (with one exception: [:need:`SWS_EM_01023`]). This creates some expectations towards system configuration. The specification expects that `State Management`_ will be configured to run in every `Machine State`_ (this includes *Startup*, ``Shutdown``  and ``Restart`` \ ) [SWS_SM_CONSTR_00001]. Above expectation is needed in order to ensure that there is always a software entity that can introduce changes in the current state of the `Machine`_. If (for example) system integrator doesn't configure `State Management`_ to be started in *Startup* `Machine State`_, then `Machine`_ will never be able transit to any other state and will be stuck forever in it. This also applies to any other `Machine State`_ that doesn't have `State Management`_ configured.


Shutdown/Restart
^^^^^^^^^^^^^^^^

`Execution Management`_ does not perform shutdown/restart of the `Machine`_ to avoid embedding project-specific behavior within `Execution Management`_. Instead a project-specific actor is expected to provide a mechanism to shutdown/restart the `Machine`_, such as, a standalone process that is configured to be started by `Execution Management`_ during transition to the ``Shutdown``  / ``Restart``  `Machine State`_ or a process started in ``Startup``  `Machine State`_ that waits for a signal before shutting down the `Machine`_. This approach enables the control of both WHEN and HOW shutdown/restart occurs to be managed in a project-specific manner. See `DOC_TPS_2d_ManifestSpecification`_ [constr_1618] and [constr_1619].

Requirements [:need:`SWS_EM_02241`] and [:need:`SWS_EM_01023`] dictate a dependency by `Execution Management`_ on the presence of the ``Startup``  `Machine State`_ and [TPS_MANI_01330] mandates configuration of ``Startup``  and ``Shutdown``  / ``Restart``  `Machine State`_. However there is no equivalent requirement on ``Shutdown``  or ``Restart``  `Machine State`_ as their omission does not prevent `Execution Management`_ from starting. Therefore, the response by `Execution Management`_ to this misconfiguration is implementation-specific.

A request to `Execution Management`_ to change the current `Machine State`_ to either Shutdown or Restart is handled the same as any other `Function Group`_ state change request. From the point of view of `Execution Management`_ all `Function Group`_\ s are independent and therefore changes to them, can be applied without any side effects.

However, from the point of view of `State Management`_, where knowledge of the dependencies between different Function Groups exist this may not be true. AUTOSAR assumes that `State Management`_ will requests ``"MachineFG"``  Shutdown or Restart when it's valid to do so; see `DOC_SWS_2d_StateManagement`_ for advice on how to orchestrate shutdown of the `Machine`_.

Please note it is system integrator's responsibility to carefully consider when system shutdown / restart should be requested because all `process`_ which are still running will not be terminated by `Execution Management`_, which means that they will not be able to persist their data.

As mentioned in Section :ref:`Startup<sec_3a_MSStartup>`, AUTOSAR assumes that `State Management`_ will be configured to run in Shutdown and Restart. State transition is not a trivial system change and it can fail for a number of reasons - in which case `State Management`_ should remain alive to report errors and wait for further instructions. Please note that the purpose of entering the Shutdown or Restart state is to shutdown or restart the `Machine`_ (this includes `State Management`_\ ) in a clean manner.

.. sw_req:: MachineFG.Off handling
   :id: SWS_EM_02549
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   `Execution Management`_ shall refuse a request to change ``"MachineFG"``  `Function Group State`_ to ``Off``  with error `ara::exec::ExecErrc.kInvalidTransition`_.

   (`RS_EM_00101`_)

   .. verify:: the MachineFG Off shall never be accepted as a valid state transition.
      :id: VC_SWS_EM_02549

      Whenever the MachineFG startup was reached, if a state trasition requests the off state, that request shall be rported as an invalid transition.


.. _sec_3a_EMFunctionGroupState:

Function Group State
--------------------

If there is a group of `Application`_ installed on the machine, it will be useful to have ability of controlling them coherently. For that very reason the concept of `Function Group`_ was introduced to `AUTOSAR Adaptive Platform`_.

Each `Function Group`_ has its own set of `process`_ and set of states called `Function Group State`_. Each `Function Group State`_ defines which `process`_ shall be started when `State Management`_ requests `Function Group State`_ activation from `Execution Management`_.

The `Function Group`_ mechanism is very flexible and is intended as a tool used to start and stop `process`_ of `Application`_. System integrator can assign `process`_ to a `Function Group State`_ and then request it by `State Management`_. For details on state change management see Section `State Transition`_.

A `Modelled Process`_ may not be assigned to more than one `Function Group`_ [constr_1688]. To see why this constraint is required consider the contrary a `Modelled Process`_ mapped to two states in two `Function Group`_. The `Modelled Process`_ is now running in the two states and a `Function Group State`_ transition in either state would require the `process`_ to be terminated. This termination would violate the integrity of the second `Function Group State`_ and hence the constraint exists to prevent this situation.

In general, `Machine State`_ (see Section :ref:`Machine State<sec_3a_MachineState>`\ ) are used to control machine lifecycle (startup/shutdown/restart) and `process`_ of platform level `Application`_, while other `Function Group State`_ individually control `process`_ which belong to groups of functionally coherent user level `Application`_. Please note that this doesn't mean that all `process`_ of platform level `Application`_ have to be controlled by `Machine State`_.

Figure `State dependent process control`_ shows an example of state change sequence where several `process`_ reference `Machine State`_ and `Function Group State`_ of two additional `Function Group`_ **FG1** and **FG2**. For simplicity, only the three static `Process State`_ ``Idle`` , ``Running`` , and ``Terminated``  are shown for each process.

.. _`State dependent process control`:

.. figure:: img/FunctionGroupStates.png

   State dependent process control

- `process`_ **A** references the `Machine State`_ ``Startup`` . It is a `Self-terminating Process`_, i.e. it terminates after executing once.
- `process`_ **B** references `Machine State`_ ``Startup``  and ``Running`` . It depends on the termination of `process`_ **A**, i.e. an `Execution Dependency`_ has been configured, as described in Section :ref:`Execution Dependency<sub_3a_Execution_20_Dependency>`
- `process`_ **C** references `Machine State`_ ``Running``  only. It terminates when `Machine State`_ ``Diagnostics``  is requested by `State Management`_.
- `process`_ **D** and **E** references `Function Group State`_ ``FG1:Running``  only and there is no `Execution Dependency`_ configured between them. `Execution Management`_ will start and terminate them in an arbitrary order (e.g. in parallel if possible).
- `process`_ **F** references ``FG2:Running``  and ``FG2:Fallback`` . It has different startup configurations assigned to the two states, therefore it terminates at the state transition and starts again, using a different startup configuration.

System design and integration should ensure that enough resources are available on the machine at any time, i.e. the added resource consumption of all `process`_ which reference simultaneously active states should be considered.

.. sw_req:: Function Group configuration
   :id: SWS_EM_01107
   :dng_id: 153163
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   `Execution Management`_ shall obtain configuration of the `Function Group`_ from the `Processed Manifest`_ to set-up the `Function Group`_ specific state management.

   (`RS_EM_00101`_)

   .. verify:: The ExM reads in a configuration that originates from the Machine Manifest and sets up Function Groups accordingly.
      :id: VC_SWS_EM_01107

      The ExM reads in a configuration that originates from the Machine Manifest and sets up Function Groups accordingly.

A proper system configuration requires that each `process`_ references in its `Execution Manifest`_ one or more `Function Group State`_ (which can be `Machine State`_\ ) of the same `Function Group`_. If a `process`_ doesn't reference any `Function Group State`_ it will never be started, for more details please refer to [:need:`SWS_EM_01066`] and chapter `State Transition`_ State Transition.

.. sw_req:: Function Group State
   :id: SWS_EM_01013
   :dng_id: 153165
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   `Execution Management`_ shall support the execution of a specific `Modelled Process`_, depending on the current `Function Group State`_ and on information provided in the `Execution Manifest`_.

   (`RS_EM_00101`_)

   .. verify:: For a specific ARXML machine/execution manifest config:
      :id: VC_SWS_EM_01013

      For a specific ARXML machine/execution manifest config:
      ExM is started with Process A being configured in a specific FG and FG state. When ExM changes to this state, the process is started correctly.

Each `Modelled Process`_ is assigned to one or several startup configurations (\ :ref:`StartupConfig<ARMetaClass_StartupConfig>`\ ), which each can define the startup behavior in one or several `Function Group State`_ (including `Machine State`_\ ). For details see `DOC_TPS_2d_ManifestSpecification`_. By parsing this information from the `Execution Manifest`_, `Execution Management`_ can determine which `Modelled Process`_ need to be launched if a specific `Function Group State`_ is entered, and which startup parameters are valid.

.. sw_req:: process start-up configuration
   :id: SWS_EM_01033
   :dng_id: 153167
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_CFGLDR

   To enable a `Modelled Process`_ to be launched in multiple `Function Group State`_, `Execution Management`_ shall be able to configure the `process`_ started on every `Function Group State`_ change based on information provided in the `Execution Manifest`_.

   (`RS_EM_00009`_, `RS_EM_00101`_)

   .. verify:: A Process is configured with different startup configurations in in different FG-states. When the FG-state is changed, the Process is stopped and started with the deviation configuration.
      :id: VC_SWS_EM_01033

      A Process is configured with different startup configurations in in different FG-states. When the FG-state is changed, the Process is stopped and started with the deviation configuration.

      A Process is configured with identical startup configuration in in different FG-states. When the FG-state is changed, the Process remains running.


.. sw_req:: Misconfigured process - assigned to more than one Function Group
   :id: SWS_EM_02254
   :dng_id: 198915
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_LDR

   During a `Function Group State`_ transition, any `process`_ involved that references states from more than one `Function Group`_, shall cause EM to perform following actions:

   #. Stop the `Function Group State`_ transition, so `State Management`_ can decide how to proceed.
   #. Log event if needed
   #. Set the current `Function Group State`_ to `Undefined Function Group State`_.
   #. Report `ara::exec::ExecErrc.kFailed`_ in the `SWS_EM_02278.ara::exec::StateClient::SetState`_ interface to indicate that the State change request cannot be fulfilled.
   #. Report the `StartupConfig.executionError`_ configured for requested `Function Group State`_ via the `SWS_EM_02542.ara::exec::StateClient::GetExecutionError`_ interface.

   (`RS_EM_00101`_)

   .. verify:: It is not possible to configure several states for one process
      :id: VC_SWS_EM_02254

      It is not possible to configure several states for one process

Please note AUTOSAR doesn't support the possibility of assigning a single `process`_ to more than one `Function Group`_, see `DOC_TPS_2d_ManifestSpecification`_ ([constr_1688]).

.. sw_req:: Off States
   :id: SWS_EM_01110
   :dng_id: 153169
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   Each `Function Group`_ (including the `Function Group`_ ``"MachineFG"`` \ ) has an ``Off``  State which shall be used by `Execution Management`_ as initial `Function Group State`_, if no other state was requested.

   (`RS_EM_00101`_)

   .. verify:: EXM shall verify proper configuration from FunctionGroups
      :id: VC_SWS_EM_01110

      After EXM parses the configuration, the presence of the Off state from each FunctionGroup shall be verified. Moreover when initializing the FunctionGroup, the default state should be Off. Exception: MachineFG, since it will automatically start a state transition towards Startup FunctionGroupState.

Please note that [:need:`SWS_EM_01110`] and [:need:`SWS_EM_01023`] together define the very first `Function Group`_ state transition after the power up. When `Execution Management`_ starts it performs `Machine State`_ transition from the ``"Off"``  state (the initial state) to the ``"Startup"``  state.

The ``"Off"``  state is mandatory [TPS_MANI_03195] and must not have `Modelled Process`_ mapped [constr_3424].

`process`_ reference in their `Execution Manifest`_ the states in which they want to be executed. A state can be any `Function Group State`_, including a `Machine State`_. For details see `DOC_TPS_2d_ManifestSpecification`_, especially "State-dependent Startup Configuration" chapter and "Function Groups" chapter.

The arbitrary state change sequence as shown in Figure `State Change Sequence -- Transition to machine state StateXYZ`_ applies to state changes of any `Function Group`_ - just replace ``"MachineFG"``  by the name of the `Function Group`_. On receipt of the state change request, `Execution Management`_ terminates no longer needed `process`_ and then starts `process`_ active in the new `Function Group State`_ before confirming the state change to `State Management`_. For details see Section `State Transition`_.


State Interaction
-----------------

Figure `Interaction between states`_ shows a simplified example for the interaction between different types of states, after `State Management`_ functional cluster has requested different `Function Group State`_ . One can see the state transitions of the `Function Group`_ and the process and Execution States of one `process`_ which references one state of this `Function Group`_, ignoring possible delays and dependencies if several `process`_ were involved.

.. _`Interaction between states`:

.. figure:: img/StateOverview.png

   Interaction between states


State Transition
----------------

`State Management`_ can request to change one or several `Function Group State`_ (including the `Machine State`_\ ), using API described in Section `StateClient class`_. `SWS_EM_02278.ara::exec::StateClient::SetState`_ allows `State Management`_ to request several `Function Group State`_ changes in parallel. If `Machine State`_ change is required, the name of the `Function Group`_ passed shall be: ``"MachineFG"`` .

When Execution Management receives an `SWS_EM_02278.ara::exec::StateClient::SetState`_ request for a `Function Group`_ that is already under state transition, Execution Management shall cancel the ongoing state transition, by sending `ara::exec::ExecErrc.kCancelled`_ transition result to the requester, before accepting the new request, see [:need:`SWS_EM_02298`].

.. _`Example configuration for state transition`:

.. figure:: img/ExampleStateTransition.png

   Example configuration for state transition

Before we specify how internals of a state transition works, let's consider an example configuration illustrated in figure Figure `Example configuration for state transition`_. As we can see `Execution Dependency`_ that spans outside of a `Function Group`_ and moreover of a single `Function Group State`_ are forbidden. The dependency from `process`_ **B** (inside `Function Group`_ *FG_B*\ ) to `process`_ **A** (inside `Function Group`_ *FG_A*\ ) is forbidden, as it would introduce hidden dependencies between `Function Group`_ that are not visible to `State Management`_. If system configuration requires this kind of dependencies, please see `DOC_SWS_2d_StateManagement`_ for advice on how to configure them. Dependencies outside of a single `Function Group State`_ definition are forbidden, as they would result in starting a `process`_ that is not configured to run in the given ``State`` . For more information on `Execution Dependency`_ see chapter Section :ref:`Execution Dependency<sub_3a_Execution_20_Dependency>` ([:need:`SWS_EM_01001`] and [constr_1689]).

Please note that `process`_ **B** has different `Execution Dependency`_ in `Function Group State`_ ABC and `Function Group State`_ XYZ. This configuration requires existence of two different startup configurations (\ :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>`\ ), which in turns will mandate `process`_ **B** restart if `State Management`_ request `Function Group State`_ change from ABC to XYZ. This is enforced by [:need:`SWS_EM_02251`].

From the above we can conclude that each `Function Group`_ is a separate entity and state transition of one `Function Group`_ doesn't have side effects on another `Function Group`_. Please note that this is true from the point of view of `Execution Management`_ and may differ from the point of view of `State Management`_ (see `DOC_SWS_2d_StateManagement`_ if you need more information on this).

In the following requirements the `Execution Manifest`_ of a `Modelled Process`_ is the formal modelling of `process`_ startup behaviour and is implemented by means of the aggregation of meta-class :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` in the role :ref:`Process<ARMetaClass_Process>` ([TPS_MANI_01012]).

The term "the `process`_ references a ``State`` " indicates a `StateDependentStartupConfig.functionGroupState`_ that references an instance of :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` within the ``StartupConfig``  that is applicable for the `process`_ associated with the specific `Function Group State`_.

``CurrentState``  is the current (currently active) ``State``  of a `Function Group`_ for which the state transition was requested; or the current `Machine State`_ if the `Function Group`_ has ``"MachineFg"``  name. In short this is a `Function Group State`_ or `Machine State`_.

``RequestedState``  is the state that will become the ``CurrentState`` , once the state transition finishes successfully.

In other words ``CurrentState``  is the starting point of the transition, the list of the `process`_ that should be currently running inside the `Function Group`_ (please note the existence of `Self-terminating Process`_\ ). ``RequestedState``  is a destination point of the state transition, the list of the `process`_ that will be running inside of the `Function Group`_ once the state transition finishes successfully (please note the existence of `Self-terminating Process`_\ ).

``StartupConfig``  is a :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` that is aggregated in the role :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_ for a given `process`_.

State transition is a complicated process, however it is composed out of three simple logical steps:

- Terminate all `process`_ that are currently running and are not needed in the ``RequestedState``
- Restart all `process`_ that are currently running and have ``StartupConfig``  that differs between the ``CurrentState``  and the ``RequestedState``
- Start all `process`_ that are not running currently and are needed in the ``RequestedState``

Please see Section `Execution State`_ and Section `Process States`_ for more detail information on how `Execution Management`_ handles termination and start of `process`_ (restart is a sequence of termination and start).

.. sw_req:: State transition - termination behavior
   :id: SWS_EM_01060
   :dng_id: 153193
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT

   On state transition `Execution Management`_ shall request termination ([:need:`SWS_EM_01055`]) of each `process`_ that references the ``CurrentState``  in its `Execution Manifest`_, but does not reference the ``RequestedState``  and has a `Process State`_ different than \ :math:`\lbrack```Idle``  or ``Terminated`` \ \ :math:`\rbrack`.

   (`RS_EM_00101`_)

   .. verify:: On FG state change Process A, referenced in the current state but not in the RequestedState is terminated.
      :id: VC_SWS_EM_01060

      On FG state change Process A, referenced in the current state but not in the RequestedState is terminated.


.. sw_req:: State transition - restart behavior
   :id: SWS_EM_02251
   :dng_id: 198901
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT

   On state transition `Execution Management`_ shall terminate all `process`_ that reference the ``CurrentState``  in its `Execution Manifest`_, but references the ``RequestedState``  with different ``StartupConfig``  and have `Process State`_ different than \ :math:`\lbrack```Idle``  or ``Terminated`` \ \ :math:`\rbrack`.

   (`RS_EM_00101`_)

   .. verify:: The FG state is changed for FG with a Process that is running in both FG states but with different StartupConfigs. This process is terminated before the Fg state change is complete.
      :id: VC_SWS_EM_02251

      The FG state is changed for FG with a Process that is running in both FG states but with different StartupConfigs. This process is terminated before the Fg state change is complete.

Please note that [:need:`SWS_EM_02251`] only request a termination of `process`_, the start part will fall under [:need:`SWS_EM_01066`] requirement thus making the restart complete.

`Execution Management`_ monitors the time required by each `process`_ to terminate. The default value of the `process`_ termination timeout is defined by the system integrator in the `Machine Manifest`_, see [TPS_MANI_03151]. This value may be overwritten in the startup configuration of individual `process`_ by defining the termination timeout parameter in the `Execution Manifest`_, see [TPS_MANI_01278].

.. sw_req:: State transition - process termination timeout monitoring
   :id: SWS_EM_01065
   :dng_id: 153196
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT,
      SC_EXM_LOG

   `Execution Management`_ shall monitor the time required by the `process`_ to terminate (the time needed by the `process`_ to reach the ``Terminated``  `Process State`_\ ).

   (`RS_EM_00101`_)

   .. verify:: ExM monitors the time for each Process termination and is ablle to perform a reaction (e.g. SWS_EM_02255)
      :id: VC_SWS_EM_01065

      ExM monitors the time for each Process termination and is ablle to perform a reaction (e.g. SWS_EM_02255)

.. sw_req:: State transition - process termination timeout reaction
   :id: SWS_EM_02255
   :dng_id: 198898
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT

   In the event of a `process`_ termination timeout (defined by configuration :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.timeout`_\ ), `Execution Management`_ shall request the `Operating System`_ to forcibly terminate the underlying process.

   (`RS_EM_00101`_)

   .. verify:: A Process configured as "Termination Management by ExM" is not terminated upon ExM termination request. After timeout violation ExM initiated forced termination.
      :id: VC_SWS_EM_02255

      A Process configured as "Termination Management by ExM" is not terminated upon ExM termination request. After timeout violation ExM initiated forced termination.

On multi-process POSIX platforms, this could be achieved using a ``SIGKILL``  signal.

.. sw_req:: State transition - process termination timeout reporting
   :id: SWS_EM_02258
   :dng_id: 198896
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT,
      SC_EXM_LOG

   When the termination of a `process`_ resulted in the timeout, `Execution Management`_ shall log the event, if logging is activated.

   (`RS_EM_00101`_)

   .. verify:: A process termination timeout occurrs for Process A during a FG state change, and an error Code is reported to Statemanagement, stating FG state change cannot be fulfilled
      :id: VC_SWS_EM_02258

      A process termination timeout occurrs for Process A during a FG state change, and an error Code is reported to Statemanagement, stating FG state change cannot be fulfilled

`Execution Management`_ continues a state-transition even in the presence of non-terminating processes, since the target `Function Group State`_ will be reached as these processes will be killed (see [:need:`SWS_EM_02255`] and [:need:`SWS_EM_01060`]). Continuing in case of a timeout on termination assures in particular, that the `Function Group State`_ "Off" can always be reached (provided that a process termination on OS level is always successful).

This is different in case of processes that timeout during start-up (see [:need:`SWS_EM_02259`]): these processes cannot be forced to start and the `Function Group State`_ will not be reached.

.. sw_req:: State transition - start behavior
   :id: SWS_EM_01066
   :dng_id: 153198
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT

   On state transition `Execution Management`_ shall start all `process`_ that references the ``RequestedState``  in its `Execution Manifest`_ and have `Process State`_ that is \ :math:`\lbrack```Idle``  or ``Terminated`` \ \ :math:`\rbrack`.

   (`RS_EM_00101`_)

   .. verify:: On FG state change Process A (currently in state Idle or Terminated), not referenced in the current state but in the RequestedState is started by ExM
      :id: VC_SWS_EM_01066

      On FG state change Process A (currently in state Idle or Terminated), not referenced in the current state but in the RequestedState is started by ExM

`Execution Management`_ monitors the time required by each `process`_ to start. The start-up timeout is defined per `process`_ startup configuration by the system integrator in the `Execution Manifest`_, see [TPS_MANI_01277].

.. sw_req:: State transition - process start-up timeout monitoring
   :id: SWS_EM_02253
   :dng_id: 198893
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT,
      SC_EXM_LOG

   `Execution Management`_ shall monitor the time required by the `process`_ to start-up (the time between `Execution Management`_ requesting process creation from the operating system and the `process`_ successfully reporting the ``Running``  `Process State`_\ ).

   (`RS_EM_00101`_)

   .. verify:: State client is notified if configured value is exceeded
      :id: VC_SWS_EM_02253

      State client is notified if configured value is exceeded

`Execution Management`_ monitors the time required by each `process`_ to start. The value of the `process`_ start-up timeout is defined by the system integrator in the `Execution Manifest`_, see [TPS_MANI_03149]. Please note that startup time for `Non-reporting Process`_ is zero because `Non-reporting Process`_ immediately switch from `Process State`_ ``Idle``  to ``Running``  skipping the ``Starting``  state.

.. sw_req:: State transition - process start-up timeout reaction
   :id: SWS_EM_02260
   :dng_id: 198891
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_FGM

   In the event of a `process`_ start-up timeout (defined by configuration :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.timeout`_\ ), `Execution Management`_ shall attempt to restart the `process`_ up to `Process.numberOfRestartAttempts`_ times.

   (`RS_EM_00101`_)

   .. verify:: Process A started by ExM is terminated by OS after violation of startup timeout and a restart is attempted for the configured number of numberOfRestartAttempts if timeout occurence persists.
      :id: VC_SWS_EM_02260

      Process A started by ExM is terminated by OS after violation of startup timeout and a restart is attempted for the configured number of numberOfRestartAttempts if timeout occurence persists.

`process`_ start-up timeout is caused by a malfunction and therefore *Execution Management* requests termination of the `process`_ by the operating system (e.g. using ``SIGKILL`` \ ) rather than requesting termination through ``SIGTERM``  as the `process`_ is assumed to be in an erroneous state.

.. sw_req:: Effect on Execution Dependency
   :id: SWS_EM_02280
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_FGM

   A restart attempt according to [:need:`SWS_EM_02260`] shall not fulfill any terminated dependencies.

   (`RS_EM_00101`_)

   .. verify:: A restart of a process shall be seen as a "normal" start as many times as defined in numberOfRestartAttempts
      :id: VC_SWS_EM_02280

      If during starting of a process it has to be terminated and restarted by the Execution Management, during the termination of the process, no other dependent process shall be started. Since actually the process is still in "starting" phase.

.. sw_req:: State transition - process termination after start-up timeout reaction
   :id: SWS_EM_02310
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_FGM

   In case a `process`_ start-up timeout occurred after `Execution Management`_ attemted to restart the `process`_ `Process.numberOfRestartAttempts`_ times, `Execution Management`_ shall request the `Operating System`_ to terminate the underlying `process`_.

   (`RS_EM_00101`_)

   .. verify:: If the start-up timeeout occurs before the process reports kRuning, the Execution Management shall kill the process.
      :id: VC_SWS_EM_02310

      If the start-up timeeout occurs before the process reports kRuning, the Execution Management shall kill the process using SIGKILL.

.. sw_req:: State transition - process start-up timeout reporting
   :id: SWS_EM_02259
   :dng_id: 198890
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT,
      SC_EXM_LOG

   When the start-up of a `process`_ resulted in the timeout, `Execution Management`_ shall perform following actions:

   #. Stop the `Function Group State`_ transition, so `State Management`_ can decide how to proceed.
   #. log event, if logging is activated
   #. Set the ``CurrentState``  to `Undefined Function Group State`_.
   #. Report `ara::exec::ExecErrc.kFailed`_ in the `SWS_EM_02278.ara::exec::StateClient::SetState`_ interface to indicate that the State change request cannot be fulfilled.
   #. Report the configured `StartupConfig.executionError`_ via the `SWS_EM_02542.ara::exec::StateClient::GetExecutionError`_ interface.

   (`RS_EM_00101`_)

   .. verify:: A process start-up timeout occurs for Process A during a FG state change, and an error Code is reported to Statemanagement, stating FG state change cannot be fulfilled
      :id: VC_SWS_EM_02259

      A process start-up timeout occurs for Process A during a FG state change, and an error Code is reported to Statemanagement, stating FG state change cannot be fulfilled

.. sw_req:: Order of process start-up timeout reaction
   :id: SWS_EM_02312
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_FGM,
      SC_EXM_APL

   `Execution Management`_ shall perform the terminate reaction [:need:`SWS_EM_02310`] before reporting to `State Management`_ [:need:`SWS_EM_02259`].

   (`RS_EM_00101`_)

   .. verify:: After a timeout of a Process when starting is reached, the SIGKILL shall be send before informing State Management.
      :id: VC_SWS_EM_02312

      After a timeout of a Process when starting is reached, the SIGKILL shall be send before informing State Management.

When starting new `process`_, `Execution Management`_ is obligated to perform dependency resolution. When doing so it may came across a configuration where `process`_ B depends on `process`_ A, but `process`_ A needs to be restarted during state change. Another example is a configuration where `process`_ D depends on a `Self-terminating Process`_ C to be in `Process State`_ ``Terminated`` . `process`_ C has to be started and terminated in the requested `Function Group State`_ to fulfill D's `Execution Dependency`_. Please see Figure `Dependency resolution during state change`_ for more details.

.. _`Dependency resolution during state change`:

.. figure:: img/FunctionGroupStatesDependencies.png

   Dependency resolution during state change

.. sw_req:: Dependency resolution during state change
   :id: SWS_EM_02245
   :dng_id: 153201
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_APL,
      SC_EXM_STATE_CLIENT

   `Execution Management`_ shall perform `Execution Dependency`_ resolution against the `process`_ that are configured for ``RequestedState`` .

   (`RS_EM_00101`_)

   .. verify:: A Process that is in the RequestedState is checked for dependencies to other processes before getting started [with the resolving processes within the same FG]
      :id: VC_SWS_EM_02245

      A Process that is in the RequestedState is checked for dependencies to other processes before getting started [with the resolving processes within the same FG]

      A Process that is in the RequestedState is checked for inter-FG dependencies to other processes before getting started

Please note that [:need:`SWS_EM_02245`] doesn't bring new functionality to state transition. It merely ensures that [:need:`SWS_EM_02251`] and [:need:`SWS_EM_01066`] are performed on `process`_ A, before [:need:`SWS_EM_01066`] is performed on `process`_ B. If this order is not ensured then [:need:`SWS_EM_02245`] could not be satisfied as `process`_ A will be a `process`_ that is configured for ``CurrentState``  and not for ``RequestedState`` .

Description of `Function Group State`_ transition in this chapter may give impression that, it is required to first stop all `process`_ that are not needed in ``RequestedState`` , before you can start any of the `process`_ that are needed. Please note that this is not the case. Step by step approach of this chapter was chosen to introduce as much clarity as possible, when describing `Function Group State`_ transition. Implementers are free to parallelize as much steps (needed for state transition) as possible for a particular implementation.

`Execution Management`_ considers a state transition has been performed successfully when the following have occurred:

- Dependency resolution ([:need:`SWS_EM_02245`]) has identified `process`_ to start/stop
- All `process`_ expected to terminate have terminated ([:need:`SWS_EM_01060`])
- All started ([:need:`SWS_EM_01066`]) or restarted [:need:`SWS_EM_02251`]) `Reporting Process`_ have reported `ara::exec::ExecutionState.kRunning`_.

.. sw_req:: Actions on Completion State Transition
   :id: SWS_EM_01067
   :dng_id: 153206
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT

   On successful completion of a state transition, `Execution Management`_ shall set the ``CurrentState``  to the ``RequestedState``  and report success back to `State Management`_.

   (`RS_EM_00101`_)

   .. verify:: during a state transition:
      :id: VC_SWS_EM_01067

      during a state transition:
      - when all started processes reported "running"
      - and all stopped processes are exited

      then the SM (initiator) shall be notified (success).

.. sw_req:: Unexpected Termination of starting process during Function Group State transition
   :id: SWS_EM_02313
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   In case of `Unexpected Termination`_ during `process`_ startup ([:need:`SWS_EM_01066`]), `Execution Management`_ shall perform the following actions:

   #. Stop the `Function Group State`_ transition, so `State Management`_ can decide how to proceed.
   #. log event, if logging is activated
   #. Set the ``CurrentState``  to `Undefined Function Group State`_.
   #. Report `ara::exec::ExecErrc.kFailedUnexpectedTerminationOnEnter`_ in the `SWS_EM_02278.ara::exec::StateClient::SetState`_ interface to indicate that the State change request cannot be fulfilled.
   #. Report the configured `StartupConfig.executionError`_ via the `SWS_EM_02542.ara::exec::StateClient::GetExecutionError`_ interface.

   (`RS_EM_00101`_)

   .. verify:: The unexpected termination of a process is handle by Execution Management during state transition and informs State Management.
      :id: VC_SWS_EM_02313

      All the mentioned steps from the SWSs shall be performed by Execution Management when a started process stops unexpectedly during a state transition.

Please note that [:need:`SWS_EM_02313`] also applies to `Unexpected Self-termination`_.

.. sw_req:: Unexpected Termination of terminating process during Function Group State transition
   :id: SWS_EM_02314
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_FGM

   In case of `Unexpected Termination`_ during `process`_ termination ([:need:`SWS_EM_01060`],[:need:`SWS_EM_02251`]), `Execution Management`_ shall log the event, if logging is activated.

   (`RS_EM_00101`_)

   .. verify:: If a terminating process has an unexpected termination, it shall not be treated as state transition error.
      :id: VC_SWS_EM_02314

      During a state transition, when a terminating process does not terminates properly, the Execution Management shall log the termination but continue with the state transition, without informing the error to State Management.
      This requirement present one known deviation, which will be solved with PWI #38835.

If process B depends on the termination of process A during the startup phase of a `Function Group State`_ transition, [:need:`SWS_EM_01309`] (unexpected termination) applies: if a process dies before finishing its task, the `Function Group State`_ transition will be stopped and an error will be reported to `State Management`_.

.. sw_req:: StateClient usage restriction
   :id: SWS_EM_02297
   :dng_id: 198886
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG

   `StateClient`_ API shall return `ara::exec::ExecErrc.kCommunicationError`_ when invoked by a `process`_ with :ref:`Process<ARMetaClass_Process>`.\ `Process.functionClusterAffiliation`_ configured to anything else than STATE_MANAGEMENT.

   (`RS_EM_00101`_)

   .. verify:: A Process not configured with the role State Manager is not able to use the State Client Interface.
      :id: VC_SWS_EM_02297

      A Process not configured with the role State Manager is not able to use the State Client Interface.

If not protected `StateClient`_ can be used to destabilise `Machine`_, see Section `StateClient class`_ for more details.

