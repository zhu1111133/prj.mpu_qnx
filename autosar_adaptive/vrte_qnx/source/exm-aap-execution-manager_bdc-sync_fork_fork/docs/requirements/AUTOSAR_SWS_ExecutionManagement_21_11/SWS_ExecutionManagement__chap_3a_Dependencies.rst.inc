*****************************************
Dependencies to other Functional Clusters
*****************************************

`Execution Management`_ is dependent on the Operating System Interface `DOC_SWS_2d_OperatingSystemInterface`_. The OSI is used to control specific aspects of `Application`_ execution, for example, to set scheduling parameters or to execute an `Application`_.

`Execution Management`_ may depend on the Operating System beyond the Operating System Interface `DOC_SWS_2d_OperatingSystemInterface`_, e.g. to control the core affinity of processes (refer  `Core Affinity`_\ ).

There are no requirements within this document that mandate a specific dependency on Persistency `DOC_SWS_2d_Persistency`_ functional cluster however an implementation of `Execution Management`_ may require the storage of persistent data. One possible use case might be Resource Group limitation of the data storage for processes.

`Execution Management`_ might provide supporting `process`_ information to `Platform Health Management`_ `DOC_SWS_2d_PlatformHealthManagement`_. The exact form of the information is platform dependent and therefore not standardized by AUTOSAR. However it is expected to include information about `process`_ startup/termination and/or `Function Group State`_ change.


.. include:: SWS_ExecutionManagement__chap_3a_Procol_layer_depies__8200cbc2.rst.inc

