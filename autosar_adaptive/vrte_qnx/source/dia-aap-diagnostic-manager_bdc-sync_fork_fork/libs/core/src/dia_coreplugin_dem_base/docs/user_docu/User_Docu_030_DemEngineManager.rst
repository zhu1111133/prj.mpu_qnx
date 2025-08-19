..
   (c)) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

DEM Engine Manager
==================

The :term:`DEM` Engine Manager maintains one Engine per context. The interaction is depicted in the following picture.

.. uml:: ../model/static_structure_engine_manager.plantuml
   :caption: High-level overview of the :term:`DEM` Engine Manager

All external requests to :term:`DEM` are serialized using a :code:`ukernel::Queue<std::shared_ptr<ukernel::Event>>`.
This queue is processed by the Engine Manager.