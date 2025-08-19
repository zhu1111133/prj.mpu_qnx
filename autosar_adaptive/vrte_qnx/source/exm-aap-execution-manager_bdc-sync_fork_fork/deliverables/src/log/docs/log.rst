.. _logger:

##########################
Logger
##########################

.. sw_comp::  Logger
    :id: SC_EXM_LOG
    :status: accepted

Logging abstraction. Supported backends:
    * ara::log
    * printf
    * slogger
    * cout

.. uml:: ./diagrams/sw_comp_log.puml

**Provided Interface:**
    * :cpp:class:`exm::log::ILog`
    * :cpp:class:`exm::log::ILogStaticDataAccessor` implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`

**Required Interface**
    * :cpp:class:`exm::fga::IFuncGroupUniqueIdTranslator` implementation in: :ref:`Function Group Accessor<function_group_accessor>`

**Detailed Design**: 
    * :cpp:class:`exm::log::Logger`

***************************
Design  Decisions
***************************

.. des_dec:: Logger
    :id: DD_EXM_LOG
    :status: accepted
    :relates_to: SC_EXM_LOG

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_LOG" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************

**NOTE:**
    Logger is not viewed as a standalone software component. 
    Rather, it functions as a software unit that is used across several other software components. 
    Therefore, there is no need for targeted component testing specifically for this software unit. 
    Its functionality is adequately addressed by other tests performed within this and other software components.

.. needtable::
    :filter: type == "test_spec" and "SC_EXM_LOG" in tests
    :style: table
    :columns: id;status
   