Deterministic Execution
=======================


Determinism
-----------

In real-time systems, deterministic execution often means, that a calculation of a given set of input data always produces a consistent output within a bounded time, i.e. the behavior is reproducible.

In the context of `Execution Management`_, the term \`\`calculation'' can apply to execution of a thread, a `process`_, or a group of `process`_. The calculation can be event-driven or cyclic; i.e. time-driven.

It is also worthwhile to note that determinism must be distinguished from other non-functional qualities like reliability or availability, which all deal in different ways with the statistical risk of failures. Determinism does not provide such numbers, it only defines the behavior in the absence of errors.

There are multiple elements in determinism and here we distinguish them as follows:

- Time Determinism: The output of the calculation is always produced before a given deadline (a point in time).
- Data Determinism: Given the same input and internal state, the calculation always produces the same output.
- Full Determinism: Combination of Time and Data Determinism as defined above.

In particular, deterministic behavior is important for safety-critical systems, which may not be allowed to deviate from the specified behavior at all. Whether Time Determinism, or in addition Data Determinism is necessary to provide the required functionality depends on the system and on the safety goals.

Expected use cases of the `AUTOSAR Adaptive Platform`_ where such determinism is required include:

- Software Lockstep: To execute ASIL C/D applications with high computing performance demands, specific measures, such as software lockstep are required, due to high transient hardware error rates of high performance microprocessors. Software lockstep is a technique where the calculation is done redundantly through two different execution paths and the results are compared. To make the redundant calculations comparable, software lockstep requires a fully deterministic calculation. For details see `Deterministic Client`_.
- Reuse of verified software: The deterministic subsystem shows the same behavior on different platforms which satisfy the performance and resource needs of the subsystem, regardless of other differences in each environment, such as existence of unrelated applications. Examples include the different development and simulation platforms. Due to reproducible functional behavior, many results of testing, configuration and calibration of the subsystem are valid in each environment where the subsystem is deployed on and don't need to be repeated.


.. _sec_3a_IntroductionDetTime:

Time Determinism
^^^^^^^^^^^^^^^^

Each time a calculation is started, its results are guaranteed to be available before a specified deadline. To achieve this, sufficient and guaranteed computing resources (processor time, memory, service response times etc.) should be assigned to the software entities that perform the calculation. For more information on resources see chapter `Resource Limitation`_.

Non-deterministic \`\`best-effort'' `process`_ can request guaranteed minimum resources for basic functionality, and additionally can have maximum resources specified for monitoring purposes. However, if Time Determinism is requested, the resources must be guaranteed at any time, i.e. minimum and maximum resources are identical.

If the assumptions for deterministic execution are violated, e.g. due to a deadline miss, this is an error detectable by the Application. In non-deterministic \`\`best-effort'' subsystems such deadline violations or other deviations from normal behavior sometimes can be tolerated and mitigated without dedicated error management.

Fully-Deterministic behavior additionally requires Data Determinism, however in many cases Time Determinism is sufficient.


.. _sec_3a_IntroductionDetData:

Data Determinism
^^^^^^^^^^^^^^^^

For Data Determinism, each time a calculation is started, its results only depend on the input data. For a specific sequence of input data, the results always need to be exactly the same, assuming the same initial internal state.

A common approach to verify Data Determinism in a safety context is the use of lockstep mechanisms, where execution is done simultaneously through two different paths and the result is compared to verify consistency. Hardware lockstep means that the hardware has specific equipment to make this double-/multi-execution transparent. Software lockstep is another technique that allows providing a similar property without requiring the use of dedicated hardware.

Depending on the Safety Level, as well as the Safety Concept employed, software lockstep may involve executing multiple times the same software, in parallel or sequentially, but may also involve running multiple separate implementations of the same algorithm.


.. _sec_3a_IntroductionDetFull:

Full Determinism
^^^^^^^^^^^^^^^^

For Full Determinism, each time a calculation is started, its results are available before a specified deadline and only depend on the input data, i.e. both Time and Data Determinism must be guaranteed.

Non-deterministic behavior may arise from different reasons; for example insufficient computing resources, or uncoordinated access of data, potentially by multiple threads running on multiple processor cores. The order in which the threads access such data will affect the result, which makes it non-deterministic (\`\`race condition'').

A fully deterministic calculation must be designed, implemented and integrated in a way such that it is independent of processor load caused by other functions and calculations, sporadic unrelated events, race conditions, deviating random numbers etc., i.e. for the same input and initial conditions it always produces the same result within a given time.


Deterministic Client
--------------------

As explained in `Determinism`_, future systems need high computing performance in combination with high ASIL safety goals. In this chapter we specify mechanisms which support deterministic multithread execution to support high performance software lockstep solutions. Here are some additional rationales behind it:

- Safety goals for Highly Automated Driving (HAD) systems can be up to ASIL D.
- High Performance Computing (HPC) demands can only be met by non automotive-grade, e.g. consumer electronics (CE), microprocessors, which have high transient hardware error rates compared to automotive-grade microcontrollers. Most likely no such microprocessor is available for ASIL above B, at least for the parts relevant to the design.
- To deal with high error rates, ASIL C/D HAD applications require specific measures, in particular software lockstep, where execution is done redundantly through two different paths and the result is compared to detect errors.
- To make these redundant calculations comparable, software lockstep requires a fully deterministic calculation as defined in :ref:`Full Determinism<sec_3a_IntroductionDetFull>`.
- To meet HPC demands, highly predictable and reliable multi-threading must be supported

Two redundant `process`_, which run in an internal cycle, get in each cycle the same input data via regular interfaces of `Communication Management`_ and produce (in the absence of errors) the same results, due to full deterministic execution.

`Execution Management`_ provides :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` APIs to support control of the process-internal cycle, a deterministic worker pool, activation time stamps and random numbers. In case of software lockstep, the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` interacts with an optional software lockstep framework to ensure identical behavior of the redundantly executed `process`_. :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` interacts with `Communication Management`_ to synchronize data handling with cycle activation.

For each execution cycle, the software lockstep framework synchronizes input data in cooperation with `Communication Management`_, makes sure that random numbers and activation time stamps are identical for the redundantly executed `process`_, synchronizes triggering of execution, and compares the output to detect failures (e.g. transient processor core or memory errors due to radiation) in one of the redundant `process`_. This infrastructure layer can span over multiple hardware instances and is implementation specific.

Details of the software lockstep framework are out of scope of the Adaptive Platform specification.

The `AUTOSAR Adaptive Platform`_ needs to provide some library functions to support redundant deterministic execution with sufficient isolation. The library functions (\ :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ ) run in the context of the user `process`_. Figure :ref:`Cyclic Deterministic Execution<fig_3a_DeterministicExecution>` considers how :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` can be used in one of the redundantly executed `process`_.

.. _fig_3a_DeterministicExecution:

.. figure:: img/DeterministicExecution.png
   
   Cyclic Deterministic Execution
   
Cyclic `process`_ behavior is controlled by a wait point API. The API returns a code to control the process mode (register services/ service discovery/ init/ run/ terminate). The execution is triggered by the `ara::exec::DeterministicClient`_ (see [:need:`SWS_EM_02210`]), depending on a defined period or on received events. Within a `process`_, all input data is available via ara::com (polling-based access only) when execution starts and is stable over one execution cycle. For details see `Control of Cyclic Execution`_.

The workload can be deployed to a worker pool API, which allows deterministic execution of a set of container elements (e.g. data sets), which are processed in parallel by the same runnable object (i.e. application function). The runnable object is not allowed to exchange any information while it is running, i.e. it doesn't access data which can be altered by other instances of the runnable object to avoid race conditions. The runnable object instances can physically run in parallel or sequentially in any order. For details see `Worker Pool`_.

Additional :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` APIs provide random numbers and activation time stamps. Common HAD algorithms use particle filters which require random numbers. If used from within the worker pool, the random numbers are assigned to specific container elements to allow deterministic redundant execution. The activation time stamps don't change until the `process`_ reaches its next wait point. For deterministic redundant execution, random number seeds and time stamps need to be synchronized. For details see `Random Numbers`_ and `Time Stamps`_.

At the end of the execution cycle, the `process`_ returns to the wait point and waits for the next activation.

The APIs of :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` are standardized and provide abstraction of the application deployment on the actual hardware. The implementation is vendor specific and needs to be configured at integration time individually for each `process`_ which uses it.

The :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` Class is only local to the `process`_. Therefore, there is currently no security concern foreseen for this API.

Different variants of the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` might work in a software lockstep environment or stand-alone, to support cyclic execution and deterministic worker pools.

.. sw_req:: Missing DeterministicClient
   :id: SWS_EM_02551
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   If the configuration of `DeterministicClient`_ is missing then `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return Error `ara::exec::ExecErrc.kFailed`_.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02551
      
      <Verification criteria text> "todo"
   
.. _`Deterministic Execution Interface`:

.. figure:: img/ArchitectureView-DeterministicClient.png
   
   Deterministic Execution Interface
   

.. _sec_3a_DetExeCyclicDetExe:

Cyclic Deterministic Execution
------------------------------

This section describes the APIs shown in Figure :ref:`Cyclic Deterministic Execution<fig_3a_DeterministicExecution>`, and how they need to be used by a `process`_ to execute deterministically, so the `process`_ can be transparently integrated into a software lockstep environment.


Control of Cyclic Execution
^^^^^^^^^^^^^^^^^^^^^^^^^^^

`Execution Management`_ provides an API to trigger and control recurring, i.e. cyclic execution of the main thread code within a `process`_.

.. sw_req:: Cyclic Execution
   :id: SWS_EM_01301
   :dng_id: 153284
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `Execution Management`_ shall provide a blocking wait point API `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_.
   
   (`RS_EM_00052`_, `RS_EM_00113`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01301
      
      <Verification criteria text> "todo"
   
After the `process`_ has been started by `Execution Management`_, it reports `ara::exec::ExecutionState`_ `ara::exec::ExecutionState.kRunning`_ (see `Execution State`_\ ) and calls `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_.

The `process`_ executes one cycle when `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ returns and then calls the API again to wait for the next activation.

A return value controls the internal lifecycle (e.g. init, run, terminate) of the `process`_, see Figure :ref:`Cyclic Deterministic Execution<fig_3a_DeterministicExecution>`. The return codes are used to synchronize the behavior of two `process`_ in case they are executed redundantly.

.. sw_req:: Cyclic Execution Control
   :id: SWS_EM_01302
   :dng_id: 153288
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   
   `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return a code to control the execution mode of the calling `process`_. Possible codes are `ara::exec::ActivationReturnType.kRegisterServices`_, `ara::exec::ActivationReturnType.kServiceDiscovery`_, `ara::exec::ActivationReturnType.kInit`_, `ara::exec::ActivationReturnType.kRun`_, and `ara::exec::ActivationReturnType.kTerminate`_.
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01302
      
      <Verification criteria text> "todo"
   
The `ara::exec::ActivationReturnType`_ (see [:need:`SWS_EM_02201`]) returned from `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ determines the actions taken at each cycle:

- `ara::exec::ActivationReturnType.kRegisterServices`_ -- The `process`_ registers its communication services, i.e. the services it offers via `Communication Management`_. This should be the only occasion for performing service registering. No other functionality should be performed in this step to limit resource consumption and runtime, so no dedicated budget needs to be assigned.
- `ara::exec::ActivationReturnType.kServiceDiscovery`_ -- The `process`_ does communication service discovery. This should be the only occasion for performing service discovery, except a service needs to be replaced later (see ([:need:`SWS_EM_01304`]). No other functionality should be performed in this step to limit resource consumption and runtime, so no dedicated budget needs to be assigned.
- `ara::exec::ActivationReturnType.kInit`_ -- The `process`_ initializes its internal data structures. The worker pool (see `Worker Pool`_\ ) can be accessed once or several time sequentially. A budget (see `Real-Time Resources`_\ ) needs to be assigned to the \`\`Init'' cycle.
- `ara::exec::ActivationReturnType.kRun`_ -- The `process`_ performs one cycle of its normal cyclic execution. This can be repeated indefinitely. The worker pool (see `Worker Pool`_\ ) can be accessed once or several times sequentially within a cycle. A budget (see `Real-Time Resources`_\ ) needs to be assigned.
- `ara::exec::ActivationReturnType.kTerminate`_ -- The deterministic client prepares to terminate. It is up to the `process`_ whether this also leads to the actual termination of the `process`_ and if so the actual termination is performed according to [:need:`SWS_EM_01404`], see section `Process States`_.

.. sw_req:: Cyclic Execution Control Sequence
   :id: SWS_EM_01303
   :dng_id: 153295
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   The return code of `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall follow this sequence: `ara::exec::ActivationReturnType.kRegisterServices`_, `ara::exec::ActivationReturnType.kServiceDiscovery`_, `ara::exec::ActivationReturnType.kInit`_, `ara::exec::ActivationReturnType.kRun`_, and `ara::exec::ActivationReturnType.kTerminate`_. Note that `ara::exec::ActivationReturnType.kRun`_ is expected to be returned multiple times.
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01303
      
      <Verification criteria text> "todo"
   
.. sw_req:: Service Modification
   :id: SWS_EM_01304
   :dng_id: 153296
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   In case a service which is accessed by the `process`_ needs to be replaced (e.g. due to unavailability) while the `ara::exec::ActivationReturnType.kRun`_ cycles are executed, `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return `ara::exec::ActivationReturnType.kServiceDiscovery`_ once immediately after `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ is called, and then continue with the normal `ara::exec::ActivationReturnType.kRun`_ cycle.
   
   (`RS_EM_00051`_, `RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01304
      
      <Verification criteria text> "todo"
   
The service discovery update needs to be triggered in an implementation specific way, e.g. through a callback triggered by ``StartFindService``  indicating service unavailability. Because the service discovery update runs in addition to the `ara::exec::ActivationReturnType.kRun`_ execution within a `ara::exec::ActivationReturnType.kRun`_ cycle, the worst case execution time estimation and budget assignment need to consider that `ara::exec::ActivationReturnType.kRun`_ and `ara::exec::ActivationReturnType.kServiceDiscovery`_ might run sequentially within the configured execution cycle time (see below).

The point in time when `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ returns with `ara::exec::ActivationReturnType.kRegisterServices`_, `ara::exec::ActivationReturnType.kServiceDiscovery`_, `ara::exec::ActivationReturnType.kInit`_, `ara::exec::ActivationReturnType.kRun`_ (first `ara::exec::ActivationReturnType.kRun`_ cycle only, otherwise see below) or `ara::exec::ActivationReturnType.kTerminate`_ is implementation specific. In case of redundant execution, the sequences need to be synchronized.

The activation behavior of the `ara::exec::ActivationReturnType.kRun`_-cycles can be realized by `Execution Management`_ together with the `Communication Management`_ as required by the safety concept. Execution can be triggered via two distinct mechanisms.

- Periodic activation means that `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ returns periodically based on a configured period.
- Event-triggered activation means that `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ returns based on the communication-event-triggers that are configured for the `process`_ from the outside via `Communication Management`_, e.g. by external units, events generated due to the arrival of data or timer events.

Details of the synchronization for both periodic and event-triggered activation are discussed in section `Deterministic Synchronization`_.

.. sw_req:: Execution Cycle Time
   :id: SWS_EM_01351
   :dng_id: 153301
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return `ara::exec::ActivationReturnType.kRun`_ when a configurable `DeterministicClient.cycleTimeValue`_ (as measured from the last return of `ara::exec::ActivationReturnType.kRun`_\ ) has been reached.
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01351
      
      <Verification criteria text> "todo"
   
.. sw_req:: Execution Cycle Termination
   :id: SWS_EM_02550
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return `ara::exec::ActivationReturnType.kTerminate`_ when the `ara::exec::ActivationReturnType.kRun`_-cycle is to be terminated by either exceeding the `ara::exec::ActivationReturnType.kRun`_ loop count [:need:`SWS_EM_01323`] or by `DeterministicSyncMaster`_ synchronization response [:need:`SWS_EM_01326`].
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02550
      
      <Verification criteria text> "todo"
   
.. sw_req:: Execution Cycle Timeout
   :id: SWS_EM_01352
   :dng_id: 153302
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall return error `ara::exec::ExecErrc.kCycleOverrun`_ if the previous cycle did overrun (i.e. configured `DeterministicClient.cycleTimeValue`_ has been exceeded).
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01352
      
      <Verification criteria text> "todo"
   
Note that with respect to [:need:`SWS_EM_01352`], the deterministic client used by the Application detects the `DeterministicClient.cycleTimeValue`_ overrun and reports it to the application. The Application developer/System Designer can then take the relevant project-specific actions.

.. sw_req:: Event-triggered Cycle Activation
   :id: SWS_EM_01353
   :dng_id: 153303
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   If the configured `DeterministicClient.cycleTimeValue`_ is zero, `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ shall support event triggered activation.
   
   (`RS_EM_00052`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01353
      
      <Verification criteria text> "todo"
   
`DeterministicSyncMaster`_ provides support for event triggered `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ (see Section :ref:`DeterministicSyncMaster<sec_3a_DeterministicSyncMaster>`\ ) as well as synchronized cyclic execution. In these cases the return from `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ is synchronized through a *Synchronization Response Message* from `DeterministicSyncMaster`_ [:need:`SWS_EM_01326`][:need:`SWS_EM_01327`][:need:`SWS_EM_01327`].

This cyclic behavior can be used in a software lockstep environment to initialize and trigger execution of redundant `process`_ and compare the results after a cycle has finished. For redundant execution, the execution behavior and its budget (activation timing, computing time, computing resources) should be explicitly visible at integration time to configure `Execution Management`_ accordingly.

Optionally, e.g. if necessary for a software lockstep implementation, all input data as received via `Communication Management`_ should be available when a cycle starts and guaranteed to be deterministically consistent.


Worker Pool
^^^^^^^^^^^

.. sw_req:: Worker Pool
   :id: SWS_EM_01305
   :dng_id: 153307
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `Execution Management`_ shall provide a blocking API `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ to run a deterministic worker pool to be used within the `process`_ execution cycle.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01305
      
      <Verification criteria text> "todo"
   
The worker pool is triggered by the main-thread of the `process`_ in a sequential order. `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ is blocking and therefore there is no parallelism between the main-thread and the worker pool. The user `process`_ is not allowed to create threads on its own by using normal POSIX mechanisms to avoid the risk of inducing indeterministic behavior.

`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ registers a \`\`worker'' runnable object, along with its parameter object. The :ref:`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container<ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container>` parameter contains a set of objects, which are processed in parallel by the same runnable object invoked from multiple workers (e.g. based on POSIX threads) in the pool (see Figure `Worker Pool Usage`_\ ). This means, the deterministic worker pool is used to process a set of container elements, which are the parameters to the worker. Each element in the container represents a job to be computed. The deterministic distribution of the elements to individual workers is done by using the container iterator.

.. sw_req:: processing Container Objects
   :id: SWS_EM_01306
   :dng_id: 153310
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ shall sequentially (using the iterator of input parameter :ref:`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container<ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container>`\ ) call a method `SWS_EM_02520.ara::exec::WorkerRunnable::Run`_ (input parameter :ref:`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.runnableObj<ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.runnableObj>`\ ) on every element of :ref:`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container<ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container>`, by using a worker pool of size `DeterministicClient.numberOfWorkers`_.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01306
      
      <Verification criteria text> "todo"
   
The Worker object passed to `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ is an instance of `ara::exec::WorkerRunnable`_. This would typically be achieved through a sub-class derived from `ara::exec::WorkerRunnable`_ using public inheritance to enable project-specification extensions to be added.

Within `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ the elements of :ref:`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container<ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container>` are iteratively processed by the background worker pool. If more elements are available than workers then sequential processing will occur. In pseudo-code (ignoring parallelisation) the method `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_ behaves as follows:


.. code-block:: 
   
   std::array<WorkerThread,4> workers;
   
   template<typename C> ara::core::Result<void>
   DeterministicClient::RunWorkerPool( WorkerRunnable<typename C::value_type>& w, C& container) noexcept
   {
     ara::core::Result r;
     int count = 0;
     auto c = container.begin();
     while( c != container.end() ) {
       w.Run( *c++, workers[count++] );
       count %= workers.size();
     }
     return r;
   }
   
The implementation and size of the worker pool (i.e. number of threads) is hidden from the user. The Integrator decides about the size and the implementation and configures a parameter `DeterministicClient.numberOfWorkers`_. The distribution of the worker threads to processor cores is left to the Operating System.

.. _`Worker Pool Usage`:

.. figure:: img/WorkerPool.png
   
   Worker Pool Usage
   
If the number of required container elements exceeds the number of workers (threads) in the deterministic worker pool, `Execution Management`_ can use the worker pool several times sequentially (with unrestricted interleaving), which shall be transparent to the user of the worker pool.

To achieve Data Determinism, the parallel workers need to satisfy certain implementation properties, e.g. no exchange of data is allowed between the instances of the runnable object which are processed by the workers. For details see `DOC_EXP_2d_AdaptivePlatformInterfacesGuidelines`_. Other, more complex solutions which allow interaction between the workers would be possible, but they increase complexity, reduce utilization and transparency, and are error-prone regarding the deterministic behavior.

The worker pool runs within the `process`_ context of the caller of this API. It is designed as part of `Execution Management`_ to guarantee the deterministic behavior by incorporating it in the `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ cycle.

An example for the implementation of a worker runnable object can be found in `DOC_EXP_2d_AdaptivePlatformInterfacesGuidelines`_.

The aim is to abstract the data processing as far as possible, irrespective of the actual number of available parallel execution paths. Example: a task with N similar subtasks (e.g. N Kalman-filters). The task is assigned to the worker pool and the worker pool processes it using a given worker runnable object (in this example the worker runnable object would be the Kalman-filter).

The worker pool cannot be used to process multiple different tasks in parallel. The use of multiple potentially different explicit functions (worker runnable objects) could add unnecessary complexity and can lead to extremely heterogeneous runtime utilization, as each worker may have different computing time. This would complicate the planning of resource deployment, which is necessary for black-box integration.


Random Numbers
^^^^^^^^^^^^^^

.. sw_req:: Random Numbers
   :id: SWS_EM_01308
   :dng_id: 153319
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `Execution Management`_ shall provide an API `SWS_EM_02225.ara::exec::DeterministicClient::GetRandom`_ [:need:`SWS_EM_02225`] which provides \`\`Deterministic'' random numbers. \`\`Deterministic'' means, that the provided random numbers are identical for `process`_ which are executed redundantly, including within runnable objects being processed by a worker pool (see [:need:`SWS_EM_01305`]).
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01308
      
      <Verification criteria text> "todo"
   
`Execution Management`_ provides the `SWS_EM_02225.ara::exec::DeterministicClient::GetRandom`_ API to support the distribution of `Deterministic Random Numbers`_ to workers within the worker pool.

If used from within `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_, the random numbers are assigned to specific container elements, using the container iterator, to allow deterministic redundant execution.

The `SWS_EM_02226.ara::exec::DeterministicClient::SetRandomSeed`_ API can be used to seed the pseudo random numbers generation to guarantee the deterministic behavior by incorporating it in the DeterministicClient::WaitForNextActivation cycle.

Implementations of :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` which do not need to support redundant execution can provide standard random numbers without specific properties.


Time Stamps
^^^^^^^^^^^

The deterministic user `process`_ might need timing information while cyclically (see `Control of Cyclic Execution`_\ ) processing its input data in the `ara::exec::ActivationReturnType.kRun`_ cycle. The used time value may have an influence on the calculated results. Therefore, `Execution Management`_ returns deterministic timestamps that represent the points in time when the current cycle was activated and when the next cycle will be activated, if this value is known. The timestamps are required to be identical for `process`_ which are executed redundantly, e.g. in a lockstep environment (see `Deterministic Client`_\ ).

.. sw_req:: Get Activation Time
   :id: SWS_EM_01310
   :dng_id: 153325
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `Execution Management`_ shall provide an API `SWS_EM_02231.ara::exec::DeterministicClient::GetActivationTime`_ which returns an `ara::exec::DeterministicClient::TimeStamp`_ that represents the point in time when the current `ara::exec::ActivationReturnType.kRun`_ cycle was activated by `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ (see [:need:`SWS_EM_01301`]). Deterministic means, that the timestamps are identical for `process`_ which are executed redundantly. Subsequent calls within a cycle shall always return the same value.
   
   (`RS_EM_00053`_, `RS_EM_00113`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01310
      
      <Verification criteria text> "todo"
   
.. sw_req:: Activation Time Unknown
   :id: SWS_EM_01311
   :dng_id: 153326
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   If `SWS_EM_02231.ara::exec::DeterministicClient::GetActivationTime`_ is called from outside a `ara::exec::ActivationReturnType.kRun`_ cycle, `Execution Management`_ shall return `ara::exec::ExecErrc.kNoTimeStamp`_.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01311
      
      <Verification criteria text> "todo"
   
.. sw_req:: Get Next Activation Time
   :id: SWS_EM_01312
   :dng_id: 153327
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02236.ara::exec::DeterministicClient::GetNextActivationTime`_ shall provide a deterministic timestamp that represents the point in time when the next `ara::exec::ActivationReturnType.kRun`_ cycle will be activated by `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ (see [:need:`SWS_EM_01301`]). Deterministic means, that the timestamps are identical for `process`_ which are executed redundantly. Subsequent calls within a cycle shall always return the same value.
   
   (`RS_EM_00053`_, `RS_EM_00113`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01312
      
      <Verification criteria text> "todo"
   
.. sw_req:: Next Activation Time Unknown
   :id: SWS_EM_01313
   :dng_id: 153328
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `SWS_EM_02236.ara::exec::DeterministicClient::GetNextActivationTime`_ shall return `ara::exec::ExecErrc.kNoTimeStamp`_ if :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`.\ `DeterministicClient.cycleTimeValue`_ is configured to zero.
   
   (`RS_EM_00051`_, `RS_EM_00053`_, `RS_EM_00113`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01313
      
      <Verification criteria text> "todo"
   

Real-Time Resources
^^^^^^^^^^^^^^^^^^^

To ensure Time Determinism (see :ref:`Time Determinism<sec_3a_IntroductionDetTime>`\ ), i.e. to make sure that a cyclic deterministic execution within a `process`_ (see `Control of Cyclic Execution`_\ ) is finished at a given deadline we need:

- `Execution Management`_ supports deterministic multithreading to meet high performance demand, see `Worker Pool`_
- The integrator needs to assign appropriate resources to the `process`_.
- The integrator needs to assign appropriate scheduling policies. Details and options other than standard POSIX scheduling policies (see [:need:`SWS_EM_01014`]) heavily depend on the used Operating System, are vendor specific, and are for now out of scope of the Adaptive Platform specification.
- The integrator needs to configure deadline monitoring, possibly execution budget monitoring. For more details on resources see `Resource Limitation`_.

To make sure that all `process`_ which use the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` APIs get enough computing resources and can finish their cycle in time, it is in particular important to know when the worker pool (\ `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_\ ) is needed within a `ara::exec::ActivationReturnType.kInit`_ and `ara::exec::ActivationReturnType.kRun`_ `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ cycle. Also, a good computing resource utilization can only be achieved if usage of the workers (i.e. of available cores) can be distributed evenly over time. If the application code is known to the integrator, it should not be a problem to analyze the behavior and configure the system accordingly. However, if third party \`\`black box'' applications are delivered for integration, their resource demands need to be described in a standardized way, so the integrator has a rough idea about the distribution of resource consumption within a `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_-cycle.

To describe budget needs within the `ara::exec::ActivationReturnType.kInit`_ and `ara::exec::ActivationReturnType.kRun`_ cycle, we use a normalized value :ref:`NormalizedInstruction<ARMetaClass_NormalizedInstruction>` to specify runtime consumption on the target system.

:ref:`NormalizedInstruction<ARMetaClass_NormalizedInstruction>` = runtime in sec \* clock frequency in Hz

:ref:`NormalizedInstruction<ARMetaClass_NormalizedInstruction>` does not reflect the actual number of code instructions, but allows the description of comparative resource needs.

The following parameters (\ :ref:`DeterministicClientResource<ARMetaClass_DeterministicClientResource>`, see [TPS_MANI_01200] in `DOC_TPS_2d_ManifestSpecification`_\ ) are relevant for describing the computing time budget needs of a `process`_ which uses `SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`_.

The parameters are needed to be specified twice per `process`_ which uses :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`, once for the `ara::exec::ActivationReturnType.kInit`_ cycle and once for the `ara::exec::ActivationReturnType.kRun`_ cycles (\ :ref:`DeterministicClientResourceNeeds<ARMetaClass_DeterministicClientResourceNeeds>`, and [TPS_MANI_01199]).

- *numberOfInstructions* [NormalizedInstructions]

  This is the normalized runtime consumption on the target system within one cycle, assuming the \`\`worst-case'' runtime where the workers would be executed sequentially.
- *speedup* = sequental runtime / parallelized runtime

  Defines how much faster the calculations within one cycle can be finished if `DeterministicClient.numberOfWorkers`_ (see `Worker Pool`_\ ) are physically available, i.e. if enough cores were available on the machine to perform parallel execution of all workers.
- *sequentialInstructionsBegin* [NormalizedInstructions]

  This is the normalized sequential runtime at the beginning of the cycle (which mostly cannot be parallelized), before the main usage of the worker pool starts.
- *sequentialInstructionsEnd* [NormalizedInstructions]

  This is the normalized sequential runtime at the end of the cycle (which mostly cannot be parallelized), after the main usage of the worker pool has ended.


.. _Examples:

**Examples**

.. note::
   
   _`Worker_20_Pool_20_at_20_Beginning_20_of_20_Cycle`
   
   The `process`_ uses the worker pool mainly in the middle of the cycle. The first 100 (normalized) instructions are mostly sequential, the next 275 instructions have a benefit when using the worker pool, and the last 125 instructions are mostly sequential again. The average speedup, over the complete 500 instructions is 1.3.
   
.. note::
   
   _`Sequential_20_process`
   
   The `process`_ runs sequentially throughout most of the cycle and does not benefit in using the worker pool, i.e. the overhead of using the worker pool compensates the parallelization gain.
   
.. note::
   
   _`Full_20_Utilization_20_of_20_Worker_20_Pool`
   
   The `process`_ fully utilizes the worker pool throughout the cycle.
   

Deterministic Synchronization
-----------------------------

The API `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ is described in :ref:`Cyclic Deterministic Execution<sec_3a_DetExeCyclicDetExe>` as the wait point in deterministic redundant execution. In this section, more details on synchronization behaviors will be provided for both periodic and event-triggered activation in the execution cycles.


.. _sec_3a_DeterministicSyncMaster:

DeterministicSyncMaster
^^^^^^^^^^^^^^^^^^^^^^^

A `DeterministicSyncMaster`_ is a synchronization control point that receives the synchronization requests through a dedicated communication channel, for example ``ara::com`` , and sends the calculated cycle information for the next execution cycle to the connected :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s in the same domain.

Note that it is not limited to use ``ara::com``  or API of other communication channel, and it is up to the vendor to decide which to use. This specification only describes the integration with ``ara::com``  API for `DeterministicSyncMaster`_. The integration with other communication APIs is not covered and may be specified in a later release.

Figure `Sequence Diagram of the Synchronization Control Messages with single DeterministicSyncMaster`_ shows an example of how a `DeterministicSyncMaster`_ controls the synchronization for two :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s of the application `process`_ based on ``ara::com``  interface for request and response communication.

.. _`Sequence Diagram of the Synchronization Control Messages with single DeterministicSyncMaster`:

.. figure:: img/SingleSyncMaster.png
   
   Sequence Diagram of the Synchronization Control Messages with single `DeterministicSyncMaster`_
   
For event-triggered activation, a specific policy of the synchronization should be provided. The policy is highly dependent on vendor solution and requirements, for example, the synchronization response is sent to the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s only if the synchronization requests from all the `process`_ are received. There can be more complicated policies, e.g. the match of 2 out of 3 synchronization requests are received before the given deadline, which is also known as the M-out-of-N (MooN) policy.

For periodic activation, the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s require a single synchronization for the first `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ call that is initiated after the execution of `ara::exec::ActivationReturnType.kInit`_ or `ara::exec::ActivationReturnType.kServiceDiscovery`_ cycle (see [:need:`SWS_EM_01304`] for service modification). The activation response includes a global time stamp for the activation of the first `ara::exec::ActivationReturnType.kRun`_ cycle, which should also give a reasonable time buffer for receiving the activation response for the :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s through the channel. All :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s will count on local time until the activation time is reached and then starts `ara::exec::ActivationReturnType.kRun`_. Further calls of `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ will not send any synchronization request, but just return when the predefined deadline that was configured with `DeterministicClient.cycleTimeValue`_ property is reached by the local time counter (see [:need:`SWS_EM_01351`]). The handling of missed deadline in the `ara::exec::ActivationReturnType.kRun`_ cycles for periodic activation is described in [:need:`SWS_EM_01352`].

For both periodic and event-triggered activation, a set of parameters need to be defined before the `DeterministicSyncMaster`_ starts.

.. sw_req:: Number of DeterministicClients
   :id: SWS_EM_01320
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   The number of :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s that are connected to the `DeterministicSyncMaster`_ shall be set during the initialization of the `DeterministicSyncMaster`_.
   
   (`RS_EM_00050`_, `RS_EM_00051`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01320
      
      <Verification criteria text> "todo"
   
.. sw_req:: Minimum number of required synchronization requests
   :id: SWS_EM_01321
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   The minimum number of required synchronization requests from the connected :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s in the same domain shall be initialized for `DeterministicSyncMaster`_.
   
   (`RS_EM_00050`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01321
      
      <Verification criteria text> "todo"
   
The MooN policy defines a rule for `DeterministicSyncMaster`_ to decide when it should respond to the synchronization requests for next execution cycle. \ :math:`N` is the number of the `process`_ that are connected to the `DeterministicSyncMaster`_ in the same domain ([:need:`SWS_EM_01320`]), and \ :math:`M` is the minimum required synchronization requests to be received in the same domain ([:need:`SWS_EM_01321`]). The usage of MooN can be modified based on the requirements of the redundant execution. For example, when \ :math:`M` requests are received (\ :math:`M<N`), the `DeterministicSyncMaster`_ may ignore the rest of the unreceived requests, and start calculating the cycle information for the next activation based on the received requests. The cycle information is encapsulated into a response message and propagated to all of the connected :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s. If \ :math:`M` equals \ :math:`N`, this means all of the requests from \ :math:`N` :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s should be received before proceeding to the calculation of next cycle .

Note that for the current release only MooN policy is described and the configuration of other policies may be specified in a later release.

.. sw_req:: Calculation of the next cycle
   :id: SWS_EM_01322
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   `DeterministicSyncMaster`_ shall calculate the next activation time based on the MooN policy and the received synchronization request (see [:need:`SWS_EM_01325`]).
   
   (`RS_EM_00050`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01322
      
      <Verification criteria text> "todo"
   
The calculated cycle information is sent via a response message to all connected :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s (see [:need:`SWS_EM_01326`]). Based on the response message, a :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` triggers the next execution cycle on the activation time by returning from the `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ call.

.. sw_req:: Total ara::exec::ActivationReturnType.kRun loop count
   :id: SWS_EM_01323
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   The total number of the `ara::exec::ActivationReturnType.kRun`_ loops shall be set for the target :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` during the initialization of the `DeterministicSyncMaster`_ to indicate when a `ara::exec::ActivationReturnType.kTerminate`_ shall be returned from `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01323
      
      <Verification criteria text> "todo"
   
.. sw_req:: Infinite ara::exec::ActivationReturnType.kRun loop
   :id: SWS_EM_01324
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   A setting of `ara::exec::ActivationReturnType.kRun`_ loop count with value zero shall indicate an infinite `ara::exec::ActivationReturnType.kRun`_ cycle count.
   
   (`RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01324
      
      <Verification criteria text> "todo"
   
Note: The data type for storing the `ara::exec::ActivationReturnType.kRun`_ loop count is implementation specific.

The current specification of `DeterministicSyncMaster`_ supports redundant deterministic execution in single domain and multiple domains. The `DeterministicSyncMaster`_ acts as a Time Slave, in order to receive the global time stamp when it is needed for calculating and distributing the deterministic time stamps of execution cycles. The `process`_ implemented with :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s should be in the same global time domain as the `DeterministicSyncMaster`_, so they can be synchronized even if they are connected through network or gateway.

For single domain synchronization, both :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` and `DeterministicSyncMaster`_ can use the local time resource for simplicity and efficiency when acquiring the current time. The access of the local time can be achieved by calling ``ara::core::SteadyClock``  or, for example, the ``std::chrono``  APIs.

For multiple domain synchronization, both :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` and `DeterministicSyncMaster`_ can be configured to use the same global time resource, for example GPS time. The configuration of the cross network synchronization will be specified in a later release.

The assurance of secure access to the Time Resource should be managed by the Policy Decision Point (PDP) and Policy Enforcement Point (PEP) configurations for Time Slave and Master. For example an Access Manager may be able to grant the permission for `DeterministicSyncMaster`_ to access the configured Time Master and Time Resource. As the `DeterministicSyncMaster`_ exposes only ``ara::com``  and ``ara::tsync``  interfaces, access control to functions of the `DeterministicSyncMaster`_ should be enforced using IAM for ``ara::com``  and ``ara::tsync`` .

When the `process`_ is running in the execution cycles, each cycle needs to be synchronized by calling `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_. The behaviors to synchronize the `process`_ and the redundancies should be performed by the `DeterministicSyncMaster`_, which can be deployed in Execution Management `process`_, Software Lockstep `process`_ or in a separate `process`_. Figure `An example deployment of DeterministicSyncMaster in a separate process`_ shows an example of running the `DeterministicSyncMaster`_ in a separate `process`_.

.. _`An example deployment of DeterministicSyncMaster in a separate process`:

.. figure:: img/SeperateSyncMaster.png
   
   An example deployment of `DeterministicSyncMaster`_ in a separate process
   
The Software Lockstep is an optional framework to ensure identical behavior of the redundantly executed `process`_. The Software Lockstep framework does not necessarily interact with `DeterministicSyncMaster`_, but they can be integrated in order to simplify the control logic and reduce the communication effort over ``ara::com``  or other dedicated communication channels. For example the Software Lockstep may also need to understand the state of each execution cycle, in order to give more reasonable and trusty comparison results. Details of Software Lockstep is out of the scope of the current specification, only the possible integration architectures are briefly discussed. Figure `process mode (left) and library mode (right) integration`_ gives examples of a Software Lockstep framework in library mode and `process`_ mode. Details of Software Lockstep will be specified in a later release.

.. _`process mode (left) and library mode (right) integration`:

.. figure:: img/SoftwareLockstepIntegration.png
   
   process mode (left) and library mode (right) integration
   
For `process`_ mode of Software Lockstep, the `DeterministicSyncMaster`_ functionality can be integrated inside the Software Lockstep as a library. For library mode of Software Lockstep, it can be integrated into the `DeterministicSyncMaster`_ `process`_.

Figure `Library Mode with multiple DeterministicSyncMasters`_ and `Process Mode with multiple DeterministicSyncMasters`_ illustrates examples of the possible ways to integrate `DeterministicSyncMaster`_ with the Software Lockstep in `process`_ mode and library mode for cross domain with two `DeterministicSyncMaster`_\ s. For both modes, the `DeterministicSyncMaster`_\ s should be connected via the synchronization channel for making the final decision. Whether multiple Software Lockstep instances should run in different domains is not within the scope of this concept as it depends on the deployment and solution of the vendor based on the available integration possibilities.

.. _`Library Mode with multiple DeterministicSyncMasters`:

.. figure:: img/MultipleSyncMastersInLibrary.png
   
   Library Mode with multiple `DeterministicSyncMaster`_\ s
   
.. _`Process Mode with multiple DeterministicSyncMasters`:

.. figure:: img/MultipleSyncMastersInProcess.png
   
   Process Mode with multiple `DeterministicSyncMaster`_\ s
   

Synchronization Control Messages
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In this section, we specify the basic elements of the control messages, in order to run redundant deterministic execution based on platform vendor implementation and data structure. Dedicated interface(s) and data structure(s) will be specified in a later release.

.. sw_req:: Synchronization Request Message
   :id: SWS_EM_01325
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   The `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ for a :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` activation shall send a synchronization request message to the connected `DeterministicSyncMaster`_.
   
   (`RS_EM_00050`_, `RS_EM_00051`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01325
      
      <Verification criteria text> "todo"
   
A synchronization request should contain at least the following data members:

- **Service ID**: The Service ID of the service skeleton in :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` that the synchronization request was sent from.
- **Instance ID**: The Instance ID of the `process`_ that sent the synchronization request through the service skeleton.
- **Activation timestamp of the previous cycle**: the activation of the previous cycle is used for calculate the next cycle.
- **Code of the current cycle**: the type of the current cycle is used to determine the type of next execution cycle. Possible codes are `ara::exec::ActivationReturnType.kServiceDiscovery`_, `ara::exec::ActivationReturnType.kInit`_, `ara::exec::ActivationReturnType.kRun`_.
- **Count of the current loop**: the number of the execution loop is used to determine when `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ should return `ara::exec::ActivationReturnType.kTerminate`_.

The data types of the members are implementation specific, as the interface is between two platform specific elements.

.. sw_req:: Synchronization Response Message
   :id: SWS_EM_01326
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   A `DeterministicSyncMaster`_ shall send a synchronization response message to all the connected :ref:`DeterministicClient<ARMetaClass_DeterministicClient>`\ s when the applied synchronization policy is matched.
   
   (`RS_EM_00050`_, `RS_EM_00051`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01326
      
      <Verification criteria text> "todo"
   
A synchronization response should contain at least the following data members:

- **Service ID**: The Service ID of the service skeleton in `DeterministicSyncMaster`_ that the synchronization response was sent from.
- **Instance ID**: The Instance ID of the `process`_ running the `DeterministicSyncMaster`_ that sent the synchronization response through the service skeleton.
- **Activation timestamp for the next cycle**: The calculated activation timestamp of the next execution cycle.
- **Code of the next cycle**: The determined code of the next cycle. Possible values are `ara::exec::ActivationReturnType.kRun`_, `ara::exec::ActivationReturnType.kServiceDiscovery`_, and `ara::exec::ActivationReturnType.kTerminate`_. A `ara::exec::ActivationReturnType.kServiceDiscovery`_ code is returned when a service modification is necessary (see [:need:`SWS_EM_01304`]). The code `ara::exec::ActivationReturnType.kTerminate`_ indicates the termination of the deterministic client and is returned when the total `ara::exec::ActivationReturnType.kRun`_ loop count is reached or the termination is requested by Execution Management (see [:need:`SWS_EM_01404`]).

.. sw_req:: Return of the wait point API
   :id: SWS_EM_01327
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   A `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ call shall not return until the local time counter reaches the activation timestamp that was sent with the response message of the synchronization for the next `ara::exec::ActivationReturnType.kRun`_ cycle.
   
   (`RS_EM_00050`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01327
      
      <Verification criteria text> "todo"
   
.. sw_req:: Immediate return from wait point
   :id: SWS_EM_01328
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   A "0" value in the synchronization response message timestamp [:need:`SWS_EM_01326`] shall indicate that `SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`_ call shall return immediately.
   
   (`RS_EM_00050`_, `RS_EM_00053`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_01328
      
      <Verification criteria text> "todo"
   
