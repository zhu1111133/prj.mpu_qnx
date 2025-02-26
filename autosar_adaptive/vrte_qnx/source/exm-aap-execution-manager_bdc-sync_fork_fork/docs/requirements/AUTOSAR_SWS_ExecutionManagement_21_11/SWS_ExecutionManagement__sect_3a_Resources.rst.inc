Resource Limitation
===================

Despite the correct behavior of a particular `Adaptive Application`_ in the system, it is important to ensure any potentially incorrect behavior, as well as any unforeseen interactions cannot cause interference in unrelated parts of the system [RS_SAF_10008]. As `AUTOSAR Adaptive Platform`_ also strives to allow consolidation of several functions on the same machine, ensuring Freedom From Interference is a key property to maintain.

However, `AUTOSAR Adaptive Platform`_ cannot support all mechanisms as described in this overview chapter in a standardized way, because the availability highly depends on the used Operating System.

In addition, it is important to consider that `Execution Management`_ is only responsible for the correct configuration of the `Machine`_. However, enforcing the associated restrictions is usually done by either the `Operating System`_ or another `Application`_ like the Persistency service.

Some mechanisms that could be standardized will not yet be defined in this release.


Resource Configuration
----------------------

This section provides an overview on resource assignment to `Modelled Process`_. The resources considered in this specification are:

- RAM (e.g. for code, data, thread stacks, heap)
- CPU time

Other resources like persistent storage or I/O usage are also relevant, but are currently out of scope for this specification.

In general, we need to distinguish between two resource demand values:

- Minimum resources, which need to be guaranteed so the process can reach its Running state and perform its basic functionality.
- Maximum resources, which might be temporarily needed and shall not be exceeded at any time, otherwise an error can be assumed.

The following stakeholders are involved in resource management:

- Application Developer

  The Application developer should know how much memory (RAM) and computing resources the `Modelled Process`_ need to perform their tasks within a specific time. This needs to be specified in the Application description (which can be the pre-integration stage of the `Execution Manifest`_\ ) which is handed over to the integrator. Additional constraints like a deadline for finishing a specific task, e.g. cycle time, will usually also be configured here.

  However, the exact requirements may depend on the specific use case, e.g.

  - The RAM consumption might depend on the intended use, e.g. a video filter might be configurable for different video resolutions, so the resource needs might vary within a range.
  - The computing power required depends on the processor type. i.e. the resource demands need to be converted into a computing time on that specific hardware. Possible parallel thread execution on different cores also needs to be considered here.


  Therefore, while the Application developer should be able to bring estimates regarding the resource consumption, a precise usage cannot be provided out of context.
- Integrator

  The integrator knows the specific platform and its available resources and constraints, as well as other applications which may run at the same time as the `Modelled Process`_ to be configured. The integrator should assign available resources to the applications which can be active at the same time, which is closely related to `State Management`_ configuration, see section :ref:`State Management<sect_3a_EMMachineStateManagement>`. If not enough resources are available at any given time to fulfill the maximum resource needs of all running `Modelled Process`_, assuming they are actually used by the `Modelled Process`_, several steps have to be considered:

  - Assignment of resource criticality to `Modelled Process`_, depending on safety and functional requirements.
  - Depending on the Operating System, maximum resources which cannot be exceeded by design (e.g. Linux cgroups) can be assigned to a process or a group of `process`_.
  - A scheduling policy has to be applied, so threads of `process`_ with high criticality get guaranteed computing time and finish before a given deadline, while threads of less critical `process`_ might not. For details see section `CPU Usage`_.
  - If the summarized maximum RAM needs of all `process`_, which can be running in parallel at any given time, exceeds the available RAM, this cannot be solved easily by prioritization, since memory assignment to low critical `process`_ cannot just be removed without compromising the `process`_. However, it should be ensured that `process`_ with high criticality have ready access to their maximum resources at any time, while lower criticality `process`_ need to share the remaining resources. For details see `Memory Budget and Monitoring`_.


Based on the above, all the resource configuration elements are to be configured during platform integration, most probably by the Integrator. To group these configuration elements, we define a :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`. It may have several properties configured to enable restricting `Application`_ running in the group. Subsequently, each `Modelled Process`_ is required to belong to a :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`, clarifying how the `Application`_ will be constrained at the system level.

.. sw_req:: Memory control
   :id: SWS_EM_02102
   :dng_id: 153360
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall use :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`.\ `ResourceGroup.memUsage`_ to configure the maximum amount of RAM available for all `process`_ in the :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` before loading any `process`_ from the :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`.

   (`RS_EM_00005`_)

   .. verify:: The sum of the memory consumption of all running Processes in a given resource group is lower than the configured value
      :id: VC_SWS_EM_02102

      The sum of the memory consumption of all running Processes in a given resource group is lower than the configured value

If a :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` does not have a configured RAM limit, then the `process`_ are only bound by their implicit memory limit.

.. sw_req:: CPU usage control
   :id: SWS_EM_02103
   :dng_id: 153362
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall use :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`.\ `ResourceGroup.cpuUsage`_ to configure the maximum amount of CPU time available for all `process`_ in each :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` before loading any `process`_ from the :ref:`ResourceGroup<ARMetaClass_ResourceGroup>`.

   (`RS_EM_00005`_)

   .. verify:: The value configured for ResourceGroup::cpuUsage corresponds to the scheduler's max cpu time parameter for a running Process
      :id: VC_SWS_EM_02103

      The value configured for ResourceGroup::cpuUsage corresponds to the scheduler's max cpu time parameter for a running Process

If :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` does not have a configured CPU usage limit, then the processes are only bound by their implicit CPU usage limit (priority, scheduling scheme...).

Because scheduling is done in very different ways depending on the `Operating System`_, the specific algorithm for scheduling as well as limiting the CPU usage is not described [SWS_OSI_02002].

The intention of :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` is that limits are never reached and the :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` limits shall be configured by the integrator, based on measurement, not worst-case execution time.


Resource Monitoring
-------------------

As far as technically possible, the resources which are actually used by a `process`_ should be controlled at any given time. For the entire system, the monitoring part of this activity is fulfilled by the Operating System. For details on CPU time monitoring see `CPU Usage`_. For RAM monitoring see `Memory Budget and Monitoring`_. The monitoring capabilities depend on the used Operating System. Depending on system requirements and safety goals, an appropriate Operating System has to be chosen and configured accordingly, in combination with other monitoring mechanisms (e.g. for execution deadlines) which are provided by `Platform Health Management`_.

Resource monitoring can serve several purposes, e.g.

- Detection of misbehavior of the monitored `process`_ to initiate appropriate `Recovery Action`_\ s, like `process`_ restart or state change, to maintain the provided functionality and guarantee functional safety.
- Protection of other parts of the system by isolating the erroneous `process`_ from unaffected ones to avoid resource shortage.

For `process`_ which are attempting to exceed their configured maximum resource needs (see `Resource Configuration`_\ ), one of the following alternatives is valid:

- The resource limit violation or deadline miss is considered a failure and `Recovery Action`_\ s may need to be initiated. Therefore the specific violation gets reported to the `State Management`_, which then starts `Recovery Action`_\ s which have been configured beforehand. This will be the standard option for deterministic subsystems (see `Determinism`_\ ).
- For `Modelled Process`_ without hard deadlines, resource violations sometimes can be mitigated without dedicated error `Recovery Action`_\ s, e.g. by interrupting execution and resuming at a later point in time.
- If the OS provides a way to limit resource consumption of a `process`_ or a group of `process`_ by design, explicit external monitoring is usually not necessary and often not even possible. Instead, the limitation mechanisms make sure that resource availability for other parts of the system is not affected by failures within the enclosed `process`_. When such by-design limitation is used, monitoring mechanisms may still be used for the benefit of the platform, but are not required. Self-monitoring and out-of-process monitoring is currently out-of-scope in `AUTOSAR Adaptive Platform`_.


Application-level Resource Configuration
----------------------------------------

We need to be able to configure minimum, guaranteed resources (RAM, computing time) and maximum resources. In case Time or Full Determinism is required, the maximum resource needs are guaranteed.


CPU Usage
^^^^^^^^^

CPU usage is represented in a process by its threads. Generally speaking, `Operating System`_\ s use some properties of each thread's configuration to determine when to run it, and additionally constrain a group of threads to not use more than a defined amount of CPU time. Because threads may be created at runtime, only the first thread can be configured by `Execution Management`_.


Core Affinity
^^^^^^^^^^^^^

.. sw_req:: Core affinity
   :id: SWS_EM_02104
   :dng_id: 153375
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS,
      SC_EXM_LOG

   `Execution Management`_ shall configure the Core affinity of the `process`_ initial thread (restricting it to a sub-set of cores in the system) based on the configuration :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.\ `ProcessToMachineMapping.shallRunOn`_ and :ref:`ProcessToMachineMapping<ARMetaClass_ProcessToMachineMapping>`.\ `ProcessToMachineMapping.shallNotRunOn`_.

   (`RS_EM_00008`_)

   .. verify:: When a Process configured with a specific core affinity is spawned, then the main() thread of the resulting posix process shall have exactly this core affinity.
      :id: VC_SWS_EM_02104

      When a Process configured with a specific core affinity is spawned, then the main() thread of the resulting posix process shall have exactly this core affinity.

      All other threads created by this process shall inherit this core affinity.

Requirement [:need:`SWS_EM_02104`] permits the initial thread (the \`\`main'' thread of the process) to be bound to certain cores [SWS_OSI_01012]. Depending on the capabilities of the `Operating System`_ the sub-set could be a single core. If the `Operating System`_ does not support binding to specific cores then the only supported sub-set is the entire set of cores.


Scheduling
^^^^^^^^^^

Currently available POSIX-compliant `Operating System`_\ s offer the scheduling policies required by POSIX, and in most cases additional, but different and incompatible scheduling strategies. This means for now, the required scheduling properties need to be configured individually, depending on the chosen OS.

Moreover, scheduling strategy is defined per thread and the POSIX standard allows for modifying the scheduling policy at runtime for a given thread, using ``pthread_setschedparam()``. It is therefore not currently possible for the `AUTOSAR Adaptive Platform`_ to enforce a particular scheduling strategy for an entire process, but only for its first thread.

.. sw_req:: Scheduling policy
   :id: SWS_EM_01014
   :dng_id: 153380
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall configure the process scheduling policy (when launching a `process`_\ ) based on the relevant configuration :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPolicy`_.

   (`RS_EM_00002`_)

   .. verify:: A valid Process Scheduling Policy and priority configuration shall be successful.
      :id: VC_SWS_EM_01014

      A valid Process Scheduling Policy and priority configuration shall be successful.

For the detailed definitions of these policies, refer to `DOC_IEEE1003_2e_1_2d_2016`_. Note, ``SCHED_OTHER``  shall be treated as non real-time scheduling policy, and actual behavior of the policy is implementation specific. It should not be assumed that the scheduling behavior is compatible between different `AUTOSAR Adaptive Platform`_ implementations, except that it is a non real-time scheduling policy in a given implementation.

-

  .. sw_req:: Scheduling FIFO
     :id: SWS_EM_01041
     :dng_id: 153383
     :status: verified
     :safety_level: ASIL-B
     :securityrelevant: False
     :tags: vrte;dasy_idc5
     :satisfied_by:
         SC_EXM_PRD_LINUX,
         SC_EXM_PRD_QNX,
         SC_EXM_PRD_BASE,
         SC_EXM_UTILS

     `Execution Management`_ shall be able to configure FIFO scheduling using policy ``SCHED_FIFO`` .

     (`RS_EM_00002`_)

     .. verify:: When a Process configured with FIFO scheduling policy is spawned, then the main() thread of the resulting posix process shall have the FIFO scheduling policy.
        :id: VC_SWS_EM_01041

        When a Process configured with FIFO scheduling policy is spawned, then the main() thread of the resulting posix process shall have the FIFO scheduling policy.

-

  .. sw_req:: Scheduling Round-Robin
     :id: SWS_EM_01042
     :dng_id: 153384
     :status: verified
     :safety_level: ASIL-B
     :securityrelevant: False
     :tags: vrte
     :satisfied_by:
         SC_EXM_PRD_LINUX,
         SC_EXM_PRD_QNX,
         SC_EXM_PRD_BASE,
         SC_EXM_UTILS

     `Execution Management`_ shall be able to configure round-robin scheduling using policy ``SCHED_RR`` .

     (`RS_EM_00002`_)

     .. verify:: When a Process configured with RR scheduling policy is spawned, then the main() thread of the resulting posix process shall have the RR scheduling policy.
        :id: VC_SWS_EM_01042

        When a Process configured with RR scheduling policy is spawned, then the main() thread of the resulting posix process shall have the RR scheduling policy.

-

  .. sw_req:: Scheduling Other
     :id: SWS_EM_01043
     :dng_id: 153385
     :status: verified
     :safety_level: ASIL-B
     :securityrelevant: False
     :tags: vrte
     :satisfied_by:
         SC_EXM_PRD_LINUX,
         SC_EXM_PRD_QNX,
         SC_EXM_PRD_BASE,
         SC_EXM_UTILS

     `Execution Management`_ shall be able to configure non real-time scheduling using policy ``SCHED_OTHER`` .

     (`RS_EM_00002`_)

     .. verify:: When a Process configured with OTHER scheduling policy is spawned, then the main() thread of the resulting posix process shall have the OTHER scheduling policy.
        :id: VC_SWS_EM_01043

        When a Process configured with OTHER scheduling policy is spawned, then the main() thread of the resulting posix process shall have the OTHER scheduling policy.


Note that the Scheduling Policies specified here are the minimal set. Depending on the OS there may be more Scheduling Policies configurable.

While scheduling policies are not a sufficient method to guarantee Full Determinism, they contribute to improve it. While the aim is to limit CPU time for a process, scheduling policies apply to threads.

Note that while `Execution Management`_ will ensure the proper configuration for the first thread (that calls the ``main()``  function), it is the responsibility of the `process`_ itself to properly configure secondary threads.

.. sw_req:: Scheduling priority
   :id: SWS_EM_01015
   :dng_id: 153388
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall support the configuration of a scheduling priority when launching a `process`_ based on the relevant configuration :ref:`StartupConfig<ARMetaClass_StartupConfig>`.\ `StartupConfig.schedulingPriority`_.

   (`RS_EM_00002`_)

   .. verify:: When a Process configured with a specific priority spawned, then the main() thread of the resulting posix process shall have exactly this priority.
      :id: VC_SWS_EM_01015

      When a Process configured with a specific priority spawned, then the main() thread of the resulting posix process shall have exactly this priority.

The available priority range and actual meaning of the scheduling priority depends on the selected scheduling policy, see [constr_1692], [TPS_MANI_01061] and [TPS_MANI_01188] in `DOC_TPS_2d_ManifestSpecification`_.


Resource Management
"""""""""""""""""""

In general, for deterministic behavior the required computing time is guaranteed and violations are treated as errors, while best-effort subsystems are more robust and might be able to mitigate sporadic violations, e.g. by continuing the calculation at the next activation, or by providing a result of lesser quality. This means, if time (e.g. deadline or runtime budget) monitoring is in place, the reaction on deviations is different for deterministic and best-effort subsystems.

In fact, it may not even be necessary to monitor best-effort subsystems, since they by definition are doing only a function that may not succeed. This leads to an architecture where monitoring is an optional property.

The remaining critical property however is to guarantee that a particular process or set of processes cannot adversely affect the behavior of other processes.

To guarantee Full Determinism for the entire system, it is important to ensure Freedom From Interference, which the :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` contribute to ensure through the optional partitioning of available CPU and memory for the processes mapped to the group [:need:`SWS_EM_02107`][:need:`SWS_EM_02108`].

.. sw_req:: ResourceGroup assignment
   :id: SWS_EM_02106
   :dng_id: 153395
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall configure the `process`_ according to its :ref:`ResourceGroup<ARMetaClass_ResourceGroup>` membership.

   (`RS_EM_00005`_)

   .. verify:: It is possible to configure exactly one Resource Group per Process.
      :id: VC_SWS_EM_02106

      It is possible to configure exactly one Resource Group per Process.
      The cpu/memory limits shall then be applied to Processes according to their ResourceGroup membership.


Memory Budget and Monitoring
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

`process`_ require memory for their execution (e.g. code, data, heap, thread stacks). Over the course of its execution however, not all of this memory is required at all times, such that an OS can take advantage of this property to make these ranges of memory available on-demand, and provide them to other `process`_ when the memory is no longer used.

While this has clear advantages in terms of system flexibility as well as memory efficiency, it is also in the way of both Time Determinism and Full Determinism: when a range of memory that was previously unused should now be made available, the OS may have to execute some amounts of potentially-unbounded activities to make this memory available. Often, the reverse may also be happening, removing previously available (but unused) memory from the `process`_ under scope, to make it available to other `process`_. This is detrimental to an overall system determinism.

`Execution Management`_ should ensure that the entire memory range that deterministic `process`_ may be using is available at the start and for the whole duration of the respective `process`_ execution.

Applications not configured to be deterministic may be mapped on-demand.

In order to provide sufficient memory at the beginning of the execution of a `process`_, some properties may need to be defined for each `process`_.

.. sw_req:: Maximum heap
   :id: SWS_EM_02107
   :dng_id: 153402
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall configure the Maximum heap usage for a `process`_ with the value of :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.resourceConsumption`_.\ `ResourceConsumption.heapUsage`_.

   (`RS_EM_00005`_)

   .. verify:: The maximum heap usage of processes can be configured and a Process is spawned with this limit
      :id: VC_SWS_EM_02107

      The maximum heap usage of processes can be configured and a Process is spawned with this limit

Heap memory is used for dynamic memory allocation inside a `process`_ e.g. through ``malloc()``/``free()`` and ``new``/``delete``.

.. sw_req:: Maximum system memory usage
   :id: SWS_EM_02108
   :dng_id: 153404
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_BASE,
      SC_EXM_UTILS

   `Execution Management`_ shall configure the Maximum system memory usage of the `process`_ according to the configuration item :ref:`Process<ARMetaClass_Process>`.\ `Process.stateDependentStartupConfig`_.\ `StateDependentStartupConfig.resourceConsumption`_.\ `ResourceConsumption.systemMemoryUsage`_.

   (`RS_EM_00005`_)

   .. verify:: The maximum system memory usage of processes can be configured and a Process is spawned with this limit
      :id: VC_SWS_EM_02108

      The maximum system memory usage of processes can be configured and a Process is spawned with this limit

System memory can be used to create extra resources like file handles or semaphores, as well as creating new threads.

.. sw_req:: process pre-mapping
   :id: SWS_EM_02109
   :dng_id: 153406
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: Collides with xAAP strategy

   `Execution Management`_ shall pre-map a `process`_ if :ref:`Process<ARMetaClass_Process>`.\ `Process.preMapping`_ is set to true.

   (`RS_EM_00005`_)

Fully pre-mapping a `Modelled Process`_ ensures that code and data execution is not going to be delayed at its first execution by demand-loading. This helps providing Time Determinism during system startup and first execution phases, but also helps with safety where code handling error cases can be preloaded and made guaranteed to be available. In addition, pre-mapping avoids late issues where filesystem may be corrupted and part of the `Modelled Process`_ may not be loadable anymore.


Working Folder
^^^^^^^^^^^^^^

The working folder of a process is not defined by configuration but rather is deliberately left as an implementation-specific element. The required PSE51 POSIX profile does not define that an (Adaptive) `Application`_ may use the path or file argument for any function using a file pathname (e.g., ``open`` \ ), instead only to specify the name of the object without any file system semantics implied.

The PSE51 POSIX profile does not require the existence of a file system. Consequently, paths in `Adaptive Application`_ merely identify objects (e.g. in calls to ``open()`` or ``stat()``\ ). The usage of sub-parts of a given path (e.g. "``/data``" when "``/data/config.dat``" was given) is implementation-defined.

