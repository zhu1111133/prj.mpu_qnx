..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

dia_vrte_flatcfg
================

.. sw_comp:: dia_vrte_flatcfg
   :id: SC_dia_vrte_flatcfg
   :status: accepted

   The component dia_vrte_flatcfg loads the flatbuffers config of diagnostic manager daemon and creates configuration tree items for DM micro-core.
   It also makes a pointer of the loaded flatbuffers configuration available to other plugins.
   Additionally some hard coded transport layer configuration entries are stored in the tree.


   .. uml:: interfaces_dia_vrte_flatcfg.plantuml

Design Decisions
----------------

.. des_dec:: dia_vrte_flatcfg provides functionality to load flatbuffers configuration files
   :id: DD_dia_vrte_flatcfg_01
   :status: accepted
   :relates_to: SC_dia_vrte_flatcfg

   This component loads the flatbuffers configuration file and creates configuration tree items for DM micro-core.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: dia_vrte_flatcfg provides access of loaded flatbuffers configuration to other components
   :id: DD_dia_vrte_flatcfg_02
   :status: accepted
   :relates_to: SC_dia_vrte_flatcfg

   Loaded flatbuffers config is used directly to configure the vrte plugins.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: dia_vrte_flatcfg terminates rb-dm process if configuration is not loaded.
   :id: DD_dia_vrte_flatcfg_03
   :status: accepted
   :relates_to: SC_dia_vrte_flatcfg

   If flatbuffers configuration cannot be loaded successfully then a fatal error is logged and rb-dm process is terminated by calling ara::core::Abort.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

Detailed Design dia_vrte_flatcfg
-------------------------------------------------

.. toctree::
   :maxdepth: 2

   GetFlatCfgPointer
   ConfigParserVrteFlatCfg
