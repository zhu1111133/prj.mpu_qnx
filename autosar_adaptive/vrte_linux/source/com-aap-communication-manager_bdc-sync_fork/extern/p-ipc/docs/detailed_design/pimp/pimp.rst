pimp
####

PIMP stands for **P**\ aranoid **I**\ nterprocess **M**\ essage **P**\ assing
and provides a high-performance IPC socket implementation, which is designed to support Mixed Criticality communication scenarios.

Each Socket represents a duplex one-to-one connection between two communication partners.

.. uml:: Pimp_Classes.puml


API (doxygen)
**************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1pimp.html>`_.


Safety Analyses
***************

.. toctree::
   :maxdepth: 1
   
   pimp_queue.rst   
   pimp_notifier.rst
