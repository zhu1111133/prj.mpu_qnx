.. _loader:

##########################
Loader Interface
##########################

.. sw_comp:: Loader
   :id: SC_EXM_LDR
   :status: accepted

Provides the configuration interface to the outside world.
The ExM is partially statically configured in the ExMConfig.so shared library. This library will be loaded by the ExM Daemon at its start.
The ExMconfig library contains:
    * ErrorHook.cpp contains the exemplar implementations of the user application error hooks ErrorApp and ErrorCritical. 
      Typically these hooks would be customized based on project specific requirements.
    * ExmConfig.hpp defines the ILoaderControl subclass specifying the Execution Management interface.
    * Posibility to configure QNX security policy.
    * Configuration of schedule policy and security policy from Execution Management daemon itself.

**The legacy Early App Config file ExMConfig.cpp (corresponding library libExMConfig.so) needs to be built 
and has to be present in any Execution Management process.**

- [OBSOLETE] The method defined by ILoaderControl::start() provides the configuration of the Processes.
- [OBSOLETE] The methods defined by ILoaderControl::join() and ILoaderControl::cancel() are currently not called by the execution manager. 
  It is enough to provide an empty implementation that returns an error code.
- The method defined by ILoaderControl:: get_em_sched() provides the scheduling policy and priority of all the threads of the execution manager daemon. 
  If the scheduling information shall be skipped, please return StdReturnType::NOT_APPLICABLE, else StdReturnType::OK
- The method defined by ILoaderControl::getISecurityPolicy() returns the safe translation unit for QNX security policy (string to integer id). 
  The translation unit is optional, so it is not an error to return nullptr.

.. uml:: ./diagrams/sw_comp_ldr.puml

**Provided Interface:**
    * :cpp:class:`exm::ldr::ILoaderControl`
    * :cpp:class:`exm::ldr::ILoaderRegistrar`
    * :cpp:class:`exm::ldr::IAppInstanceFuncGroupRegistration`

**Detailed Design:**
    * :cpp:class:`exm::ldr::InstanceIf`
    * :cpp:class:`exm::ldr::Instance`

***************************
Design Decisions
***************************

.. des_dec:: Loader
    :id: DD_LOADER
    :status: accepted
    :relates_to: SC_EXM_LDR

    The ExMConfig shared library shall contain a static function MyExMConfig() that returns the implementation of the ILoaderControl interface.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_LDR" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_LDR" in tests
    :style: table
    :columns: id;status
   