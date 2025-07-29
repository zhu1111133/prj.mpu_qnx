.. _`exm-daemon-config`:

***********************************************
ExMConfig library
***********************************************

.. warning::
    The legacy Early App Config file ExMConfig.cpp (corresponding library libExMConfig.so) needs to be built and has to be present in any Execution Management process.

The ExM is partially statically configured in the ExMConfig.so shared library. This library will be loaded by the ExM Daemon at its start.

Notes:

    * It is the integrator’s task to provide this shared library.
    * In a safety relevant context, the implementation of the ExM static configuration shall be developed according to the project specific development process for safety (ISO26262).

The ExMconfig library contains:

    * ErrorHook.cpp – contains the exemplar implementations of the user application error hooks ErrorApp and ErrorCritical. Typically these hooks would be customized based on project specific requirements.
    * ExmConfig.hpp – defines the ILoaderControl subclass specifying the Execution Management interface.
    * Posibility to configure QNX security policy.
    * Configuration of schedule policy and security policy from Execution Management daemon itself.

.. warning::
    - The manual configuration for the Execution and Machine Manifests shall not be used any more!
    - Only ARXML configuration is allowed!

See how to deploy this library :ref:`here<how-to-build-libExMConfig>`

***********************************************
Configuration of the Execution Manager itself
***********************************************

The ExMConfig shared library shall contain a static function MyExMConfig() that returns the implementation of the ILoaderControl interface.

For example:

.. code:: c++

    #include "ldr/Loader.hpp"
    #include "ldr/ILoaderControl.hpp"
    class ExMConfig: public ILoaderControl
    {
        public:
            virtual ~ExMConfig();

            ExMConfig();

            // \deprecated
            StdReturnType start(ILoaderRegistrar& reg) override;

            // \deprecated
            StdReturnType join() override;

            // \deprecated
            StdReturnType cancel() override;

            // customizing schedule policy and priority from the exm daemon
            StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

            // configuring QNX security policy via the exm daemon
            utils::ISecurityPolicy* getISecurityPolicy() override;
    };

    // global object
    ExMConfig MyExMConfig;
    ILoaderControl& getLoaderControl()
    {
        return MyExMConfig;
    }
..

    * [OBSOLETE] The method defined by ILoaderControl::start() provides the configuration of the Processes.
    * [OBSOLETE] The methods defined by ILoaderControl::join() and ILoaderControl::cancel() are currently not called by the execution manager. It is enough to provide an empty implementation that returns an error code.
    * The method defined by ILoaderControl:: get_em_sched() provides the scheduling policy and priority of all the threads of the execution manager daemon. If the scheduling information shall be skipped, please return StdReturnType::NOT_APPLICABLE, else StdReturnType::OK
    * The method defined by ILoaderControl::getISecurityPolicy() returns the safe translation unit for QNX security policy (string to integer id). The translation unit is optional, so it is not an error to return nullptr.


**************************
Security policy interface
**************************

.. note::
    For a proper handling of the QNX security policy, please refer to the chapter :ref:`QNX Security Policy Mechanism<qnx_security_policy_mechanism>`.


***************************************
Schedule configuration for EXM daemon
***************************************
To set the scheduling of Execution Management daemon to a specific policy and priority, changes are required in the ExMConfig::get_em_sched method.
    - Any of the following can be specified for policy.
        - SCHED_FIFO , SCHED_RR , SCHED_OTHER
    - The priority that can be set may vary by policy and platform.

Implementation example:

.. code:: c++

    StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
    {
        sch_policy = SCHED_RR;
        sch_param.sched_priority = 1;

        return StdReturnType::OK; 
    }

..

In addition, in the case of the following setting values, the default values of the OS are applied.

Implementation example:

.. code:: c++

    StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
    {
        (void) sch_policy;
        (void) sch_param;
    
        return StdReturnType::NOT_APPLICABLE;
    }

..


*************
Error hooks
*************

The user shall also provide following static functions for error reporting:
    * exm::rep::ErrorApp() : this user hook will be called when the ExM detects a Process-related error. The user may choose to report this to the platform health management.
    * exm::rep::ErrorCritical() : this user hook will be called as soon as an unexpected internal error is detected. It is recommended to report the error to the platform health management and to put the software system into a safe state.

The error hooks also have access to the file descriptor lock interface and shall make use of it when dealing with file descriptors (refer to :ref:`Handling of file descriptors using the file descriptor lock interface<handling-of-file-descriptors>` for proper handling of file descriptors)

Implementation example:

.. code:: c++

    #include "rep/IApplicationError.hpp"
    #include "rep/ICriticalError.hpp"
    namespace exm {
    namespace rep {
        void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid,
        void* errordata , utils::IMutex& fdlock)
        {
            // error reaction for an application error:
            // e.g. report to platform health management

            // File descriptor lock interface shall be used when
            // dealing with file descriptors
            fdlock.Lock();
            // Add “close on exec” flag to any file descriptors which are to be opened
            fdlock.Unlock();
        }

        void ErrorCritical(ICriticalError::CriticalError errortype , utils::IMutex& fdlock)
        {
            // error reaction for a critical error:
            // e.g. report and shutdown the system

            // File descriptor lock interface shall be used when
            // dealing with file descriptors
            fdlock.Lock();
            // Add “close on exec” flag to any file descriptors which are to be opened
            fdlock.Unlock();
        }
    }
    }

..
