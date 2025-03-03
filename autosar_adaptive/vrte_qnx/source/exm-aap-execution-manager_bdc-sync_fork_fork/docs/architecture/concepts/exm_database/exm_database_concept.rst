###############################################
Internal data structure of Execution Manager
###############################################

**********
Database 
**********

The Manifest Front End (MFE) retains all static (means configuration) and dynamic (means current state and dynamic data) information about all the executable instance in the system. Each executable instance is represented by an :cpp:class:`exm::mfe::InstancePriv` object in the :cpp:class:`exm::mfe::Database`. Executable instances can be either installed into the database at startup or during runtime. It is (currently) NOT safe to use the :cpp:class:`exm::mfe::Database` methods in a multi threaded context. The current implementation fills the database at startup time from the main() thread. After that, it will run (currently not implemented) in a dedicated MFE thread for installing executable instances at runtime.

The method registers InstanceIf objects, one object for each Adaptive Application instance.

The Execution Management configuration API is defined within the exm::ldr namespace to ensure that it is separate from the AUTOSAR defined APIs in the ara::exec namespace.

********************
Executable instance 
********************

These are the allowed states of an executable instance:

.. figure:: ./images/InstanceStateMachine.png
   
   InstanceStateMachine

Notes:  
    * More info on the state machine can be found in the Adaptive Autosar specification of the execution manager.
    * The "terminated" flag indicates that an application was properly terminated. This flag shall be cleared when entering the STARTING state.
    * Error state: 
        * From any state it is possible to enter the error state. An error code must be passed.
        * Each time that the ERROR state is entered, an error shall be reported to the error management.
        * It is only possible to leave the ERROR state with a new START command. In this case, error code shall be cleared.
