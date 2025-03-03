##########################
Logger
##########################

.. sw_comp::  Logger
    :id: SC_EXM_LOG
    :status: accepted

.. uml:: ./diagrams/ClassDiagram-log.puml    

**Detailed Design**: :cpp:class:`exm::log::ILog`, :cpp:function:`exm::log::AppLog()`, :cpp:function:`exm::log::FunGroupLog()`, :cpp:function:`exm::log::Log()`

***************************
Design  Decisions
***************************

.. des_dec:: Logger
    :id: DD_EXM_LOG
    :status: accepted
    :relates_to: SC_EXM_LOG

    Logging abstraction. Supported backends:
        * ara::log
        * printf
        * slogger
        * cout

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
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_LOG" in tests
    :style: table
    :columns: id;status
   