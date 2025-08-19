############################
Security Policy Mechanism
############################

**************
Introduction
**************

The purpose of this document is to describe the current architecture and logic of the security policy mechanism, used to control the ability of processes in spawning other processes.

***********
Hierarchy
***********

There is currently some integration level C++ configuration required for the security policy implementation.

    * A security policy class which inherits from the utils::ISecurityPolicy interface during integration, is required to provide an implementation for the getQNXSecpol method.
    * An instance of this security policy class can then be retrieved using the exm::ldr::ILoaderControl::getISecurityPolicy() method from the EXMConfig class (inherits from the ILoaderControl class during integration)
    * An instance of the EXMConfig class can be obtained using the static function exm::ldr::getLoaderControl() defined in EXMConfig during integration
    * The EXMConfig instance is passed to exm::em::ExecutionManagerBase::start() during initialisation
    * Within exm::em::ExecutionManagerBase::start(), the security policy class instance is then passed to exm::prd::ProcessorDriverBase::start() using exm::ldr::ILoaderControl::getISecurityPolicy()
    * The security policy class instance is then assigned to the utils::ISecurityPolicy* exm::prd::ProcessorDriverBase::secpol member variable

****************
Implementation
****************

Configuration of which processes are able/unable to spawn processes is provided on a process level in arxml using the "securityPolicyDetails" tag.  The ID string used in this tag needs to match the ID string used in QNXs security policy file in order to configure using QNX secpol (see https://www.qnx.com/developers/docs/7.0.0//index.html#com.qnx.doc.security.dev_guide/topic/manual/libsecpol_api.html).

On a process spawn, a call is made to exm::prd::ProcessDriver::spawn() which takes the exm::AppInstId for the process to be spawned as an input argument.  Instance attributes based on the arxml configuration for the corresponding process are then retrieved, including (if present) the qnx_secpol_type_name which is populated by the ID given in the "securityPolicyDetails" tag in arxml.

During the setting of spawn attributes for the process (exm::prd::set_spawn_attributes_security()), if the qnx_secpol_type_name has been configured for that process, a call is made into the user defined utils::ISecurityPolicy::getQNXSecpol() method.  This finds the integer type_id in the QNX secpol file that corresponds to the string qnx_secpol_type_name (from arxml).  This integer ID is then associated with the process thus associating the corresponding secpol configuration from the QNX secpol file with the process to be spawned.