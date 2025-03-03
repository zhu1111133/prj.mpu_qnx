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

General
-------

.. sw_req:: The execution manager shall support Linux as a target operating system
   :id: SWS_EM_EXT_194500
   :dng_id: 194500
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_EXM_PRD_LINUX
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_194500
   :reject_reason: this requirement is to generic. It is not Software Specifications, this are RS.

   The execution manager shall support Linux as a target operating system

   .. verify:: VC_SWS_EM_EXT_194500
      :id: VC_SWS_EM_EXT_194500

      The ExM can be compiled for OS Linux and run on a Linux OS with its full Testsuite.


.. sw_req:: The execution manager shall support QNX as a target operating system
   :id: SWS_EM_EXT_194501
   :dng_id: 194501
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_194501
   :reject_reason: this requirement is to generic. It is not Software Specifications, this are RS.

   The execution manager shall support QNX as a target operating system

   .. verify:: VC_SWS_EM_EXT_194501
      :id: VC_SWS_EM_EXT_194501

      The ExM can be compiled for OS QNX and run on a QNX OS with its full Testsuite


Execution manager scheduling configuration
------------------------------------------

.. sw_req:: exm scheduling policy
   :id: SWS_EM_EXT_175205
   :dng_id: 175205
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175205
   :satisfied_by:
      SC_EXM_LOG,
      SC_EXM_UTILS

   It shall be possible to configure the scheduling policy of the execution manager process itself.

   .. verify:: If the exm's scheduling policy is configured (ExMConfig.so), any child Process started by the exm shall be able to retrieve it by reading its parent's scheduling policy.
      :id: VC_SWS_EM_EXT_175205

      If the exm's scheduling policy is configured (ExMConfig.so), any child Process started by the exm shall be able to retrieve it by reading its parent's scheduling policy.


.. sw_req:: It shall be possible to configure the scheduling priority of the execution manager process itself.
   :id: SWS_EM_EXT_175206
   :dng_id: 175206
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175206
   :satisfied_by:
      SC_EXM_LOG,
      SC_EXM_UTILS

   It shall be possible to configure the scheduling priority of the execution manager process itself.

   .. verify:: If the exm's scheduling priority is configured (ExMConfig.so), any child Process started by the exm shall be able to retrieve it by reading its parent's scheduling priority.
      :id: VC_SWS_EM_EXT_175206

      If the exm's scheduling priority is configured (ExMConfig.so), any child Process started by the exm shall be able to retrieve it by reading its parent's scheduling priority.


.. sw_req:: The execution manager shall make the usage of the adaptive partitioning scheduler configurable by command line parameter.
   :id: SWS_EM_EXT_192894
   :dng_id: 192894
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_EXM_BASE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192894

   The execution manager shall make the usage of the adaptive partitioning scheduler configurable by command line parameter.

   .. verify:: The APS shall only be available when configured via a command line parameter
      :id: VC_SWS_EM_EXT_192894

      The APS shall only be available when configured via a command line parameter


.. sw_req:: If any APS operation fails, the execution manager shall report an error to the logging functionality.
   :id: SWS_EM_EXT_192896
   :dng_id: 192896
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_EXM_PRD_BASE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192896

   If any APS operation fails, the execution manager shall report an error to the logging functionality.

   .. verify:: ExM calls a APS operation which fails (as e.g. APS is not configured in the QNX OS) and ExM logs an error
      :id: VC_SWS_EM_EXT_192896

      ExM calls a APS operation which fails (as e.g. APS is not configured in the QNX OS) and ExM logs an error


.. sw_req:: If a Process configuration requests the usage of APS or the configuration defines an APS partition and the APS support is deactivated in ExM, the ExM shall report an error to logging functionality and ignore the APS related configuration
   :id: SWS_EM_EXT_192897
   :dng_id: 192897
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_EXM_MFE
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192897

   If a Process configuration requests the usage of APS or the configuration defines an APS partition and the APS support is deactivated in ExM, the ExM shall report an error to logging functionality and ignore the APS related configuration

   .. verify:: A Process is configured with APS configuration but APS is not activated for ExM. Hence ExM logs an error and ignores the APS configuration
      :id: VC_SWS_EM_EXT_192897

      A Process is configured with APS configuration but APS is not activated for ExM. Hence ExM logs an error and ignores the APS configuration



.. sw_req:: The execution manager shall support to create adaptive partitions when run on QNX operating system.
   :id: SWS_EM_EXT_181280
   :dng_id: 181280
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181280
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager shall support to create adaptive partitions when run on QNX operating system.

   .. verify:: For each configured Resource Group, an APS partition is created.
      :id: VC_SWS_EM_EXT_181280

      For each configured Resource Group, an APS partition is created.


.. sw_req:: The execution manager shall support to assign processes to adaptive partitions on instantiation.
   :id: SWS_EM_EXT_181281
   :dng_id: 181281
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181281
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager shall support to assign processes to adaptive partitions on instantiation.

   .. verify:: Each started Process shall be assigned to a QNX APS partition, according to its Resource Group configuration.
      :id: VC_SWS_EM_EXT_181281

      Each started Process shall be assigned to a QNX APS partition, according to its Resource Group configuration.


Secure process start
--------------------

.. sw_req:: No leak allowed
   :id: SWS_EM_EXT_175210
   :dng_id: 175210
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175210
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS

   Note: this requirement will become obsolete once the p-ipc is used for the StateClient and ExecClient APIs.

   The execution manager shall only pass the necessary file handles to its child processes.

   .. verify:: Following standard file descriptors may be open: stin, stdout and stderr (0, 1, 2).
      :id: VC_SWS_EM_EXT_175210

      Following standard file descriptors may be open: stin, stdout and stderr (0, 1, 2).

      - SM shall inherit exactly 3 additional file descriptors.
      - all other reporting Processes shall inherit exactly 1 additional file descriptor
      - all other non-reporting Processes shall inherit exactly 0 additional file descriptor

      All other possible file descriptors shall be closed.


.. sw_req:: The execution manager shall provide a file descriptor synchronization mechanism to all user callouts.
   :id: SWS_EM_EXT_185296
   :dng_id: 185296
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_185296, implemented_before
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS

   Note: this requirement will become obsolete once the p-ipc is used for the StateClient and ExecClient APIs.

   The execution manager shall provide a file descriptor synchronization mechanism to all user callouts.

   .. verify:: The callout interfaces provide the synchronization mechanism for the test implementation.
      :id: VC_SWS_EM_EXT_185296

      The callout interfaces provide the synchronization mechanism for the test implementation.


.. sw_req:: The execution manager's file descriptor synchronization mechanism shall support the user to prevent user file descriptors from leaking to children Processes.
   :id: SWS_EM_EXT_185297
   :dng_id: 185297
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_185297, implemented_before
   :satisfied_by:
      SC_EXM_FDS,
      SC_EXM_UTILS

   Note: this requirement will become obsolete once the p-ipc is used for the StateClient and ExecClient APIs.

   The execution manager's file descriptor synchronization mechanism shall support the user to prevent user file descriptors from leaking to children Processes.

   .. verify:: When the sync mechnism is in use:
      :id: VC_SWS_EM_EXT_185297

      When the sync mechnism is in use:
      - File descriptors used in the user callouts don't collide with the kernel's process spawn API.
      - File descriptors used in the user callouts are not leaked to the children processes of the exm process.


.. sw_req:: The execution manager shall support to set the QNX security policy type of its child processes to a configurable value.
   :id: SWS_EM_EXT_175212
   :dng_id: 175212
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175212
   :satisfied_by:
      SC_EXM_PRD_QNX

   The execution manager shall support to set the QNX security policy type of its child processes to a configurable value.

   .. verify:: A Process started with a specific secpol type name shall have exactly the abilities of this secpol type.
      :id: VC_SWS_EM_EXT_175212

      A Process started with a specific secpol type name shall have exactly the abilities of this secpol type.


.. sw_req:: If the QNX security policy type of a Process was not configured, the execution manager process shall pass its own security policy type to the given Process.
   :id: SWS_EM_EXT_184464
   :dng_id: 184464
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184464
   :satisfied_by:
      SC_EXM_PRD_QNX

   If the QNX security policy type of a Process was not configured, the execution manager process shall pass its own security policy type to the given Process.

   .. verify:: A Process configured without QNX security policy shall inherit the security policy of the exm process.
      :id: VC_SWS_EM_EXT_184464

      A Process configured without QNX security policy shall inherit the security policy of the exm process.


.. sw_req:: The execution manager shall support to set the Linux cgroup association of its child processes to a configurable value.
   :id: SWS_EM_EXT_175213
   :dng_id: 175213
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175213
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_MFE

   The execution manager shall support to set the Linux cgroup association of its child processes to a configurable value.

   .. verify:: Resource Groups configured map to the setting of cgroups when running on Linux OS
      :id: VC_SWS_EM_EXT_175213

      Resource Groups configured map to the setting of cgroups when running on Linux OS


.. sw_req:: The execution manager shall support to set certain rlimits of its child processes
   :id: SWS_EM_EXT_181290
   :dng_id: 181290
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181290

   The execution manager shall support to set certain rlimits of its child processes
   This includes:
   RLIMIT_AS  (for QNX and Linux)
   RLIMIT_CPU  (for QNX and Linux)
   RLIMIT_DATA  (for QNX and Linux)
   RLIMIT_STACK (for Linux)

   Note, that the setting of the RLIMIT_STACK and RLIMIT_CPU does not follow the AUTOSAR requirements [SWS_EM_02102] and [SWS_EM_02103].


   .. verify:: Process Resources configured map to the setting of RLIMITS when running on QNX
      :id: VC_SWS_EM_EXT_181290

      Process Resources configured map to the setting of RLIMITS when running on QNX and Linux


.. sw_req:: The execution manager shall support to configure the rlimits parameters AS and DATA of each configured process.
   :id: SWS_EM_EXT_196822
   :dng_id: 196822
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_MFE,
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_196822
   :reject_reason: this requirement is already contained in SWS_EM_EXT_181290

   The execution manager shall support to configure the rlimits parameters AS and DATA of each configured process.

   .. verify:: RLIMITs can be configured and ExM acts according to configuration.
      :id: VC_SWS_EM_EXT_196822

      RLIMITs can be configured and ExM acts according to configuration.


.. sw_req:: The execution manager shall support to set the POSIX real user id and real group id of its child processes to a configurable value.
   :id: SWS_EM_EXT_175211
   :dng_id: 175211
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175211
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   The execution manager shall support to set the POSIX real user id and real group id of its child processes to a configurable value.

   .. verify:: When a Process configured with specific UID/GID values is spawned, it shall retrieve the exact same values by calling getuid() and getgid().
      :id: VC_SWS_EM_EXT_175211

      When a Process configured with specific UID/GID values is spawned, it shall retrieve the exact same values by calling getuid() and getgid().


.. sw_req:: If the POSIX real user id and real group id of a Process are not configured, the execution manager process shall pass its own real user and real group.
   :id: SWS_EM_EXT_184460
   :dng_id: 184460
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184460
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   If the POSIX real user id and real group id of a Process are not configured, the execution manager process shall pass its own real user and real group.

   .. verify:: A Process without credential configuration shall inherit the real user and real group id of the exm process.
      :id: VC_SWS_EM_EXT_184460

      A Process without credential configuration shall inherit the real user and real group id of the exm process.


.. sw_req:: Alternatively to the real user id and real group id configuration, the execution manager shall support to set the user name and group name provided in the Operating System's configuration.
   :id: SWS_EM_EXT_184463
   :dng_id: 184463
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184463
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   Alternatively to the real user id and real group id configuration, the execution manager shall support to set the user name and group name provided in the Operating System's configuration.

   .. verify:: A Process configured with named credentials shall have the corresponding uid/gid set.
      :id: VC_SWS_EM_EXT_184463

      A Process configured with named credentials shall have the corresponding uid/gid set.


.. sw_req:: If the user name of a Process was configured, the execution manager shall set the POSIX supplementary groups of this Process according to the Operating System's configuration of the provided user name.
   :id: SWS_EM_EXT_184461
   :dng_id: 184461
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184461
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   If the user name of a Process was configured, the execution manager shall set the POSIX supplementary groups of this Process according to the Operating System's configuration of the provided user name.

   .. verify:: A Process configured with the named credentials will have the supplementary group configured in the Os.
      :id: VC_SWS_EM_EXT_184461

      A Process configured with the named credentials will have the supplementary group configured in the Os.


.. sw_req:: If the user name of a Process was not configured, the execution manager process shall pass its POSIX supplementary groups to its child processes.
   :id: SWS_EM_EXT_184462
   :dng_id: 184462
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184462
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX

   If the user name of a Process was not configured, the execution manager process shall pass its POSIX supplementary groups to its child processes.

   .. verify:: - A Process configured without credentials shall inherit the exm process supplementary groups.
      :id: VC_SWS_EM_EXT_184462

      - A Process configured without credentials shall inherit the exm process supplementary groups.

      - A Process configured with credentials by id shall inherit the exm process's supplementary group.


.. sw_req:: The execution manager shall provide the Process unique identifier (short name) to each spawned Process.
   :id: SWS_EM_EXT_192441
   :dng_id: 192441
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192441
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT
   :reject_reason: this requirement is implemented via the :cpp:class:`exm::pdbp::ExecutionClientExtImpl`. This class offers APIs, which are deprecated. The retrieval of LOG configurationis solved in a different way by AraLog and ARXML configuration. The Process name is already passed as Argument[0] to the process by the Execution Manager daemon (see :need:`SWS_EM_01072`).

   The execution manager shall provide the Process unique identifier (short name) to each spawned Process.


Process scheduling
------------------

.. sw_req:: If the scheduling priority of a Process is not configured, the execution manager shall pass its own scheduling priority to this given Process.
   :id: SWS_EM_EXT_184466
   :dng_id: 184466
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184466
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   If the scheduling priority of a Process is not configured, the execution manager shall pass its own scheduling priority to this given Process.

   .. verify:: A Process configured without scheduling information shall inherit the scheduling of the exm process.
      :id: VC_SWS_EM_EXT_184466

      A Process configured without scheduling information shall inherit the scheduling of the exm process.


.. sw_req:: If the scheduling policy of a Process is not configured, the execution manager shall pass its own scheduling policy to this given Process.
   :id: SWS_EM_EXT_184467
   :dng_id: 184467
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_184467
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   If the scheduling policy of a Process is not configured, the execution manager shall pass its own scheduling policy to this given Process.

   .. verify:: A Process configured without scheduling information shall inherit the scheduling of the exm process.
      :id: VC_SWS_EM_EXT_184467

      A Process configured without scheduling information shall inherit the scheduling of the exm process.


.. sw_req:: Execution Management shall configure the minimum guarantee of CPU time available globally for all Process belonging to each ResourceGroup when defined in the configuration, before loading a Process from this ResourceGroup.
   :id: SWS_EM_EXT_192444
   :dng_id: 192444
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192444
   :satisfied_by:
      SC_EXM_PRD_QNX

   NOTE: Set back into "in clarification" since the ResourceGroup handling is not properly implemented based on AUTOSAR, nor properly tested. The rework is planned in feature #28900

   Execution Management shall configure the minimum guarantee of CPU time available globally for all Process belonging to each ResourceGroup when defined in the configuration, before loading a Process from this ResourceGroup.
   Info: this is an extension to [SWS_EM_02103]

   .. verify:: The value configured for ResourceGroup::SetResourceBudget corresponds to the scheduler's min cpu guarantee parameter.
      :id: VC_SWS_EM_EXT_192444

      The value configured for ResourceGroup::SetResourceBudget(uint8_t min_guarantee_param, ...) corresponds to the scheduler's min cpu guarantee parameter.


Execution manager availability
------------------------------

.. sw_req:: The execution manager shall ignore all catchable POSIX signals.
   :id: SWS_EM_EXT_175215
   :dng_id: 175215
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175215

   The execution manager shall ignore all catchable POSIX signals.

   .. verify:: When ExM receives a catchable POSIX signal, the signal is ignored
      :id: VC_SWS_EM_EXT_175215

      When ExM receives a catchable POSIX signal, the signal is ignored


.. sw_req:: The execution manager shall be robust against "denial of service" attacks.
   :id: SWS_EM_EXT_175216
   :dng_id: 175216
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_175216

   The execution manager shall be robust against "denial of service" attacks.

   .. verify:: The ExM is robust against excessive unintended use of its public Interfaces, especially the execution client.
      :id: VC_SWS_EM_EXT_175216

      The ExM is robust against excessive unintended use of its public Interfaces, especially the execution client.
      The ExM performs its duties while a Process reports his process state e.g. "krunning" at high frequency



Process Management
------------------

.. sw_req:: The Execution Manager shall read the Executable path from the execution manifest.
   :id: SWS_EM_EXT_180768
   :dng_id: 180768
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_180768
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG

   The Execution Manager shall read the Executable path from the execution manifest.

   .. verify:: - Path is provided by execution manifest.
      :id: VC_SWS_EM_EXT_180768

      - Path is provided by execution manifest.
      - Path is successfully configured using the exm's configuration interface.
      - Configured Process can be started.


.. sw_req:: The Execution Manager shall identify all Processes by their unique short-name.
   :id: SWS_EM_EXT_180773
   :dng_id: 180773
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_180773
   :satisfied_by:
      SC_EXM_LDR
   :reject_reason: Cannot be verified. During the generation of the FlatbBuffers based on the ARXML files, if Processes have duplicated Shortnames, the generation fails. Therefore there is no way to test duplicated Process-Shortnames within the Execution Management code.

   The Execution Manager shall identify all Processes by their unique short-name.


.. sw_req:: The Execution Manager shall set the current working directory of each Process, as the same directory in which the Executable is installed.
   :id: SWS_EM_EXT_182552
   :dng_id: 182552
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_182552
   :satisfied_by:
      SC_EXM_MFE,
      SC_EXM_PRD_BASE,
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_LINUX

   The Execution Manager shall set the current working directory of each Process, as the same directory in which the Executable is installed.

   .. verify:: - Possibility to install different Executables in different directories.
      :id: VC_SWS_EM_EXT_182552

      - Possibility to install different Executables in different directories.
      - usage of getcwd() Posix call in Processes.


.. sw_req:: The same Execution Dependency used to define the startup order are also used to define the shutdown order. However the situation is reversed as Execution Management is required to ensure that dependent processes are shutdown after the process to ensure tha
   :id: SWS_EM_EXT_192911
   :dng_id: 192911
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_STATE_CLIENT,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192911
   :reject_reason: This extended requirement is a duplicate from SWS_EM_01051

   The same Execution Dependency used to define the startup order are also used to define the shutdown order. However the situation is reversed as Execution Management is required to ensure that dependent processes are shutdown after the process to ensure that the services required remain available until no longer required.

   .. verify:: Configured dependencies apply for Process start and Process stop.
      :id: VC_SWS_EM_EXT_192911

      Configured dependencies apply for Process start and Process stop.


.. sw_req:: The execution management shall limit the number of connections and file handles used per process
   :id: SWS_EM_EXT_197505
   :dng_id: 197505
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_197505

   The execution management shall limit the number of connections and file handles used per process

   .. verify:: A Process started by ExM is not able to use more connections and file handles than configured
      :id: VC_SWS_EM_EXT_197505

      A Process started by ExM is not able to use more connections and file handles than configured


.. sw_req:: [Replacement for SWS_EM_02077]
   :id: SWS_EM_EXT_192920
   :dng_id: 192920
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192920
   :reject_reason: SWS_EM_02077 does no longer exists. Moreover, the ProcessStateClient solution covers the process state notifications to PHM. See chapter Alive supervision support to Platform Health Management.

   [Replacement for SWS_EM_02077]
   The execution management shall report all defined Process state transitions to the Platform health management.

   .. verify:: An IFC Interface exists between ExM and PHM,
      :id: VC_SWS_EM_EXT_192920

      An IFC Interface exists between ExM and PHM,
      PHM gets notified on defined Process state transitions.


.. sw_req:: the execution management shall report the platform health management if a Process respective state transition was expected by the execution manager
   :id: SWS_EM_EXT_209970
   :dng_id: 209970
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_209970
   :reject_reason: The ProcessStateClient solution covers the process state notifications to PHM. See chapter Alive supervision support to Platform Health Management.

   the execution management shall report the platform health management if a Process respective state transition was expected by the execution manager

   .. verify:: ExM initiates a Process state change (triggered by e.g. SM) and Process changes its state -> expected flag is set.
      :id: VC_SWS_EM_EXT_209970

      ExM initiates a Process state change (triggered by e.g. SM) and Process changes its state -> expected flag is set.
      Process changes its state (e.g. terminates) unexpected -> expected flat is not set.


State Management
----------------

.. sw_req:: The Execution Manager shall support FunctionGroupState transition requests from different FunctionGroups parallelly.
   :id: SWS_EM_EXT_100170
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100170
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT,
      SC_EXM_FGCLT,
      SC_EXM_FGCHNL,
      SC_EXM_FGCTRL

   Using the ara::exec::StateClient::SetState API (:need:`SWS_EM_02278`) as well as ara::exec::StateClient::GetExecutionError (:need:`SWS_EM_02542`)
   Execution Management shall handle several FunctionGroupState requests coming from different FunctionGroups in parallel. Returning for each request
   (SetState or GetExecutionError) the respective response.
   Requests from the same FunctionGroup shall follow :need:`SWS_EM_02298`.

   .. verify:: VS_SWS_EM_EXT_100170
      :id: VS_SWS_EM_EXT_100170

      Multiple FunctionGroupState transitions are requested in parallel via SetState for different FunctionGroups. Some of the "first" FunctionGroupState
      transition requests shall take longer as some of the "last" requests. So that it can be prooved, that the responses from the "latest" requests
      are ready meanwhile other "first" transitions are still on going.

.. sw_req:: Maximum number of parallel FunctionGroupState transitions
   :id: SWS_EM_EXT_100171
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT,
      SC_EXM_FGCLT,
      SC_EXM_FGCHNL,
      SC_EXM_FGCTRL

   The Execution Manager shall support as many parallel FunctionGroupState transitions as maximum allowed modelled FunctionGroups. This shall support,
   that even if all FunctionGroups are currently in transition, a recovery action from any of the FunctionGroups can be treated by the Execution Management
   immediately. The cancelling of the ongoing transition follows :need:`SWS_EM_02298`.

   .. verify:: VS_SWS_EM_EXT_100171
      :id: VS_SWS_EM_EXT_100171

      Parallel FunctionGroupState transitions are done for as many FunctionGroups were modelled. Any incoming request for any FunctionGroup is taken
      immediately.

Configurability
---------------

.. sw_req:: The Execution Manager shall check each configuration element for plausibility.
   :id: SWS_EM_EXT_181158
   :dng_id: 181158
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181158
   :satisfied_by:
      SC_EXM_LDR
   :reject_reason: this is not an atomic requirement. The plausibility checks will be covered via atomic EXM validation rules in feature #1463. See :ref:`config_validation_rules<config_validation_rules>`.

   The Execution Manager shall check each configuration element for plausibility.

   .. verify:: The configuration attributes return a success/failure value.
      :id: VC_SWS_EM_EXT_181158

      The configuration attributes return a success/failure value.


.. sw_req:: The Execution Manager shall support dynamic configuration loading for all system and application elements, which are provided by ECU configuration functionality.
   :id: SWS_EM_EXT_180772
   :dng_id: 180772
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_180772
   :satisfied_by:
      SC_EXM_CFGLDR
      SC_EXM_REP,
      SC_EXM_LDR,
      SC_EXM_UTILS,
      SC_EXM_LOG,
      SC_EXM_STATE_CLIENT
   :reject_reason: this requirement is already covered by several AUTOSAR SWS, since the configuration has to be done based on the ARXML model and the loading of the model from the processed manifests. E.g. SWS_EM_01000, SWS_EM_01107, SWS_EM_01013, SWS_EM_01033, SWS_EM_01060, etc.

   The Execution Manager shall support dynamic configuration loading for all system and application elements, which are provided by ECU configuration functionality.

   .. verify:: All element configured in the processed manifest are loaded and taken in account by the execution manager.
      :id: VC_SWS_EM_EXT_180772

      All element configured in the processed manifest are loaded and taken in account by the execution manager.


.. sw_req:: The Execution Manager shall support to load changes in configuration during runtime from the ECU configuration functionality.
   :id: SWS_EM_EXT_181286
   :dng_id: 181286
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_MFE,
      SC_EXM_EM_FULL
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181286

   The Execution Manager shall support to load changes in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the ExM makes use of this configuration without restart.
      :id: VC_SWS_EM_EXT_181286

      A new configuration is deployed on the target and the ExM makes use of this configuration without restart.


.. sw_req:: Runtime update of Processes during runtime
   :id: SWS_EM_EXT_090000
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_PROCESS_RUNTIME_UPDATE

   The Execution Manager shall support to load changes related to **Processes** (add/remove/change)
   in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the process configuration gets updated/added/removed.
      :id: VC_SWS_EM_EXT_090000

      A new configuration is deployed on the target.

      - For a new Process: a new Process and its startup configuration was added and mapped to existing FunctionGroup states.
      - For an updated Process: the existing Process was mapped to e.g. more/less/other FunctionGroup states, or changes in the StartupConfiguration were done.
      - For removal: the existing Process was removed from the FunctionGroup state mappings. The Process ID cannot be reused.


.. sw_req:: Runtime update of Function group during runtime
   :id: SWS_EM_EXT_090001
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_FUNCGROUP_RUNTIME_UPDATE

   The Execution Manager shall support to load changes related to **Function Groups** (add/remove/change)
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
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_MFE
   :tags: SWS_EM_RESGROUP_RUNTIME_UPDATE

   The Execution Manager shall support to load changes related to **Resource Groups** (add/remove/change)
   in configuration during runtime from the ECU configuration functionality.

   .. verify:: A new configuration is deployed on the target and the ResourceGroup configuration gets updated.
      :id: VC_SWS_EM_EXT_090002

      A new configuration is deployed on the target.
      The ResourceGroup configured in the MachineManifest is updated when EXM loads the configuration, e.g. during state transitions.


.. sw_req:: The Execution Manager shall support that the PHM and SM functionalities are in separated Processes
   :id: SWS_EM_EXT_192776
   :dng_id: 192776
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_192776
   :reject_reason: already defined by :need:`TPS_MANI_01337`, where the class Process in the ExecutionManifest defines multiplicity 0 to 1 for the functionClusterAffiliation.

   The Execution Manager shall support that the PHM and SM functionalities are in separated Processes

   .. verify:: it is possible to configure the AR platform with two Processes serving as PHM and SM respectively
      :id: VC_SWS_EM_EXT_192776

      it is possible to configure the AR platform with two Processes serving as PHM and SM respectively


Error Management
----------------

.. sw_req:: The Execution Manager shall report internally detected errors in form of an user error callback function.
   :id: SWS_EM_EXT_181013
   :dng_id: 181013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181013
   :satisfied_by:
      SC_EXM_REP,
      SC_EXM_UTILS,
      SC_EXM_LOG

   NOTE: during the FMEA analyze of EXM (21.04.2023), any handling of errors should be done via AraLog and not by added functionality like this error hooks. Therefore feature #44513 will remove this functionality as part of a safety scope.

   The Execution Manager shall report internally detected errors in form of an user error callback function.

   .. verify:: - Error callback functions interface are available.
      :id: VC_SWS_EM_EXT_181013

      - Error callback functions interface are available.
      - If any Application error (unexpected termination, unexpected reporting, timeout) happens, an error shall be reported.


.. sw_req:: The execution manager shall report errors during process instantiation to the platform health management.
   :id: SWS_EM_EXT_181291
   :dng_id: 181291
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181291
   :reject_reason: the ProcessStateClient is the only current communication with PHM, in order to support PHM supervision of safety relevant processes.

   The execution manager shall report errors during process instantiation to the platform health management.

   .. verify:: Specific errors during process instantiation are reported to PHM
      :id: VC_SWS_EM_EXT_181291

      Specific errors during process instantiation are reported to PHM


.. sw_req:: The Execution Manager shall report resource exceeding activities of processes if accessible.
   :id: SWS_EM_EXT_181282
   :dng_id: 181282
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181282

   The Execution Manager shall report resource exceeding activities of processes if accessible.

   .. verify:: Process resource limit violations are reported as errors via the logging functionality
      :id: VC_SWS_EM_EXT_181282

      Process resource limit violations are reported as errors via the logging functionality


Logging
-------

.. sw_req:: The Execution Manager shall support logging of internal event via ara::log.
   :id: SWS_EM_EXT_181284
   :dng_id: 181284
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181284
   :satisfied_by:
      SC_EXM_LOG

   The Execution Manager shall support logging of internal event via ara::log.

   .. verify:: Verified by Design
      :id: VC_SWS_EM_EXT_181284

      Verified by Design


.. sw_req:: The Execution Manager shall classify each log message according to the ara::log defined log levels.
   :id: SWS_EM_EXT_181285
   :dng_id: 181285
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181285
   :satisfied_by:
      SC_EXM_LOG

   The Execution Manager shall classify each log message according to the ara::log defined log levels.

   .. verify:: Verified by Design
      :id: VC_SWS_EM_EXT_181285

      Verified by Design


Thread Client
-------------

.. sw_req:: The Thread Client functionality shall support the creation of threads. Upon creation of a thread, the Thread Client functionality shall take the passed attribute reference as a string.
   :id: SWS_EM_EXT_216683
   :dng_id: 216683
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216683

   The Thread Client functionality shall support the creation of threads. Upon creation of a thread, the Thread Client functionality shall take the passed attribute reference as a string.

   .. verify:: The configured attributes shall apply to the created thread.
      :id: VC_SWS_EM_EXT_216683

      The configured attributes shall apply to the created thread.


.. sw_req:: A thread attribute reference shall contain information on the thread attributes:
   :id: SWS_EM_EXT_216889
   :dng_id: 216889
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216889

   A thread attribute reference shall contain information on the thread attributes:
   - Thread name
   - Thread scheduling priority
   - Thread scheduling policy
   - CPU affinity
   - Stack size
   Each of these elements are optional. If not configured, the Os default shall apply.

   .. verify:: A thread is created with its set attributes name, sched prio, sched policiy, CPU affinity, stack size
      :id: VC_SWS_EM_EXT_216889

      A thread is created with its set attributes name, sched prio, sched policiy, CPU affinity, stack size


.. sw_req:: The ThreadClient shall create a thread using OS specific default thread attributes, when the provided attribute reference is non existent.
   :id: SWS_EM_EXT_216684
   :dng_id: 216684
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216684

   The ThreadClient shall create a thread using OS specific default thread attributes, when the provided attribute reference is non existent.

   .. verify:: The OS default attributes shall apply to the created thread.
      :id: VC_SWS_EM_EXT_216684

      The OS default attributes shall apply to the created thread.


.. sw_req:: The ThreadClient shall provide the possibility to retrieve information whether the thread creation was successful.
   :id: SWS_EM_EXT_216685
   :dng_id: 216685
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216685

   The ThreadClient shall provide the possibility to retrieve information whether the thread creation was successful.

   .. verify:: An assertion method shall signal successful creation of the thread, which forwards the return status of the OS thread api.
      :id: VC_SWS_EM_EXT_216685

      An assertion method shall signal successful creation of the thread, which forwards the return status of the OS thread api.


.. sw_req:: The ThreadClient shall provide an interface to join a created thread.
   :id: SWS_EM_EXT_216686
   :dng_id: 216686
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216686

   The ThreadClient shall provide an interface to join a created thread.

   .. verify:: The kernel thread object is destructed after the ThreadClient thread is joined
      :id: VC_SWS_EM_EXT_216686

      The kernel thread object is destructed after the ThreadClient thread is joined


.. sw_req:: A thread created by the ThreadClient shall be joined implicitly when moving out of scope.
   :id: SWS_EM_EXT_216687
   :dng_id: 216687
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216686

   A thread created by the ThreadClient shall be joined implicitly when moving out of scope.

   .. verify:: The kernel thread object is destructed after a ThreadClient thread moves out of scope
      :id: VC_SWS_EM_EXT_216687

      The kernel thread object is destructed after a ThreadClient thread moves out of scope


.. sw_req:: The ThreadClient functionality shall provide an interface to access the Os specific thread attributes for a given thread attribute reference.
   :id: SWS_EM_EXT_216688
   :dng_id: 216688
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216688

   The ThreadClient functionality shall provide an interface to access the Os specific thread attributes for a given thread attribute reference.

   .. verify:: A Process can retrieve the thread attributes for a thread attribute reference from the ThreadClient. The Os specific attributes match the configuration.
      :id: VC_SWS_EM_EXT_216688

      A Process can retrieve the thread attributes for a thread attribute reference from the ThreadClient. The Os specific attributes match the configuration.


.. sw_req:: The thread attributes for a thread attribute reference shall be retrieved using ECUCFG.
   :id: SWS_EM_EXT_216689
   :dng_id: 216689
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_216689

   The thread attributes for a thread attribute reference shall be retrieved using ECUCFG.


   .. verify:: The thread attributes for a thread attribute reference are equal to thread attributes configured in xAAP adaptive studio.
      :id: VC_SWS_EM_EXT_216689

      The thread attributes for a thread attribute reference are equal to thread attributes configured in xAAP adaptive studio.


Daemon Mode
-----------

.. sw_req:: The Execution Manager shall support daemon mode.
   :id: SWS_EM_EXT_239950
   :dng_id: 239950
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_239950

   The Execution Manager shall support daemon mode.
   Once it is started , It shall detach itself from the invoking process group and run independently

   .. verify:: ExM shall be started as daemonized
      :id: VC_SWS_EM_EXT_239950

      ExM shall be started as daemonized
      [When ExM is started (by the startup script), it shall run like a daemon]

Reloading of Configuration
--------------------------

.. sw_req:: ExM shall receive the trigger from UCM and in turn ExM shall trigger loader component for a reparse of the configuration.
   :id: SWS_EM_EXT_100001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100001

   ExM shall receive the trigger from UCM and in turn ExM shall trigger loader component for a reparse of the configuration.

   .. verify:: Request UCM trigger, observe EXM configuration
      :id: VC_SWS_EM_EXT_100001

      Request UCM trigger, observe EXM configuration


.. sw_req:: EXM shall trigger the reloading of the EXM configuration via loader component, when the UCM trigger is requested
   :id: SWS_EM_EXT_100002
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100002
   :reject_reason: this is a duplicate to SWS_EM_EXT_100001

   EXM shall trigger the reloading of the EXM configuration via loader component, when the UCM trigger is requested

.. sw_req:: EXM shall retrieve the new information from the reparsed ecu configuration related to FunctionGroup names, FunctionGroupState names, Process names upon receiving the UCM trigger
   :id: SWS_EM_EXT_100003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100003

   EXM shall retrieve the new information from the reparsed ecu configuration related to FunctionGroup names, FunctionGroupState names, Process names upon receiving the UCM trigger

   .. verify:: Request UCM trigger, verify validity of retrieved information
      :id: VC_SWS_EM_EXT_100003

      Request UCM trigger, verify validity of retrieved information

.. sw_req:: EXM shall return a value, regardless of results, which is used by the UCM-Trigger-API
   :id: SWS_EM_EXT_100004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_UCMTRIGGER,
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100004

   EXM shall shall return a value, regardless of results, which is used by the UCM-Trigger-API

   .. verify:: Request UCM trigger, observe EXM return value
      :id: VC_SWS_EM_EXT_100004

      Request UCM trigger, observe EXM return value

.. sw_req:: EXM shall perform a merge between the new retrieved lists and the internal stored DB
   :id: SWS_EM_EXT_100005
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR,
      SC_EXM_UTILS,
      SC_EXM_LOG
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100005

   Considerations for merge:
      * existing elements, which were just updated, shall keep their IDs
      * new elements shall be added to the internal lists, and new IDs shall be assigned to them
      * removed elements shall be removed from the internal lists

   .. verify:: Request UCM trigger, observe EXM internal lists
      :id: VC_SWS_EM_EXT_100005

      Request UCM trigger, observe EXM internal lists

Alive supervision support to Platform Health Management
--------------------------------------------------------

For more detailed information see the concept `Process State Client API as support for Process Alive Supervision <../../architecture/concepts/exm_phm_api/exm_phm_api_concept.html>`_.

The "process data base provider" interface provides the API used by the Execution Management (EXM)
in order to gather and provide information about the project configuration and assigned IDs to the Platform Heatl Management (PHM)

The content of the database is

   - Mappings between: FunctionGroupState and assigned ID
   - Mappings between: Modelled Proccess and assigned ID

where the IDs are assinged by EXM and the FunctionGroupState and Modelled Processes have an absolut AUTOSAR Path
   e.g. AR_Package_1/AR_Package_2/Process_X

The absolute AUTOSAR Path assures that those elements can be identified by EXM and PHM.

.. sw_req:: Open IPC communication channel for `exm::pdbp::IProcessDataBaseProvider` API.
   :id: SWS_EM_EXT_100101
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100101

   The `exm::pdbp::IProcessDataBaseProvider::Init` opens the communication channel (e.g. POSIX shared memory), which allows
   writing the ProcessDataBase.

   If an error occurs while setting IPC communication, it shall return `exm::psc::ProcessStateClientErrc::kCommunicationError`,
   for any other error `exm::psc::ProcessStateClientErrc::kGeneralError`.

   The opening of the IPC communication from the reader side is done by :need:`SWS_EM_EXT_100156`.

   .. verify:: Open IPC communication channel
      :id: VC_SWS_EM_EXT_100101

      IPC communication channel is ready. It has the needed access rights in order to start writing information.

.. sw_req:: Writting collected FunctionGroupStates and Modelled Processes with `exm::pdbp::IProcessDataBaseProvider::WriteProcessDataBase`
   :id: SWS_EM_EXT_100102
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100102

   EXM shall collect FunctionGroupStates and Modelled Processes from the current configuration and write them into share memory, using
   the communication channel :need:`SWS_EM_EXT_100101`.

   If an error occurs while writing, it shall return `exm::psc::ProcessStateClientErrc::kCommunicationError`,
   for any other error `exm::psc::ProcessStateClientErrc::kGeneralError`.

   .. verify:: Prepare mappings based on the parsed configuration and write to shared memory
      :id: VC_SWS_EM_EXT_100102

      The mappings collecting the functionGroupState and Process Modelled configuration shall correspond to the ARXML project configuration
      and shall follow the same AUTOSAR Paths as in the ARXML model. EXM is able to write the data, so that it can be shared asynchronous
      with PHM.

The data writen by :need:`SWS_EM_EXT_100102` is parsed via :need:`SWS_EM_EXT_100151`.

.. sw_req:: Non-Reporting processes and self-terminated-processes shall not be part of the ProcessDataBase
   :id: SWS_EM_EXT_100103
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100103

   Non-reporting processes and self-terminated-processes are not consider for the Alive Supervision, and therefore shall not be part
   of the process database writen by :need:`SWS_EM_EXT_100102`.

   .. verify:: Non-reporting processes and self-terminated-processes are not present in the process database
      :id: VC_SWS_EM_EXT_100103

      Even if non-reporting processes and self-terminated-processes are present in the project configuration, they shall not be present
      in the process database.

.. sw_req:: ProcessDataBase data clean before writing new database
   :id: SWS_EM_EXT_100104
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100104

   During machine startup and an update session, the process database shall be writen into share memory. Before writing it, the data from
   the previous database shall be completly removed via `exm::pdbp::IProcessDataBaseProvider::CleanProcessDataBase`.

   If an error occurs while cleaning, it shall return `exm::psc::ProcessStateClientErrc::kCommunicationError`,
   for any other error `exm::psc::ProcessStateClientErrc::kGeneralError`.

   .. verify:: Before writing a process database, the previous database is cleaned
      :id: VC_SWS_EM_EXT_100104

      Before writing a process database, the previous database is cleaned.

.. sw_req:: Append FunctionGroupState to process database
   :id: SWS_EM_EXT_100105
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100105

   During parsing the project configuration, each FunctionGroupState and its assigned id shall be appended
   to the process database via `exm::pdbp::IProcessDataBaseProvider::AppendFuncGroupStateWithId`.

   Each FunctionGroupState is defined using its AUTOSAR Path.

   .. verify:: Collecting all FunctionGroupStates from the current project
      :id: VC_SWS_EM_EXT_100105

      The configured FunctionGroupStates from the project shall be stored with their Ids and using the AUTOSAR paths in the
      process database.

.. sw_req:: Append Modelled Process to process database
   :id: SWS_EM_EXT_100106
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_CFGLDR,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100106

   During parsing the project configuration, each Modelled Process and its assigned id shall be appended
   to the process database via `exm::pdbp::IProcessDataBaseProvider::AppendProcessWithId`. The relevant for PHM processes are
   defined in :need:`SWS_EM_EXT_100103`.

   Each Modelled Process is defined using its AUTOSAR Path.

   .. verify:: Collecting all relevant to PHM Modelled Proccesses from the current project
      :id: VC_SWS_EM_EXT_100106

      The configured FunctionGroupStates from the project shall be stored with their Ids and using the AUTOSAR paths in the
      process database.

.. sw_req:: Open IPC communication channel for `exm::psn::IProcessStateNotifier` API.
   :id: SWS_EM_EXT_100107
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100107

   The `exm::psn::IProcessStateNotifier::Init` opens the communication channel (e.g. POSIX shared memory), which allows
   writing ProcessState changes of posix process.

   If an error occurs while setting IPC communication, it shall return `exm::psc::ProcessStateClientErrc::kCommunicationError`,
   for any other error `exm::psc::ProcessStateClientErrc::kGeneralError`.

   The opening of the IPC communication from the reader side is done by :need:`SWS_EM_EXT_100160`.

   .. verify:: Open IPC communication channel
      :id: VC_SWS_EM_EXT_100107

      IPC communication channel is ready. It has the needed access rights in order to start writing information.


.. sw_req:: Storing relevant changes of process states for PHM Alive suppervision
   :id: SWS_EM_EXT_100108
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_PSN
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100108

   Posix processes changing to the Process-State INITIALIZING, RUNNING, TERMINATING and TERMINATED shall be notified to PHM via
   `exm::psn::IProcessStateNotifier::QueuePosixProcess`.

   The relevant processes to trace are defined by :need:`SWS_EM_EXT_100103`.

   The reading of this data is done by :need:`SWS_EM_EXT_100160`.

   .. verify:: Posix process state changes are traced and stoted.
      :id: VC_SWS_EM_EXT_100108

      Whenever a posix process changes from state, the notification is writen via IPC mechanism.

.. sw_req:: Posix process notification via `exm::psc::PosixProcess`
   :id: SWS_EM_EXT_100109
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_UTILS,
      SC_EXM_APL,
      SC_EXM_PSN,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100109

   The posix process change of process-state notifications shall be done by populating the current posix process status using the
   structure `exm::psc::PosixProcess`. Defined with :need:`SWS_EM_EXT_100169`.

   .. verify:: The notification of process state changes is done using PosixProcess structure
      :id: VC_SWS_EM_EXT_100109

      Whenever a posix process changes from process-state and is relevant to PHM Alive Supervision, the complete process current status
      is collected using the `exm::psc::PosixProcess` structure.


API specification
=================

Thread Client
-------------

.. sw_req:: The Execution Manager shall allow processes to create and delete additional threads in addition to the initial process main thread.
   :id: SWS_EM_EXT_181279
   :dng_id: 181279
   :status: implemented
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_THCLT
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_181279

   The Execution Manager shall allow processes to create and delete additional threads in addition to the initial process main thread.

   .. verify:: A Process spawned by ExM is able to create and delete additional threads
      :id: VC_SWS_EM_EXT_181279

      A Process spawned by ExM is able to create and delete additional threads

Alive supervision suppport to Platform Health Management
--------------------------------------------------------

.. sw_req:: ProcessStateClientErrc
   :id: SWS_EM_EXT_100150
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100150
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
   | **Values:**          | kGeneralError= 1\ _`exm::psc::ProcessStateClientErrc.kGeneralError`                                |                    Some unspecified error occurred                                                                   |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kCommunicationError= 2\ _`exm::psc::ProcessStateClientErrc.kCommunicationError`                    |                    Communication error occurred                                                                      |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kNoPosixProcess= 3\ _`exm::psc::ProcessStateClientErrc.kNoPosixProcess`                            |                No more PosixProcesses are availble to PHM                                                            |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kPosixProcessOverflow= 4\ _`exm::psc::ProcessStateClientErrc.kPosixProcessOverflow`                |   No more memory space for writing new PosixProcesses                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/ProcessStateClientErrorCodes.hpp"                                                                                                                                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Defines an enumeration class for the Process State Client error codes.                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100150

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessDataBaseClient class
   :id: SWS_EM_EXT_100151
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100151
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

   .. verify:: It shall be possible to use the IProcessDataBaseClient from the mentioned header.
         :id: VC_SWS_EM_EXT_100151

      It shall be possible to use the IProcessDataBaseClient from the mentioned header.

.. sw_req:: IProcessDataBaseClient constructor
   :id: SWS_EM_EXT_100152
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100152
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
   | **Notes:**            | PHM shall create an instance of this class to collect the ProcessDataBase via the provided API.    |
   +-----------------------+----------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100152

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessDataBaseClient::~IProcessDataBaseClient destructor
   :id: SWS_EM_EXT_100153
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100153
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~IProcessDataBaseClient()\ _`SWS_EM_EXT_100153.exm::psc::IProcessDataBaseClient::IProcessDataBaseClient`             |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100153

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessDataBaseClient::IProcessDataBaseClient Copy Constructor
   :id: SWS_EM_EXT_100154
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100154
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                                                                     |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | IProcessDataBaseClient(const IProcessDataBaseClient &other)\ _`SWS_EM_EXT_100154.exm::psc::IProcessDataBaseClient::IProcessDataBaseClient`          |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100154

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessDataBaseClient::operator= Move assignment operator
   :id: SWS_EM_EXT_100155
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100155
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                                                                                     |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(IProcessDataBaseClient &&other)\ _`SWS_EM_EXT_100155.exm::psc::IProcessDataBaseClient::operator`                                          |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**                | class exm::psc::IProcessDataBaseClient                                                                                                                                       |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``IProcessDataBaseClient& operator= (exm::psc::IProcessDataBaseClient &&other) = delete;``                                                                                   |
   +---------------------------+------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_EXT_100155.exm::psc::IProcessDataBaseClient::operator.other`             | --                                            |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100155

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessDataBaseClient::Init
   :id: SWS_EM_EXT_100156
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100156

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Init()\ _`SWS_EM_EXT_100156.exm::psc::IProcessDataBaseClient::Init`                                                                                                                                |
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


   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100156

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessDataBaseClient::GetFunctionGroupStateIdsByNames
   :id: SWS_EM_EXT_100157
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100157
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetFunctionGroupStateIdsByNames(std::vector<std::string> f_listFgStateNames)\ _`SWS_EM_EXT_100157.exm::psc::IProcessDataBaseClient::GetFunctionGroupStateIdsByNames`                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                                                             |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual std::vector<int16_t> GetFunctionGroupStateIdsByNames(std::vector<std::string> f_listFgStateNames) noexcept = 0;``                                                                                                                                        |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100157.exm::psc::IProcessDataBaseClient::GetFunctionGroupStateIdsByNames.f_listFgStateNames`       | list of FunctionGroupState names as AUTOSAR Path                                                    |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Return value:**    | std::vector<int16_t>                                                                                                                                         | FunctionGroupState IDs in the same order as the given names in @a f_listFgStateNames. -1 if INVALID |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | For the given vector of FunctionGroupState names, the respective FunctionGroupState IDs (assigned by EXM) are collected and returned                                                                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100157

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessDataBaseClient::GetProcessIdsByNames
   :id: SWS_EM_EXT_100158
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100158
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetProcessIdsByNames(std::vector<std::string> f_listProcessNames)\ _`SWS_EM_EXT_100158.exm::psc::IProcessDataBaseClient::GetProcessIdsByNames`                                                                                                           |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual std::vector<int16_t> GetProcessIdsByNames(std::vector<std::string> f_listProcessNames) noexcept = 0;``                                                                                                                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100158.exm::psc::IProcessDataBaseClient::GetProcessIdsByNames.f_listProcessNames`                                   | list of Modelled Process names as AUTOSAR Path                                                    |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Return value:**    | std::vector<int16_t>                                                                                                                                                          | Modelled Process IDs in the same order as the given names in @a f_listProcessNames. -1 if INVALID |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | For the given vector of Modelled Process names, the respective Modelled Process IDs (assigned by EXM) are collected and returned                                                                                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100158

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessDataBaseClient::GetIdByProcess
   :id: SWS_EM_EXT_100159
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100159
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetIdByProcess(const std::string f_processPath)\ _`SWS_EM_EXT_100159.exm::psc::IProcessDataBaseClient::GetIdByProcess`                                                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessDataBaseClient                                                                                                                                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual int16_t GetIdByProcess(const std::string f_processPath) noexcept = 0;``                                                                                                                                       |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_EXT_100159.exm::psc::IProcessDataBaseClient::GetIdByProcess.f_processPath`                      | Absolute AUTOSAR Path from the Modelled Process                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------+
   | **Return value:**    | int16_t                                                                                                                                               | ID assigned by EXM to the given Modelled Process. -1 if INVALID |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessDataBaseClient.hpp"                                                                                                                                                                           |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Retrieves the ID assigned by EXM to the given Modelled Process                                                                                                                                                          |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100159

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessStateClient class
   :id: SWS_EM_EXT_100160
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100160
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

   .. verify:: It shall be possible to use the IProcessStateClient from the mentioned header.
         :id: SWS_EM_EXT_100160

      It shall be possible to use the IProcessStateClient from the mentioned header.

.. sw_req:: IProcessStateClient constructor
   :id: SWS_EM_EXT_100161
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100161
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
   | **Notes:**            | PHM shall create an instance of this class to collect the ProcessState changes via the provided API. |
   +-----------------------+------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100161

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessStateClient::~IProcessStateClient destructor
   :id: SWS_EM_EXT_100162
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100162
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~IProcessStateClient()\ _`SWS_EM_EXT_100162.exm::psc::IProcessStateClient::IProcessStateClient`             |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100162

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessStateClient::IProcessStateClient Copy Constructor
   :id: SWS_EM_EXT_100163
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100163
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | IProcessStateClient(const IProcessStateClient &other)\ _`SWS_EM_EXT_100163.exm::psc::IProcessStateClient::IProcessStateClient`          |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100163

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessStateClient::operator= Move assignment operator
   :id: SWS_EM_EXT_100164
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100164
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                                              |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(IProcessStateClient &&other)\ _`SWS_EM_EXT_100164.exm::psc::IProcessStateClient::operator`         |
   +---------------------------+------------------------------------------------------------------------------ --------------------------------------------------------+
   | **Scope:**                | class exm::psc::IProcessStateClient                                                                                                   |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``IProcessStateClient& operator= (exm::psc::IProcessStateClient &&other) noexcept = delete;``                                         |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------------+-----------+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_EXT_100164.exm::psc::IProcessStateClient::operator.other`             | --        |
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

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100164

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessStateClient::Init
   :id: SWS_EM_EXT_100165
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC
   :tags: SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100165

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Init()\ _`SWS_EM_EXT_100156.exm::psc::IProcessStateClient::Init`                                                                                                      |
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


   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100165

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessStateClient::AnyProcessStateChanged
   :id: SWS_EM_EXT_100166
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100166
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | AnyProcessStateChanged()\ _`SWS_EM_EXT_100166.exm::psc::IProcessStateClient::AnyProcessStateChanged`         |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual bool AnyProcessStateChanged() noexcept = 0;``                                                                               |
   +----------------------+------------------------------------------------------------------------+--------------------------------------------------------------+
   | **Return value:**    | bool                                                                   | true if at least one posix process changed its process state |
   +----------------------+------------------------------------------------------------------------+--------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                            |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This call shall give PHM an overview, if there are PosixProcesses to be parsed.                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100166

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: IProcessStateClient::QueuedPosixProcessesOverflow
   :id: SWS_EM_EXT_100167
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100167
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | QueuedPosixProcessesOverflow()\ _`SWS_EM_EXT_100167.exm::psc::IProcessStateClient::QueuedPosixProcessesOverflow`          |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual bool QueuedPosixProcessesOverflow() noexcept = 0;``                                                                                      |
   +----------------------+---------------------------------------------+------------------------------------------------------------------------------------------------------+
   | **Return value:**    | bool                                        | true if an overflow happened since the last time PHM retrieved the queued posix process information. |
   +----------------------+---------------------------------------------+------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This call shall give PHM an overview, if an overflow happened. After each PHM polling, this flag is set to false.                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100167

      Implement a test that strictly follows the interface specification. Build and run shall pass.


.. sw_req:: IProcessStateClient::GetNextChangedPosixProcess
   :id: SWS_EM_EXT_100168
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_EM_EXT_100168
   :satisfied_by:
      PUB_ARA_EXM_PROCESSSTATECLIENT,
      SC_EXM_PSC

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                             |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetNextChangedPosixProcess(const std::string f_processPath)\ _`SWS_EM_EXT_100168.exm::psc::IProcessStateClient::GetNextChangedPosixProcess`                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class exm::psc::IProcessStateClient                                                                                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<exm::psc::PosixProcess> GetNextChangedPosixProcess() noexcept = 0;``                                                                                     |
   +----------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result<exm::psc::PosixProcess>                 | An instance of ara::core::Result. The instance holds a PosixProcess struct, which contains all relevant                  |
   |                      |                                                           | information about the current posix process. Or the error code kNoPosixProcess, if there are no more processes to parse. |
   +----------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/IProcessStateClient.hpp"                                                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Returns the queued PosixProcess, which PHM has not yet parsed.                                                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100168

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: PosixProcess struct
   :id: SWS_EM_EXT_100169
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte, SWS_AUTOSAR_EXECUTIONMANAGEMENT_EXT_100169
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
   |                      | timespec systemClockTimestamp\ _`exm::psc::PosixProcess.systemClockTimestamp`                      |   Stores the timestamp based on the system clock when storing the new change of this posix process (nanoseconds precision).                  |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   |                      | bool parsedByPHM\ _`exm::psc::PosixProcess.parsedByPHM`                                            |   helper flag in order to identify if the information of this PosixProcess was already retrieved by PHM                                      |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "exm/psc/PosixProcess.hpp"                                                                                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Structure containing the Processe current state, its mapped FuncionGroupState and the timestamp when the process state changed.                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Implement a test that strictly follows the usage of the structure. Build and run shall pass.
      :id: VC_SWS_EM_EXT_100169

      Implement a test that strictly follows the usage of the structure. Build and run shall pass.


Service Interfaces
==================

none


Appendix
==========


.. include:: AUTOSAR_SWS_ExecutionManagement_ext__ConstraintHistory.rst.inc