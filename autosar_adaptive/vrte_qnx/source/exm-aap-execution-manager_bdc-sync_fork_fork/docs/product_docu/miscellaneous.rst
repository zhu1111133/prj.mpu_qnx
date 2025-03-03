###########################
Miscellaneous
###########################

.. _`machinefg-startup-shutdown-states`:

*************************************
MachineFG Startup and Shutdown states
*************************************

Platform Startup
*******************

The fundamental task of Execution Management is managing the Platform Lifecycle – the ordered start-up and shutdown of the Adaptive Platform. Execution Management uses state changes to the MachineFG function group to reflect states in the lifecycle.

AUTOSAR defines mandatory states for the MachineFG function group. Additional User-Defined States can be defined for the MachineFG function group to reflect different run-time stages of the Platform Lifecycle.

Execution Management is the first Adaptive Platform component executed within the Adaptive Machine. It responsible for starting all other Adaptive Applications and, hence, the Execution Management component is the parent process of all Adaptive Applications and can thus monitor their state.

The initial state of the MachineFG function group is defined by AUTOSAR to be STARTUP. When entering the state, Execution Management performs platform start-up by starting platform-level applications implementing functional Clusters, Adaptive AUTOSAR services, as well as any user-level applications assigned to the STARTUP state.

Any function group state transition request shall be performed only by the State Manager via the StateClient API.

Execution Management is solely responsible for starting and stopping Adaptive Applications. Initial application configuration (based on manifest information) informs Execution Management how and when each Adaptive Application should be started, for example, the applicable function groups, command-line arguments, core affinity, etc.

Platform Shutdown
*******************

Finally, platform shutdown is handled as a transition to a specific AUTOSAR defined SHUTDOWN MachineFG function group state. However as the mechanism required to shut down hardware is Machine specific this is typically handled by an application run by Execution Management on entry to the SHUTDOWN state.

.. note::
    On entry to SHUTDOWN state Execution Management terminates all applications that are not assigned to the state. For greater control of application shutdown it is recommended to set all other Function Groups to the OFF state prior to initiating the transition to state SHUTDOWN of function group MachineFG.

Execution Management does not directly shutdown the machine but rather AUTOSAR expects that there is special process (application) that can perform this task. For example, on Linux this can be easily implemented using the reboot command.

The shutdown process should be assigned to the MachineFG function group in state SHUTDOWN. The State Manager would then switch all other function groups to Off (and hence stop all activity) before requesting Execution Management to move MachineFG to SHUTDOWN and hence initiate the shutdown application.


.. _`Reporting-execution-state-to-ExM`:

**************************************************************
AUTOSAR Adaptive Application reporting execution state to ExM
**************************************************************

Application Lifecycle
************************

To support platform state management Execution Management includes the concept of “Application Lifecycle”. The transitions between states in the Application Lifecycle are controlled by the Process itself and enable Execution Management to control the start-up sequence of applications within a function group state.

Application Lifecycle comprises two complimentary states; **Execution State** and **Process State**.

A Process reports its current Execution State to Execution Management using the ReportExecutionState API. This API takes a single parameter, the next execution state of the Process, and can thus take the value kRunning. Execution State is thus the Process’s own view of its state.

Process State is Execution Management’s view of the Process’s execution stage. This state is managed internally within Execution Management and can change either in response to ReportExecutionState API invocations or due to Execution Management actions. Consequently, Process State can have more states than Execution State, e.g. kStarting , kTerminated , etc.

Process States are managed internally by Execution Management and hence the states are not directly visible to Processes. Instead the Process State is used by Execution Management within Execution Dependencies to control the sequence in which Processes are started/stopped, i.e. making the start-up of Process dependent on another Process being in either the kRunning or kTerminated Process State.

Unlike Function Group States, the Execution State values are defined by AUTOSAR and cannot be extended by configuration. Likewise, Process State is internal to Execution Management and thus fixed by platform implementation. The possible values for Execution State are defined by type ExecutionState.


.. figure:: ../requirements/AUTOSAR_SWS_ExecutionManagement_21_11/img/StateOverview.png
   
   State overview from AUTOSAR 21-11


The transition to a new Execution State is managed by the Adaptive Application itself rather than by an external State Manager. The Adaptive Platform includes the ReportExecutionState API for a Process to report the transition to Execution Management. The API is implemented as a member function of class ExecutionClient.

.. code:: c++

    #include "ara/exec/execution_client.h"
    ara::exec::ExecutionClient appclient;

..

Once an instance of class ExecutionClient has been created (typically in global scope), the Process can report Execution State transitions using the ReportExecutionState API.

.. code:: c++

    Execution_ReturnType
    ExecutionClient::ReportExecutionState(state)

..

A Process is expected to report Execution State transitions in a timely fashion to avoid triggering timeouts. The start and stop timeout values shall be configured in the Execution Manifest of the Process at ARXML level.

From the perspective of Execution Management, one Execution State transition is important:

    * kInitializing - kRunning : 
        The kRunning state transition is reported by a Process when initialization is complete and the application is ready to offer services. An Adaptive Application can also discover required services during the initialization phase but due to the potential for delay (due to time taken to discover services) may choose to defer discovery until the kRunning state.

Execution States characterizes the internal life-cycle of a Process. In other words, they describe it from the point of view of a process that is executed.

.. _`Execution State`:

.. figure:: ../requirements/AUTOSAR_SWS_ExecutionManagement_21_11/img/ApplicationStates.png
   
   Execution States

ExM supports application state management as per ARA release 21-11.

Developers need to follow the following steps in order to report the process internal execution state to ExM:

    #. Include the header "ara/exec/execution_client.h"
    #. Instantiate class ara::exec::ExecutionClient
    #. Call the api ReportExecutionState()
        * parameter must be `kRunning`
        * return value is as per AUTOSAR requirements
    #. Link your target against the shared library libara_exec.so

Example for the implementation of an Adaptive application:

.. code:: c++

    #include "ara/exec/execution_client.h"
    int main(int argc, char** argv)
    {
        ara::exec::ExecutionClient client;

        // ... Initialize all resources provided by this Process.

        //Reporting Running State
        ara::core::Result<void> returnValue = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (false == returnValue.HasValue())
        {
            // "Could not report 'Running'
            // retrieving returned error
            auto = returnValue.Error();
        }

        // ... now this Process is in the RUNNING state.
        // ... do something, e.g. wait for SIGTERM.

        // ... clean up all resources provided by this Process.
        return 0;
    }

..

* After a Process has been spawned, it is in the INITIALIZING state. All resources provided by this Process shall be created at this time.
* Report kRunning: The Process is in the RUNNING state. All Processes that depend on this Process with a “Running dependency” can be started at that point in time.
* Process receiving SIGTERM: it shall clean up all created resources.
* Exit the Process: The Process goes back to the initial IDLE state.

.. note::
    For “non-reporting” applications: Processes that were not developed according to the Adaptive Autosar standard will (or may) not report their execution state to the ExM. In this case the ExM will internally auto-report “running”.

.. _`implementing-sigterm-in-app`:

********************************************************
Handling Termination in an Adaptive AUTOSAR Application
********************************************************

It is important to handle the termination of an application correctly as Execution Management will detect unexpected termination, log a warning or even stop a current function group state transition.

Execution Management requests that an application shutdown by sending the SIGTERM signal to the application. All adaptive applications are expected to register a signal handler that catches the SIGTERM signal and initiates shutdown of the application.

.. code:: c++

    #include <csignal>
    void signal_handler( int signal )
    {
        gSignalStatus = ( signal == SIGTERM );
    }

..

The handler must then be registered with the OS:

.. code:: c++
    
    // Install a signal handler
    std::signal( SIGTERM, signal_handler );

..

It is recommended to return either EXIT_SUCCESS or EXIT_FAILURE from main rather than relying on simple numeric values when process terminates.

.. note::

    If no user-defined signal handle is present the POSIX default will result in immediate "abnormal" termination of the process. It is thus recommended to always define a handler.

When Execution Management requests an application terminate it starts a timeout. If this timeout expires without the application terminating the process will be killed (SIGKILL).
