..
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Component View
==============

.. uml:: ../model/component_persistence.plantuml
   :caption: Component Diagram for Persistence


Software Architecture Overview
==============================

This Plugin *(Persistence)* contains several managers, each of them is a :code:`singleton` and handles a specific support task.

- :code:`PersistenceManager`

