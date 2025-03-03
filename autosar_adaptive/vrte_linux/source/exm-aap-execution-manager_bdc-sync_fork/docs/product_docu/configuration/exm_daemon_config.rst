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

            // todo description
            // \deprecated
            StdReturnType start(ILoaderRegistrar& reg) override;

            // todo description
            // \deprecated
            StdReturnType join() override;

            // todo description
            // \deprecated
            StdReturnType cancel() override;

            // todo description
            StdReturnType get_em_sched(Integer& sch_policy, sched_param& sch_param) override;

            // todo description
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

The user is able to set the security policy type by calling the utils::ISecurityPolicy (using QNX’s libsecpol).
It is important to always use the file descriptor lock interface when opening, reading or closing the security policy file to prevent any collisions of the libsecpol internal file descriptor with the Execution Manager’s handling of file descriptors.

Implementation example:

.. code:: c++

    StdReturnType clSecurityPolicy::getQNXSecpol
    (utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
    {
        StdReturnType ret = StdReturnType::OK;
        
        // It is important to always open/read/close under the guard,
        // so that the libsecpol internal file descriptor doesn't collide with
        // exm handling of file descriptors.
        
        const utils::MutexGuard mguard(guard)/*creates the guard and checks for an */\
        if (mguard.GetMutexReturnType() != StdReturnType::OK) /* error.This is use
        ful enough to */
        \
        {
            /* keep. */
            \
            return StdReturnType::FATAL_ERROR;
            \
        }
        secpolFileHandler = secpol_open(NULL, 0);
        if (nullptr == secpolFileHandler)
        {
            ret = StdReturnType::FATAL_ERROR;
        }
        type_id = secpol_get_type_id(secpolFileHandler, secpolname);
        if (SECPOL_INVALID_TYPE == type_id)
        {
            ret = StdReturnType::FATAL_ERROR;
        }
        if (nullptr != secpolFileHandler)
        {
            secpol_close(secpolFileHandler);
        }
        return ret;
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
