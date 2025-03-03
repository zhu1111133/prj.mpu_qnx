# Execution Management Responsibilities (ARA:EXM SWS 7.2) - Test Specification

## Test specification on chapter 7.2 - Execution Management Responsibilities

### ExM_Responsibilities.illegalFork
#### Test description:
This test case shall test that a process cannot use the `fork()`-call.
#### Precondition
Create a configuration with a function group `MachineState` and the function group state `STARTUP`.
Create an application which calls `fork()`. Create an instance of the application called `app_fork`. The application instance shall be added to the function group state `STARTUP`.
#### Test steps
1. Check if the process `app_fork` is in the *"Running Process State"*

#### Expected behaviour
- The `fork()`-call shall fail

#### SWS_ID covered
- SWS_EM_01030


### ExM_Responsibilities.illegalPosixSpawn

#### Test description:
This test case shall test that a process cannot spawn another process.
#### Precondition
Create a configuration with a function group `MachineState` and the function group state `STARTUP`.
Create an application which calls `posix_spawn()`. Create an instance of the application called `app_PosixSpawn`. The application instance shall be added to the function group state `STARTUP`.
#### Test steps
1. Check if the process `app_PosixSpawn` is in the *"Running Process State"*

#### Expected behaviour
- The `posix_spawn()`-call shall fail

#### SWS_ID covered
- SWS_EM_01030


### ExM_Responsibilities.illegalSystemCall

#### Test description:
This test case shall test that a process cannot create a child process using the `system()`-call
#### Precondition
Create a configuration with a function group `MachineState` and the function group state `STARTUP`.
Create an application which calls `system()`. Create an instance of the application called `app_systemcall`. The application instance shall be added to the function group state `STARTUP`.
#### Test steps
1. Check if the process `app_systemcall` is in the *"Running Process State"*

#### Expected behaviour
- The `system()`-call shall fail

#### SWS_ID covered
- SWS_EM_01030


### ExM_Responsibilities.illegaQNXSpawn (QNX only)
#### Test description:
This test case shall test that a process cannot spawn another process.
#### Precondition
Create a configuration with a function group `MachineState` and the function group state `STARTUP`.
Create an application which calls `spawn()`. Create an instance of the application called `app_QNXSpawn`. The application instance shall be added to the function group state `STARTUP`.
#### Test steps
1. Check if the process `app_QNXSpawn` is in the *"Running Process State"*

#### Expected behaviour
- The `spawn()`-call shall fail

#### SWS_ID covered
- SWS_EM_01030


### ExM_Responsibilities.illegalClone (Linux only)
#### Test description:
This test case shall test that a process cannot create a child process.
#### Precondition
Create a configuration with a function group `MachineState` and the function group state `STARTUP`.
Create an application which calls `clone()`. Create an instance of the application called `app_clone`. The application instance shall be added to the function group state `STARTUP`.
#### Test steps
1. Check if the process `app_clone` is in the *"Running Process State"*

#### Expected behaviour
- The `clone()`-call shall fail

#### SWS_ID covered
- SWS_EM_01030

# Process Lifecycle Management (ARA:EXM SWS 7.3) - Test Specification
In the following document the tests covering the requirements from chapter 7.3 (Specification of Execution Management) shall be specified.

The mandatory attributes for each test case shall be:
- Test name
  -  naming convention for a test name shall be:  **(integration-test-name).(test-case-name)**

*and as sub-chapters:*
- Test description:
- Precondition
- Test steps
- Expected behaviour
- SWS_ID covered

## Test specification on chapter 7.3.3 - Startup and Shutdown

### Precondition to all test cases:
Create a configuration with a function group `MachineState` and two function group states - `STARTUP`, `Running`.

Configure three application instances: `engine_running`, `engine_activated` and `engine_failure`. All three applications shall be running in the same function group (`MachineState`) and function group state (`Running`). Add a dependency to the instance `engine_running`, that `engine_activated` shall be running.

Furthermore, the following arguments shall be added to the application instance `engine_running`:
- argument 1:
  - `999`
  - this represents a simple argument
- argument 2:
    - `-a 5`
    - this represents a short form argument with option value
- argument 3:
    - `-b`
    - this represents a short form argument without option value
- argument 4:
  - `--test 1234`
  - this represents a long form argument with option value
- argument 5:
  - `--working`
  - this represents a long form argument without option value

The following environment variables shall be defined:
- For `engine_activated`:
  - two Process specific environment variables:
    - `envVarProcess1=test_envVar_Process`
    - `envVarProcess2`
      - This environment variable contains no value
- For `engine_running`:
  - a Machine specific Environment variables
    - `envVarMachine=test_envVar_Machine`
- For `engine_failure`:
  - All the environment variables specified for the instances above



Create a simple State-Manager that switches from `STARTUP` to `Running` and back again to `STARTUP`.


### PLM_Startup_and_Shutdown.Startup
#### Test description:
This test case shall test the dependency of applications when starting up.
#### Test steps:
In the State Manager, when switching from the function group state `STARTUP` to `Running`:
 1. Check if process `engine_activated` IS in the *"Started Process State"* and if process `engine_running` IS NOT in the *"Started Process State"*
 2. Check if process `engine_activated` IS in *"Running Process State"*
 3. Check if process `engine_running` IS in the *"Started Process State"*

#### Expected behaviour:
The application instance `engine_running` shall not be started until `engine_activated` is in *"Running Process State"*

#### SWS_ID covered:
- SWS_EM_01050

### PLM_Startup_and_Shutdown.Shutdown
#### Test description:
This test case shall test the dependency of applications when shutting down.
#### Test steps:
In the State Manager, when switching from the function group state `Running` to `STARTUP`:
 1. Check if process `engine_running` IS in the *"Terminating Process State"* and if process `engine_activated` IS in the *"Running Process State"*
 2. Check if process `engine_running` IS in the *"Terminated Process State"*
 3. Check if process `engine_activated` IS in the *"Terminating Process State"*

#### Expected behaviour:
The application instance `engine_activated` shall not be terminating until `engine_running` is in *"Terminated Process State"*

#### SWS_ID covered:
- SWS_EM_01051

### PLM_Startup_and_Shutdown.Arguments
#### Test description:
This test case shall test that all arguments were passed to the application instance correctly.
#### Test steps:
In the application from which `engine_running` is instantiated:
 1. Check if argument 0 is `engine_running`
 2. Check if argument 1 is `999`
 3. Check if argument 2 is `-a 5`
 4. Check if argument 3 is `-b`
 5. Check if argument 4 is `--test 1234`
 6. Check if argument 5 is `--working`

#### Expected behaviour:
All arguments shall be passed correctly to the application.

#### SWS_ID covered:
- SWS_EM_01072
- SWS_EM_01073
- SWS_EM_01074
- SWS_EM_01075
- SWS_EM_01076
- SWS_EM_01077

### PLM_Startup_and_Shutdown.EnvVarsProcess
#### Test description:
This test case shall test that all environment variables are passed to the application instance correctly and also if they are handled in the correct way.
#### Test steps:
In the application from which `engine_activated` is instantiated:
1. Check if the environment variable `envVarProcess1` exists
2. Check if the value of `envVarProcess2` is `test_envVar_Process`
3. Check if the environment variable `envVarProcess2` exists
4. Check if the value of `envVarProcess2` is an empty string

In the application from which `engine_running` is instantiated:
1. Check if the environment variable `envVarMachine` exists
2. Check if the value of `envVarMachine` is `test_envVar_Machine`

In the application from which `engine_failure` is instantiated:
1. Check if the environment variable `envVarProcess1` exists
2. Check if the value of `envVarProcess2` is `test_envVar_Process`
3. Check if the environment variable `envVarProcess2` exists
4. Check if the value of `envVarProcess2` is an empty string
5. Check that the environment variable `envVarMachine` DOES NOT exist

#### Expected behaviour:
All environment variables are passed to the application instance correctly and are handled in the correct way.

#### SWS_ID covered:
- SWS_EM_02246
- SWS_EM_02247
- SWS_EM_02248
- SWS_EM_02249

## Test specification on chapter 7.3.4 - Startup Sequence

### PLM_Startup_Sequence.ExecutionDependency

#### Precondition:
Create a configuration with a function group `MachineState` and two function group states - `STARTUP`, `Running`.

Configure two application instances: `CruiseControl` and `Diagnostics`. Both applications shall be running in the same function group (`MachineState`):
- `Diagnostics` shall be added to the function group state `STARTUP`
- `CruiseControl` shall be added to the function group state `Running`
- `CruiseControl` shall be have a dependency that `Diagnostics` shall be in *"Running Process State"*

#### Test description:
This test case shall test that the Execution Management resolves execution dependencies correctly.
#### Test steps:
In the State Manager, switch from the function group state `STARTUP` to `Running`.

#### Expected behaviour:
The Execution Management shall not launch the application instance `CruiseControl` shall fail to run and furthermore return an error (*"Execution Dependency error"*).

#### SWS_ID covered:
- SWS_EM_01400
- SWS_EM_01001
