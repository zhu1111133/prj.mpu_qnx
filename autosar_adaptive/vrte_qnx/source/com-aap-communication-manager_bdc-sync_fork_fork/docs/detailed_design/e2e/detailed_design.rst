#######################
Detailed Design for E2E
#######################

End-to-end communication protection for Events and Methods
----------------------------------------------------------

The following diagram illustrates the communications of End-to-end protected events and methods between ServiceProxy and ServiceSkeleton

.. uml:: e2e_block_diagram.puml

Protector and Checker interface classes
----------------------------------------------------
.. doxygenclass:: com::e2e::IE2EProtector
   :project: VRTE
   :members:
.. doxygenclass:: com::e2e::IE2EChecker
   :project: VRTE
   :members:

Functions to get an E2E-Protector or an E2E-Checker
----------------------------------------------------
.. doxygenfunction:: com::e2e::getE2EProtector
   :project: VRTE
.. doxygenfunction:: com::e2e::getE2EChecker
   :project: VRTE

E2E data types
----------------------------------------------------
.. doxygenenum:: com::e2e::DataIdMode
   :project: VRTE
.. doxygenenum:: com::e2e::ProfileType
   :project: VRTE
.. doxygenstruct:: com::e2e::StateMachineConfig
   :project: VRTE
   :members:
.. doxygenstruct:: com::e2e::ProfileConfig
   :project: VRTE
   :members:
