# How to design a proper Binary Test

The goals are:
 - a common design for all BTs which increases the readability.
 - a common design which is used by all of us, which increases the quality and stability of the common pattern. Please contribute to this pattern with your improvements and enforce it in your reviews. No failing tests due to timing dependencies or other side effects apart the test goal anymore.
 - omit the necessity of blocking sleep statements.
 - utlization of already tested mechanismns in UTs and CTs of the ARA to synchronize the BTs.
 - increase the speed and responsiveness of all tests with an event driven design (a side comment -> enabling event driven architectures is a major goal of the Adaptive AUTOSAR standard, as such we should utilize it ;) ).

## General setup

- A test fixture is to be used for the test application
- The test fixture shall implement a function `static void SetUpTestSuite()` for one-time initialization steps
  - This function shall at least initialize the logging and call the GetInstance method of the ara runtime
  - Additional steps could be setting up proxies & skeletons, which are always required and
    don't need to be set up newly for every test case.
    These proxies & skeletons shall be defined as `std::unique_ptr`s with global scope with
    initialization in `SetupTestSuite` and deinitialization in `TearDownTestSuite`. This constraint has to be applied for the `TestController` service as a must! Gtest's ASSERT/EXPECT calls do not work in these two functions, instead a combination of std:cerr/std::abort() shall be used.

- Only smart pointers shall be used, no direct usage of `new` or `delete`, 
  - For setting up proxies, the function `GetProxy()` shall be used. It returns a `std::unique_ptr` and calls `StopFindService()`.

## Usage of which Apps for which Test?

The BT_GoldenExample provides two Applications. App1 runs the tests and controls the satellite by calling the method CallCommand. 
It utilizes the `TestController` service with a SOMEIP deployment. Also the example service has a SOMEIP binding. 
Anyhow, this example represents also a pattern for IPC related BTs. 
To distinguish between IPC and SOMEIP, two cmake macros are provided. 
If you want to use the `TestController` service just with an IPC deployment, you have to add the macro `comtest_add_test_controller_ipc()` to your */cfg/CMakeFiles.txt*. If you need a SOMEIP deployment use `comtest_add_test_controller_someip()`.

### Relevant files and folders

| Folder                                 | Description                                                                                                                              |
| ---------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------|
| /tests/VRTE_BT/BT_GoldenExample        | The Blueprint of the `TestController` Implementation with two examples for the test_controller usage.                                    |
| /tests/common/test_controller          | The common and shared configuration of the `TestController`. The configuration shall be added as dependency to your CMakeLists.txt file. |
| ~~/tests/VRTE_BT/utils/Semaphore.hpp~~ | ~~provides a Semaphore implementation to synchronize your test~~                                                                         |
| /extern/pipc/utils/Semaphore.hpp       | provides a Semaphore implementation to synchronize your test                                                                             |
| ~~/tests/VRTE_BT/utils/utils.h~~       | ~~provides helper functions~~                                                                                                            |
| /tests/VRTE_BT/utils/utils_new.h       | provides helper functions                                                                                                                |

Striketroughed files are deprecated and shall not be used anymore.

## Test case synchronization

- The test shall not rely on any sleep statements for synchronization
  - The only exception are sleep statements in a loop, which check for a condition with a timeout.
    However, if such functionality can be achieved with a semaphore or a condvar, that functionality shall be preferred over using sleep statements in a while loop
- If action of a server is required (e.g. send an event, stop offering a service etc.), this action shall be requested with a `TestController` method call. For this use case a service `TestController` shall be configured.
  - The basic idea of the `TestController` is to give a possibility to control all test satellites used by a test case.
  - Every behaviour of a satellite shall be commanded with a call of the test controller.
    In combination with the usage of handlers it is possible to mitigate static busy sleeps in the test code.
    Therewith, it is possible to configure timeouts with high values to achieve robust test sequences, but if any called event appears earlier, the test continues.
  - For confirming that a request has succeeded, the `TestController::callCommand` method returns a future with a proper feedback. 

## TestController Protocol

The general protocol is defined by the `TestController` configuration. The usage is defined in the *Defintions.hpp* file which shall be located in the include directory of each test applications. This protocol is follows the std::variants of C++ and is reimplemented as trivialVariant.
This implementation requires that a given sequence is fullfilled in any case. Every `struct xyz` has to have the `enum Type` in the exact sequence like you have added it line by line into your source file. Followed by the exact same sequence added to the `TrivialVariant`. An example and details can be found in the GoldenExample implementations *Definitions.hpp*.

This protocol provides you all the flexibility but with a general design. 
You can add every message which fits into a 64 Byte long array (64 * uint8_t). 

## TestController Configuration
The test controller configuration is located under /tests/common/testcontroller and shall be included by BT_ tests without changing anything. 
If changes are done, it has to be compatible to the previous version!

## Data comparison between different processes

- If data is to be send in one process and received in another one and tested for equality, that data shall be provided in a common source file and used by both processes. It reduces the complexity of the test design and ensures, that changes to a shared variables is changed for all involved tests.
- This constraint is used for the `TestController`. Every tests requires its own Commands, SubCommands and additional information which is processed by a test satellite. Therefore, all IDs, and all information which is exchanged between the test application shall be centrally defined in the *Defintions.hpp* file.

## Logging

- Errors shall be logged with gtest's ASSERT & EXPECT mechanism, which supports stream operators
  
~~~~
    ASSERT_TRUE(myProxyPtr) << "Proxy is not valid.";
    ...
    EXPECT_TRUE(future.is_ready()) << "Method call xyz timed out.";
~~~~

- The tests shall use a console-based logging mechanism, if additional logging info is desired.
  This is to ensure that log levels of tests can be set independent of ara::log levels and that log messages
  are in sync with gtest's log outputs.
- std::cout shall not be used for logging, as it does not provide log formatting and log levels
  Currently we have INFO_PRINTF, ERR_PRINTF etc., but this is deprecated
  - TODO: Make a logging API available similar to PIPC's logging for our tests, which includes colored log
    messages and references to lines in the source code
- All log invocations shall have appropriate log levels set (ERROR, WARN, INFO etc.)
