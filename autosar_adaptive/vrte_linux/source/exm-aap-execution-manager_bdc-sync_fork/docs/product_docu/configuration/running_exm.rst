.. _`running-exm`:

***************************************
exmd daemon - executable
***************************************

The rb-exmd executable shall be started at the QNX/Linux system’s start-up. 

For QNX: Before starting the Daemon Process, the QNX pipe server shall be up and running. 

It shall be ensured that the library path passed to the ExM Daemon Process contains the path to the ExMConfig library.

.. note::
    - In a safety relevant system, the ExM Daemon Process shall be started by a safe environment, so that the safe boot chain is preserved.

The Execution Management daemon ( exmd ) loads the configuration at runtime via FlatBuffers. (see :ref:`Deploy project specific configuration on target<deploy-project-specific-config>` )

The Execution Management daemon must be passed a startup timeout parameter.

.. code::

    exmd -t <timeout_in_ms>
    
..

The <timeout_in_ms> parameter expresses the maximum time (in milliseconds) necessary for all startup processes to launch; i.e. all processes configured for activation in MachineFG STARTUP must report execution state kRunning within this interval, otherwise Execution Management will abort startup.

.. warning:: Not passing a timeout parameter will result in an immediate termination of the exmd.

*******************
Startup Strategy
*******************

All the steps described below are implemented in the Execution Management start-up logic.

    1. **Register all needed processes**  
        All processes that need to be launched by ExM shall be properly configured at ARXML level and the generated manifest deployed in the target.
    2. **Create application state pipes**
        Applications started by ExM need to communicate their internal states back to ExM. POSIX Pipes are used for this communication. During the startup stage itself we create the pipes for all instances.
    3. **Initialize the system**  
        The system options under the control of the execution manager must be initialized, e.g.: APS (Adaptive Partitioning Scheduling), the system tick, ... E.g. `exm::prd::IResourceGroupMgmt`.
    4. **Start the dependencies of the execution manager**  
        Typically, the communication channel (e.g. IPC or Middleware) used by the execution manager is relevant here.  
        Obviously, this early dependency startup is dependent on the underlying operating system. Under Linux this could also mean to load some mandatory kernel modules.
    5. **Create all interfaces**  
        Now that the communication channel is up, all interfaces to the execution manager can be created.


