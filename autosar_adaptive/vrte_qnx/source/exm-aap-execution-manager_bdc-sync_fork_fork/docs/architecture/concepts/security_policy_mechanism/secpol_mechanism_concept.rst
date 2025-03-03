.. _`qnx_security_policy_mechanism`:

#############################
QNX Security Policy Mechanism
#############################

**************
Introduction
**************

The purpose of this document is to describe the current architecture and logic of the QNX security policy mechanism, 
used to control the ability of processes in spawning other processes.

.. note::
    Motivation :need:`SWS_EM_01030`.

****************************************
Enabling the QNX security policy in EXM
****************************************

In order to make use of the QNX security policy, several steps are required. 

The preparation is needed at different levels:

0. Make sure to have all needed QNX tools and libraries
1. Preparing QNX security policy secpol.bin file
2. Preparing the libExMConfig.so library needed by the EXM daemon
3. Defining which types (defined in step 1) are used by which executables (Execution Manifest - ARXML)
4. Prepare the target for using activating the secpol.bin
5. Run the EXM daemon and verify, that those executables affected with the QNX security policy, indeed have different abilities (like cannot spawn child processes, :need:`SWS_EM_01030`).

************************************************************
Step 0. Make sure to have all needed QNX tools and libraries
************************************************************

In order to make use of the QNX security policy you need:

- QNX licence
- QNX tools like *secpol* and *secpolcompile*
- QNX libraries like *libsecpol.so* and *libsecpol.so.1*

.. note:: 
    the package prp-os-addons/[^1.1.0]@{CONAN_USER}/stable contains the secpol and libraries.

    .. line-block::
        prp-os-addons/
        └── share
            └── test
                └── prp-os-addons
                    ├── libsecpol.so
                    ├── libsecpol.so.1
                    ├── secpol
                    └── secpolmonitor


******************************************************
Step 1. Preparing QNX security policy secpol.bin file
******************************************************

The QNX security policy file shall be configured based on project needs and following the QNX manual and expected grammar.

Example from a secpol.txt file defining two test types and conferring later on some abilities. SecPolA_t can spawn, SecPolB_t cannot.

.. code::

    ...
    #test types
    type SecPolA_t;
    type SecPolB_t;
    ...
    allow_attach SecPolA_t {
    /
    };

    allow_attach SecPolB_t {
        /...
    };
    ...
    allow  SecPolA_t self : ability {
    #channel_connect
        PRIORITY
        SPAWN
        fork
        map_fixed
        pathspace
        prot_exec
        public_channel
        pgrp
        iofunc/exec
        nonroot
    };

    allow  SecPolB_t self : ability {
        PRIORITY
        #CHANNEL_CONNECT
        MAP_FIXED
        PROT_EXEC
        pgrp
        nonroot
    };

..


Once the *secpol.txt* file is ready, it has to be compiled in order to get the *secpol.bin* file.

Example: `secpolcompile -o mysecpol.bin  mysecpol.txt`

Here an incomplete list of links, where more information information can be read.

- https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.security.system/topic/manual/secpol_language.html
- https://www.qnx.com/developers/docs/7.0.0/index.html#com.qnx.doc.neutrino.utilities/topic/s/secpolcompile.html


***********************************************************************
Step 2. Preparing the libExMConfig.so library needed by the EXM daemon
***********************************************************************

In order that the EXM daemon takes into account the QNX security policy active in the target, it has to:

1. know the location of the secpol.bin file
2. open the policy in run time

These steps are done via the ExMConfig library, which is parsed as very first step once the EXM daemon is started.

- A security policy class which inherits from the utils::ISecurityPolicy interface during integration, is required to provide an implementation for the getQNXSecpol method.
- An instance of this security policy class can then be retrieved using the exm::ldr::ILoaderControl::getISecurityPolicy() method from the EXMConfig class (inherits from the ILoaderControl class during integration)
- An instance of the EXMConfig class can be obtained using the static function exm::ldr::getLoaderControl() defined in EXMConfig during integration
- The ExMConfig instance is passed to exm::em::ExecutionManagerBase::start() during initialization
- Within exm::em::ExecutionManagerBase::start(), the security policy class instance is then passed to exm::prd::ProcessorDriverBase::start() using exm::ldr::ILoaderControl::getISecurityPolicy()
- The security policy class instance is then assigned to the utils::ISecurityPolicy* exm::prd::ProcessorDriverBase::secpol member variable

**Security policy interface**

The user is able to set the security policy type by calling the utils::ISecurityPolicy (using QNX’s libsecpol).
It is important to always use the file descriptor lock interface when opening, reading or closing the security policy file to prevent any collisions of the libsecpol internal file descriptor with the Execution Manager’s handling of file descriptors.

Example implementation of the utils::ISecurityPolicy interface:

.. code:: c++

    #include <secpol/secpol.h>

    #include "utils/StdReturnType.hpp"
    #include "utils/ISecurityPolicy.hpp"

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
                /// @brief the security policy file handler, if nullptr, no secpol file is available
                secpol_file_t* secpolFileHandler;

                /// @brief prevent copy construction
                clSecurityPolicy(const clSecurityPolicy &rhs);

                /// @brief prevent copy assignment
                clSecurityPolicy& operator=(const clSecurityPolicy&);

        };

    }/* namespace utils */
    }/* namespace exm */

..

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

.. warning::
    Please note, that if teh secpol.bin is not located in the default location /proc/boot, the customize path has to be given
    in the secpol_open().

    Example:
    `secpolFileHandler = secpol_open("/opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin", 0);`

**************************************************************
Step 3. Configure QNX security policy types at process level
**************************************************************

Configuration of which processes are able/unable to spawn processes is provided on a process level in arxml using the "securityPolicyDetails" tag.  The ID string used in this tag needs to match the ID string used in QNXs security policy *secpol.bin* file in order to configure using QNX secpol (see https://www.qnx.com/developers/docs/7.0.0//index.html#com.qnx.doc.security.dev_guide/topic/manual/libsecpol_api.html).

On a process spawn, a call is made to exm::prd::ProcessDriver::spawn() which takes the exm::AppInstId for the process to be spawned as an input argument.  Instance attributes based on the arxml configuration for the corresponding process are then retrieved, including (if present) the qnx_secpol_type_name which is populated by the ID given in the "securityPolicyDetails" tag in arxml.

During the setting of spawn attributes for the process (exm::prd::set_spawn_attributes_security()), if the qnx_secpol_type_name has been configured for that process, a call is made into the user defined utils::ISecurityPolicy::getQNXSecpol() method.  This finds the integer type_id in the QNX secpol file that corresponds to the string qnx_secpol_type_name (from arxml).  This integer ID is then associated with the process thus associating the corresponding secpol configuration from the QNX secpol file with the process to be spawned.

**Example for Process_A (ability to spawn) and Process_B (cannot spawn)**

.. code-block:: XML

    <PROCESS>
        <SHORT-NAME>Process_A</SHORT-NAME>
        <ADMIN-DATA>
        <SDGS>
            <SDG GID="VRTE">
            <SD GID="securityPolicyDetails">SecPolA_t</SD>
            </SDG>
        </SDGS>
        ...
    ...
    <PROCESS>
        <SHORT-NAME>Process_B</SHORT-NAME>
        <ADMIN-DATA>
        <SDGS>
            <SDG GID="VRTE">
            <SD GID="securityPolicyDetails">SecPolB_t</SD>
            </SDG>
        </SDGS>


********************************************************************
Step 4. Prepare the target for activating and using the secpol.bin
********************************************************************

1. Make sure that your target has the *secpol* and that it can be executed.
    - e.g. `chmod a+x secpol`
2. Deploy the *secpol.bin* in the target
    - Note: the default location is /proc/boot, which is a read-only directory. This means, the *secpol.bin* has to be deployed at image creation!
    - Note: alternatively, the *secpol.bin* can be deployed in any other location, and the path has to be given as parameter to the *secpol* with the *-i* option.
3. Push the *secpol.bin* into the kernel
    -  e.g. for default location `secpol -p` 
    -  e.g. for customized location `secpol -i /opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin  -p`


*****************************
Step 5. Start the EXM daemon
*****************************

The EXM Daemon can be started as usual. Whenever a process needs to be spawned, if there is a QNX security policy type assigned to the processes,
the ISecurityPolicy::getQNXSecpol() will retrieve it, and the process will be spawned with the according abilities.

Example: Process_A will be capable to spawn as many child processes as desired. Process_B will not be able to spawn any child process.

.. note::
    Hint: the QT :need:`TS_BT_QNX_security_policy_QT` provides a complete example about the QNX Security Policy usage.

