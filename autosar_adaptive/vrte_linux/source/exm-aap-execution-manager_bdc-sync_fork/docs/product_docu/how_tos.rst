########
HowTos
########

**********************************************************************
How to handel MachineFG::Startup and MachineFG::Shutdown in a project
**********************************************************************

- See :ref:`MachineFG Startup and Shutdown states<machinefg-startup-shutdown-states>` in miscellaneous chapter.


***********************************************
How can a process report execution state to ExM
***********************************************

- See :ref:`AUTOSAR Adaptive Application reporting execution state to ExM<Reporting-execution-state-to-ExM>` in miscellaneous chapter.


*********************************************************
How can a process receive a termination request from ExM
*********************************************************

- See :ref:`Handling Termination in an Adaptive AUTOSAR Application<implementing-sigterm-in-app>` in miscellaneous chapter.


.. _`how-to-build-libExMConfig`:
*****************************
How to build libExMConfig.so
*****************************

Copy the <XAAP_SDK_PATH>/exm_config into your project root folder and then you can build the libExmConfig.so . This can be achieved via CMake by adding this fragment to your Adaptive Application CMakeLists.txt file:

.. code::

    find_package(exm-aap-execution-manager REQUIRED)
    set(EXMD_SRC ${CMAKE_SOURCE_DIR}/exm_config/src/exmd)
    set(EXMD_GENERATED_SRC
        ${CMAKE_SOURCE_DIR}/gen/exm_earlyapp_config_files)
    add_library(ExMConfig SHARED ${EXMD_GENERATED_SRC}/ExMConfig.cpp
        ${EXMD_SRC}/ErrorHook.cpp)
    target_include_directories(ExMConfig PRIVATE ${EXMD_SRC}
        ${EXM_AAP_EXECUTION_MANAGER_INCLUDE_DIRS})
    add_library(EXM::CONFIG ALIAS ExMConfig)
    install(TARGETS ExMConfig DESTINATION opt/vrte/usr/lib COMPONENT
        ExMConfig PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

..

.. warning::
    The new libExMConfig.so must be used at runtime by the Target ECU.

****************************************
How we should create the config file?
****************************************

- Using the Adaptive Studio the Machine and Execution Manifests for the project shall be modelled.
- The tooling shall create generated manifests, which are then deployed into the target.
- Sample for `ARXML project configuration <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=%2F&version=GBdevelop-vrte&_a=contents>`_.

*******************************************************
How do we configure security policies for processes?
*******************************************************
Process security policy configuration (e.g. disabling spawn ability of processes) is handled using the QNX secpol library.  See https://www.qnx.com/developers/docs/7.0.0//index.html#com.qnx.doc.security.dev_guide/topic/manual/libsecpol_api.html for details.
For each process level security policy configuration in the QNX secpol file there exists a string process identifier (the QNX secpol type name) - this identifier must be associated with the corresponding process in the arxml configuration using the "securityPolicyDetails" tag. For example:

.. code-block:: XML

    <SHORT-NAME>Processes</SHORT-NAME>
        <ELEMENTS>
        <PROCESS>
            <SHORT-NAME>exm_ability_no_spawn</SHORT-NAME>
            <ADMIN-DATA>
            <SDGS>
                <SDG GID="VRTE">
                <SD GID="securityPolicyDetails">SecPolB_t</SD>
                <SDG GID="dependencies">
                    <SD GID="TERMINATED">exm_ability_spawn</SD>
                </SDG>
                </SDG>
            </SDGS>

In order for EXM to associate a process with a QNX security policy, the integrator needs to provide an implementation of the utils::ISecurityPolicy interface as part of the EXMconfig library.  This interface provides the method getQNXSecpol which retrieves an integer type ID from the QNX secpol file that corresponds with the securityPolicyDetails string ID provided in the arxml configuration.

Example implementation of the utils::ISecurityPolicy interface:

.. code-block:: cpp

    namespace exm
    {
    namespace utils
    {

        /// @brief Security Policy interface realisation
        class clSecurityPolicy: public utils::ISecurityPolicy
        {
            public:
                /// @brief Constructor
                clSecurityPolicy();

                /// @brief Destructor
                virtual ~clSecurityPolicy();

                /// @brief Get the security policy type id by name
                /// @param guard guard for safe and secure file descriptor handling
                /// @param secpolname Name of the secpol to translate
                /// @param type_id Output parameter for the type id
                /// @return StdReturnType::OK if the translation was successful. All other values: the translation was not successful. type_id is invalid.
                virtual StdReturnType getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id);

            private:
    #ifdef __QNX__
                /// @brief the security policy file handler, if nullptr, no secpol file is available
                secpol_file_t* secpolFileHandler;
    #endif

                /// @brief prevent copy construction
                clSecurityPolicy(const clSecurityPolicy &rhs) = delete;

                /// @brief prevent copy assignment
                clSecurityPolicy& operator=(const clSecurityPolicy&) = delete;
        };


    }/* namespace utils */
    }/* namespace exm */


Example implementation of getQNXSecpol:

.. code-block:: cpp

    StdReturnType clSecurityPolicy::getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
    {
        StdReturnType ret = StdReturnType::OK;

        // It is important to always open/read/close under the guard,
        // so that the libsecpol internal file descriptor doesn't collide with
        // exm handling of file descriptors.

        const utils::MutexGuard mguard(guard);                /* creates the guard and checks for an */
        if (mguard.GetMutexReturnType() != StdReturnType::OK) /* error. This is useful enough to */
        {                                                     /* keep. */
            return StdReturnType::FATAL_ERROR;
        }

    #ifdef __QNX__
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
    #endif

        return ret;
    }


*****************************************************************
How ara::log will know where to find ExM logging configuration?
*****************************************************************

- For exm, it is a special case. Please refer the `LOG - Sample Config Guide  <https://dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_wiki/wikis/VRTE-DevelopmentSupport.wiki/2475/LOG-Sample-Config-Guide>`_ document.


******************************************************************
How and who sets PROCESSIDENTIFIER to Execution Management daemon
******************************************************************

- AFAIK ara::log require PROCESSIDENTIFIER variable to be set in order to run correctly

- AUTOSAR assumes that ExM can (should) be started as initial process of machine. If kernel starts ExM, then who will set this variable for ExM?**

    - Example:

    .. code::

        export LOGTRACEDEFAULTLOGLEVEL=info

        export LOGTRACELOGMODE=network,console

        export LOGTRACEPROCESSDESC="XAAP:EXM: daemon logging"

        export LOGTRACEPROCESSID=EXM

        export PROCESSIDENTIFIER=rb_exmd

        export ECUCFG_ENV_VAR_ROOTFOLDER="/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11/"

        echo "XAAP: EXM logging: mode=$LOGTRACELOGMODE default_level=$LOGTRACEDEFAULTLOGLEVEL"

    ..

****************************************************************************************
How the log config file affects the error of not calling ara::core::Initialize()?
****************************************************************************************

- If it is “CreateLogger used before Initialize()” error, then it is just a warning message, not impacting the further execution.

****************************************************************************************
How to resolve the LOG DataModel couldn't be loaded, using default config values error?
****************************************************************************************

- The generated files based on the ARXML models shall be deployed into specific locations. The main LOG file goes to the dev-aap-dlt directory, under the etc/ecu-cfg/ar-21-11. For the rest of the LOG files belonging to each process, they should be deployed in the process directories.

*********************************************************************************
How are the interfaces between ExM and its Processes working? Which IPC is used?
*********************************************************************************

All interfaces between the ExM Daemon and its processes are based on Posix pipe IPC. Basically there are 2 types of interfaces:
- The Process reporting interface. each Process gets one write end of the pipe.
- The state manager interface --> only for the state manager Process. It gets additionally one write end and one read end of two different pipes.

The ExM daemon initially creates all necessary pipes and associates them to each Process on demand --> This is done in the “file descriptor server (FDS)” component. When a given Process needs to be spawned the daemon does following operations:
1. Pass to the spawned Process one or more environment variables with the file descriptor encoded into it.
2. Ensure that all other file descriptors will not be passed to this Process, in order to avoid file descriptor leaks. This is achieved via the “close on exec” flag and via the posix_spawn() “close list”.

The ExM's test suite includes several tests that are ensuring this mechanism is working well.

********************************************************************
What happens at ExM's startup? What FunctionGroup/State is applied?
********************************************************************

`MachineFG::Startup` is initially and automatically applied at startup. All other FG state change are triggered via the state manager's interface (StateClient). That’s why it is highly recommended to put the STM daemon into the `MachineFG::Startup`, so that it iniatially gets started.

***************************
How is a Process spawned?
***************************

.. ToDo:: under construction

*******************************************************************
What's happening if a Function Group State transition is failing?
*******************************************************************

Execution Managemet will change to Undefined State, log an error message, and inform State Management daemon about the error.
what to do next (in scope of the Adaptive Machine) is responsibility of the State Management project specific logic.

**********************************************************************************************************************
I got the warning message "not able to init ResourceGroup management / Feature is now deactivated". What happened?
**********************************************************************************************************************

The ExM tries to set the windows size at first; if this is not possible, it assumes that the APS functionanlity is not loaded into the kernel. The ExM will just ignore the resource group configuration.

For safety reason, in future we would like to make the usage of the APS configurable and throw an error if the APS doesn’t work as expected. Purpose is to report an error in case APS is *really* needed, e.g. because it ensures FFI.

