What is Execution Management?
=============================

`Execution Management`_ is the functional cluster within the `Adaptive Platform Foundation`_ that is responsible for platform initialization and the startup and shutdown of `Modelled Process`_. `Modelled Process`_ are self-contained, e.g. have internal control of thread creation. `Execution Management`_ performs these tasks using information contained within one or more `Manifest`_ content such as when and how `Executable`_ should be started. `Execution Management`_ also provides support for State Management (see Section :ref:`State Management<sect_3a_EMMachineStateManagement>`\ ), Deterministic Execution (see Section `Deterministic Execution`_\ ), and Security (Section `Security`_\ ).

The `Execution Management`_ functional cluster is part of the `AUTOSAR Adaptive Platform`_. However, the `AUTOSAR Adaptive Platform`_ is usually not exclusively used within a single AUTOSAR System as the vehicle is also equipped with a number of ECUs developed on the *AUTOSAR Classic Platform*. The System design for the entire vehicle will therefore cover both *AUTOSAR Classic Platform* ECUs as well as `AUTOSAR Adaptive Platform`_ `Machine`_.

