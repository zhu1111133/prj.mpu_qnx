.. _development-hints:

Development hints
=======================

.. _`handling-of-file-descriptors`:

-----------------------------------------------------------------------------
Handling of file descriptors using the file descriptor lock interface
-----------------------------------------------------------------------------

The handling of file descriptors in the ILoaderControl::start() function shall be treated with great care.

To prevent file descriptors being wrongly inherited by a Process, the “close-on-exec” flag (FD_CLOEXEC) shall be set for any file descriptor. A locking mechanism is provided to the configuration interface. This keeps the opening, closing and inheriting of file descriptors atomic.

Implementation example:

.. code:: c++

    // ...
    // Getting a file descriptor lock guard
    utils::IMutex& fd_guard = reg.getFdGuard();
    // Locking
    if (StdReturnType::OK != fd_guard.Lock())
    {
        // error handling
    }
    else
    {
        // TODO HERE:
        // 1. open a file descriptor
        // 2. and set the "close on exec" flag for that file descriptor

        if(StdReturnType:: OK != fd_guard.Unlock())
        {
            // error handling
        }
    }
    // ...

..

-------------------------
Safety recommendation
-------------------------

* The source code of the ExM software shall not be changed.
* The compiler options recommended for the ExM’s build shall be used.
* The execution manager shall be started from a safe environment.
* All code provided for configuring the ExM shall be developed according to the defined safety standard.
* All configuration attributes shall be explicitly set.
* All file descriptors shall use the “close on exec” flag and shall make use of the file descriptor lock interface.
* Opening/reading/closing of security policy file shall be done under lock.

.. note::
    the software implementation makes assumptions about the properties and reliability of the hardware that must not be violated.


-------------------------
Doxygen guidelines
-------------------------

.. toctree::
    :maxdepth: 2

    ./doxygen_guidelines.rst

-------------------------
ExM directory structure
-------------------------

This chapter intends to show the *Execution Manager* directory structure.

|    |__ cmake
|    |__ CMakeLists.txt
|    |__ deliverables
|    |   |__ CMakelists.txt
|    |   |__ inc
|    |   |   |__ <AUTOSAR version>/ara/exec/
|    |   |   |__ bosch/vrte/exm/
|    |   |
|    |   |__ src
|    |       |__ software_component_A
|    |       |   |__ CMakelists.txt
|    |       |   |__ docs/
|    |       |   |__ inc/
|    |       |   |__ src/
|    |       |   |__ CMakelists.txt
|    |       |__ software_component_B
|    |       |   |__ CMakelists.txt
|    |       |   |__ docs/
|    |       |   |__ inc/
|    |       |   |__ src/
|    |       |   |__ CMakelists.txt
|    |       |__ CMakeLists.txt
|    |__ docs
|    |__ tests

* Directory **cmake** contains the Config.cmake and ConfigVersion.cmake files.
* Directory **deliverables** contains a directory for storing all the ExM related deliverables. This is further broken down into subfolders
    to provide more guidance on where specific components are stored.
* Directory **inc** contains public API of Execution Manager. This API is intended towards external applications and functional clusters.
    * Directory *inc/<AUTOSAR version>/ara/exec* -> contains API specified by Adaptive AUTOSAR.
    * Directory *inc/bosch/vrte/exm*     -> contains XAAP specific API.
* Directory **src** contains the source files and private header files of ExM components.
    * Directory *docs* -> contains documentation about the software component.
    * Directory *inc* -> contains API which is public inside ExM component (i.e. API between ExM sub-components).
    * Directory *src* -> contains component specific source files and API which is private to the component.
* Directory **docs** contains the documentation.
* Directory **tests** contains test suite of the ExM. Test implementation to validate the deliverables.


---------------------------
Build Execution Management
---------------------------

.. warning:: chapter under construction...

Following tools are required for building the ExM:

- QNX build environment (QCC, for QNX build) or the GNU compiler suite (for Linux build)
- CMake
- Conan
- Doxygen (only for the documentation generation)

To build your own configuration:

.. code::

    cmake -DCMAKE_TOOLCHAIN_FILE=toolchain_file -DTARGET=QNX  /path/to/your/exm/repo/
    make
    make install DESTDIR=/path/to/your/bin/dir/

..

- `DEBUG_LEVEL` can take following values: `DEBUG_LEVEL_NONE`, `DEBUG_LEVEL_INFO`, `DEBUG_LEVEL_WARNING`, `DEBUG_LEVEL_ERROR`. This option is optional. It must be ommitted for series deliveries.
- `TARGET` target system. It can take following values: `QNX`, `Linux`

Recommended compiler options:

.. code::

    -Wall -std=c++11 -D_QNX_SOURCE -Wold-style-cast -Wuseless-cast -Wshadow -Wextra -fno-exceptions -fno-rtti -Os -s -nostdinc++ -Werror -Waggregate-return

..

---------------------------------------------------------
State Manager - StateClient and IStateClientNotificator
---------------------------------------------------------

Classes:

- StateClient

Interfaces:

- :cpp:class:`IStateClientNotificator`


 The State Manager uses the StateClient class to issue SetState (to set the state of one or multiple function groups) and GetState (to retrieve the state of a given function group) requests to the ExM.
 For both cases, a referenced object will be notified upon completion, which implements the IStateClientNotificator interface.
 The addressed function group may be the 'Machine State'.

 For the GetState functionality, there is also an option that it will not return "IN_TRANSITION" but rather wait until the transition has completed or a configurable timeout has expired.

 For the SetState functionality, there is an option to issues a bulk set of requests to invoke multiple function group state changes in one call.

 To use the StateClient, a State Manager creates an instance of the class and calls one of the objects when needed.
 The StateClient instance handles the underlying communication with the Execution Manager deamon.

 Please note that connection to Execution Management is only set up and working if configuration marks the State Management Process as authorized to use this API. In other words: configuration needs to assign "StateManager" role to a given Process, otherwise it will not be able to communicate with the Execution Manager with the StateClient class.

 For details on the usage of interfaces, please read the documentation of StateClient.hpp.

Example Code:

.. code:: c++

    class NotificationHandler : public exm::IStateClientNotificator
    {
    public:
        NotificationHandler()
        {
        }

        void SetStateFinished(exm::StateClientResult result,
                uint32_t nrOfFailedTransitions)
        {
            switch (result)
            {
            case exm::StateClientResult::OK:
                printf("Set state successfully finished.");
                break;
            default:
                printf("Set State transition failed with: %d. Nr of failed transitions: %d\n",
                    result, nrOfFailedTransitions);
                break;
            }
        }

        void SetStatePartFinished(exm::StateClientResult result,
                const char* funcGroup, const char* funcGroupState)
        {
            switch (result)
            {
                case exm::StateClientResult::OK:
                printf("Set State transition for FuncGroup %s successfully completed transition to %s.\n",
                    funcGroup, funcGroupState);
                break;
                default:
                printf("Set State transition for FuncGroup %s failed with: %d. State: %s\n",
                    funcGroup, result, funcGroupState);

            }
        }

        void GetStateFinished(exm::StateClientResult result,
                const char* funcGroupState, uint32_t funcGroupStateSize)
        {
            (void)funcGroupState;
            (void)funcGroupStateSize;
            switch (result)
            {
                case exm::StateClientResult::OK:
                printf("Got state: %s\n",funcGroupState);
                break;
                default:
                printf("Get state failed.");
                break;
            }
        }
    };

    int main() {
    NotificationHandler notifier;
    StatClient stateClient;
    char fgStateBuffer[100];

    //Check if MachineState 'Startup' has been reached first, it may still be in transition.
    //Give it 2000 ms to finish (example value).
    StateClientResult result = stateClient.GetState("MachineState", fgStateBuffer,
        sizeof(fgStateBuffer), notifier, 2000);

    //User must provide some code here to wait until notifier is called and state is reached.

    //Set some unrelated FG
    result = stateClient.SetState("FG2", "StateC", notifer);

    //Set two FGs at once
    StateClient::TransitionRequests container;
    container.emplace_back("MachineState", "StateX");
    container.emplace_back("FG5", "StateE");
    result = stateClient.SetState(container, notifer);

    //Get state of a FG. If transition has not finished state is IN_TRANSITION.
    result = stateClient.GetState("FG5", fgStateBuffer, sizeof(fgStateBuffer), notifier);
    }
..


.. _`exm_threads_overview`:

---------------------------------------------------------
Threads overview
---------------------------------------------------------

    Overview of EXM threads

    **Existing threads in EXM and classes to which they correspond**

        - EM_AppWorker - ApplicationWorker - :need:`SC_EXM_APW`
        - EM_UcmTriggerReceiver - UcmTriggerReceiver  - :need:`SC_EXM_EM_FULL`
        - EM_FgClient - FuncGroupClientResponseHandler  - :need:`SC_EXM_FGCLT`
        - EM_FgControl - FuncGroupController  -  :need:`SC_EXM_FGCLT`
        - EM_ProcDriverBase - ProcessDriverBase -   :need:`SC_EXM_PRD_BASE`
        - EM_StateNotification - StateNotification  -  :need:`SC_EXM_PRD_BASE`
        - EM_StateReporter - StateReporter   - :need:`SC_EXM_PRD_BASE`
        - ExecutionManagerBase - ExecutionManagerBase  - :need:`SC_EXM_BASE`
        - EM_ExecutionManagerBase - ExecutionManagerBase  - :need:`SC_EXM_BASE`
        - EM_TimerOutServer - TimeoutServer  - :need:`SC_EXM_UTILS`
        - Thread - Thread - :need:`SC_EXM_THCLT`

    All threads are joinable. Detailed explanation of each thread below. All threads started by ExecutionManagerBase are running at all times.

    **Breakdown of each EXM thread**
        - EM_AppWorker
            - based on the utils::Thread class implementation
            - handles IPC requests
            - is created/cancelled/joined at the same time as the ExecutionManagerBase, which is created at startup
            - will always be created as long as ExecutionManagerBase starts
            - only one instance will be created

        - EM_UcmTriggerReceiver
            - based on the utils::Thread class implementation
            - all of its execution is mandated by the UCM_TRIGGER flag
            - is created, cancelled and joined at the same time as the ExecutionManagerBase through calls to ExecutionManagerFull
            - will always be created as long as ExecutionManagerBase starts
            - only one instance will be created

        - EM_FgClient
            - based on the utils::Thread class implementation
            - directly related to FuncGroupClient, used to check the results of the GetState/SetState/GetExecutionError requests from StateClient
            - one instance is created/destroyed during each SetState/GetState/GetExecutionError call inside the FuncGroupClient, itself created/used by the StateClient API to handle state requests
            - does not forward any replies to the StateClient API, seeming only to provide a way to check for results of the calls, while forwarding the calls for SetState/GetState/GetExecutionError to EXM internal is handled by FuncGroupClientRequestHandler

        - EM_FgControl
            - based on the utils::Thread class implementation
            - forwards function group requests to the Function Group Manager, decouples the business logic from extern details
            - it is the counterpart of FuncGroupClient within ExM
            - the functionality from FuncGroupController does not seem to be called externally, it only handles requests via a pipe mechanism
            - send replies to the StateClient API with the result of the GetState/SetState/GetExecutionError operation results
            - is created, cancelled and joined at the same time as the ExecutionManagerBase through calls to ExecutionManagerFull

        - EM_ProcDriverBase
            - based on the utils::Thread class implementation
            - used to spawn processes
            - is created, cancelled and joined at the same time as the ExecutionManagerBase

        - EM_StateNotification
            - based on the utils::Thread class implementation
            - used by the EM_StateReporter to provide a mechanism to send notifications about the changed process state to the ringbuffer
            - only one instance created as long as the StateReporter is called
            - created/cancelled/joined at the same time as StateReporter

        - EM_StateReporter
            - based on the utils::Thread class implementation
            - Send further notifications using EM_StateNotification for events related to the process
            - used by EM_ProcDriverBase for all reporting processes to handle reports about their states, like the kRunning state of themselves, as well as reporting
            - communicates with the software component "Application Launcher" ( :need:`SC_EXM_APL`)
            - only one instance, always created as long as the EM_ProcDriverBase is created during EXM startup
            - created/cancelled/joined at the same time as EM_ProcDriverBase

        - ExecutionManagerBase
            - used to instantiate all basic sub-components of ExM and call the start and/or init routines of them
            - always started
            - exists through the entire EXM lifecycle
            - first thread to be created

        - EM_ExecutionManagerBase
            - based on the utils::Thread class implementation
            - used to monitor the reception of termination signals and cancel each thread that has already been started when a termination signal is received
            - is created and joined at the same time as the ExecutionManagerBase
            - If no child processes are running when the termination signal is received, the thread will be canceled
        
        - EM_TimerOutServer
            - used to create Timeout objects and check for expiring timeouts
            - there are only two TimeoutServer instances present during the EXM lifecycle, one of which is present at all times and one which is created during EM_FgClient execution
            - there is one global TimeoutServer instance, declared in the main.cpp, which is created/cancelled/joined during the creation/cancellation/joining of the ExecutionManagerBase, used for the MachineFG startup and remaining in use throughout the lifecycle. Also, only this instance periodically sends checkpoint notifications to PHM via SesReporter
            - the other TimeoutServer instance is created during every request received by EM_FgClient from the StateClient API, and it is cancelled/joined during EM_FgClient destruction, or if any errors occur during EM_FgClient initialisation

        - Thread
            - utility class used to create threads
            - used by most other classes that implement thread behavior

    **API Thread relation**

        - ExecutionClient, ProcessStateClient and StateClient have no threaded implementation on EXM side
        - The EXM side of the ExecutionClient is the ExecutionClientImpl, which uses file descriptors and a 10 second polling mechanism to retrieve the state of the reporting process
        - The EXM side of the ProcessStateClient is made out of 2 parts, one responsible with collecting the information needed by PHM and sending it to shared memory, the other used by PHM to retrieve information from the shared memory
        - The EXM side of the StateClient is handled by the StateClientImpl, which in turn uses the EM_FgClient for requests, and the EM_FgControl for responses
        - UCM Trigger api is active for the entire lifecycle if the UCM_TRIGGER flag is set. It waits for a signal via IPC, at which point it triggers a reparse functionality inside EXM, then ceases to exist.

    **Critical section for threads**
        - EM_AppWorker
            - mutex lock for reserving and freeing an ApplicationWorkerRequest

        - EM_UcmTriggerReceiver
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_FgClient
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_FgControl
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_ProcDriverBase
            - mutex lock in prd_linux and prd_qnx during process spawn

        - EM_StateNotification
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_StateReporter
            - no mutex/semaphore/CRITICAL_SECTION found

        - ExecutionManagerBase
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_ExecutionManagerBase
            - no mutex/semaphore/CRITICAL_SECTION found

        - EM_TimeoutServer
            - mutex lock used to create new timeout

        - Thread
            - no mutex/semaphore/CRITICAL_SECTION found

