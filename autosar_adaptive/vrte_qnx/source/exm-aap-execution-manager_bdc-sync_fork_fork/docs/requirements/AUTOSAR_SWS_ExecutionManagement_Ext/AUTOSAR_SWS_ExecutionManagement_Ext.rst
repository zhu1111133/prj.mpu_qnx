.. sectnum::

Introduction and functional overview
====================================

Acronyms and abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Dependencies to other functional clusters
=========================================

Requirements tracing
====================

Functional specification
========================

Execution manager scheduling configuration
------------------------------------------

.. sw_req:: exm scheduling policy
   :id: SWS_EM_EXT_175205
   :dng_id: 175205
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175205
   :satisfied_by:
      SC_EXM_LOG,
      SC_EXM_UTILS

   It should be possible to configure the scheduling policy of the execution manager process itself.

   .. verify:: If the exm's scheduling policy is configured (ExMConfig.so), any child Process started by the exm should be able to retrieve it by reading its parent's scheduling policy.
      :id: VC_SWS_EM_EXT_175205

      If the exm's scheduling policy is configured (ExMConfig.so), any child Process started by the exm should be able to retrieve it by reading its parent's scheduling policy.


.. sw_req:: It should be possible to configure the scheduling priority of the execution manager process itself.
   :id: SWS_EM_EXT_175206
   :dng_id: 175206
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175206
   :satisfied_by:
      SC_EXM_LOG,
      SC_EXM_UTILS

   It should be possible to configure the scheduling priority of the execution manager process itself.

   .. verify:: If the exm's scheduling priority is configured (ExMConfig.so), any child Process started by the exm should be able to retrieve it by reading its parent's scheduling priority.
      :id: VC_SWS_EM_EXT_175206

      If the exm's scheduling priority is configured (ExMConfig.so), any child Process started by the exm should be able to retrieve it by reading its parent's scheduling priority.


.. sw_req:: The execution manager should make the usage of the adaptive partitioning scheduler configurable by command line parameter.
   :id: SWS_EM_EXT_192894
   :dng_id: 192894
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_EXM_BASE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192894

   The execution manager should make the usage of the adaptive partitioning scheduler configurable by command line parameter.

   .. verify:: The APS should only be available when configured via a command line parameter
      :id: VC_SWS_EM_EXT_192894

      The APS should only be available when configured via a command line parameter


.. sw_req:: If any APS operation fails, the execution manager should report an error to the logging functionality.
   :id: SWS_EM_EXT_192896
   :dng_id: 192896
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_EXM_PRD_BASE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192896

   If any APS operation fails, the execution manager should report an error to the logging functionality.

   .. verify:: ExM calls a APS operation which fails (as e.g. APS is not configured in the QNX OS) and ExM logs an error
      :id: VC_SWS_EM_EXT_192896

      ExM calls a APS operation which fails (as e.g. APS is not configured in the QNX OS) and ExM logs an error


.. sw_req:: If a Process configuration requests the usage of APS or the configuration defines an APS partition and the APS support is deactivated in ExM, the ExM should report an error to logging functionality and ignore the APS related configuration
   :id: SWS_EM_EXT_192897
   :dng_id: 192897
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_EXM_MFE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192897

   If a Process configuration requests the usage of APS or the configuration defines an APS partition and the APS support is deactivated in ExM, the ExM should report an error to logging functionality and ignore the APS related configuration

   .. verify:: A Process is configured with APS configuration but APS is not activated for ExM. Hence ExM logs an error and ignores the APS configuration
      :id: VC_SWS_EM_EXT_192897

      A Process is configured with APS configuration but APS is not activated for ExM. Hence ExM logs an error and ignores the APS configuration



.. sw_req:: The execution manager should support to create adaptive partitions when run on QNX operating system.
   :id: SWS_EM_EXT_181280
   :dng_id: 181280
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181280
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager should support to create adaptive partitions when run on QNX operating system.

   .. verify:: For each configured Resource Group, an APS partition is created.
      :id: VC_SWS_EM_EXT_181280

      For each configured Resource Group, an APS partition is created.


.. sw_req:: The execution manager should support to assign processes to adaptive partitions on instantiation.
   :id: SWS_EM_EXT_181281
   :dng_id: 181281
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181281
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager should support to assign processes to adaptive partitions on instantiation.

   .. verify:: Each started Process should be assigned to a QNX APS partition, according to its Resource Group configuration.
      :id: VC_SWS_EM_EXT_181281

      Each started Process should be assigned to a QNX APS partition, according to its Resource Group configuration.


Secure process start
--------------------

.. sw_req:: No leak allowed
   :id: SWS_EM_EXT_175210
   :dng_id: 175210
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175210
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS
   :reject_reason: This requirement has become obsolete because p-ipc is used for both  StateClient and ExecClient APIs.

   The execution manager should only pass the necessary file handles to its child processes.

   .. verify:: Following standard file descriptors may be open: stin, stdout and stderr (0, 1, 2).
      :id: VC_SWS_EM_EXT_175210

      Following standard file descriptors may be open: stin, stdout and stderr (0, 1, 2).

      - SM should inherit exactly 3 additional file descriptors.
      - all other reporting Processes should inherit exactly 1 additional file descriptor
      - all other non-reporting Processes should inherit exactly 0 additional file descriptor

      All other possible file descriptors should be closed.


.. sw_req:: The execution manager should provide a file descriptor synchronization mechanism to all user callouts.
   :id: SWS_EM_EXT_185296
   :dng_id: 185296
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_185296, implemented_before
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS
   :reject_reason: This requirement has become obsolete because p-ipc is used for both  StateClient and ExecClient APIs.

   The execution manager should provide a file descriptor synchronization mechanism to all user callouts.

   .. verify:: The callout interfaces provide the synchronization mechanism for the test implementation.
      :id: VC_SWS_EM_EXT_185296

      The callout interfaces provide the synchronization mechanism for the test implementation.


.. sw_req:: The execution manager's file descriptor synchronization mechanism should support the user to prevent user file descriptors from leaking to children Processes.
   :id: SWS_EM_EXT_185297
   :dng_id: 185297
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_185297, implemented_before
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS
   :reject_reason: This requirement has become obsolete because p-ipc is used for both  StateClient and ExecClient APIs.

   The execution manager's file descriptor synchronization mechanism should support the user to prevent user file descriptors from leaking to children Processes.

   .. verify:: When the sync mechnism is in use:
      :id: VC_SWS_EM_EXT_185297

      When the sync mechanism is in use:
      - File descriptors used in the user callouts don't collide with the kernel's process spawn API.
      - File descriptors used in the user callouts are not leaked to the children processes of the exm process.


.. sw_req:: The execution manager should support to set the QNX security policy type of its child processes to a configurable value.
   :id: SWS_EM_EXT_175212
   :dng_id: 175212
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175212
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager should support to set the QNX security policy type of its child processes to a configurable value.

   .. verify:: A Process started with a specific secpol type name should have exactly the abilities of this secpol type.
      :id: VC_SWS_EM_EXT_175212

      A Process started with a specific secpol type name should have exactly the abilities of this secpol type.


.. sw_req:: If the QNX security policy type of a Process was not configured, the execution manager process should pass its own security policy type to the given Process.
   :id: SWS_EM_EXT_184464
   :dng_id: 184464
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184464
   :satisfied_by:
      SC_EXM_PRD_QNX

   If the QNX security policy type of a Process was not configured, the execution manager process should pass its own security policy type to the given Process.

   .. verify:: A Process configured without QNX security policy should inherit the security policy of the exm process.
      :id: VC_SWS_EM_EXT_184464

      A Process configured without QNX security policy should inherit the security policy of the exm process.


.. sw_req:: The execution manager should support to set the Linux cgroup association of its child processes to a configurable value.
   :id: SWS_EM_EXT_175213
   :dng_id: 175213
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175213
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_MFE

   The execution manager should support to set the Linux cgroup association of its child processes to a configurable value.

   .. verify:: Resource Groups configured map to the setting of cgroups when running on Linux OS
      :id: VC_SWS_EM_EXT_175213

      Resource Groups configured map to the setting of cgroups when running on Linux OS


.. sw_req:: The execution manager should support to set certain rlimits of its child processes
   :id: SWS_EM_EXT_181290
   :dng_id: 181290
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181290

   The execution manager should support to set certain rlimits of its child processes
   This includes:
   RLIMIT_AS  (for QNX and Linux)
   RLIMIT_CPU  (for QNX and Linux)
   RLIMIT_DATA  (for QNX and Linux)
   RLIMIT_STACK (for Linux)

   Note, that the setting of the RLIMIT_STACK and RLIMIT_CPU does not follow the AUTOSAR requirements [SWS_EM_02102] and [SWS_EM_02103].


   .. verify:: Process Resources configured map to the setting of RLIMITS when running on QNX
      :id: VC_SWS_EM_EXT_181290

      Process Resources configured map to the setting of RLIMITS when running on QNX and Linux


.. sw_req:: The execution manager should support to set the POSIX real user id and real group id of its child processes to a configurable value.
   :id: SWS_EM_EXT_175211
   :dng_id: 175211
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175211
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   The execution manager should support to set the POSIX real user id and real group id of its child processes to a configurable value.

   Note that the UID and GID can be set as GID elements. Below an example:

   .. code:: xml

      <PROCESS>
         <SHORT-NAME>process_X</SHORT-NAME>
         <ADMIN-DATA>
            <SDGS>
               <SDG GID="VRTE">
                  <SD GID="uid">1000</SD>
                  <SD GID="gid">1000</SD>
               </SDG>
            </SDGS>
         </ADMIN-DATA>

   ..

   .. verify:: When a Process configured with specific UID/GID values is spawned, it should retrieve the exact same values by calling getuid() and getgid().
      :id: VC_SWS_EM_EXT_175211

      When a Process configured with specific UID/GID values is spawned, it should retrieve the exact same values by calling getuid() and getgid().


.. sw_req:: If the POSIX real user id and real group id of a Process are not configured, the execution manager process should pass its own real user and real group.
   :id: SWS_EM_EXT_184460
   :dng_id: 184460
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184460
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX
   :reject_reason: This req is no longer compatible with the current xAAP security strategy. Any child of the EXM daemon should not be spawned per default with the same permissions as the EXM daemon. EXM daemon is a process with "higher" privileges in comparison to the rest of the processes. If UID and GID are not given the :need:`SWS_EM_EXT_184465` should be followed.

   .. warning::
      This requirement was in status "verified", but is no longer compatible with the current xAAP security strategy!

   If the POSIX real user id and real group id of a Process are not configured, the execution manager process should pass its own real user and real group.

   .. verify:: A Process without credential configuration should inherit the real user and real group id of the exm process.
      :id: VC_SWS_EM_EXT_184460

      A Process without credential configuration should inherit the real user and real group id of the exm process.

.. sw_req:: UID and GID Configuration Requirement for EXM Daemon Child Processes
   :id: SWS_EM_EXT_184465
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_STATE_CLIENT,
      PUB_ARA_EXM_STATECLIENT

   The requirement should ensure that during a Function Group State transition, if any involved process lacks configuration of either the UID or GID, the EXM daemon should perform the following actions:

   1. **Stop the Function Group State transition**: Allow State Management to decide on further actions.
   2. **Log the event**: Record the occurrence for future reference.
   3. **Set the current Function Group State to "Undefined Function Group State"**: Reflect the undefined status due to the configuration issue.
   4. **Report `kFailed` in the `ara::exec::StateClient::SetState` interface**: Indicate that the State change request cannot be fulfilled.
   5. **Report the `executionError` via the `ara::exec::StateClient::GetExecutionError` interface**: Communicate the specific execution error configured for the requested Function Group State.

   .. verify:: A Process without or with partial credential configuration should not be spawned.
      :id: VC_SWS_EM_EXT_184465

      A Process without a real user or real group id should cause that the FunctionGroupState transition fails, since that process should not be spawned.


.. sw_req:: Alternatively to the real user id and real group id configuration, the execution manager should support to set the user name and group name provided in the Operating System's configuration.
   :id: SWS_EM_EXT_184463
   :dng_id: 184463
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184463
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX
   :reject_reason: the current xAAP security concept only requires uid and gid as numbers and not strings. This requirement is no longer compatible to the ARXML configuration (only valid way for configuration). This requirement was tested via the ExMConfig manual configuration only.

   Alternatively to the real user id and real group id configuration, the execution manager should support to set the user name and group name provided in the Operating System's configuration.


.. sw_req:: If the user name of a Process was configured, the execution manager should set the POSIX supplementary groups of this Process according to the Operating System's configuration of the provided user name.
   :id: SWS_EM_EXT_184461
   :dng_id: 184461
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184461
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX
   :reject_reason: This req is no longer compatible with the current xAAP security strategy. The EXM daemon should set the supplementary groups based on the ARXML given configuration and not based on existing target with preconfigured supplementary groups. Only :need:`` applies.

   If the user name of a Process was configured, the execution manager should set the POSIX supplementary groups of this Process according to the Operating System's configuration of the provided user name.

   .. verify:: A Process configured with the named credentials will have the supplementary group configured in the Os.
      :id: VC_SWS_EM_EXT_184461

      A Process configured with the named credentials will have the supplementary group configured in the Os.

.. sw_req:: Handling of Configured Supplementary Group IDs for a Modelled Process
   :id: SWS_EM_EXT_184469
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   If one or more supplementary group IDs (sgids) are configured for a Modelled Process, the EXM daemon should set those supplementary groups to the spawned POSIX process. This parameter is optional, and therefore, no action is needed if no sgid is configured.

   The list of supplementary groups can be provided as a list of GID elements. Below is an example:

   .. code:: xml

      <PROCESS>
         <SHORT-NAME>process_X</SHORT-NAME>
         <ADMIN-DATA>
            <SDGS>
               <SDG GID="VRTE">
                  <SD GID="sgid">1000</SD>
                  <SD GID="sgid">2000</SD>
                  <SD GID="sgid">3000</SD>
                  ...
               </SDG>
            </SDGS>
         </ADMIN-DATA>

   ..

   .. verify:: Handling of configured supplementary group IDs of a Modelled Process
      :id: VC_SWS_EM_EXT_184469

      If a Modelled Process has no sgid elements, the posix process should not be mapped to any supplementary group. If a Modelled Process has one or mode sgids, those should be set by the EXM daemon to the spawned posix process, and access to the resources from those groups should be possible.


.. sw_req:: If the user name of a Process was not configured, the execution manager process should pass its POSIX supplementary groups to its child processes.
   :id: SWS_EM_EXT_184462
   :dng_id: 184462
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184462
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX
   :reject_reason: This req is no longer compatible with the current xAAP security strategy. Any child of the EXM daemon should not inherit per default the same sgids as the EXM daemon. EXM daemon is a process with "higher" privileges in comparison to the rest of the processes. Only the :need:`SWS_EM_EXT_184461` should apply.

   If the user name of a Process was not configured, the execution manager process should pass its POSIX supplementary groups to its child processes.

   .. verify:: - A Process configured without credentials should inherit the exm process supplementary groups.
      :id: VC_SWS_EM_EXT_184462

      - A Process configured without credentials should inherit the exm process supplementary groups.

      - A Process configured with credentials by id should inherit the exm process's supplementary group.


Process scheduling
------------------

.. sw_req:: If the scheduling priority of a Process is not configured, the execution manager should pass its own scheduling priority to this given Process.
   :id: SWS_EM_EXT_184466
   :dng_id: 184466
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184466
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   If the scheduling priority of a Process is not configured, the execution manager should pass its own scheduling priority to this given Process.

   .. verify:: A Process configured without scheduling information should inherit the scheduling of the exm process.
      :id: VC_SWS_EM_EXT_184466

      A Process configured without scheduling information should inherit the scheduling of the exm process.


.. sw_req:: If the scheduling policy of a Process is not configured, the execution manager should pass its own scheduling policy to this given Process.
   :id: SWS_EM_EXT_184467
   :dng_id: 184467
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184467
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   If the scheduling policy of a Process is not configured, the execution manager should pass its own scheduling policy to this given Process.

   .. verify:: A Process configured without scheduling information should inherit the scheduling of the exm process.
      :id: VC_SWS_EM_EXT_184467

      A Process configured without scheduling information should inherit the scheduling of the exm process.

.. sw_req:: Schedule configuration completeness for a Modelled Process should be assured
   :id: SWS_EM_EXT_184468
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   The execution manager should pass its own scheduling policy and priority to the given Process, if the Modelled Process has an incomplete schedule configuration. This means either priority or policy is not configured for the Modelled Process. See also :need:`SWS_EM_EXT_184467`, :need:`SWS_EM_EXT_184466` and :need:`SWS_EM_EXT_216707`.

   .. verify:: Schedule configuration inherited from EXM daemon if process has incomplete schedule configuration.
      :id: VC_SWS_EM_EXT_184468

      A Process configured without scheduling priority or policy information should inherit the scheduling of the EXM daemon.

.. sw_req:: Execution Management should configure the minimum guarantee of CPU time available globally for all Process belonging to each ResourceGroup when defined in the configuration, before loading a Process from this ResourceGroup.
   :id: SWS_EM_EXT_192444
   :dng_id: 192444
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192444
   :satisfied_by:
      SC_EXM_PRD_QNX

   NOTE: Set back into "in clarification" since the ResourceGroup handling is not properly implemented based on AUTOSAR, nor properly tested. The rework is planned in feature #28900

   Execution Management should configure the minimum guarantee of CPU time available globally for all Process belonging to each ResourceGroup when defined in the configuration, before loading a Process from this ResourceGroup.
   Info: this is an extension to [SWS_EM_02103]

   .. verify:: The value configured for ResourceGroup::SetResourceBudget corresponds to the scheduler's min cpu guarantee parameter.
      :id: VC_SWS_EM_EXT_192444

      The value configured for ResourceGroup::SetResourceBudget(uint8_t min_guarantee_param, ...) corresponds to the scheduler's min cpu guarantee parameter.


Execution manager availability
------------------------------

.. sw_req:: Formal modeling of graceful termination behavior
   :id: SWS_EM_EXT_175218
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR

   The formal modeling of graceful termination behavior for the EXM Daemon is implemented by the Admin-Data GracefulTermination as child
   element of the executable in the role of Execution Management.

   .. code:: xml

      <EXECUTABLE>
         <SHORT-NAME>exm</SHORT-NAME>
         <ADMIN-DATA>
            <SDGS>
               <SDG GID="xAAP">
                  <SD GID="GracefulTermination">True</SD>
               </SDG>
            </SDGS>
         </ADMIN-DATA>

   ..

   .. verify:: Parsing GracefulTermination configuration
      :id: VC_SWS_EM_EXT_175218

      When the GracefulTermination configuration is present, the EXM daemon is able to parse it.


.. sw_req:: Default value for attribute GracefulTermination
   :id: SWS_EM_EXT_175219
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR

   .. note:: This requirement is still under analyze and will be updated once the final concept is ready.

   If no GracefulTermination termination is present in the configuration of the executable in the role of Execution Management, the default value for the GracefulTermination should be False.

   .. verify:: GracefulTermination default value
      :id: VC_SWS_EM_EXT_175219

      If the GracefulTermination configuration is not present, the EXM daemon treats it as False.

.. sw_req:: Ignoring Catchable POSIX Signals During Adaptive Machine Operation
   :id: SWS_EM_EXT_175215
   :dng_id: 175215
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175215
   :satisfied_by:
      SC_EXM_BASE

   The execution manager should ignore safe-catchable POSIX signals to terminate and should not perform any self-termination as long as one or more child processes are still running.
   If any other POSIX signal is received, the execution manager should execute the default signal handling action.


   .. verify:: When EXM receives a safe-catchable POSIX signal, they are ignored if child processes are still running
      :id: VC_SWS_EM_EXT_175215

      When EXM receives a safe-catchable POSIX signals to terminate and a child-process is still running, the signal is ignored and the EXM daemon continues to running.



.. sw_req:: Graceful termination of the EXM daemon if Adaptive Machine is stopped
   :id: SWS_EM_EXT_175217
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_BASE

   The execution manager should terminate gracefully if no child-process is running and a termination signal is received.

   .. verify:: When EXM receives a catchable POSIX signal and no child-process runs, the signal is ignored
      :id: VC_SWS_EM_EXT_175217

      When EXM receives a catchable POSIX signal and no child-process runs, the EXM daemon starts graceful termination.


.. sw_req:: The execution manager should be robust against "denial of service" attacks.
   :id: SWS_EM_EXT_175216
   :dng_id: 175216
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175216

   The execution manager should be robust against "denial of service" attacks.

   .. verify:: The ExM is robust against excessive unintended use of its public Interfaces, especially the execution client.
      :id: VC_SWS_EM_EXT_175216

      The ExM is robust against excessive unintended use of its public Interfaces, especially the execution client.
      The ExM performs its duties while a Process reports his process state e.g. "kRunning" at high frequency



Process Management
------------------

.. sw_req:: The Execution Manager should read the Executable path from the execution manifest.
   :id: SWS_EM_EXT_180768
   :dng_id: 180768
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_180768
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG

   The Execution Manager should read the Executable path from the execution manifest.

   .. verify:: - Path is provided by execution manifest.
      :id: VC_SWS_EM_EXT_180768

      - Path is provided by execution manifest.
      - Path is successfully configured using the exm's configuration interface.
      - Configured Process can be started.

.. sw_req:: The Execution Manager should set the current working directory of each Process, as the same directory in which the Executable is installed.
   :id: SWS_EM_EXT_182552
   :dng_id: 182552
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_182552
   :satisfied_by:
      SC_EXM_MFE,
      SC_EXM_PRD_BASE,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_LINUX

   The Execution Manager should set the current working directory of each Process, as the same directory in which the Executable is installed.

   .. verify:: - Possibility to install different Executables in different directories.
      :id: VC_SWS_EM_EXT_182552

      - Possibility to install different Executables in different directories.
      - usage of getcwd() Posix call in Processes.


.. sw_req:: The execution management should limit the number of connections and file handles used per process
   :id: SWS_EM_EXT_197505
   :dng_id: 197505
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_197505

   The execution management should limit the number of connections and file handles used per process

   .. verify:: A Process started by ExM is not able to use more connections and file handles than configured
      :id: VC_SWS_EM_EXT_197505

      A Process started by ExM is not able to use more connections and file handles than configured


State Management
----------------

.. sw_req:: The Execution Manager should support FunctionGroupState transition requests from different FunctionGroups parallelly
   :id: SWS_EM_EXT_100170
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100170
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT,
      SC_EXM_FGCLT,
      SC_EXM_FGCTRL

   Using the ara::exec::StateClient::SetState API (:need:`SWS_EM_02278`) Execution Management should handle several FunctionGroupState
   requests coming from different FunctionGroups in parallel. Returning for each SetState() request the respective response.
   Requests from the same FunctionGroup should follow :need:`SWS_EM_02298`. See also :need:`DD_EXM_STATE_CLIENT_PARALLEL_CALLS`.

   .. verify:: VC_SWS_EM_EXT_100170
      :id: VC_SWS_EM_EXT_100170

      Multiple FunctionGroupState transitions are requested in parallel via SetState for different FunctionGroups. Some of the "first"
      FunctionGroupState transition requests should take longer as some of the "last" requests. So that it can be proved, that the
      responses from the "latest" requests are ready meanwhile the "first" transitions are still on going.

.. sw_req:: Support for Maximum Number of Parallel FunctionGroupState Transitions
   :id: SWS_EM_EXT_100171
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT,
      SC_EXM_FGCLT,
      SC_EXM_FGCTRL

   The Execution Manager should support parallel FunctionGroupState transitions up to the maximum number of modelled FunctionGroups.
   This ensures that even if all FunctionGroups are currently in transition, a recovery action from any FunctionGroup can be addressed
   by the Execution Manager immediately. The cancellation of ongoing transitions should follow the guidelines specified in :need:`SWS_EM_02298`.

   .. verify:: VC_SWS_EM_EXT_100171
      :id: VC_SWS_EM_EXT_100171

      Parallel FunctionGroupState transitions are done for as many FunctionGroups were modelled. Any incoming request for any FunctionGroup is taken
      immediately.

Configurability
---------------

.. sw_req:: The Execution Manager should support to load changes in configuration during runtime from the ECU configuration functionality.
   :id: SWS_EM_EXT_181286
   :dng_id: 181286
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_MFE,
      SC_EXM_EM_FULL
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181286

   The Execution Manager should support to load changes in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the ExM makes use of this configuration without restart.
      :id: VC_SWS_EM_EXT_181286

      A new configuration is deployed on the target and the ExM makes use of this configuration without restart.


.. sw_req:: Runtime Update of Processes
   :id: SWS_EM_EXT_090000
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_PROCESS_RUNTIME_UPDATE

   The Execution Manager should support the loading of changes related to **Processes** (addition, removal or modification)
   in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the process configuration gets updated/added/removed.
      :id: VC_SWS_EM_EXT_090000

      A new configuration is deployed on the target.

      - For a new Process: a new Process and its startup configuration was added and mapped to existing FunctionGroup states.
      - For an updated Process: the existing Process was mapped to e.g. more/less/other FunctionGroup states, or changes in the StartupConfiguration were done.
      - For removal: the existing Process was removed from the FunctionGroup state mappings. The Process ID cannot be reused.


.. sw_req:: Runtime Update of Function Groups
   :id: SWS_EM_EXT_090001
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_FUNCGROUP_RUNTIME_UPDATE

   The Execution Manager should support loading changes related to **Function Groups** (addition, removal, or modification)
   in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the FunctionGroup configuration gets updated/added/removed.
      :id: VC_SWS_EM_EXT_090001

      A new configuration is deployed on the target.

      - A new FunctionGroup was added and a new ID is assigned to it.
      - An existing FunctionGroup was updated (same ID but configuration was modified)
      - An existing FunctionGroup was removed, which means the Process mapped to its states are also unmapped.


.. sw_req:: Runtime update of Resource group during runtime
   :id: SWS_EM_EXT_090002
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_RESGROUP_RUNTIME_UPDATE

   The Execution Manager should support to load changes related to **Resource Groups** (add/remove/change)
   in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the ResourceGroup configuration gets updated.
      :id: VC_SWS_EM_EXT_090002

      A new configuration is deployed on the target.
      The ResourceGroup configured in the MachineManifest is updated when EXM loads the configuration, e.g. during state transitions.


Error Management
----------------

.. sw_req:: The Execution Manager should report internally detected errors in form of an user error callback function.
   :id: SWS_EM_EXT_181013
   :dng_id: 181013
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181013
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_EM_FULL,
      SC_EXM_BASE
   :reject_reason: All the errors mentioned in the requirement are reported through AraLog. EXMConfig Library is considered deprecated and should not be used

   The Execution Manager should report internally detected errors in form of an user error callback function.

   .. verify:: - Error callback functions interface are available.
      :id: VC_SWS_EM_EXT_181013

      - Error callback functions interface are available.
      - If any Application error (unexpected termination, unexpected reporting, timeout) happens, an error should be reported.


.. sw_req:: The Execution Manager should report resource exceeding activities of processes if accessible.
   :id: SWS_EM_EXT_181282
   :dng_id: 181282
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181282

   The Execution Manager should report resource exceeding activities of processes if accessible.

   .. verify:: Process resource limit violations are reported as errors via the logging functionality
      :id: VC_SWS_EM_EXT_181282

      Process resource limit violations are reported as errors via the logging functionality


Logging
-------

.. sw_req:: The Execution Manager should support logging of internal event via ara::log.
   :id: SWS_EM_EXT_181284
   :dng_id: 181284
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181284
   :satisfied_by:
      SC_EXM_EM_FULL,
      SC_EXM_BASE,
      SC_EXM_FGCTRL,
      SC_EXM_FGM,
      SC_EXM_LOG

   The Execution Manager should support logging of internal event via ara::log.

   .. verify:: Verified by Design
      :id: VC_SWS_EM_EXT_181284

      Verified by Design


.. sw_req:: The Execution Manager should classify each log message according to the ara::log defined log levels.
   :id: SWS_EM_EXT_181285
   :dng_id: 181285
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181285
   :satisfied_by:
      SC_EXM_LOG,
      SC_EXM_EM_FULL,
      SC_EXM_BASE,
      SC_EXM_FGCTRL,
      SC_EXM_FGM

   The Execution Manager should classify each log message according to the ara::log defined log levels.

   .. verify:: Verified by Design
      :id: VC_SWS_EM_EXT_181285

      Verified by Design


Thread Client
-------------

.. sw_req:: Thread Creation Support in Thread Client Functionality
   :id: SWS_EM_EXT_216683
   :dng_id: 216683
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216683

   The Thread Client functionality shall support the creation of threads. Upon creation of a thread, the Thread Client functionality shall take the passed attribute reference as a string.

   .. verify:: The configured attributes should apply to the created thread.
      :id: VC_SWS_EM_EXT_216683

      The configured attributes should apply to the created thread.


.. sw_req:: A thread attribute reference should contain information on the thread attributes
   :id: SWS_EM_EXT_216889
   :dng_id: 216889
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216889

   Note1: Implementation not working and still under research.

   Note2: When the requirement will be set on status verified, "satisfied_by:" links should be added(SC_EXM_THCLT, PUB_ARA_EXM_EXECUTIONCLIENT)

   A thread attribute reference should contain information on the thread attributes:
   - Thread namePrefix
   - Thread scheduling priority
   - Thread scheduling policy
   - CPU affinity
   - Stack size
   Each of these elements are optional. If not configured, :need:`SWS_EM_EXT_216691`, :need:`SWS_EM_EXT_216692`, :need:`SWS_EM_EXT_216693`, :need:`SWS_EM_EXT_216694` apply.

   .. verify:: A thread is created with its set attributes name, sched prio, sched policiy, CPU affinity, stack size
      :id: VC_SWS_EM_EXT_216889

      A thread is created with its set attributes namePrefix, sched prio, sched policiy, CPU affinity, stack size


.. sw_req:: The ThreadClient should create a thread using OS specific default thread attributes, when the provided attribute reference is non existent.
   :id: SWS_EM_EXT_216684
   :dng_id: 216684
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216684
   :reject_reason: Setting default values in case the values are not configured in ARXML should be treated cannot be defined in one requirement, since depending on the property a different action is needed. Therefore atomic requirements will replace this requirement.

   The ThreadClient should create a thread using OS specific default thread attributes, when the provided attribute reference is non existent.

   .. verify:: The OS default attributes should apply to the created thread.
      :id: VC_SWS_EM_EXT_216684

      The OS default attributes should apply to the created thread.

.. sw_req:: Default value for thread's namePrefix
   :id: SWS_EM_EXT_216691
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(SC_EXM_THCLT, PUB_ARA_EXM_EXECUTIONCLIENT)

   If the thread namePrefix is not configured in the Execution Manifest, the ThreadClient should create a thread with empty string as namePrefix. The value should be then available when calling the ThreadAttr::getThreadNamePrefix().

   .. verify:: Verify default thread namePrefix
      :id: VC_SWS_EM_EXT_216691

      No configuration is provided for the thread namePrefix. After creation of the thread, its namePrefix should be an empty string.

.. sw_req:: Default value for thread's nameSuffix
   :id: SWS_EM_EXT_216695
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT

   If the thread nameSuffix is passed as empty string when calling the creation of a thread, the ThreadClient should set the default string "thread".

   .. verify:: Verify default thread nameSuffix
      :id: VC_SWS_EM_EXT_216695

      When a process calls the creation of a thread via the ThreadClient API and the nameSuffix is an empty string, the ThreadClient should internally change the empty string to "thread".

.. sw_req:: Default values for thread's schedule policy and priority
   :id: SWS_EM_EXT_216692
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(SC_EXM_THCLT, PUB_ARA_EXM_EXECUTIONCLIENT)

   If the thread's schedule policy or priority are not configured in the Execution Manifest, the ThreadClient should create a thread using the same schedule policy and priority as the parent thread.

   .. verify:: Verify default thread schedule policy and priority
      :id: VC_SWS_EM_EXT_216692

      In the following 3 cases the thread's schedule policy and priority should be the same as its parent thread:

      - no schedule policy, no schedule priority
      - schedule policy given, not no schedule priority
      - no schedule policy, but schedule priority given

.. sw_req:: Default value for thread's cpu mask
   :id: SWS_EM_EXT_216693
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(SC_EXM_THCLT, PUB_ARA_EXM_EXECUTIONCLIENT)

   If the thread's cpu mask is not configured in the Execution Manifest, the ThreadClient should create a thread using the OS specific default thread attribute. The value should be then available when calling the ThreadAttr::getThreadRunmask().

   .. verify:: Verify default thread cpu mask
      :id: VC_SWS_EM_EXT_216693

      No cpu mask configuration is provided for the thread. After creation of the thread, its cpu mask is set by the OS with the OS default value and the same value can be retrieved via ThreadAttr::getThreadRunmask().

.. sw_req:: Default value for thread's stack size
   :id: SWS_EM_EXT_216694
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(SC_EXM_THCLT, PUB_ARA_EXM_EXECUTIONCLIENT)

   If the thread's stack size is not configured in the Execution Manifest, the ThreadClient should create a thread using the OS specific default thread attribute. The value should be then available when calling the ThreadAttr::getThreadStackSize().

   .. verify:: Verify default thread stack size
      :id: VC_SWS_EM_EXT_216694

      No stack size configuration is provided for the thread. After creation of the thread, its stack size is set by the OS with the OS default value and the same value can be retrieved via ThreadAttr::getThreadStackSize().

.. sw_req:: The ThreadClient should provide the possibility to retrieve information whether the thread creation was successful.
   :id: SWS_EM_EXT_216685
   :dng_id: 216685
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216685

   The ThreadClient should provide the possibility to retrieve information whether the thread creation was successful.

   .. verify:: An assertion method should signal successful creation of the thread, which forwards the return status of the OS thread api.
      :id: VC_SWS_EM_EXT_216685

      An assertion method should signal successful creation of the thread, which forwards the return status of the OS thread api.


.. sw_req:: The ThreadClient should provide an interface to join a created thread.
   :id: SWS_EM_EXT_216686
   :dng_id: 216686
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216686

   The ThreadClient should provide an interface to join a created thread.

   .. verify:: The kernel thread object is destructed after the ThreadClient thread is joined
      :id: VC_SWS_EM_EXT_216686

      The kernel thread object is destructed after the ThreadClient thread is joined


.. sw_req:: A thread created by the ThreadClient should be joined implicitly when moving out of scope.
   :id: SWS_EM_EXT_216687
   :dng_id: 216687
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216686

   A thread created by the ThreadClient should be joined implicitly when moving out of scope.

   .. verify:: The kernel thread object is destructed after a ThreadClient thread moves out of scope
      :id: VC_SWS_EM_EXT_216687

      The kernel thread object is destructed after a ThreadClient thread moves out of scope


.. sw_req:: Access to OS-Specific Thread Attributes for Given Thread Attribute Reference
   :id: SWS_EM_EXT_216688
   :dng_id: 216688
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216688

   The ThreadClient functionality should provide an interface to access the OS-specific thread attributes for a given thread attribute reference.

   **Note:** Implementation for Linux is currently missing, and the implementation is not functioning as expected and is still under research.

   .. verify:: A Process can retrieve the thread attributes for a thread attribute reference from the ThreadClient. The Os specific attributes match the configuration.
      :id: VC_SWS_EM_EXT_216688

      A Process can retrieve the thread attributes for a thread attribute reference from the ThreadClient. The Os specific attributes match the configuration.


.. sw_req:: Configuration of thread attributes as Environmental Variables in Execution Manifest of the process
   :id: SWS_EM_EXT_216689
   :dng_id: 216689
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216689

   The thread attributes for a thread attribute reference should be configured as Environmental Variables and therefore should be retrieved from the Execution Manifest of the process via Flatbuffers.

   .. verify:: The thread attributes parsing validation
      :id: VC_SWS_EM_EXT_216689

      The thread attributes for a thread attribute reference are equal to thread attributes configured in the ARXML Execution Manifest of the process.

.. sw_req:: Mandatory keys and prefix for ARXML threads configuration for the ThreadClient
   :id: SWS_EM_EXT_216690
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_THCLT

   The KEY-element of a thread attribute used by the ThreadClient should start with the prefix "EXM_PROC_THREAD_ATTRIBUTE_" followed by a customized string. Pattern: EXM_PROC_THREAD_ATTRIBUTE_<customized string>.
   The VALUE-element should define a map between one of the following allowed attributes and its value:

   - "namePrefix"
   - "policy"
   - "priority"
   - "runmask"
   - "stacksize"

   Code example:

   .. code-block:: xml

      <STARTUP-CONFIG>
         <SHORT-NAME>StartupConfig</SHORT-NAME>
         <ENVIRONMENT-VARIABLES>
            ...
            <TAG-WITH-OPTIONAL-VALUE>
               <KEY>EXM_PROC_THREAD_ATTRIBUTE_AllAttrSet</KEY>
               <VALUE>{"namePrefix":"ThreadNameA","runmask":2,"priority":1,"stacksize":524288,"policy":"SCHED_FIFO"}</VALUE>
            </TAG-WITH-OPTIONAL-VALUE>
            <TAG-WITH-OPTIONAL-VALUE>
               <KEY>EXM_PROC_THREAD_ATTRIBUTE_ThreadNameAttrSet</KEY>
               <VALUE>{"namePrefix":"ThreadNameD"}</VALUE>
            </TAG-WITH-OPTIONAL-VALUE>
            <TAG-WITH-OPTIONAL-VALUE>
               <KEY>EXM_PROC_THREAD_ATTRIBUTE_SchedulingFIFOAttrSet</KEY>
               <VALUE>{"priority":1,"policy":"SCHED_FIFO"}</VALUE>
            </TAG-WITH-OPTIONAL-VALUE>
            <TAG-WITH-OPTIONAL-VALUE>
               <KEY>EXM_PROC_THREAD_ATTRIBUTE_SchedulingRRAttrSet</KEY>
               <VALUE>{"priority":1,"policy":"SCHED_RR"}</VALUE>
            </TAG-WITH-OPTIONAL-VALUE>
            ...
         </ENVIRONMENT-VARIABLES>

   ..

   .. verify:: The thread attribute for ThreadClient usage
      :id: VC_SWS_EM_EXT_216690

      Within the environmemtal variables of a process, those starting with the prefix EXM_PROC_THREAD_ATTRIBUTE_ are parsed and used by the ThreadClient APIs.


Daemon Mode
-----------

.. sw_req:: The Execution Manager should support daemon mode.
   :id: SWS_EM_EXT_239950
   :dng_id: 239950
   :status: implemented
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_239950

   The Execution Manager should support daemon mode.
   Once it is started , It should detach itself from the invoking process group and run independently

   .. verify:: ExM should be started as daemonized
      :id: VC_SWS_EM_EXT_239950

      ExM should be started as daemonized
      [When ExM is started (by the startup script), it should run like a daemon]

Reloading of Configuration
--------------------------

.. sw_req:: Triggering Configuration Reparse by Loader Component via ExM
   :id: SWS_EM_EXT_100001
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100001

   The ExM should receive the trigger from the UCM and subsequently trigger the loader component to reparse the configuration.

   .. verify:: Request UCM trigger, observe EXM configuration
      :id: VC_SWS_EM_EXT_100001

      Request UCM trigger, observe EXM configuration

.. sw_req:: Retrieving Updated Configuration Information After UCM Trigger
   :id: SWS_EM_EXT_100003
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100003

   Upon receiving the trigger from the UCM, the EXM should retrieve the new information from the reparsed ECU configuration. This information includes FunctionGroup names, FunctionGroupState names, and Process names.

   .. verify:: Request UCM trigger, verify validity of retrieved information
      :id: VC_SWS_EM_EXT_100003

      Request UCM trigger, verify validity of retrieved information

.. sw_req:: Return Value from EXM for UCM-Trigger-API
   :id: SWS_EM_EXT_100004
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100004

   The EXM should return a value, regardless of the results, which is used by the UCM-Trigger-API.

   .. verify:: Request UCM trigger, observe EXM return value
      :id: VC_SWS_EM_EXT_100004

      Request UCM trigger, observe EXM return value

.. sw_req:: EXM should perform a merge between the new retrieved lists and the internal stored DB
   :id: SWS_EM_EXT_100005
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100005

   Considerations for merge:
      * existing elements, which were just updated, should keep their IDs
      * new elements should be added to the internal lists, and new IDs should be assigned to them
      * removed elements should be removed from the internal lists

   .. verify:: Request UCM trigger, observe EXM internal lists
      :id: VC_SWS_EM_EXT_100005

      Request UCM trigger, observe EXM internal lists

Interaction with Platform Health Management
-------------------------------------------

For more detailed information see the concepts :ref:`Process State Client API as support for Process Supervision<process_state_client_concept>`
and :ref:`Process State Client API as EXM unrecoverable state notification<exm_unrecoverable_state_phm_concept>`.

The "process data base provider" interface provides the API used by the Execution Management (EXM)
in order to gather and provide information about the project configuration and assigned IDs to the Platform Health Management (PHM)

The content of the database is

   - Mappings between: FunctionGroupState and assigned ID
   - Mappings between: Modelled Process and assigned ID

where the IDs are assigned by EXM and the FunctionGroupState and Modelled Processes have an absolute AUTOSAR Path
   e.g. AR_Package_1/AR_Package_2/Process_X

The absolute AUTOSAR Path assures that those elements can be identified by EXM and PHM.

Moreover this API notifies as well whenever the EXM process changes to the *unrecoverable state* due a a critical error.

.. sw_req:: Open IPC communication channel for `exm::pdbp::IProcessDataBaseProvider` API.
   :id: SWS_EM_EXT_100101
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100101, processstateclient

   The `exm::pdbp::IProcessDataBaseProvider::Init` function should open the communication channel (e.g. POSIX shared memory) to allow
   writing to the ProcessDataBase.

   If an error occurs while setting IPC communication, it should return `exm::psc::ProcessStateClientErrc::kCommunicationError`.
   For any other error `exm::psc::ProcessStateClientErrc::kGeneralError`.

   The opening of the IPC communication from the reader side is handled by :need:`SWS_EM_EXT_100156`.

   .. verify:: Open IPC communication channel
      :id: VC_SWS_EM_EXT_100101

      IPC communication channel is ready. It has the needed access rights in order to start writing information.

.. sw_req:: Writing FunctionGroupStates and Modelled Processes with `exm::pdbp::IProcessDataBaseProvider::WriteProcessDataBase`
   :id: SWS_EM_EXT_100102
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100102, processstateclient

   The EXM should collect FunctionGroupStates and Modelled Processes from the current configuration and write them into shared memory using
   the communication channel :need:`SWS_EM_EXT_100101`.

   If an error occurs while writing, it should return `exm::psc::ProcessStateClientErrc::kCommunicationError`.
   For any other error, it should return `exm::psc::ProcessStateClientErrc::kGeneralError`.

   .. verify:: Prepare mappings based on the parsed configuration and write to shared memory
      :id: VC_SWS_EM_EXT_100102

      The mappings collecting the functionGroupState and Process Modelled configuration should correspond to the ARXML project configuration
      and should follow the same AUTOSAR Paths as in the ARXML model. EXM is able to write the data, so that it can be shared asynchronous
      with PHM.

The data written by :need:`SWS_EM_EXT_100102` is parsed via :need:`SWS_EM_EXT_100151`.

.. sw_req:: Non-Reporting processes and self-terminated-processes should not be part of the ProcessDataBase
   :id: SWS_EM_EXT_100103
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100103, processstateclient
   :reject_reason: This requirement has become obsolete because the reporting processes are relevant in the PHM supervision concept, and therefore
   are required in the ProcessDataBase.

   Non-reporting processes and self-terminated-processes are not consider for the PHM Supervision, and therefore should not be part
   of the process database written by :need:`SWS_EM_EXT_100102`.

   .. verify:: Non-reporting processes and self-terminated-processes are not present in the process database
      :id: VC_SWS_EM_EXT_100103

      Even if non-reporting processes and self-terminated-processes are present in the project configuration, they should not be present
      in the process database.

.. sw_req:: Only Reporting processes should be considered in the ProcessDataBase
   :id: SWS_EM_EXT_100110
   :status: implemented
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: processstateclient

   Only reporting processes (non self-terminated and self-terminated) are relevant to the PHM supervision concept, and therefore should be part
   of the process database written by :need:`SWS_EM_EXT_100102`.

   NOTE: when this requirement is implemented, it will invalidate :need:`SWS_EM_EXT_100103`.

   .. verify:: Only Reporting processes should be considered in the ProcessDataBase
      :id: VC_SWS_EM_EXT_100110

      Even if non-reporting processes (non-self-terminated and self-terminated-processes) are present in the project configuration, they should not be present
      in the process database. Reporting processes (regardless of termination behaviour) are present in the process database.

.. sw_req:: Execution Management ProcessState supervision constraints
   :id: SWS_EM_EXT_239963
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: processstateclient, exm_supervision

   Enforing :need:`SWS_EM_EXT_239963`, the *Execution Management* *ProcessState* changes should not be communicated via the *ProcessStateClient*,
   and therefore the *Execution Management* *Modelled Process* should not be part of the *ProcessDataBase* as well.
   *PHM* treats the supervision of the *Execution Management* daemon in the scope of *ProcessState* changes in a special manner.

   .. verify:: VC_SWS_EM_EXT_239963
      :id: VC_SWS_EM_EXT_239963

      Even if the *Execution Management* has a dummy *ExecutionManifest* (see :need:`SWS_EM_EXT_239962`) with a configured *Modelled Process*, this
      process is completly ignored in the *ProcessDataBase* and *ProcessStateClient* logic.

.. sw_req:: Cleaning ProcessDataBase Data Before Writing New Database
   :id: SWS_EM_EXT_100104
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100104, processstateclient

   During machine startup and an update session, the process database should be written into shared memory. Before writing it, the data from the
   previous database should be completely removed using `exm::pdbp::IProcessDataBaseProvider::CleanProcessDataBase`.

   If an error occurs while cleaning the database, it should return `exm::psc::ProcessStateClientErrc::kCommunicationError`.
   For any other error, it should return `exm::psc::ProcessStateClientErrc::kGeneralError`.

   .. verify:: Before writing a process database, the previous database is cleaned
      :id: VC_SWS_EM_EXT_100104

      Before writing a process database, the previous database is cleaned.

.. sw_req:: Appending FunctionGroupState to Process Database
   :id: SWS_EM_EXT_100105
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100105, processstateclient

   During the parsing of the project configuration, each FunctionGroupState and its assigned ID should be appended 
   to the process database via  `exm::pdbp::IProcessDataBaseProvider::AppendFuncGroupStateWithId`.

   Each FunctionGroupState is defined using its AUTOSAR Path.

   .. verify:: Collecting all FunctionGroupStates from the current project
      :id: VC_SWS_EM_EXT_100105

      The configured FunctionGroupStates from the project should be stored with their Ids and using the AUTOSAR paths in the
      process database.

.. sw_req:: Appending Modelled Process to Process Database
   :id: SWS_EM_EXT_100106
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100106, processstateclient

   During the parsing of the project configuration, each Modelled Process and its assigned ID should be appended to 
   the process database via `exm::pdbp::IProcessDataBaseProvider::AppendProcessWithId`. The relevant processes for PHM are
   defined in :need:`SWS_EM_EXT_100103`.

   Each Modelled Process is defined using its AUTOSAR Path.

   .. verify:: Collecting all relevant to PHM Modelled Processes from the current project
      :id: VC_SWS_EM_EXT_100106

      The configured FunctionGroupStates from the project should be stored with their Ids and using the AUTOSAR paths in the
      process database.

.. sw_req:: Opening IPC Communication Channel for `exm::psn::IProcessStateNotifier` API.
   :id: SWS_EM_EXT_100107
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100107, processstateclient

   The `exm::psn::IProcessStateNotifier::Init` function should open the communication channel (e.g. POSIX shared memory) 
   to allow writing ProcessState changes of POSIX processes.

   If an error occurs while setting up IPC communication, it should return `exm::psc::ProcessStateClientErrc::kCommunicationError`.
   For any other error, it should return `exm::psc::ProcessStateClientErrc::kGeneralError`.

   The opening of the IPC communication from the reader side is handled by :need:`SWS_EM_EXT_100160`.

   .. verify:: Open IPC communication channel
      :id: VC_SWS_EM_EXT_100107

      IPC communication channel is ready. It has the needed access rights in order to start writing information.


.. sw_req:: Storing Relevant Process State Changes for PHM Supervision
   :id: SWS_EM_EXT_100108
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100108, processstateclient

   POSIX processes changing to the Process-State STARTING (INITIALIZING), RUNNING, TERMINATING, and TERMINATED should be notified to PHM via
   `exm::psn::IProcessStateNotifier::QueuePosixProcess`.

   .. note:: STARTING is a process state. INITIALIZING is an execution state. Both covers the process initialization before reaching RUNNING.

   The relevant processes to trace are defined by :need:`SWS_EM_EXT_100103`.

   The reading of this data is handled by :need:`SWS_EM_EXT_100160`.

   Please note that overflow handling is implementation-specific on the `exm::psn::IProcessStateNotifier` side and that PHM can be informed by
   :need:`SWS_EM_EXT_100167` in the scope of `exm::psc::ProcessStateClient`.

   .. uml:: ../../architecture/diagrams/sequence-diagrams/process_lifecycle/process_state.puml

   .. verify:: Posix process state changes are traced and stored.
      :id: VC_SWS_EM_EXT_100108

      Whenever a posix process changes from state, the notification is written via IPC mechanism.

.. sw_req:: POSIX Process Notification via `exm::psc::PosixProcess`
   :id: SWS_EM_EXT_100109
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_PSN,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100109, processstateclient

   The POSIX process state change notifications should be performed by populating the current POSIX process status using
   the structure  `exm::psc::PosixProcess`, as defined in :need:`SWS_EM_EXT_100169`.

   .. verify:: The notification of process state changes is done using PosixProcess structure
      :id: VC_SWS_EM_EXT_100109

      Whenever a posix process changes from process-state and is relevant to the PHM supervision, the complete process current status
      is collected using the `exm::psc::PosixProcess` structure.

-------------------
Unrecoverable state
-------------------

The unrecoverable state is a special internal state from the Execution Management, triggered by an error, which the Execution
Management can no longer handle, neither with internal recovery actions, nor via State Management recovery actions.

For more details please refer to: :ref:`EXM unrecoverable state<exm_unrecoverable_state_phm_concept>`.

.. sw_req:: Unrecoverable State Transition on OS Interaction Failure
   :id: SWS_EM_EXT_100111
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_PRD_BASE,
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_PSN,
      SC_EXM_PSC
   :tags: unrecoverable_state

   If the Execution Management cannot interact with the operating system APIs, it should enter the unrecoverable state. In this state,
   the ProcessStateClient APIs should return only the error `exm::psc::ProcessStateClientErrc::kNoOsInteraction`, 
   providing the error description via the `ErrorDomain::Message`.

   .. verify:: VC_SWS_EM_EXT_100111
      :id: VC_SWS_EM_EXT_100111

      Preparing an environment, where the existing APIs used by the EXM daemon when starting and terminating processes are failing,
      and test that the process implementing the ProcessStateClient retrieves `exm::psc::ProcessStateClientErrc::kNoOsInteraction` when
      requesting any API.

   Possible examples (but not limited to) are:

   - Execution Management is unable to spawn Processes,
   - Execution Management cannot set the CpuMask of a process to be spawned,
   - Execution Management cannot kill processes (SIGKILL not working)

   Note that if processes cannot be spawned nor terminated, the FunctionGroupState transition will fail. STM may try to request other
   FunctionGroupState transitions in the scope of recovery actions, but since the problem does not relay in the transition itself, but
   rather the EXM daemon is no longer working properly, any successive FunctionGroupState transition is expected to failed. Therefore
   notifying this critical error as soon as possible, and not waiting until STM recognizes that something wrong is happing to the EXM
   daemon, is the main purpose of this notification to PHM.


.. sw_req:: Unrecoverable State Transition on Loss of Communication with State Management
   :id: SWS_EM_EXT_100112
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
       PUB_ARA_EXM_STATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_STATE_CLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC
   :tags: unrecoverable_state

   If Execution Management loses connection to State Management, if State Management fails to start, or if State Management starts 
   but the startup timeout is reached [:need:`SWS_EM_02310`], the Execution Management should enter the unrecoverable state.
   In this state, the ProcessStateClient APIs should return only the error `exm::psc::ProcessStateClientErrc::kNoStateManagement`,
   providing the error description via the `ErrorDomain::Message`.

   .. verify:: VC_SWS_EM_EXT_100112
      :id: VC_SWS_EM_EXT_100112

      Preparing an environment, where the the EXM daemon cannot respond to the SetState or GetExecutionError since connection is broken,
      or where the STM daemon cannot start, or starts but never reports kRunning. In any case the process implementing the ProcessStateClient
      should retrieve `exm::psc::ProcessStateClientErrc::kNoStateManagement` when requesting any API.

.. sw_req:: Unrecoverable State Transition on Failure to Reload Configuration After UCM Rollback
   :id: SWS_EM_EXT_100113
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN,
      SC_EXM_PSC
   :tags: unrecoverable_state

   If Execution Management cannot reload the processed manifests (configuration) after a UCM rollback, it should enter the unrecoverable state.
   In this state, the ProcessStateClient APIs should return only the error `exm::psc::ProcessStateClientErrc::kNoExmConfiguration`, providing 
   the error description via the `ErrorDomain::Message`.

   .. verify:: VC_SWS_EM_EXT_100113
      :id: VC_SWS_EM_EXT_100113

      Preparing an environment, where the reloading of the configuration is not working (e.g. configuration not found, corrupted, without read access)
      and then calling again the reloading of the configuration (simulating rollback procedure from UCM). The 2nd reloading should also fail and
      the process implementing the ProcessStateClient should retrieve `exm::psc::ProcessStateClientErrc::kNoExmConfiguration` when
      requesting any API.

   Please note, that after the first try for reloading the Execution Management configuration, any error will be reported back to the UCM via
   the `exm::em::UcmTriggerReceiver::exm_reparse`. Changing to the unrecoverable state at that point in time would limit the UCM to perform
   a rollback as recovery action. If the reloading of the Execution Management configuration persist to fail after the original configuration
   was deployed by UCM in the scope of a Rollback, then this is a critical error for the Execution Management and should be notified to the PHM
   immediately.

----------------------------------------
Supervision of the Execution Management
----------------------------------------

.. sw_req:: Alive Supervision for the Execution Management
   :id: SWS_EM_EXT_239967
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_CFGLDR,
      SC_EXM_EM_FULL,
      SC_EXM_SES_REPORTER,
      SC_EXM_UTILS
   :tags: exm_supervision

   The Execution Management process should provide Alive Supervision notifications to the PHM process via the interface SupervisedEntity::reportCheckpoint().
   Please refer to the Alive Supervision concept :ref:`here<exm_alive_supervision_concept>`.

   .. verify:: VC_SWS_EM_EXT_239967
      :id: VC_SWS_EM_EXT_239967

      The Execution Management process reports to the PHM process periodic Alive Supervision Checkpoints following the requirements from
      this chapter and the related concept.

.. sw_req:: Earliest start of the Execution Management supervision
   :id: SWS_EM_EXT_239961
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_SES_REPORTER,
      SC_EXM_APL
   :tags: exm_supervision

   The Execution Management should start sending the PHM the Checkpoints related to any type of supervision only after the process with
   the SoftwareClusterAffiliation PLATFORM_HEALTH_MANAGEMENT reported kRunning.

   .. verify:: VC_SWS_EM_EXT_239961
      :id: VC_SWS_EM_EXT_239961

      The exm daemon waits until a process with the SoftwareClusterAffiliation equals to PLATFORM_HEALTH_MANAGEMENT send the kRunning,
      and inmmediatly after that starts its alive supervision Checkpoints.

.. sw_req:: Extended value for attribute Process.functionClusterAffiliation
   :id: SWS_EM_EXT_239962
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_CFGLDR
   :tags: exm_supervision

   The Execution Management should have a dummy ExecutionManifest where its process can be identified via the attribute
   Process.functionClusterAffiliation with the value EXECUTION_MANAGEMENT

   Example:

   .. code:: xml

      <PROCESS>
         <SHORT-NAME>name of the execution management process</SHORT-NAME>
         <EXECUTABLE-REF DEST="EXECUTABLE">refenrece to executbale</EXECUTABLE-REF>
         <FUNCTION-CLUSTER-AFFILIATION>EXECUTION_MANAGEMENT</FUNCTION-CLUSTER-AFFILIATION>
      </PROCESS>

   ..

   .. verify:: VC_SWS_EM_EXT_239962
      :id: VC_SWS_EM_EXT_239962

      In each project there should be a dummy ExecutionManifest.arxml for the Execution Management process, which functionClusterAffiliation
      has the value of EXECUTION_MANAGEMENT.

.. sw_req:: MAX_POLLING_TIME configuration in Execution Management ExecutionManifest
   :id: SWS_EM_EXT_239964
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_SES_REPORTER,
      SC_EXM_CFGLDR
   :tags: exm_supervision

   The MAX_POLLING_TIME time value should be configurable in the dummy ExecutionManifest from the process with functionClusterAffiliation
   EXECUTION_MANAGEMENT. The MAX_POLLING_TIME value should define the largest allowed interval to wait before sending an alive supervision
   Checkpoint.

   Example:

   .. code:: xml
      <PROCESS>
         <SHORT-NAME>name of the Execution Management process</SHORT-NAME>
         <ADMIN-DATA>
            <SDGS>
               <SDG GID="xAAP">
                  <SD GID="MAX_POLLING_TIME_second">0.5</SD>
               </SDG>
            </SDGS>
         </ADMIN-DATA>
         <FUNCTION-CLUSTER-AFFILIATION>EXECUTION_MANAGEMENT</FUNCTION-CLUSTER-AFFILIATION>
      </PROCESS>

   ..

   .. verify:: VC_SWS_EM_EXT_239964
      :id: VC_SWS_EM_EXT_239964

      The dummy ExecutionManifest for the Execution Management process defines as AdminData the MAX_POLLING_TIME value in seconds.

.. note::
   Please note that the :cpp:class:`exm::utils::TimeoutServer` routine may be triggered earlier on demand in case some timeout elapses
   or get cancelled. But if there is no "on demand" request, then the routine should evaluate all running timeouts latest each
   MAX_POLLING_TIME, and therefore the CheckPoint is sent to the PHM at least the minimum number of times during the one Alive
   Supervision cycle.

.. sw_req:: MAX_POLLING_TIME allowed range
   :id: SWS_EM_EXT_239965
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_SES_REPORTER,
      SC_EXM_CFGLDR
   :tags: exm_supervision

   The MAX_POLLING_TIME value has to guarantee that the minimum number of alive supervision Checkpoints are sent from the
   :cpp:class:`exm::utils::TimeoutServer` to PHM based on the project specific Alive Supervision configuration for
   the Execution Management.

   Example:

   For the following Alive Supervision configuration, the range would be 500ms > MAX_POLLING_TIME.

   +--------------------------+------------------------------+
   | Parameter                | Value                        |
   +==========================+==============================+
   | Time based monitor       | 1 second                     |
   +--------------------------+------------------------------+
   | expectedAliveIndications | 2                            |
   +--------------------------+------------------------------+
   | min margin               | 1                            |
   +--------------------------+------------------------------+
   | tolerance                | 0                            |
   +--------------------------+------------------------------+

   .. verify:: VC_SWS_EM_EXT_239965
      :id: VC_SWS_EM_EXT_239965

      The configured value for MAX_POLLING_TIME covers the minimum time constraints defined by the project specific alive supervision
      of the Execution Management.

.. sw_req:: MAX_POLLING_TIME default value
   :id: SWS_EM_EXT_239966
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
      SC_EXM_SES_REPORTER,
      SC_EXM_CFGLDR
   :tags: exm_supervision

   If not MAX_POLLING_TIME is configured, the MAX_POLLING_TIME default value should be 400ms (miliseconds).

   .. verify:: VC_SWS_EM_EXT_239966
      :id: VC_SWS_EM_EXT_239966

      If no MAX_POLLING_TIME is configured, the MAX_POLLING_TIME default value is 400ms.


Non functional specification
============================

Scalability
-----------

.. sw_req:: Handling a Maximum of 200 Child Processes in Execution Management
   :id: SWS_EM_EXT_239951
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_CFGLDR,
      SC_EXM_FDS,
      SC_EXM_PSN

   The Execution Management should be capable of handling the lifecycle of a maximum of 200 processes within an Adaptive Machine.
   It is project-specific how these processes are grouped into FunctionGroups and FunctionGroupStates, making scenarios where 
   all 200 processes are spawned at once possible.

   This limit of 200 processes includes platform processes as well.

   .. verify:: VC_SWS_EM_EXT_239951
      :id: VC_SWS_EM_EXT_239951

      Starting and terminating 200 processes at once or splitted in different FunctionGroup and state transitions is be possible.

.. sw_req:: Execution Management should handle various maximum values
   :id: SWS_EM_EXT_239968
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_CFGLDR,
      SC_EXM_FDS,
      SC_EXM_PSN

   Execution Management should handle the maximum of the following values.

   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Parameter                             | Maximum Value                | comments                                                                                                                                                                       |
   +=======================================+==============================+================================================================================================================================================================================+
   | Function Groups                       | 40                           | Maximum number of function groups.                                                                                                                                             |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | FunctionGroupStates per FunctionGroup | 20                           | Maximum number of states per function group.                                                                                                                                   |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Dependencies                          | 10                           | The maximum number of dependency settings per process..                                                                                                                        |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Resolvers                             | 40                           | The maximum number of dependency settings for the recipient of a dependency.                                                                                                   |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Arguments                             | 20                           | Maximum number of Arguments per process                                                                                                                                        |
   |                                       |                              |                                                                                                                                                                                |
   |                                       |                              | Includes the executable path (argv [0]).                                                                                                                                       |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Environment variables                 | 20                           | Maximum number of Environment variables per process.                                                                                                                           |
   |                                       |                              |                                                                                                                                                                                |
   |                                       |                              | Includes process specific and Machine specific.                                                                                                                                |
   |                                       |                              |                                                                                                                                                                                |
   |                                       |                              | This value(20) includes PROCESSIDENTIFIER and EXECUTABLE_VERSION.                                                                                                              |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | StartUpConfigurations                 | 10                           | Maximum number of startup configuration per process.                                                                                                                           |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Timeout of state transition           | 50000                        | This value means 50 seconds.                                                                                                                                                   |
   |                                       |                              |                                                                                                                                                                                |
   |                                       |                              | If the state transition is not completed within 50 seconds, ExM will judge it as a state transition error, so this must be taken into consideration when designing the state.  |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Supplementary groups                  | 384                          | Maximum number of supplementary groups per process.                                                                                                                            |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Security policy type name             | 100                          | Maximum length of QNX security policy type name.                                                                                                                               |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Processor cores                       | 32                           | The maximum number of cores. Maximum value never tested.                                                                                                                       |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Argument size for an instance         | 500 (!)                      | The maximum length of environment variables and arguments.                                                                                                                     |
   |                                       |                              |                                                                                                                                                                                |
   |                                       |                              | The executable path is also included in arguments.                                                                                                                             |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | modeDeclarations ArPath               | 1024                         | The number of ArPath modeDeclarations.                                                                                                                                         |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | process ArPath                        | 1024                         | The number of ArPath process.                                                                                                                                                  |
   +---------------------------------------+------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_EM_EXT_239968
      :id: VC_SWS_EM_EXT_239968

      - Setting 40 Function Groups should be possible.
      - Setting 20 FunctionGroupStates per FunctionGroup should be possible.
      - Setting 10 dependencies should be possible.
      - Setting 40 resolvers should be possible.
      - Setting 20 arguments should be possible.
      - Setting 20 environment variables should be possible.
      - Setting 10 StartUpConfigurations should be possible.
      - Setting 384 supplementary groups should be possible.
      - Setting 100 security policy type name should be possible.
      - Setting 500 argument size for an instance should be possible.
      - Setting 1024 modeDeclarations ArPath should be possible.
      - Setting 1024 process ArPath should be possible.


API specification
=================

ExecutionClientExt
------------------

The ExecutionClientExt API offers additional process information.

.. sw_req:: IExecutionClientExt class
   :id: SWS_EM_EXT_100172
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(PUB_ARA_EXM_EXECUTIONCLIENT, SC_EXM_EXCLT)

   +------------------+------------------------------------------------------------------------+
   | **Kind:**        | class                                                                  |
   +------------------+------------------------------------------------------------------------+
   | **Symbol:**      | IExecutionClientExt\ _`exm::excltext::IExecutionClientExt`             |
   +------------------+------------------------------------------------------------------------+
   | **Scope:**       | namespace exm::excltext                                                |
   +------------------+------------------------------------------------------------------------+
   | **Syntax:**      | ``class IExecutionClientExt {...};``                                   |
   +------------------+------------------------------------------------------------------------+
   | **Header file:** | #include "exm/excltext/IExecutionClientExt.hpp"                        |
   +------------------+------------------------------------------------------------------------+
   | **Description:** | Class which offers more process information                            |
   +------------------+------------------------------------------------------------------------+

   .. verify:: It should be possible to use the IExecutionClientExt from the mentioned header.
         :id: VC_SWS_EM_EXT_100172

      It should be possible to use the IExecutionClientExt from the mentioned header.

.. sw_req:: IExecutionClientExt::GetProcessIdentifierAsArPath
   :id: SWS_EM_EXT_100173
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(PUB_ARA_EXM_EXECUTIONCLIENT, SC_EXM_EXCLT)

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetProcessIdentifierAsArPath()\ _`SWS_EM_EXT_100173.exm::excltext::IExecutionClientExt::GetProcessIdentifierAsArPath`                                                                                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::excltext::IExecutionClientExt                                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<ara::core::StringView> GetProcessIdentifierAsArPath() noexcept = 0;``                                                                                                                                                                                 |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | --                                                                                                                              | --                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<ara::core::StringView>                                                                                        | Stringified meta model identifier (short name path) where path separator is ’/’.                                                                |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/excltext/IExecutionClientExt.hpp"                                                                                                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          | ara::exec::ExecErrc::kGeneralError                                                                                              | Some unspecified error occurred                                                                                                                 |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | For the current Process, its ArPath is returned as a unique ProcessIdentifier within the Adaptive Machine. E.g. "ArPackage1/ArPackage2/Process_X".                                                                                                                                |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify stringified ProcessIdentifier as ArPath.
      :id: VC_SWS_EM_EXT_100173

      Calling IExecutionClientExt::GetProcessIdentifierAsArPath() from a running Process configured in ARXML inside several concatenated ArPackages should return its ArPath as a concatenation of its parent ArPackage shortnames.

      E.g. Based on the following ARXML, the return value would be "xaap/Processes/process_A"

      .. code:: xml

         <AR-PACKAGES>
            <AR-PACKAGE>
               <SHORT-NAME>xaap</SHORT-NAME>
               <AR-PACKAGES>
                  <AR-PACKAGE>
                     <SHORT-NAME>Processes</SHORT-NAME>
                     <ELEMENTS>
                        <PROCESS>
                           <SHORT-NAME>process_A</SHORT-NAME>
                           ...
                        </PROCESS>

      ..

.. sw_req:: IExecutionClientExt::GetExecutableVersion
   :id: SWS_EM_EXT_100174
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Note: When the requirement will be set on status verified, "satisfied_by:" links should be added(PUB_ARA_EXM_EXECUTIONCLIENT, SC_EXM_EXCLT)

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetExecutableVersion()\ _`SWS_EM_EXT_100174.exm::excltext::IExecutionClientExt::GetExecutableVersion`                                                                                                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::excltext::IExecutionClientExt                                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<ara::core::StringView> GetExecutableVersion() noexcept = 0;``                                                                                                                                                                                         |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | --                                                                                                                              | --                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<ara::core::StringView>                                                                                        | Stringified executable's semantic version plus additional labels for pre-release version and build metadata                                     |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/excltext/IExecutionClientExt.hpp"                                                                                                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          | ara::exec::ExecErrc::kGeneralError                                                                                              | Some unspecified error occurred                                                                                                                 |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | The executable version from the current Process is taken directly from the modelled ARXML value under Executable.Version, which value is compound a semantic version and additional labels for pre-release version and build metadata.                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Verify retrieval of the Executable Version.
      :id: VC_SWS_EM_EXT_100174

      Calling IExecutionClientExt::GetExecutableVersion() the value modelled under Executable.Version of the Executable mapped to the Process should be obtained.


Thread Client
-------------

.. sw_req:: Support for Creating and Deleting Additional Threads in Execution Manager
   :id: SWS_EM_EXT_181279
   :dng_id: 181279
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT,
      PUB_ARA_EXM_EXECUTIONCLIENT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181279

   The Execution Manager shall allow processes to create and delete additional threads in addition to the initial main thread of the process.

   .. verify:: A Process spawned by ExM is able to create and delete additional threads
      :id: VC_SWS_EM_EXT_181279

      A Process spawned by ExM is able to create and delete additional threads

Support to Platform Health Management supervision of processes
--------------------------------------------------------------

.. sw_req:: ProcessStateClientErrc
   :id: SWS_EM_EXT_100150
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100150, processstateclient, unrecoverable_state
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ProcessStateClientErrc\ _`exm::psc::ProcessStateClientErrc`                                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace exm::psc                                                                                                                                                                                                        |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class ProcessStateClientErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Values:**          | kGeneralError= 1\ _`exm::psc::ProcessStateClientErrc.kGeneralError`                                |   Some unspecified error occurred                                                                                    |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kCommunicationError= 2\ _`exm::psc::ProcessStateClientErrc.kCommunicationError`                    |   Any kind error coming from the IPC communication occurred (e.g. connection failed, data corrupted, etc.)           |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kPosixProcessOverflow= 4\ _`exm::psc::ProcessStateClientErrc.kPosixProcessOverflow`                |   No more memory space for writing new PosixProcesses                                                                |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | Error code for the EXM unrecoverable state                                                         |                                                                                                                      |
   +                      +                                                                                                    +                                                                                                                      +
   |                      | kNoOsInteraction= 5\ _`exm::psc::ProcessStateClientErrc.kNoOsInteraction`                          |   EXM cannot use the posix APIs (e.g. spawn, fork, ...), or signals (e.g. SIGKILL)                                   |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | Error code for the EXM unrecoverable state                                                         |                                                                                                                      |
   +                      +                                                                                                    +                                                                                                                      +
   |                      | kNoStateManagement= 6\ _`exm::psc::ProcessStateClientErrc.kNoStateManagement`                      |   EXM cannot communicate with the STM daemon, the STM daemon is not running or not sending kRunning                  |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | Error code for the EXM unrecoverable state                                                         |                                                                                                                      |
   +                      +                                                                                                    +                                                                                                                      +
   |                      | kNoExmConfiguration= 7\ _`exm::psc::ProcessStateClientErrc.kNoExmConfiguration`                    |   EXM cannot (re)load the EXM configuration (e.g. during an update session)                                          |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                                                                                                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Defines an enumeration class for the Process State Client error codes.                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100150

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ExecException class
   :id: SWS_EM_EXT_239952
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                            |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ExecException\ _`ara::psc::ExecException`                                                        |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace exm::psc                                                                               |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Base class:**  | ara::core::Exception                                                                             |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class ExecException : public ara::core::Exception{...};``                                      |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                              |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Description:** | Defines a class for exceptions to be thrown by the ProcessStateClient or ProcessDataBaseClient.  |
   +------------------+--------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239952

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ExecException constructor
   :id: SWS_EM_EXT_239953
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                      |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ExecException(ara::core::ErrorCode errorCode)\ _`exm::psc::ExecException::ExecException`                      |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::ExecException                                                                                 |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``explicit ExecException (ara::core::ErrorCode errorCode) noexcept;``                                         |
   +-----------------------+---------------------------------------------------------------------------------------------+-----------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_EXT_239953.exm::psc::ExecException::ExecException.errorCode` | The error code. |
   +-----------------------+---------------------------------------------------------------------------------------------+-----------------+
   | **Exception Safety:** | noexcept                                                                                                      |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creats a new ExecException object containing an error code.                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239953

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ProcessStateClientErrDomain class
   :id: SWS_EM_EXT_239954
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                            |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ProcessStateClientErrDomain\ _`ara::psc::ProcessStateClientErrDomain`                            |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace exm::psc                                                                               |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                                                           |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class ProcessStateClientErrDomain final : public ara::core::ErrorDomain{...};``                |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                              |
   +------------------+--------------------------------------------------------------------------------------------------+
   | **Description:** | Defines a class representing the ProcessStateClient error domain.                                |
   +------------------+--------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239954

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ProcessStateClientErrDomain constructor
   :id: SWS_EM_EXT_239955
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ProcessStateClientErrDomain()\ _`exm::psc::ProcessStateClientErrDomain::ProcessStateClientErrDomain`      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::ProcessStateClientErrDomain                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ProcessStateClientErrDomain() noexcept``                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creats a new ProcessStateClientErrDomain instance.                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239955

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ProcessStateClientErrDomain::Name
   :id: SWS_EM_EXT_239956
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`exm::psc::ProcessStateClientErrDomain::Name`                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::ProcessStateClientErrDomain                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name() const noexcept override``                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------+---------+
   | **Return value:**     | const char \*                                                                                   | "Exec". |
   +-----------------------+-------------------------------------------------------------------------------------------------+---------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Description:**      | Returns a string constant associated with ProcessStateClientErrDomain.                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239956

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ProcessStateClientErrDomain::Message
   :id: SWS_EM_EXT_239957
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(CodeType errorCode)\ _`exm::psc::ProcessStateClientErrDomain::Message`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::ProcessStateClientErrDomain                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message(CodeType errorCode) const noexcept override``                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_EXT_239957.exm::psc::ProcessStateClientErrDomain::Message.errorCode`  | The error code number. |
   +-----------------------+------------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | const char \*                                                                                        | "Exec".                |
   +-----------------------+------------------------------------------------------------------------------------------------------+------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Returns the message associated with errorCode                                                                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239957

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: ProcessStateClientErrDomain::ThrowAsException
   :id: SWS_EM_EXT_239958
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\ _`exm::psc::ProcessStateClientErrDomain::ThrowAsException`           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::ProcessStateClientErrDomain                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override``                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_EXT_239958.exm::psc::ProcessStateClientErrDomain::ThrowAsException`   |The error to throw      |
   +-----------------------+------------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates a new instance of ExecException from errorCode and throws it as a C++ exception.                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239958

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: GetProcessStateClientErrDomain
   :id: SWS_EM_EXT_239959
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetProcessStateClientErrDomain::()\ _`exm::psc::GetProcessStateClientErrDomain`                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace exm::psc                                                                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const ara::core::ErrorDomain& GetProcessStateClientErrDomain () noexcept;``                             |
   +-----------------------+--------------------------------+--------------------------------------------------------------------------+
   | **Return value:**     | const ara::core::ErrorDomain & | Return a reference to the global GetProcessStateClientErrDomain object.  |
   +-----------------------+--------------------------------+--------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Description:**      | Returns a reference to the global ProcessStateClientErrDomain object.                                     |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239959

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: MakeErrorCode
   :id: SWS_EM_EXT_239960
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                         |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(exm::psc::ExecErrc code, ara::core::ErrorDomain::SupportDataType data)\ _`exm::psc::MakeErrorCode`                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace exm::psc                                                                                                               |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::ErrorCode MakeErrorCode (exm::psc::ExecErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept;``         |
   +-----------------------+---------------------------------------------------------------------------------+------------------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_EM_EXT_239960.exm::psc::MakeErrorCode.code`              | Error code number.                             |
   +                       +---------------------------------------------------------------------------------+------------------------------------------------+
   |                       | data\ _`ARCppParam_SWS_EM_EXT_239960.exm::psc::MakeErrorCode.data`              | Vendor defined data associated with the error. |
   +-----------------------+---------------------------------------------------------------------------------+------------------------------------------------+
   | **Return value:**     |ara::core::ErrorCode                                                             | An ErrorCode object.                           |
   +-----------------------+---------------------------------------------------------------------------------+------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                         |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates an instance of ErrorCode.                                                                                                |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_239960

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient class
   :id: SWS_EM_EXT_100151
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100151, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------+
   | **Kind:**        | class                                                                  |
   +------------------+------------------------------------------------------------------------+
   | **Symbol:**      | IProcessDataBaseClient\ _`exm::psc::IProcessDataBaseClient`            |
   +------------------+------------------------------------------------------------------------+
   | **Scope:**       | namespace exm::psc                                                     |
   +------------------+------------------------------------------------------------------------+
   | **Syntax:**      | ``class IProcessDataBaseClient {...};``                                |
   +------------------+------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/IProcessDataBaseClient.hpp"                          |
   +------------------+------------------------------------------------------------------------+
   | **Description:** | Class to implement operations on Process Data Base Client.             |
   +------------------+------------------------------------------------------------------------+

   .. verify:: It should be possible to use the IProcessDataBaseClient from the mentioned header.
         :id: VC_SWS_EM_EXT_100151

      It should be possible to use the IProcessDataBaseClient from the mentioned header.

.. sw_req:: IProcessDataBaseClient constructor
   :id: SWS_EM_EXT_100152
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100152, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Symbol:**           | IProcessDataBaseClient()\ _`exm::psc::IProcessDataBaseClient::IProcessDataBaseClient`              |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessDataBaseClient                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``IProcessDataBaseClient () noexcept;``                                                            |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessDataBaseClient.hpp"                                                      |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creates the Process Data Base Client.                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------+
   | **Notes:**            | PHM should create an instance of this class to collect the ProcessDataBase via the provided API.    |
   +-----------------------+----------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100152

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient::~IProcessDataBaseClient destructor
   :id: SWS_EM_EXT_100153
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100153, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~IProcessDataBaseClient()\ _`SWS_EM_EXT_100153.exm::psc::IProcessDataBaseClient::IProcessDataBaseClient`                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessDataBaseClient                                                                                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~IProcessDataBaseClient () noexcept;``                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the class IProcessDataBaseClient.                                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100153

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient::IProcessDataBaseClient Copy Constructor
   :id: SWS_EM_EXT_100154
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100154, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                                                                     |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | IProcessDataBaseClient(const IProcessDataBaseClient &other)\ _`SWS_EM_EXT_100154.exm::psc::IProcessDataBaseClient::IProcessDataBaseClient`                                   |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class exm::psc::IProcessDataBaseClient                                                                                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``IProcessDataBaseClient& operator=(const IProcessDataBaseClient& other) = delete;``                                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Copy constructor.                                                                                                                                                            |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100154

      Implement a test that strictly follows the interface specification. Build and run should pass.


.. sw_req:: IProcessDataBaseClient::operator= Move assignment operator
   :id: SWS_EM_EXT_100155
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100155, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                                                                                     |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(IProcessDataBaseClient &&other)\ _`SWS_EM_EXT_100155.exm::psc::IProcessDataBaseClient::operator`                                                                   |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**                | class exm::psc::IProcessDataBaseClient                                                                                                                                       |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``IProcessDataBaseClient& operator= (exm::psc::IProcessDataBaseClient &&other) = delete;``                                                                                   |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_EXT_100155.exm::psc::IProcessDataBaseClient::operator.other`                                      | --                                            |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------+
   | **Return value:**         | IProcessDataBaseClient &                                                                                                     | --                                            |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------+
   | **Exception Safety:**     | noexcept                                                                                                                                                                     |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**          | Move assignment operator.                                                                                                                                                    |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**                | Move operation disabled for this class.                                                                                                                                      |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100155

      Implement a test that strictly follows the interface specification. Build and run should pass.


.. sw_req:: IProcessDataBaseClient::Init
   :id: SWS_EM_EXT_100156
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100156, processstateclient

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Init()\ _`SWS_EM_EXT_100156.exm::psc::IProcessDataBaseClient::Init`                                                                                                                                                         |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> Init() const noexcept;``                                                                                                                                                                  |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                | An instance of ara::core::Result. The instance holds an ErrorCode containing either one of the specified errors or a void-value. |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | exm::psc::ProcessStateClientErrc::kGeneralError                                          | if some unspecified error occurred                                                                                               |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   |                       | exm::psc::ProcessStateClientErrc::kCommunicationError                                    | Communication error when opening the IPC channel                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessDataBase.                                                                                                                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100156

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient::GetFunctionGroupStateIdsByNames
   :id: SWS_EM_EXT_100157
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100157, processstateclient, unrecoverable_state
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetFunctionGroupStateIdsByNames(const ara::core::Vector<ara::core::String>& f_listFgStateNames)\ _`SWS_EM_EXT_100157.exm::psc::IProcessDataBaseClient::GetFunctionGroupStateIdsByNames`                                                    |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<ara::core::Vector<int16_t>> GetFunctionGroupStateIdsByNames(ara::core::Vector<ara::core::String>& f_listFgStateNames) noexcept = 0;``                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100157.exm::psc::IProcessDataBaseClient::GetFunctionGroupStateIdsByNames.f_listFgStateNames`   | list of FunctionGroupState names as AUTOSAR Path                                                         |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<ara::core::Vector<int16_t>>                                                                                   | FunctionGroupState IDs in the same order as the given names in @a f_listFgStateNames. -1 if INVALID      |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Errors:**          | exm::psc::ProcessStateClientErrc::kGeneralError                                                                                 | Some unspecified error occurred                                                                          |
   +                      +---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | exm::psc::ProcessStateClientErrc::kCommunicationError                                                                           | Any kind error coming from the IPC communication occurred (e.g. connection failed, data corrupted, etc.) |
   +                      +---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | EXM Unrecoverable state error                                                                                                   | Any of the error codes defined for the EXM unrecoverable state. See :need:`SWS_EM_EXT_100150`            |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | For the given vector of FunctionGroupState names, the respective FunctionGroupState IDs (assigned by EXM) are collected and returned                                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100157

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient::GetProcessIdsByNames
   :id: SWS_EM_EXT_100158
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100158, processstateclient, unrecoverable_state
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetProcessIdsByNames(ara::core::Vector<ara::core::String>& f_listProcessNames)\ _`SWS_EM_EXT_100158.exm::psc::IProcessDataBaseClient::GetProcessIdsByNames`                                                                           |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                                |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<ara::core::Vector<int16_t>> GetProcessIdsByNames(ara::core::Vector<ara::core::String>& f_listProcessNames) noexcept = 0;``                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100158.exm::psc::IProcessDataBaseClient::GetProcessIdsByNames.f_listProcessNames`         | list of Modelled Process names as AUTOSAR Path                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<ara::core::Vector<int16_t>>                                                                              | Modelled Process IDs in the same order as the given names in @a f_listProcessNames. -1 if INVALID        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Errors:**          | exm::psc::ProcessStateClientErrc::kGeneralError                                                                            | Some unspecified error occurred                                                                          |
   +                      +----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | exm::psc::ProcessStateClientErrc::kCommunicationError                                                                      | Any kind error coming from the IPC communication occurred (e.g. connection failed, data corrupted, etc.) |
   +                      +----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | EXM Unrecoverable state error                                                                                              | Any of the error codes defined for the EXM unrecoverable state. See :need:`SWS_EM_EXT_100150`            |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                                         |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | For the given vector of Modelled Process names, the respective Modelled Process IDs (assigned by EXM) are collected and returned                                                                                                      |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100158

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessDataBaseClient::GetIdByProcess
   :id: SWS_EM_EXT_100159
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100159, processstateclient, unrecoverable_state
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetIdByProcess(const ara::core::String& f_processPath)\ _`SWS_EM_EXT_100159.exm::psc::IProcessDataBaseClient::GetIdByProcess`                                                                                           |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<int16_t> GetIdByProcess(const ara::core::String& f_processPath) noexcept = 0;``                                                                                                             |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100159.exm::psc::IProcessDataBaseClient::GetIdByProcess.f_processPath`      | Absolute AUTOSAR Path from the Modelled Process                                                          |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<int16_t>                                                                                   | ID assigned by EXM to the given Modelled Process. -1 if INVALID                                          |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Errors:**          | exm::psc::ProcessStateClientErrc::kGeneralError                                                              | Some unspecified error occurred                                                                          |
   +                      +--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | exm::psc::ProcessStateClientErrc::kCommunicationError                                                        | Any kind error coming from the IPC communication occurred (e.g. connection failed, data corrupted, etc.) |
   +                      +--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   |                      | EXM Unrecoverable state error                                                                                | Any of the error codes defined for the EXM unrecoverable state. See :need:`SWS_EM_EXT_100150`            |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
   | **Description:**     | Retrieves the ID assigned by EXM to the given Modelled Process                                                                                                                                                          |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100159

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient class
   :id: SWS_EM_EXT_100160
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100160, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------+
   | **Kind:**        | class                                                                  |
   +------------------+------------------------------------------------------------------------+
   | **Symbol:**      | IProcessStateClient\ _`exm::psc::IProcessStateClient`                  |
   +------------------+------------------------------------------------------------------------+
   | **Scope:**       | namespace exm::psc                                                     |
   +------------------+------------------------------------------------------------------------+
   | **Syntax:**      | ``class IProcessStateClient {...};``                                   |
   +------------------+------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/IProcessStateClient.hpp"                             |
   +------------------+------------------------------------------------------------------------+
   | **Description:** | Class to implement operations on client side for Process state changes.|
   +------------------+------------------------------------------------------------------------+

   .. verify:: It should be possible to use the IProcessStateClient from the mentioned header.
         :id: VC_SWS_EM_EXT_100160

      It should be possible to use the IProcessStateClient from the mentioned header.

.. sw_req:: IProcessStateClient constructor
   :id: SWS_EM_EXT_100161
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100161, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | IProcessStateClient()\ _`exm::psc::IProcessStateClient::IProcessStateClient`                         |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessStateClient                                                                  |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``IProcessStateClient () noexcept;``                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessStateClient.hpp"                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creates the ProcessStateClient.                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------+
   | **Notes:**            | PHM should create an instance of this class to collect the ProcessState changes via the provided API. |
   +-----------------------+------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100161

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient::~IProcessStateClient destructor
   :id: SWS_EM_EXT_100162
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100162, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~IProcessStateClient()\ _`SWS_EM_EXT_100162.exm::psc::IProcessStateClient::IProcessStateClient`                                      |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessStateClient                                                                                                  |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~IProcessStateClient () noexcept;``                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessStateClient.hpp"                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the class IProcessStateClient.                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100162

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient::IProcessStateClient Copy Constructor
   :id: SWS_EM_EXT_100163
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100163, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | IProcessStateClient(const IProcessStateClient &other)\ _`SWS_EM_EXT_100163.exm::psc::IProcessStateClient::IProcessStateClient`                                   |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class exm::psc::IProcessStateClient                                                                                                                              |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``IProcessStateClient& operator=(const IProcessStateClient& other) = delete;``                                                                                   |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "exm/psc/IProcessStateClient.hpp"                                                                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Copy constructor.                                                                                                                                                |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100163

      Implement a test that strictly follows the interface specification. Build and run should pass.


.. sw_req:: IProcessStateClient::operator= Move assignment operator
   :id: SWS_EM_EXT_100164
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100164, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                                              |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(IProcessStateClient &&other)\ _`SWS_EM_EXT_100164.exm::psc::IProcessStateClient::operator`                                  |
   +---------------------------+------------------------------------------------------------------------------ --------------------------------------------------------+
   | **Scope:**                | class exm::psc::IProcessStateClient                                                                                                   |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``IProcessStateClient& operator= (exm::psc::IProcessStateClient &&other) noexcept = delete;``                                         |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------+-----------+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_EXT_100164.exm::psc::IProcessStateClient::operator.other`                                      | --        |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------+-----------+
   | **Return value:**         | IProcessStateClient &                                                                                                     | --        |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------+-----------+
   | **Exception Safety:**     | noexcept                                                                                                                              |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "exm/psc/IProcessStateClient.hpp"                                                                                            |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**          | Move assignment operator.                                                                                                             |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**                | Move operation disabled for this class.                                                                                               |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100164

      Implement a test that strictly follows the interface specification. Build and run should pass.


.. sw_req:: IProcessStateClient::Init
   :id: SWS_EM_EXT_100165
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100165, processstateclient

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Init()\ _`SWS_EM_EXT_100156.exm::psc::IProcessStateClient::Init`                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class exm::psc::IProcessStateClient                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::core::Result<void> Init() const noexcept;``                                                                                                                                     |
   +-----------------------+-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                   | An instance of ara::core::Result. The instance holds an ErrorCode containing either one of the specified errors or a void-value. |
   +-----------------------+-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                       |
   +-----------------------+-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | exm::psc::IProcessStateClient::kGeneralError                | if some unspecified error occurred                                                                                               |
   +                       +-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   |                       | exm::psc::IProcessStateClient::kCommunicationError          | Communication error when opening the IPC channel                                                                                 |
   +-----------------------+-------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "exm/psc/IProcessStateClient.hpp"                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Opens the communication channel (e.g. POSIX shared memory) for parsing the ProcessState PosixProcess changes.                                                                                  |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100165

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient::AnyProcessStateChanged
   :id: SWS_EM_EXT_100166
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100166, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :reject_reason: Requirement has become obsolete since it is already covered by :need:`SWS_EM_EXT_100168`
   via *ara::core::Optional<exm::psc::PosixProcess>*. If there is no process to parse, :need:`SWS_EM_EXT_100168` just returns no-value.
   The ProcessStateClient API needs to be simple. There is no need to make PHM perform unnecessary calls, first *AnyProcessStateChanged*
   and later on *GetNextChangedPosixProcess*.

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | AnyProcessStateChanged()\ _`SWS_EM_EXT_100166.exm::psc::IProcessStateClient::AnyProcessStateChanged`                                  |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual bool AnyProcessStateChanged() noexcept = 0;``                                                                               |
   +----------------------+------------------------------------------------------------------------+--------------------------------------------------------------+
   | **Return value:**    | bool                                                                   | true if at least one posix process changed its process state |
   +----------------------+------------------------------------------------------------------------+--------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                            |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This call should give PHM an overview, if there are PosixProcesses to be parsed.                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100166

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient::QueuedPosixProcessesOverflow
   :id: SWS_EM_EXT_100167
   :status: rejected
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100167, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :reject_reason: Requirement has become obsolete since it is covered by :need:`SWS_EM_EXT_100168` (see the *kPosixProcessOverflow* error code).
   The ProcessStateClient API needs to be simple. There is no need to make PHM perform unnecessary calls, first *QueuedPosixProcessesOverflow* and
   later on *GetNextChangedPosixProcess*.

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | QueuedPosixProcessesOverflow()\ _`SWS_EM_EXT_100167.exm::psc::IProcessStateClient::QueuedPosixProcessesOverflow`                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual bool QueuedPosixProcessesOverflow() noexcept = 0;``                                                                                      |
   +----------------------+---------------------------------------------+------------------------------------------------------------------------------------------------------+
   | **Return value:**    | bool                                        | true if an overflow happened since the last time PHM retrieved the queued posix process information. |
   +----------------------+---------------------------------------------+------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This call should give PHM an overview, if an overflow happened. After each PHM polling, this flag is set to false.                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100167

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: IProcessStateClient::GetNextChangedPosixProcess
   :id: SWS_EM_EXT_100168
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100168, processstateclient, unrecoverable_state
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                             |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetNextChangedPosixProcess()\ _`SWS_EM_EXT_100168.exm::psc::IProcessStateClient::GetNextChangedPosixProcess`                                                                         |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> GetNextChangedPosixProcess() noexcept = 0;``                                                                |
   +----------------------+------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>   | An instance of ara::core::Result. The instance holds an ara::core::Optional of a PosixProcess struct, which       |
   +                      +                                                                  +                                                                                                                   +
   |                      |                                                                  | contains all relevant information about the current posix process, or no value (since no process has changed of   |
   +                      +                                                                  +                                                                                                                   +
   |                      |                                                                  | state so far), or an error code.                                                                                  |
   +----------------------+------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          | exm::psc::ProcessStateClientErrc::kGeneralError                  | if some unspecified error occurred                                                                                |
   +                      +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   |                      | exm::psc::ProcessStateClientErrc::kCommunicationError            | Any kind error coming from the IPC communication occurred (e.g. connection failed, data corrupted, etc.)          |
   +                      +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   |                      | exm::psc::ProcessStateClientErrc::kPosixProcessOverflow          | No more memory space for writing new PosixProcesses                                                               |
   +                      +------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   |                      | EXM Unrecoverable state error                                    | Any of the error codes defined for the EXM unrecoverable state. See :need:`SWS_EM_EXT_100150`                     |
   +----------------------+------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Returns the queued PosixProcess, which PHM has not yet parsed.                                                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run should pass.
      :id: VC_SWS_EM_EXT_100168

      Implement a test that strictly follows the interface specification. Build and run should pass.

.. sw_req:: PosixProcess struct
   :id: SWS_EM_EXT_100169
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100169, processstateclient
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSN,
      SC_EXM_PSC

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | struct                                                                                                                                                                                                                                            |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | PosixProcess\ _`exm::psc::PosixProcess`                                                                                                                                                                                                           |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace exm::psc                                                                                                                                                                                                                                |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``struct PosixProcess {...};``                                                                                                                                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Values:**          | int16_t id\ _`exm::psc::PosixProcess.id`                                                           |  Stores the Modelled Process ID as int16_t. This is based on an enum class exm::AppInstId int16_t.                                           |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   |                      | exm::ApplicationInstance::State processStateId\ _`exm::psc::PosixProcess.processStateId`           |  Stores the current ProcessState of the posix process as an enum class uint8_t.                                                              |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   |                      | int16_t funcGroupStateId\ _`exm::psc::PosixProcess.funcGroupStateId`                               |  Stores the FunctionGroupState ID in which the Process is active as int16_t. This is based on an enum class exm::FuncGroupStateId int16_t.   |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   |                      | timespec systemClockTimestamp\ _`exm::psc::PosixProcess.systemClockTimestamp`                      |  Stores the timestamp based on the system clock when storing the new change of this posix process (nanoseconds precision).                  |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/PosixProcess.hpp"                                                                                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Structure containing the Processe current state, its mapped FuncionGroupState and the timestamp when the process state changed.                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the usage of the structure. Build and run should pass.
      :id: VC_SWS_EM_EXT_100169

      Implement a test that strictly follows the usage of the structure. Build and run should pass.

Service Interfaces
==================

none


Appendix
========

.. include:: AUTOSAR_SWS_ExecutionManagement_ext_constraints.rst.inc

.. include:: AUTOSAR_SWS_ExecutionManagement_ext__ConstraintHistory.rst.inc