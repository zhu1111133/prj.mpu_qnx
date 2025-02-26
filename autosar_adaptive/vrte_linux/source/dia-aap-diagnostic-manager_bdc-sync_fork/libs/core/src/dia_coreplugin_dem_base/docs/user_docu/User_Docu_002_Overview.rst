..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


High-Level Design Overview
==========================

This Plugin *(DEM)* contains several manager, each of them is a :code:`singleton` and handles a specific support task.

- :code:`EventMemoryManager`
- :code:`DemOperationCycleManager`
- :code:`PersistenceManager`

Here we depict the startup and shutdown sequence for the DEM Engine.

.. uml:: ../model/sequence_engine.plantuml
   :caption: Startup and Shutdown sequence for DEM Engine
