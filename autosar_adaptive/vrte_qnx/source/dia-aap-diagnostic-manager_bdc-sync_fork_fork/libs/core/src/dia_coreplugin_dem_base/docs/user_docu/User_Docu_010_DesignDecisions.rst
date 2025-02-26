..
   @copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Separation of :term:`DEM` Service Handler and :term:`DEM` base
   :id: DD_dia_coreplugin_dem_base_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_dem_base

   Separation is used to separate the code of :term:`DEM` and the access to the :term:`DEM`.
   Additionally, with this separation a more precise definition of the dependencies is possible.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Configuration parameter for EventRecords
   :id: DD_dia_coreplugin_dem_base_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_dem_base

   In contrast to Adaptive Autosar, we decided to do the configuration on level of :code:`EventMemory`
   entries (:code:`EventRecord`) rather than on the :code:`EventMemory` itself. Thus, we have more flexibility
   and can tailor the behavior of our software more flexible.

   Following we will give some parameters as example (without claim to completeness):

   - Aging counter threshold
   - Trip counter threshold
   - Aging and displacement mechanism
   - Aging requires tested cycle flag

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
