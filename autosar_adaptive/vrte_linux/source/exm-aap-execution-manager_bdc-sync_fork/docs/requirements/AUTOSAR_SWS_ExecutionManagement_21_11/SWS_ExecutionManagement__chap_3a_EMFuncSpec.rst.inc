************************
Functional specification
************************

`Execution Management`_ is a functional cluster contained in the `Adaptive Platform Foundation`_. `Execution Management`_ is responsible for all aspects of system execution management including platform initialization and startup / shutdown of `Application`_.

`Execution Management`_ works in conjunction with the Operating System. In particular, `Execution Management`_ is responsible for configuring the Operating System to perform run-time scheduling and resource monitoring of `Application`_.

This chapter describes the functional behavior of `Execution Management`_.

- Section `Technical Overview`_ presents an introduction to key terms within `Execution Management`_ focusing on the relationship between `Application`_, `Executable`_, and `Modelled Process`_. With the latter, we refer to an instance of the meta-model describing a process, it will eventually be realized by an operating system `process`_.
- Section `Execution Management Responsibilities`_ covers the core `Execution Management`_ run-time responsibilities including the start of `Application`_.
- Section `Process Lifecycle Management`_ describes the lifecycle of `Application`_ including `Modelled Process`_ state transitions and startup / shutdown sequences.
- Section :ref:`State Management<sect_3a_EMMachineStateManagement>` covers several topics related to State Management within `Execution Management`_ including `Function Group`_ state management and state transition behavior.
- Section `Deterministic Execution`_ documents support provided by `Execution Management`_ *Deterministic* execution such that given the same input and internal state, a calculation will always produce the same output.
- Section `Resource Limitation`_ describes how `Execution Management`_ supports resource management including the limitation of usage of CPU and memory by an `Application`_.
- Section `Fault Tolerance`_ provides an introduction to Fault Tolerance strategies in general. This section will be expanded in a future release to describe how such strategies are realized within `Execution Management`_.
- Section `Security`_ covers the topic of `Trusted Platform`_, i.e. ensuring the integrity and authenticity of `Application`_.


.. include:: SWS_ExecutionManagement__sect_3a_FunctionalClusterLifecyle.rst.inc


.. include:: SWS_ExecutionManagement__sect_3a_TechnicalOverview.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_EMLifeCycle.rst.inc


.. include:: SWS_ExecutionManagement__chap_3a_ApplicationLifeCycleMgmt.rst.inc


.. include:: SWS_ExecutionManagement__sect_3a_EMMachineStateManagement.rst.inc


.. include:: SWS_ExecutionManagement__sec_3a_DetExecFull.rst.inc


.. include:: SWS_ExecutionManagement__sect_3a_Resources.rst.inc


.. include:: SWS_ExecutionManagement__sect_3a_EMFaultTolerance.rst.inc


.. include:: SWS_ExecutionManagement__sect_3a_EMSecurity.rst.inc

