.. _`exm_limit_values`:

*********************************
Execution management limit values
*********************************

.. note::
    EXM code imposes limitations via #define or constexpr. 
    The following table shows the current hard coded limits for several elements.

.. .. warning::
..    Most of those limits have not been tested, and therefore it cannot be guaranteed, that the Execution Management will properly handle those limit values.

+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Area                                  | Max value                     | comments                                                                                                                                  |
+=======================================+===============================+===========================================================================================================================================+
| Modelled Processes                    | 200                           | PROCESS_MAX: Maximum number of children processes.                                                                                        |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Function Groups                       | 40                            | MAX_FUNC_GROUP: Maximum number of function groups.                                                                                        |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| FunctionGroupStates per FunctionGroup | 20                            | MAX_FUNC_GROUP_STATE_PER_FG: Maximum number of states per function group.                                                                 |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Resource Groups                       | 20                            | MAX_RESOURCE_GROUP: Maximum number of resource groups.                                                                                    |                                                          
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Dependencies per Process              | 10                            | MAX_PROCESS_DEPENDENCY: The number of dependency settings per process.                                                                    |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Resolvers per Process                 | 40                            | MAX_PROCESS_RESOLVER: The number of dependency settings for the recipient of a dependency.                                                |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Arguments per Process                 | 20                            | MAX_ARGUMENTS: This value includes the executable path.                                                                                   |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Environment variables per process     | 20                            | MAX_ENV_VARIABLES: This value includes process specific and Machine specific.                                                             |
|                                       |                               | This value(20) includes PROCESSIDENTIFIER and EXECUTABLE_VERSION.                                                                         |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| StartUpConfigurations per Process     | 10                            | MAX_STARTUPCONFIGURATIONS_PER_PROCESS                                                                                                     |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Supplementary groups per Process      | 384                           | MAX_SUPPLEMENTARY_GROUPS: Maximum number of supplementary groups per process.                                                             |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Timeout of state transition           | 50000 [ms]                    | defaultRequestStateTimeoutMs: If the state transition is not completed within 50 seconds                                                  |
|                                       |                               | ExM will judge it as a state transition error, so this must be taken into consideration when designing the state.                         |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max length of instance name           | 128 [char]                    | INSTANCE_NAME_SIZE: The length of an instance name is limited to 128 characters.                                                          |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Time to wait for new data             | 30000 [ms]                    | TIMEOUT_FOR_NEW_DATA: Determines how long ExM waits for an execution status message (RUNNING/TERMINATING) from clients.                   | 
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max number of cores                   | 32                            | MAX: The maximum amount of cores representable.                                                                                           |
|                                       |                               |                                                                                                                                           |
|                                       |                               | NOTE: During runtime, the number of logical cores in the system is retrieved.                                                             |
|                                       |                               | With hyper threading these may not match the actual physical amount of cores.                                                             |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Maximum length of path                | 1024 [char]                   | MAX_LENGTH_OF_PATH: Maximum length of path for executable.                                                                                |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max length of working directory path  | 1024 [char]                   | MAX_DIR_SIZE: Maximum length of current working directory path.                                                                           |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max length of security policy         | 100 [char]                    | MAXSIZE_SECPOL_TYPE_NAME: Maximum length of QNX security policy type name.                                                                |                                                          
| type names                            |                               |                                                                                                                                           |
|                                       |                               | NOTE: QNX security policy will be defined via ARXML in the future.                                                                        |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max transition requests               | 10                            | maxTransitionsPerRequest: Upper limit for the maximum number of transition requests in a bulk transition                                  |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max argument size for an instance     | 500 [char]                    | ARG_ENV_SIZE: Maximum length of an environment variable and arguments. The executable path is also included in arguments.                 |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Max size of environment variable name | 30 [char]                     | ENV_VAR_NAME_MAX_SIZE: Maximum length of environment variable name                                                                        |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| ModeDeclarations ArPath               | 1024                          | ARPATH_MAX_SIZE: The number of ArPath modeDeclarations.                                                                                   |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Process ArPath                        | 1024                          | ARPATH_MAX_SIZE: The number of ArPath process.                                                                                            |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Default value of enter timeout        | 10000 [ms]                    | DEFAULT_PROCESS_ENTER_TIMEOUT_MS: Default enter timeout value, which is applied if no defined in Arxml configuration.                     |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
| Default value of exit timeout         | 10000 [ms]                    | DEFAULT_PROCESS_EXIT_TIMEOUT_MS: Default exit timeout value, which is applied if no defined in Arxml configuration.                       |
+---------------------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
