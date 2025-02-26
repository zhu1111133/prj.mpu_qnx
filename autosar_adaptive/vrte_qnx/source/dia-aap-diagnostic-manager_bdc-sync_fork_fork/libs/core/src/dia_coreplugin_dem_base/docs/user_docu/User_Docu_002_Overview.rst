..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Component View
==============

.. uml:: ../model/component_dem.plantuml
   :caption: Component Diagram for DEM


Software Architecture Overview
==============================

This Plugin *(DEM)* contains several managers, each of them is a :code:`singleton` and handles a specific support task.

- :code:`EventMemoryManager`
- :code:`DemOperationCycleManager`

Here we depict the startup and shutdown sequence for the DEM Engine.

.. uml:: ../model/sequence_engine_manager_startup.plantuml
   :caption: Startup and Shutdown sequence for DEM Engine
