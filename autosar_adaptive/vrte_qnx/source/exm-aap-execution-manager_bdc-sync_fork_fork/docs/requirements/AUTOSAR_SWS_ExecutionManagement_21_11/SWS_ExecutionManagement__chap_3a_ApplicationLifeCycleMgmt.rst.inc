Process Lifecycle Management
============================


Execution State
---------------

*Execution States* characterizes the internal lifecycle of a `process`_. In other words, they describe it from the point of view of a `process`_ that is executed. The states visible to the `process`_ are defined by the `ara::exec::ExecutionState`_ enumeration, see [:need:`SWS_EM_02000`].

.. _`Execution States`:

.. figure:: img/ApplicationStates.png
   
   Execution States
   
The Execution State of a `process`_ is used by `Execution Management`_ to construct and maintain the `Process State`_ as described in Section `Process States`_. Execution State change notifications from a `process`_ result in `Process State`_ changes managed by `Execution Management`_. The Execution State and `Process State`_ are maintained separately so that there is no explicit dependency between a `process`_'s Execution State and `Execution Management`_'s `Process State`_. This allows future evolution of `Process State`_ without impacting the internal Execution State of the `process`_.

`Execution Management`_ considers `process`_ initialization complete when the `Process State`_ ``Running``  is reached whether this is achieved implicitly (by a `Non-reporting Process`_\ ) or explicitly through a `process`_ reporting its Execution State.

A `process`_ is required (see [:need:`SWS_EM_01004`]) to report `ara::exec::ExecutionState.kRunning`_ state using the `SWS_EM_02003.ara::exec::ExecutionClient::ReportExecutionState`_ [:need:`SWS_EM_02003`] method of class `ara::exec::ExecutionClient`_, see [:need:`SWS_EM_02001`]. It would typically report after the completion of its initialization, but before `Service Discovery`_ is completed. If the `process`_ were to report `ara::exec::ExecutionState.kRunning`_ only after `Service Discovery`_ completion, the non-deterministic delays may impact other `process`_, due to delays in resolution of `Execution Dependency`_.

.. sw_req:: Initiation of process termination
   :id: SWS_EM_01055
   :dng_id: 153038
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_EXCLT,
      SC_EXM_LOG,
      SC_EXM_APW
   
   `Execution Management`_ shall initiate `process`_ termination by sending the ``SIGTERM``  signal to the `process`_.
   
   (`RS_EM_00103`_)
   
   .. verify:: A to be terminated Process receives a SIGTERM signal
      :id: VC_SWS_EM_01055
      
      A to be terminated Process receives a SIGTERM signal
   
Note that from the perspective of `Execution Management`_, requirement [:need:`SWS_EM_01055`] only requests the initiation of the steps necessary for graceful termination under the control of the `process`_.

It is possible that a process that should be terminated according to [:need:`SWS_EM_01055`], e.g. during the handling of `Execution Dependency`_, is no longer alive. However, as `Execution Management`_ can determine the status of child processes it would thus not attempt to terminate a process that no longer exists.

`Execution Management`_ may send ``SIGTERM``  at any time, even before the `process`_ has reported `ara::exec::ExecutionState.kRunning`_ state and thus the `process`_ is still in the ``Initializing``  `Process State`_.

On receipt of ``SIGTERM`` , a `process`_ simply commences the actual termination.

During the ``Terminating``  state, the `process`_ is expected to save persistent data and free all internally used resources. The `process`_ indicates completion of the ``Terminating``  state by termination with exit status 0 (\ ``EXIT_SUCCESS`` \ ).

`Execution Management`_ as the parent `process`_ can detect termination of the child `process`_ and take the appropriate platform-specific actions such as processing execution dependencies that rely on the ``Terminated``  state and thus ensure that there is no overlap between these `process`_ when both are running.

.. sw_req:: Default value for StartupConfig.terminationBehavior
   :id: SWS_EM_01314
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_APL,
      SC_EXM_UTILS,
      SC_EXM_LOG
   
   `Execution Management`_ shall treat a `Modelled Process`_ without specified `StartupConfig.terminationBehavior`_ as a `process`_ that terminates only on request by `Execution Management`_.
   
   (`RS_EM_00103`_)
   
   .. verify:: Process shall be treated by default as non-self-terminating processes
      :id: VC_SWS_EM_01314
      
      A Process without defining at ARXML level its termination behavior, shall be seen by the Execution Management as non-self-terminating process.
   
.. sw_req:: Unexpected Termination of a process
   :id: SWS_EM_01309
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT,
      SC_EXM_LOG
   
   In case of `Unexpected Termination`_ outside a state transition resulting from previous request from `SWS_EM_02278.ara::exec::StateClient::SetState`_, `Execution Management`_ shall perform the following actions:
   
   #. log event, if logging is activated
   #. Set the `Function Group State`_ (of the `Function Group`_ to which the relevant `Modelled Process`_ was mapped) to `Undefined Function Group State`_.
   #. Call ``undefinedStateCallback``  defined by `ara::exec::StateClient`_.
   #. Report the configured `StartupConfig.executionError`_ via the `SWS_EM_02542.ara::exec::StateClient::GetExecutionError`_ interface.

   (`RS_EM_00103`_)
   
   .. verify:: After a successfull state transition, the unexpected termination of a process shall be handled as an error and informed State Management.
      :id: VC_SWS_EM_01309
      
      After a successfull state transition, the unexpected termination of a process shall be handled as an error and informed State Management.
   
Please note that [:need:`SWS_EM_01309`] also applies for `Unexpected Self-termination`_.

Correct *Execution State* reporting performed by `process`_ is a part of consistent behavior of `Execution Management`_.

.. sw_req:: Handling Execution State Running
   :id: SWS_EM_02243
   :dng_id: 153046
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_EXCLT

   
   `Execution Management`_ shall return `ara::exec::ExecErrc.kInvalidTransition`_ when a `process`_ reports Execution State `ara::exec::ExecutionState.kRunning`_ (using the method `SWS_EM_02003.ara::exec::ExecutionClient::ReportExecutionState`_\ ) and the `process`_ is not in `Process State`_ ``Starting`` .
   
   (`RS_EM_00103`_)
   
   .. verify:: When a Process makes multiple Running reports, the execution manager returns the error kInvalidTransition to the process.
      :id: VC_SWS_EM_02243
      
      When a Process makes multiple Running reports, the execution manager returns error kInvalidTransition to the process.
   
To prevent denial-of-service attacks on `Execution Management`_ an implementation could rate-limit acceptance of Execution State reports or could request the Operating System to terminate the underlying process. However such reactions are not standardized.

`Execution Management`_ differentiates between two types of `process`_: `Reporting Process`_ and `Non-reporting Process`_. `Reporting Process`_ are considered to be the normal form of `process`_ and `Non-reporting Process`_ are considered to be an exception.

`Non-reporting Process`_ can be used to support running `Executable`_ which have not been designed with the AUTOSAR Adaptive Platform in mind. For example, if an `Executable`_ is available as binary only, if it is not feasible to patch its source code or if the `Executable`_ is only used during development time.

The implicit transition to ``Running``  `Process State`_ is described by [:need:`SWS_EM_01402`]

In safety related systems the system designer has to use `Non-reporting Process`_ functionality with care. Such `process`_ will probably not provide safety critical functionality and will not be monitored by `Platform Health Management`_ but still they might influence other safety related `process`_ and therefore can introduce a safety risk. To isolate `Non-reporting Process`_ from safety critical parts :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` can be used (see Section `Resource Limitation`_\ ).

An attempt to report *Execution State* by a `Non-reporting Process`_ is considered an error by `Execution Management`_, see [:need:`SWS_EM_01403`].


Process States
--------------

`Process State`_ characterize the lifecycle of a `process`_ from the point of view of `Execution Management`_. In other words, `Process State`_ represent the `Execution Management`_ internal tracking of the *Execution States* (see Section `Execution State`_\ ) and hence there is no need for a standardized type. Note that each `process`_ is independent and therefore has its own `Process State`_. `Process State`_ is used by `Execution Management`_ to resolve Execution Dependencies, manage timeouts, etc.

.. _`process Lifecycle`:

.. figure:: img/process-States.png
   
   process Lifecycle
   
.. sw_req:: ExecutionClient usage restriction
   :id: SWS_EM_01401
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT, 
      SC_EXM_UTILS
   
   The `AUTOSAR Adaptive Platform`_ implementation shall only allow a `process`_ to report its own ExecutionState.
   
   (`RS_EM_00103`_)
   
   .. verify:: Child processes from Execution Management can report only its kRunning state.
      :id: VC_SWS_EM_01401
      
      The IPC mechanism shall assure that Processes spawned by the Execution Management can report only their own kRunning and not interfere with other process reports.
   
.. sw_req:: Idle Process State
   :id: SWS_EM_01002
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_APL,
      SC_EXM_LOG,
      SC_EXM_UTILS
   
   The ``Idle``  `Process State`_ shall be the `Process State`_ prior to creation of the `process`_ and to resource allocation.
   
   (`RS_EM_00103`_)
   
   .. verify:: Execution Management implementation follows the defined Process lifecycle.
      :id: VC_SWS_EM_01002
      
      Execution Management implementation follows the defined Process lifecycle.
   
.. sw_req:: Starting Process State
   :id: SWS_EM_01003
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_APL,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_APW
   
   The ``Starting``  `Process State`_ shall apply when the `process`_ has been created and resources have been allocated.
   
   (`RS_EM_00103`_)
   
   .. verify:: The Process state starting happens before kRunning is reported.
      :id: VC_SWS_EM_01003
      
      Verify via e.g. loggings that the Execution Management sets the Process to "Starting" right after its creation and allocation of resources, but before the kRunning is reported and the Process changes to Running.
   
.. sw_req:: Running Process State of Reporting Processes
   :id: SWS_EM_01004
   :dng_id: 153052
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_APL
   
   The ``Running``  `Process State`_ shall apply to a `Reporting Process`_ after it has reported `ara::exec::ExecutionState.kRunning`_ Execution State to `Execution Management`_.
   
   (`RS_EM_00103`_)
   
   .. verify:: The Running state canbe be verified by using the "RUNNING dependency" between Processes:
      :id: VC_SWS_EM_01004
      
      The Running state canbe be verified by using the "RUNNING dependency" between Processes:
      When a Process has completed its initialization (means reported kRunning), it shall resolve all Processes that have a "running" dependency to it.
   
.. sw_req:: Implicit Running Process State
   :id: SWS_EM_01402
   :dng_id: 198960
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_BASE,
      SC_EXM_LOG,
      SC_EXM_UTILS,
      SC_EXM_APL
   
   For `Non-reporting Process`_ the transition from ``Starting``  to ``Running``  `Process State`_ shall implicitly apply after `Execution Management`_ has allocated the required resources and created the run-time process.
   
   (`RS_EM_00103`_)
   
   .. verify:: A non reporting Process enter timeout (configured with a low timeout value) never fires.
      :id: VC_SWS_EM_01402
      
      A non reporting Process enter timeout (configured with a low timeout value) never fires.
   
.. sw_req:: Terminating Process State after Termination Request
   :id: SWS_EM_01404
   :dng_id: 198956
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_BASE,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_APW
   
   The ``Terminating``  `Process State`_ shall apply when `Execution Management`_ sent ``SIGTERM``  signal to the `process`_.
   
   (`RS_EM_00103`_, `RS_EM_00011`_)
   
   .. verify:: When SIGTERM is sent (process stop request), the logger prints a notification stating that the process is terminating.
      :id: VC_SWS_EM_01404
      
      When SIGTERM is sent (process stop request), the logger prints a notification stating that the process is terminating.
   
.. sw_req:: Terminated Process State
   :id: SWS_EM_01006
   :dng_id: 153055
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_APL, 
      SC_EXM_PRD_BASE
   
   The ``Terminated``  `Process State`_ shall apply after the `process`_ has terminated and the `process`_ resources have been freed.
   
   (`RS_EM_00103`_, `RS_EM_00011`_)
   
   .. verify:: The Terminated state can be verified by using the "TERMINATED dependency" between Processes:
      :id: VC_SWS_EM_01006
      
      The Terminated state can be verified by using the "TERMINATED dependency" between Processes:
      When a one-shot Process terminates, it shall resolve all Processes that have a "terminated" dependency to it.
      
      Additionally, If a Process crashes while it is running, an error shall be reported.
   
For [:need:`SWS_EM_01006`], `Execution Management`_ observes the exit status of all `process`_. The mechanism is implementation dependent but could, for example, use the POSIX ``waitpid()``  API.

From the resource allocation point of view, the ``Terminated``  `Process State`_ is similar to the ``Idle``  `Process State`_ -- there is no `process`_ running and no resources are allocated. However from the execution point of view, the ``Terminated``  `Process State`_ is different from ``Idle``  as it tells `Execution Management`_ that the `process`_ has already been executed, terminated and can be now restarted (if needed) as specified in [:need:`SWS_EM_01066`]. The distinction between `Process State`_ ``Idle``  and ``Terminated``  is relevant for resolving `Execution Dependency`_ to `Self-terminating Process`_ (see Section :ref:`Execution Dependency<sub_3a_Execution_20_Dependency>`\ ).


Startup and Termination
-----------------------


.. _sub_3a_Execution_20_Dependency:

Execution Dependency
^^^^^^^^^^^^^^^^^^^^

`Execution Management`_ can derive an ordering for the startup and termination of `process`_ within `State Management`_ framework based on the declared `Execution Dependency`_. This ensures that `Application`_ are started before dependent `Application`_ use the services that they provide and, likewise, that `Application`_ are shutdown only when their provided services are no longer required.

The `Execution Dependency`_, see [TPS_MANI_01041] and [constr_1606], are configured in the `Execution Manifest`_, which is created at integration time based on information provided by the `Application`_ developer. An `Execution Dependency`_ defines the provider of functionality required by a `process`_ necessary for that `process`_ to provide its own functionality. `Execution Management`_ ensures the dependent `process`_ are in the state defined by the `Execution Dependency`_ before the `process`_ defining the dependency is started.

User-level `Application`_ are expected to use the service discovery mechanisms of `Communication Management`_ as the primary mechanism for execution sequencing as this is supported both within a `Machine`_ and across `Machine`_ boundaries. Thus user-level applications should not rely on `Execution Dependency`_ unless strictly necessary. Which `process`_ are running depends on the current `Function Group State`_, including the `Machine State`_, see Section :ref:`State Management<sect_3a_EMMachineStateManagement>`. The integrator should ensure that all service dependencies are mapped to the State Management configuration, i.e. that all dependent `process`_ are running when needed.

In real life, specifying a simple dependency to a `process`_ might not be sufficient to ensure that the depending service is actually provided. Since some `process`_ shall reach a certain *Execution State* (see Section `Execution State`_\ ) to be able to offer their services to other `process`_, the dependency information shall also refer to `Process State`_ of the `process`_ specified as dependency. With that in mind, the dependency information may be represented as a pair like: *<process>.<processState>*. For more details regarding the `Process State`_ refer to Section `Process States`_.

The following dependency use-cases have been identified:

   - **Dependency on Running Process State** 
      In case `process`_ B has a simple dependency on `process`_ A, the ``Running``  `Process State`_ of `process`_ A is specified in the dependency section of `process`_ B's `Execution Manifest`_.
      
      When `process`_ B has a ``Running``  `Execution Dependency`_ to `process`_ A, then `process`_ B will only be started once the `process`_ A achieves ``Running``  `Process State`_.
      
   - **Dependency on Terminated Process State** 
      In case `process`_ D depends on `Self-terminating Process`_ C, the ``Terminated``  `Process State`_ of `process`_ C is specified in the dependency section of `process`_ D's `Execution Manifest`_.
      
      If `process`_ D has ``Terminated``  `Execution Dependency`_ on `process`_ C, then `process`_ D will only be started once `process`_ C reaches the ``Terminated``  state.
      
      A ``Terminated``  `Execution Dependency`_ specified on a non self-terminating `process`_ is considered to be a configuration error as this would indicate a dependency that can only be fulfilled at the next group transition [:need:`SWS_EM_CONSTR_0001`]
      

**Note:** No use-case has been identified for an `Execution Dependency`_ on other `Process State`_, i.e. ``Idle``  or ``Terminating`` , and therefore these are not supported for `Execution Dependency`_ configuration. See also [:need:`SWS_EM_CONSTR_1744`].

.. sw_req:: Definition of process state in the context of the ExecutionDependency
   :id: SWS_EM_CONSTR_1744
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: todo
   
   The target :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` referenced in the role :ref:`ExecutionDependency<ARMetaClass_ExecutionDependency>`.\ `ExecutionDependency.processState`_ shall fulfill the following conditions:
   
   - It shall be owned by a :ref:`ModeDeclarationGroup<ARMetaClass_ModeDeclarationGroup>` that is referenced by a :ref:`ModeDeclarationGroupPrototype<ARMetaClass_ModeDeclarationGroupPrototype>` (in the role `ModeDeclarationGroupPrototype.type`_\ ) that in turn shall be aggregated by a :ref:`Process<ARMetaClass_Process>`.
   - The `Referrable.shortName`_ of the :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` has either of the following values:

     - *Running*
     - *Terminated*


   (`RS_EM_00100`_)
   
   .. verify:: <VC Head> todo
      :id: VC_SWS_EM_CONSTR_1744
      
      <Verification criteria text> todo
   
.. sw_req:: Modeling execution dependency for the Terminated state
   :id: SWS_EM_CONSTR_0001
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: todo
   
   A *Terminated* :ref:`ModeDeclaration<ARMetaClass_ModeDeclaration>` referenced in the :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.executionDependency`_ shall only be allowed if the process referenced in the `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.executionDependency`_ has :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.terminationBehavior`_ set to `TerminationBehaviorEnum.processIsSelfTerminating`_.
   
   (`RS_EM_00100`_)
   
   .. verify:: <VC Head> todo
      :id: VC_SWS_EM_CONSTR_0001
      
      <Verification criteria text> todo
   
.. note::
   
   _`Execution_20_Dependency_20_Use_2d_case_20__2d__20_Startup`
   
   Consider a `process`_, \ :math:`DataLogger`, which has an `Execution Dependency`_ on another `process`_, \ :math:`Storage`. For startup this means \ :math:`DataLogger` has a `Execution Dependency`_ on \ :math:`Storage` so the latter is required to be started by `Execution Management`_ before \ :math:`DataLogger` so that \ :math:`DataLogger` can store its data.
   
`process`_ are only started by `Execution Management`_ if they reference a requested `Machine State`_ or `Function Group State`_, but not because of configured `Execution Dependency`_. `Execution Dependency`_ are only used to control a startup or terminate sequence at state transitions. Note that the scope of `Execution Dependency`_ resolution is limited to one `Function Group State`_ only (see [constr_1689] and [:need:`SWS_EM_02245`]).

.. sw_req:: Start Dependent processes
   :id: SWS_EM_01050
   :dng_id: 153065
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_APL
   
   During startup of a `process`_, `Execution Management`_ shall respect `Execution Dependency`_ by ensuring that any `process`_ upon which the `process`_ to be started depends have reached the requested `Process State`_ before starting the `process`_.
   
   (`RS_EM_00100`_)
   
   .. verify:: If a RUNNING dependency is configured between two processes, then the Process requiring the dependency shall be spawned when the resolving Processes reported "running".
      :id: VC_SWS_EM_01050
      
      If a RUNNING dependency is configured between two processes, then the Process requiring the dependency shall be spawned when the resolving Processes reported "running".
      
      If a TERMINATED dependency is configured between two processes, then the Process requiring the dependency shall be spawned when the resolving Processes has terminated.
   
The same `Execution Dependency`_ used to define the startup order are also used to define the termination order. However the situation is reversed as `Execution Management`_ is required to ensure that dependent `process`_ are terminated **after** the `process`_ to ensure that the services required remain available until no longer required.

.. sw_req:: Termination of processes
   :id: SWS_EM_01051
   :dng_id: 153067
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_APL
   
   During termination of a `process`_, `Execution Management`_ shall respect `Execution Dependency`_ by ensuring that any `process`_ upon which the `process`_ to be terminated depends are not terminated before termination of the `process`_.
   
   (`RS_EM_00100`_)
   
   .. verify:: If Processes are configured as dependent on each other, then the "resolving" Processes shall be terminated after the "dependent" Processes are terminated.
      :id: VC_SWS_EM_01051
      
      If Processes are configured as dependent on each other, then the "resolving" Processes shall be terminated after the "dependent" Processes are terminated.
   
.. note::
   
   _`Execution_20_Dependency_20_Use_2d_case_20__2d__20_Termination`
   
   Consider the same `process`_, \ :math:`DataLogger`, as above which has an `Execution Dependency`_ on another `process`_, \ :math:`Storage`. For termination the `Execution Dependency`_ indicates `Execution Management`_ is required to only terminate \ :math:`Storage` after \ :math:`DataLogger` so the latter can flush its data during termination.
   
Note that [:need:`SWS_EM_01051`] merely requires `Execution Management`_ to not terminate the dependent `process`_ before terminating a `process`_. It is not an error if the `process`_ has self-terminated so is not available to be terminated.

If no `Execution Dependency`_ are specified between two `process`_ then no order is imposed and they can be started or terminated in an arbitrary order.

.. note::
   
   _`Execution_20_Dependency_20_Use_2d_case_20__2d__20_Dependency_20_on_20_Self_2d_terminating_20_Process`
   
   Consider three `process`_:
   
   For startup this means `Execution Management`_ should start \ :math:`Storage` and wait till it reports `ara::exec::ExecutionState.kRunning`_, then `Execution Management`_ should start \ :math:`StorageConsistencyChecker` and wait till it terminates and only then start \ :math:`ConfigReader`. For termination the `Execution Dependency`_ indicates that `Execution Management`_ can terminate \ :math:`Storage` and \ :math:`ConfigReader` simultaneously because \ :math:`StorageConsistencyChecker` is already terminated and \ :math:`ConfigReader` does not have a direct dependency on \ :math:`Storage`. If \ :math:`ConfigReader` has to be terminated before \ :math:`Storage`, then this can be achieved by adding a direct `Execution Dependency`_ between \ :math:`ConfigReader` and \ :math:`Storage`.
   
The required dependency information is provided by the `Application`_ developer. It is adapted to the specific `Machine`_ environment at integration time and made available in the `Execution Manifest`_.

`Execution Management`_ parses the information and uses it to build the startup sequence to ensure that the required antecedent `process`_ have reached a certain `Process State`_ before starting a dependent `process`_ [:need:`SWS_EM_01050`].

.. sw_req:: Execution Dependency error
   :id: SWS_EM_01001
   :dng_id: 153117
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_APL,
      SC_EXM_UTILS,
      SC_EXM_CFGLDR
   
   If `Execution Management`_ needs to start `process`_ A that depends on another `process`_ B and `process`_ B is not part of the same `Function Group State`_ as `process`_ A, then Execution Management shall consider this as an Error and fail to start `process`_ A.
   
   (`RS_EM_00100`_)
   
   .. verify:: Process A is configured that it depends on another Process B and Process B is not part of the same Function Group State.
      :id: VC_SWS_EM_01001
      
      Process A is configured that it depends on another Process B and Process B is not part of the same Function Group State.
      Then Execution Management shall return an error (and fail to start Process A).
   
.. note::
   
   _`Execution_20_Dependency`
   
   Let assume that `process`_ \`\`A'' depends on the ``Running``  `Process State`_ of a `process`_ \`\`B''. At a `Machine State`_ transition, `process`_ \`\`A'' shall be started, because it references the new `Machine State`_. However, `process`_ \`\`B'' does not reference that `Machine State`_, so it is not started. Due to the `Execution Dependency`_ between the two `process`_, `process`_ \`\`A'' would never start running in the new `Machine State`_ because it waits forever for `process`_ \`\`B''. This is considered to be a configuration error and shall also cause run time error.
   
Please note that requirement [:need:`SWS_EM_01001`] effectively forbids any `Execution Dependency`_ that spans outside of a single `Function Group State`_ (or a `Machine State`_\ ) definition, see also [constr_1689]. This is done on purpose, as this kind of dependencies will introduce hidden dependencies between `Function Group`_ and they will not be visible to `State Management`_. If dependencies between `Function Group`_ need to be expressed (e.g. mapping software could have dependency on GPS software), then this should be done inside `State Management`_. For more information see `DOC_SWS_2d_StateManagement`_.

Unlike a `Reporting Process`_, a `Non-reporting Process`_ is in `Process State`_ ``Running``  directly after start. Regardless of whether the process has completed its initialization phase and is ready to offer its services or not. This means that ``Running``  `Execution Dependency`_ are immediately satisfied and thus do not achieve the original semantics when specified for a `Non-reporting Process`_ without further action.

This limitation can be overcome by introducing a `Companion Process`_, which acts as a representative of the `Non-reporting Process`_. The `Companion Process`_ waits for availability of the service provided by the `Non-reporting Process`_ and reports `ara::exec::ExecutionState.kRunning`_ to `Execution Management`_. The `process`_ which in fact need the services of the `Non-reporting Process`_ can be configured to be dependent on the `Companion Process`_. Please note that the ``Terminated``  `Execution Dependency`_ is not affected as `Execution Management`_ is informed by the `Operating System`_ when `Non-reporting Process`_ are ``Terminated`` . Please see Figure `Execution dependencies on Non-reporting Process`_ for more details.

.. _`Execution dependencies on Non-reporting Process`:

.. figure:: img/ExecutionDependenciesOnNonReportingProcess.png
   
   Execution dependencies on Non-reporting Process
   
- `Non-reporting Process`_ (and `Self-terminating Process`_\ ) **A** references ``FG1:Running`` . This process is started first (as it doesn't have any `Execution Dependency`_ configured) and automatically enters **Running** `Process State`_ as per [:need:`SWS_EM_01402`].
- `Companion Process`_ **B** is started after `Non-reporting Process`_ **A** (please note that **A** and **B** are also standard AUTOSAR `process`_\ ) enter **Running** state. `process`_ **B** can use project specific method to assess if `process`_ **A** is fully functional and signal this to `Execution Management`_ by reporting (or not) `ara::exec::ExecutionState.kRunning`_ state.
- `process`_ **C** is started when (and only when) `process`_ **B** enters **Running** `Process State`_ (i.e. reports `ara::exec::ExecutionState.kRunning`_\ ). Please note this `Execution Dependency`_ will work independently from reporting / non-reporting configuration of `process`_ **C**.
- `process`_ **D** has **Terminated** `Execution Dependency`_ configured on `Self-terminating Process`_ (and `Non-reporting Process`_\ ) **A**. As mentioned earlier this works out of the box (no special action needed here).


Arguments
^^^^^^^^^

`Execution Management`_ provides argument passing for a `process`_ containing one or more :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` in the role :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_. This permits different `process`_ to be started with different arguments.

.. sw_req:: Process Argument Passing
   :id: SWS_EM_01012
   :dng_id: 153074
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_LDR
   
   At the initiation of startup of a `process`_, the aggregated :ref:`ProcessArgument<ARMetaClass_ProcessArgument>` of the :ref:`StartupConfig<ARMetaClass_StartupConfig>` referenced by the :ref:`StateDependentStartupConfig<ARMetaClass_StateDependentStartupConfig>` shall be passed to the `process`_ by `Execution Management`_ based on [:need:`SWS_EM_01072`] and [:need:`SWS_EM_01078`].
   
   (`RS_EM_00010`_)
   
   .. verify:: All the Startup Parameter configured via ExmConfig.so shall be passed to Processes.
      :id: VC_SWS_EM_01012
      
      All the Startup Parameter configured via ExmConfig.so shall be passed to Processes.
      
      VRTE: The Startup Parameter configured via EcuCfg shall be passed to Processes.
   
Note that [:need:`SWS_EM_01012`] deliberately does not specify the OS mechanism used to start a `process`_, e.g. the ``exec`` -family based POSIX interface, as this is ultimately an implementation specific property.

The first argument passed by `Execution Management`_ is the name of the `Executable`_.

.. sw_req:: process Argument Zero
   :id: SWS_EM_01072
   :dng_id: 153076
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_LDR
   
   Argument 0 shall be set to name of the `Executable`_.
   
   (`RS_EM_00010`_)
   
   .. verify:: Reading argv[0] from the main() of a Process shall contain the exact name of the executable file with which it was configured.
      :id: VC_SWS_EM_01072
      
      Reading argv[0] from the main() of a Process shall contain the exact name of the executable file with which it was configured.
   
`Execution Management`_ supports passing arguments to a `process`_ in the same way that a shell passes command line arguments to a POSIX process. `Execution Management`_ assigns each :ref:`ProcessArgument<ARMetaClass_ProcessArgument>`.\ ``argument``  to an element in the ``argv[]``  array, starting at element index 1, and passes this to the `process`_ ``main()``  function. :ref:`ProcessArgument<ARMetaClass_ProcessArgument>` ordering is used to preserve the semantics of an ``(option, argument)``  pair such as \`\```-b value`` '', where the \`\```-b`` '' argument must precede the \`\```value`` '' argument. This method supports the short form and long form argument passing conventions typically used in POSIX environments.

.. sw_req:: Process Argument strings
   :id: SWS_EM_01078
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: 
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_CFGLDR
   
   :ref:`ProcessArgument<ARMetaClass_ProcessArgument>`.\ `ProcessArgument.argument`_ shall be passed to the `process`_ in order with the first :ref:`ProcessArgument<ARMetaClass_ProcessArgument>`.\ `ProcessArgument.argument`_ starting at Process Argument 1.
   
   (`RS_EM_00010`_)
   
   .. verify:: The configured arguments in the Execution Manifest of the process shall be properly passed to the spawned process.
      :id: VC_SWS_EM_01078
      
      The list of arguments defined in the ARXML files, are properly passed to the process at spawn time.
   
The order in which the defined :ref:`ProcessArgument<ARMetaClass_ProcessArgument>` are passed is defined by the ordered :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.processArgument`_ aggregation.


Environment Variables
^^^^^^^^^^^^^^^^^^^^^

`Execution Management`_ initializes environment variables for `process`_. `process`_ specific environment variables are configured in its `Execution Manifest`_. `Machine`_ specific environment variables are configured in the `Machine Manifest`_. During runtime environment variables are accessible via POSIX ``getenv()``  command.

.. sw_req:: process specific Environment Variables
   :id: SWS_EM_02246
   :dng_id: 153089
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_UTILS
   
   `Execution Management`_ shall prepare environment variables based on the configuration from :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.startupConfig`_.\ `StartupConfig.environmentVariable`_ and pass them during a `process`_ start.
   
   (`RS_EM_00010`_, `RS_AP_00130`_)
   
   .. verify:: All env var configured in the model location given in this req shall be accessable from the started Process via std posix methods.
      :id: VC_SWS_EM_02246
      
      All env var configured in the model location given in this req shall be accessable from the started Process via std posix methods.
   
.. sw_req:: Machine specific Environment Variables
   :id: SWS_EM_02247
   :dng_id: 153090
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_UTILS
   
   `Execution Management`_ shall prepare environment variables based on the configuration from :ref:`Machine<ARMetaClass_Machine>`.\ `Machine.environmentVariable`_ and pass them during a `process`_ start.
   
   (`RS_EM_00010`_, `RS_AP_00130`_)
   
   .. verify:: All env var configured in the model location given in this req shall be accessible from the started Process via std posix methods.
      :id: VC_SWS_EM_02247
      
      All env var configured in the model location given in this req shall be accessible from the started Process via std posix methods.
   
Please note that AUTOSAR meta model (see `DOC_TPS_2d_ManifestSpecification`_\ ) uses :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>` for environment variables definition ([TPS_MANI_01208] and [TPS_MANI_01209]). As explained there, the value (\ :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_\ ) can be omitted as a way of specifying environment variable with empty value.

.. sw_req:: Missing value from Environment Variable definition
   :id: SWS_EM_02249
   :dng_id: 153092
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_UTILS
   
   Whenever `Execution Management`_ finds environment variable definition, that has :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_ missing, it should use empty string as a value for this environment variable.
   
   (`RS_EM_00010`_, `RS_AP_00130`_)
   
   .. verify:: For a Process EnvVar the tag but not the value is defined.
      :id: VC_SWS_EM_02249
      
      For a Process EnvVar the tag but not the value is defined.
      The EnvVar is still created with an empty string as content.
   
.. sw_req:: Environment Variables precedence
   :id: SWS_EM_02248
   :dng_id: 153093
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: 
      SC_EXM_CFGLDR,
      SC_EXM_UTILS
   
   Whenever the same environment variable is configured within both the `Execution Manifest`_ and the `Machine Manifest`_ then `Execution Management`_ shall use the environment variable value from the `Execution Manifest`_.
   
   (`RS_EM_00010`_, `RS_AP_00130`_)
   
   .. verify:: A Process is configured with the same EnvVar name but different content in Machine Manifest and Execution Manifest and it is ensured, that the Execution Manifest definition is passed to the process, by reading out the EnvVar in the running Process
      :id: VC_SWS_EM_02248
      
      A Process is configured with the same EnvVar name but different content in Machine Manifest and Execution Manifest and it is ensured, that the Execution Manifest definition is passed to the process, by reading out the EnvVar in the running Process
   

Machine Startup Sequence
------------------------

`Execution Management`_ is the `AUTOSAR Adaptive Platform`_'s first process. When ready, `Execution Management`_ initiates the `Machine State`_ transition from the *Off* state (the default state before EM is started) to the *Startup* state ([:need:`SWS_EM_01023`], [:need:`SWS_EM_02250`]). During the transition, `Execution Management`_ requests startup of processes that exist in the *Startup* `Machine State`_.

After the necessary state transition conditions have been met (see Section `State Transition`_ and :ref:`Startup<sec_3a_MSStartup>`\ ), `Execution Management`_ reports `Machine State`_ *Startup* transition confirmation to `State Management`_ ([:need:`SWS_EM_02241`]). At that point, `Execution Management`_ hands over responsibility for `Function Group`_ state management (i.e. initiation of state change requests) to `State Management`_.

On a `Machine`_, which can be any group of resources, i.e. a physical environment, a virtualized environment over a hypervisor, or an OS-level virtualization (container), `Execution Management`_ is not necessarily the first process launched; Other processes needed by the system may exist, such as an `Operating System`_ init process, or an `Operating System`_ Micro-kernel user level processes like drivers, filesystem, etc. All of these processes might be started and managed outside of the context of the `AUTOSAR Adaptive Platform`_.

Please note that an `Application`_ consists of one or more `Executable`_. Therefore to launch an `Application`_, `Execution Management`_ starts `process`_ as instances of each `Executable`_.

.. sw_req:: Startup order
   :id: SWS_EM_01000
   :dng_id: 153097
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_CFGLDR
   
   The startup order of the platform-level `process`_ shall be determined by `Execution Management`_ based on `Machine Manifest`_ and `Execution Manifest`_ information.
   
   (`RS_EM_00100`_)
   
   .. verify:: Dependencies configured between Processes shall be applied at startup.
      :id: VC_SWS_EM_01000
      
      Dependencies configured between Processes shall be applied at startup.
   
Please see Section :ref:`Execution Manifest<sect_3a_ExecutionManifest>`.

Figure `Startup sequence`_ shows the overall startup sequence.

.. _`Startup sequence`:

.. figure:: img/EM-Boot-Sequence.png
   
   Startup sequence
   
.. _`AUTOSAR Adaptive Platform Boundary`:

.. figure:: img/ARMachine.png
   
   AUTOSAR Adaptive Platform Boundary
   
