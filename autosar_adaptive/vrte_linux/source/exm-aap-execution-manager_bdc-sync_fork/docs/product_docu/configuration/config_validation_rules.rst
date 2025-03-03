.. _`config_validation_rules`:

***********************
Required configuration
***********************

This section shall give a view of the important settings to be considered when configuring the Execution Manager.

.. warning::
    the following rules shall be taken into consideration. Some of them are validated via Tooling (see "tool verification" column),
    others are validated in the EXM source code (see "EXM internal verification" column). Others are not yet validated at all and still
    the configurator/integrator has to make sure not to violate these requirements/rules.


**Required validation based explicitly on AUTOSAR 21-11 requirements**

.. note:: table updated on EXM side 14.04.2023, waiting for Studio team feedback.

+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| requirement            | tool verification | EXM internal verification           | level   | related functionality in EXM which needs verification support              |
+========================+===================+=====================================+=========+============================================================================+
| :need:`CONSTR_1549`    |                   | NO                                  | warning | CoreAffinity                                                               |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1553`    |                   | NO                                  | warning | ProcessToMachineMapping                                                    |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_5004`    |                   | NO                                  | warning | ProcessToMachineMapping                                                    |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_10090`   |                   | NO                                  | warning | persistency not yet implemented                                            |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3393`    |                   | NO                                  | error   | CoreAffinity                                                               |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1676`    |                   | NO                                  | error   | CoreAffinity                                                               |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1677`    |                   | NO                                  | error   | CoreAffinity                                                               |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3394`    |                   | NO                                  | error   | Process timeouts                                                           |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`TPS_MANI_01337` |                   | YES                                 | warning | ClusterAffiliation for StateClient and ProcessStateClient APIs             |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3423`    |                   | NO                                  | warning | StateDependentStartupConfig                                                |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1688`    |                   | NO                                  | error   | StateDependentStartupConfig                                                |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3396`    |                   | NO                                  | error   | StateDependentStartupConfig                                                |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3424`    |                   | NO                                  | error   | StateDependentStartupConfig and FunctionGroupState Off is always reachable |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1618`    |                   | NO                                  | warning | MachineFG special handling Shutdown                                        |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1619`    |                   | NO                                  | warning | MachineFG special handling Restart                                         |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`TPS_MANI_01328` |                   | YES                                 | error   | Schedule policies enums                                                    |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1769`    |                   | YES                                 | warning | Arguments when spawning processes                                          |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_3413`    |                   | NO                                  | error   | ResourceGroup handling                                                     |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1689`    |                   | YES (deviation)                     | error   | Execution dependencies handling (deviation implemented)                    |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1606`    |                   | NO                                  | error   | Execution dependencies handling (deviation implemented)                    |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1707`    |                   | NO                                  | error   | Resource Consumption for HeapUsage                                         |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`TPS_MANI_01334` |                   | YES                                 | error   | Termination behaviour - allowed only valid enum values                     |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_10007`   |                   | NO                                  | error   | Execution error if used, value has to exist                                |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_10008`   |                   | NO                                  | error   | Execution error value positive integer >0                                  |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`TPS_MANI_03195` |                   | YES                                 | error   | Function Group Off state must always exist                                 |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1786`    |                   | NO                                  | error   | Possible impact during update sessions and coming StateMachine concept     |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1787`    |                   | NO                                  | error   | Inconsistency during function group state transitions                      |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_10023`   |                   | NO                                  | error   | If no Verify, then update session is blocked                               |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`TPS_MANI_01330` |                   | YES (partially)                     | error   | Mandatory MachineFG FunctionGroupStates have to be configured              |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1789`    |                   | NO (planned in need:`SWS_EM_01032`) | error   | Mandatory MachineFG and SwCluster relationship                             |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1490`    |                   | No                                  | warning | Executable category                                                        |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+
| :need:`CONSTR_1661`    |                   | No                                  | warning | ResourceGroup per ModuleInstantiation                                      |
+------------------------+-------------------+-------------------------------------+---------+----------------------------------------------------------------------------+

**Validation based on Execution Manager extended requirements and expected behaviour**

.. note:: table updated on EXM side 02.05.2023, waiting for Studio team feedback.

+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| condition                                   | tool verification | EXM internal verification                                               |
+=============================================+===================+=========================================================================+
| :ref:`EXT_EM_RULE_00001<EXT_EM_RULE_00001>` |                   | NO, error catch only when already trying to spawn process               |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00002<EXT_EM_RULE_00002>` |                   | NO, error catch only when already performing a state transition         |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00003<EXT_EM_RULE_00003>` |                   | NO (in case of the EXM daemon, it will automatic terminate with errors) |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00004<EXT_EM_RULE_00004>` |                   | NO (in case of the EXM daemon, it will automatic terminate with errors) |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00005<EXT_EM_RULE_00005>` |                   | NO (in case of the EXM daemon, AraLog messages won't work)              |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00006<EXT_EM_RULE_00006>` |                   | NO (in case of the EXM daemon, AraLog messages won't work)              |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00007<EXT_EM_RULE_00007>` |                   | NO                                                                      |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00008<EXT_EM_RULE_00008>` |                   | NO                                                                      |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00009<EXT_EM_RULE_00009>` |                   | NO                                                                      |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00010<EXT_EM_RULE_00010>` |                   | NO (if configured, the value will be ignored)                           |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00011<EXT_EM_RULE_00011>` |                   | NO                                                                      |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00012<EXT_EM_RULE_00012>` |                   | NO (this validation will be done only at tooling side in the future)    |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+
| :ref:`EXT_EM_RULE_00013<EXT_EM_RULE_00013>` |                   | NO (this validation will be done only at tooling side in the future)    |
+---------------------------------------------+-------------------+-------------------------------------------------------------------------+

.. _`EXT_EM_RULE_00001`:

**EXT_EM_RULE_00001**

- RULE: Each EXECUTABLE shall have exactly one SDG "xAAP" with SD "path"
- ERROR_MESSAGE: Executable path missing oder multiple times defined for Executable <shortname>
- SEVERITY: error
- DESCRIPTION: the path is a String pointing to the location of the Executable


.. _`EXT_EM_RULE_00002`:

**EXT_EM_RULE_00002**

- RULE: Execution dependent processes have to be mapped to the same ModeDeclaration from each affected StateDependentStartupConfig
- ERROR_MESSAGE: ExecutionDependency between Process <shortname> and Process <shortname> missing in FunctionGroupState <ModeDeclaration shortname>
- SEVERITY: error
- DESCRIPTION: If Process A and Process B have ExecutionDependencies, then if Process A is mapped to DefaultFG::On and DefaultFG::Calibrate, Process B has to be mapped also to the same two FunctionGroupStates.

.. _`EXT_EM_RULE_00003`:

**EXT_EM_RULE_00003**

- RULE: Environment variable LD_LIBRARY_PATH has to exist in each StartupConfig
- ERROR_MESSAGE: LD_LIBRARY_PATH environment variable missing in StartupConfig <shortname>, the Process mapped to this StartupConfig may not work since of missing libraries.
- SEVERITY: error
- DESCRIPTION: The LD_LIBRARY_PATH shall contain all the paths from the xAAP libraries. Daemons and Processes without LD_LIBRARY_PATH will not find any library and will not work as expected.

.. _`EXT_EM_RULE_00004`:

**EXT_EM_RULE_00004**

- RULE: Environment variable ECUCFG_ENV_VAR_ROOTFOLDER has to exist in each StartupConfig
- ERROR_MESSAGE: ECUCFG_ENV_VAR_ROOTFOLDER environment variable missing in StartupConfig <shortname>, the Daemons and Processes mapped to this StartupConfig will not be able to parse any configuration.
- SEVERITY: error
- DESCRIPTION: The ECUCFG_ENV_VAR_ROOTFOLDER points to the configuration needed by the process. The configuration can be for AraLog or FC specific configuration needed by a daemon.

.. _`EXT_EM_RULE_00005`:

**EXT_EM_RULE_00005**

- RULE: Environment variable PROCESSIDENTIFIER has to exist in each StartupConfig
- ERROR_MESSAGE: PROCESSIDENTIFIER environment variable missing in StartupConfig <shortname>, this can cause unexpected behaviour of the Process as well as wrong or missing AraLog message handling.
- SEVERITY: error
- DESCRIPTION: The PROCESSIDENTIFIER is passed by the EXM to each spawned Process. This value is used by other FCs like AraLog.

.. _`EXT_EM_RULE_00006`:

**EXT_EM_RULE_00006**

- RULE: Environment variable PROCESSIDENTIFIER does not match with Process shortname
- ERROR_MESSAGE: PROCESSIDENTIFIER environment variable in StartupConfig <shortname>, does not match with the Process shortname <shortname>.
- SEVERITY: warning
- DESCRIPTION: The PROCESSIDENTIFIER has to match the Process shortname in order that other FCs can properly find the Process related files.

.. _`EXT_EM_RULE_00007`:

**EXT_EM_RULE_00007**

- RULE: EnterTimeOut shall be given at Process level or/and at Machine level.
- ERROR_MESSAGE: Process <shortname> has no EnterTimeout configured, neither at StartupConfig level, nor at Machine global configuration.
- SEVERITY: error
- DESCRIPTION: At least one of the two EnterTimeout values has to exist. Global EnterTimeout defined in :need:`TPS_MANI_03151` considering :need:`CONSTR_3394`, or :need:`TPS_MANI_01277`.

.. _`EXT_EM_RULE_00008`:

**EXT_EM_RULE_00008**

- RULE: ExitTimeOut shall be given at Process level or/and at Machine level.
- ERROR_MESSAGE: Process <shortname> has no ExitTimeout configured, neither at StartupConfig level, nor as Machine global configuration.
- SEVERITY: error
- DESCRIPTION: At least one of the two ExitTimeout values has to exist. Global ExitTimeout defined in :need:`TPS_MANI_03151` considering :need:`CONSTR_3394`, or :need:`TPS_MANI_01278`.

.. _`EXT_EM_RULE_00009`:

**EXT_EM_RULE_00009**

- RULE: SCHED_OTHER shall not have Priority 0 if running in QNX.
- ERROR_MESSAGE: Process <shortname> has schedule policy SCHED_OTHER with priority smaller than 1. Running in QNX the Process <shortname> will not start and the state transition will fail!
- SEVERITY: warning
- DESCRIPTION: In QNX the schedule policy SCHED_OTHER is treated as SCHED_RR (Round Robin) and therefore the valid priority range starts with 1.

.. _`EXT_EM_RULE_00010`:

**EXT_EM_RULE_00010**

- RULE: The value stateDependentStartupConfig.resourceConsumption.systemMemoryUsage is ignored in QNX targets.
- ERROR_MESSAGE: The StartupConfig <shortname> has resourceConsumption.systemMemoryUsage defined. In QNX systems it will be ignored.
- SEVERITY: warning
- DESCRIPTION: Any value set in the ARXML configuration for the Maximum system memory usage will be ignored in QNX targets.

.. _`EXT_EM_RULE_00011`:

**EXT_EM_RULE_00011**

- RULE: Only positive integers are allowed for timeout values, Resources limits, core ids, schedule priorities.
- ERROR_MESSAGE: The <element> <shortname> has the negative value <value> in the attribute <shortname>.
- SEVERITY: error
- DESCRIPTION: Negative values are not allowed in elements CpuUsage, MemoryUsage, HeapUsage, SystemMemoryUsage, EnterTimeoutValue, ExitTimeOutValue, SchedulePriority. Note: if 0 is allowed or not it is out of scope for this rule.

.. _`EXT_EM_RULE_00012`:

**EXT_EM_RULE_00012**

- RULE: PHM and STM processes existence in the project configuration
- ERROR_MESSAGE: No Modelled Process was found inside the *SoftwareCluster* with category PLATFORM_CORE with the *FunctionClusterAffiliation* <STATE_MANAGEMENT|PLATFORM_HEALTH_MANAGEMENT>.
- SEVERITY: warning
- DESCRIPTION: The STM and PHM processes are mandatory processes in order to guarantee a proper Adaptive Machine behaviour and healthy. Important features like state transitions, alive monitoring and recovery actions are coordinated by the PHM and STM processes.

.. _`EXT_EM_RULE_00013`:

**EXT_EM_RULE_00013**

- RULE: PHM and STM processes guaranteed execution at startup phase
- ERROR_MESSAGE: The Modelled Process <STATE_MANAGEMENT|PLATFORM_HEALTH_MANAGEMENT> has no StateDependentStartupConfig to FunctionGroupState MachineFG::Startup.
- SEVERITY: warning
- DESCRIPTION: The STM and PHM processes are mandatory processes expected to be started during the Adaptive Machine startup phase. Important features like state transitions, alive monitoring and recovery actions are coordinated by the PHM and STM processes. This rule extends :ref:`EXT_EM_RULE_00012<EXT_EM_RULE_00012>`.
