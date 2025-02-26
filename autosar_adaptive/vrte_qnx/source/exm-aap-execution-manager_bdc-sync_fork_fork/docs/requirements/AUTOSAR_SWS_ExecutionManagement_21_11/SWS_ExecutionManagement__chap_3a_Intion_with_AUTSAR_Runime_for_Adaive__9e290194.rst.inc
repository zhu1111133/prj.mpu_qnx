Interaction with AUTOSAR Runtime for Adaptive
=============================================

The set of programming interfaces to the `Adaptive Application`_ is called AUTOSAR Runtime for Adaptive (ARA). The interfaces that constitute ARA include those of `Execution Management`_ specified in Chapter `API specification`_.

`Execution Management`_, in common with other `Application`_ is assumed to be a process executed on a POSIX compliant operating system. `Execution Management`_ is responsible for initiating execution of the processes in all the Functional Clusters, Adaptive AUTOSAR Services, and user-level `Application`_. Therefore, Execution Management has no standardized dependencies. The launching order of `Application`_ is derived by `Execution Management`_ according to the specification defined in this document to ensure proper startup of the `AUTOSAR Adaptive Platform`_.

The Adaptive AUTOSAR Services are provided via mechanisms provided by the `Communication Management`_ functional cluster `DOC_SWS_2d_CommunicationManagement`_ of the `Adaptive Platform Foundation`_. In order to use the Adaptive AUTOSAR Services, the functional clusters in the `Adaptive Platform Foundation`_ must be properly initialized beforehand. Please refer to the respective specifications regarding more information on `Communication Management`_.

