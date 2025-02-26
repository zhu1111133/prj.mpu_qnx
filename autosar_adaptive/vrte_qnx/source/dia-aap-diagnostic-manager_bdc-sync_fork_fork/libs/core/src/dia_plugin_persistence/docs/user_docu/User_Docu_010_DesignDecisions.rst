..
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Separation of `Persistence` Module from :term:`DEM`
   :id: DD_dia_plugin_persistence_01
   :status: accepted
   :relates_to: SC_dia_plugin_persistence

   Separation is used to separate the code of `Persistence` and :term:`DEM`. Thus we can avoid unneeded dependencies
   in case a plugin needs the possibility to persist data.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
