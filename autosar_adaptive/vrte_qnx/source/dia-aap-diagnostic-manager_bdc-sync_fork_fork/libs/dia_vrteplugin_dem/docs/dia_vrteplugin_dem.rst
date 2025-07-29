..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteplugin_dem
==================

.. sw_comp:: dia_vrteplugin_dem
   :id: SC_dia_vrteplugin_dem
   :status: accepted

   The VRTE DEM Plugin is installed and activated by the ProtoFactory in sequence with the other plugins.

Design Decisions
----------------

.. des_dec:: dia_vrteplugin_dem provides interface for persisting EventMemory
   :id: DD_dia_vrteplugin_dem_02
   :status: accepted
   :relates_to: SC_dia_vrteplugin_dem

   The component :need:`SC_dia_vrteplugin_dem` provides interface for storing/restoring EventMemory in persistent memory through PER.
   ``DemEventMemoryPersistenceModuleAraPer`` interact with PER for storing/restoring EventMemory.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

Detailed Design dia_vrteplugin_dem
----------------------------------

.. toctree::
   :maxdepth: 2

   DataCollectionStrategy
