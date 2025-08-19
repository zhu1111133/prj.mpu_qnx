Constraints
-----------

.. sw_req:: Each EXECUTABLE shall have exactly one SDG “xAAP” with SD “path”
   :id: SWS_EM_EXT_216696
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   the path is a String pointing to the location of the Executable.
   Error message:
   Executable path missing or multiple times defined for Executable <shortname> 
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216696

      <Verification criteria text>

.. sw_req:: Execution dependent processes have to be mapped to the same ModeDeclaration from each affected StateDependentStartupConfig
   :id: SWS_EM_EXT_216697
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   If Process A and Process B have ExecutionDependencies, then if Process A is mapped to /FunctionGroups/DefaultFG/On and /FunctionGroups/DefaultFG/Calibrate, Process B has to be mapped also to the same two FunctionGroupStates.
   Error message:
   ExecutionDependency between Process <shortname> and Process <shortname> missing in FunctionGroupState <ModeDeclaration shortname> 
   Severity: error
   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216697

      <Verification criteria text>

.. sw_req:: Environment variable LD_LIBRARY_PATH has to exist in each StartupConfig
   :id: SWS_EM_EXT_216698
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   The LD_LIBRARY_PATH shall contain all the paths from the xAAP libraries. Daemons and Processes without LD_LIBRARY_PATH will not find any library and will not work as expected.
   Error message:
   LD_LIBRARY_PATH environment variable missing in StartupConfig <shortname>, the Process mapped to this StartupConfig may not work since of missing libraries.
   Severity: error 

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216698

      <Verification criteria text>

.. sw_req:: Environment variable ECUCFG_ENV_VAR_ROOTFOLDER has to exist in each StartupConfig
   :id: SWS_EM_EXT_216699
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   The LD_LIBRARY_PATH shall contain all the paths from the xAAP libraries. Daemons and Processes without LD_LIBRARY_PATH will not find any library and will not work as expected.
   Error message:
   ECUCFG_ENV_VAR_ROOTFOLDER environment variable missing in StartupConfig <shortname>, the Daemons and Processes mapped to this StartupConfig will not be able to parse any configuration. 
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216699

      <Verification criteria text>

.. sw_req:: EnterTimeOut must be defined at Process level
   :id: SWS_EM_EXT_216700
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   EnterTimeout for each Modelled Process  has to exist in each StartupConfig. If not given the process will not start. See also :need:`CONSTR_3394`, :need:`TPS_MANI_01277`
   Error message:
   Process <shortname> has no EnterTimeout configured at StartupConfig level. 
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216700

      <Verification criteria text>

.. sw_req:: ExitTimeOut shall be given at Process level or/and at Machine level
   :id: SWS_EM_EXT_216701
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   At least one of the two ExitTimeout values has to exist. Global ExitTimeout defined in :need:`TPS_MANI_03151` considering :need:`CONSTR_3394`, or :need:`TPS_MANI_01278`.
   Error message:
   Process <shortname> has no ExitTimeout configured, neither at StartupConfig level, nor as Machine global configuration. 
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216701

      <Verification criteria text>

.. sw_req:: SCHED_OTHER shall not have Priority 0 if running in QNX
   :id: SWS_EM_EXT_216702
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_CFGLDR

   In QNX the schedule policy SCHED_OTHER is treated as SCHED_RR (Round Robin) and therefore the valid priority range starts with 1.
   Error message:
   Process <shortname> has schedule policy SCHED_OTHER with priority smaller than 1. Running in QNX the Process <shortname> will not start and the state transition will fail! 
   Severity: warning

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216702

      <Verification criteria text>

.. sw_req:: The value stateDependentStartupConfig.resourceConsumption.systemMemoryUsage is ignored in QNX targets
   :id: SWS_EM_EXT_216703
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   Any value set in the ARXML configuration for the Maximum system memory usage will be ignored in QNX targets.
   Error message:
   The StartupConfig <shortname> has resourceConsumption.systemMemoryUsage defined. In QNX systems it will be ignored. 
   Severity: warning

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216703

      <Verification criteria text>

.. sw_req:: Only positive integers are allowed for timeout values, Resources limits, core ids, schedule priorities
   :id: SWS_EM_EXT_216704
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   Negative values are not allowed in elements CpuUsage, MemoryUsage, HeapUsage, SystemMemoryUsage, EnterTimeoutValue, ExitTimeOutValue, SchedulePriority. Note: if 0 is allowed or not it is out of scope for this rule.
   Error message:
   The <element> <shortname> has the negative value <value> in the attribute <shortname>. 
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216704

      <Verification criteria text>

.. sw_req:: PHM and STM processes existence in the project configuration
   :id: SWS_EM_EXT_216705
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   The STM and PHM processes are mandatory processes in order to guarantee a proper Adaptive Machine behaviour and healthy. Important features like state transitions, alive monitoring and recovery actions are coordinated by the PHM and STM processes.
   Error message:
   No Modelled Process was found inside the *SoftwareCluster* with category PLATFORM_CORE with the *FunctionClusterAffiliation* <STATE_MANAGEMENT|PLATFORM_HEALTH_MANAGEMENT>. 
   Severity: warning

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216705

      <Verification criteria text>

.. sw_req:: PHM and STM processes guaranteed execution at startup phase
   :id: SWS_EM_EXT_216706
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   The STM and PHM processes are mandatory processes expected to be started during the Adaptive Machine startup phase. Important features like state transitions, alive monitoring and recovery actions are coordinated by the PHM and STM processes. This rule extends :need:`SWS_EM_EXT_216705<SWS_EM_EXT_216705>`.
   Error message:
   The Modelled Process <STATE_MANAGEMENT|PLATFORM_HEALTH_MANAGEMENT> has no StateDependentStartupConfig to FunctionGroupState /FunctionGroups/MachineFG/Startup. 
   Severity: warning

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216706

      <Verification criteria text>

.. sw_req:: Completeness of schedule configuration has to be assure, if given
   :id: SWS_EM_EXT_216707
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_UTILS

   EXM treats a valid schedule configuration only if both schedule policy and priority are given. If one of them is missing, the scheduling of the EXM daemon will be passed to the process. See also: :need:`SWS_EM_EXT_184468`.
   Error message:
   Process <shortname> has incomplete schedule configuration. If schedule policy is given, the schedule priority shall be given as well (and viceversa).
   Severity: warning

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216707

      <Verification criteria text>

.. sw_req:: UID and GID have to be given for each Modelled Process
   :id: SWS_EM_EXT_216708
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_EXM_PRD_LINUX,
      SC_EXM_PRD_QNX,
      SC_EXM_STATE_CLIENT,
      PUB_ARA_EXM_STATECLIENT
         
   The UID and GID for each Modelled Process is mandatory. If not given both values the process will not start. See :need:`SWS_EM_EXT_184465`
   Error message:
   UID and GID have to be configured for the Modelled Process <shortname>.
   Severity: error

   .. verify:: <VC Head>
      :id: VC_SWS_EM_EXT_216708

      <Verification criteria text>