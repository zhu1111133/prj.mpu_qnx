###########################
Introduction
###########################

Execution Management is a functional cluster contained in the Adaptive Platform Foundation.

Execution Management is responsible for all aspects of system execution management including platform initialization and startup / shutdown of Applications. Execution Management works in conjunction with the Operating System. In particular, Execution Management is responsible for configuring the Operating System to perform run-time scheduling and resource monitoring of Applications.

As a Functional Cluster, Execution Management presents a C++ API to applications as well as a daemon process that implements active aspects of Execution Management. The Execution Management library, provided as part of xAAP delivery, is linked with an application to interact with the daemon process.

The start/stop of applications is done in scope of function groups state transitions requested by the Function Cluster State Management. Both Function Clusters communicates via another library provided by Execution Management.

In order to support dynamic updates during run-time, the Execution Management also interacts with the Update and Configuration Management Function Cluster. 

The Execution Management Functional Cluster is only present in the Adaptive Platform; there is no direct analogue in Classic Platform as its responsibilities are split across multiple basic software modules (the EcuM/BswM for platform start-up, RTE for application communication and scheduling). However, just like the RTE in the Classic Platform, Execution Management works in conjunction with the Operating System to perform run-time scheduling of Applications. Execution Management is therefore dependent on the Operating System Interface (OSI) Functional Cluster to configure run-time aspects of Application execution such as the scheduling parameters to control run-time scheduling of processes.

To learn more about Execution Manager, please refer to the :ref:`Autosar Specification<SWS_ExecutionManagement>` as well as the Software Architecture and concepts from the current documentation.