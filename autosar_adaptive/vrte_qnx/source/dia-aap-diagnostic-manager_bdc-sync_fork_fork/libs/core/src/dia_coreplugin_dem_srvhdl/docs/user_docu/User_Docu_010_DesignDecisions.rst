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
   :id: DD_dia_coreplugin_dem_srvhdl_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_dem_srvhdl

   Separation is used to separate the code of :term:`DEM` and the access to the :term:`DEM`.
   Additionally, with this separation a more precise definition of the dependencies is possible.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Handling of function vOnSessionChanged in dia::dem_srvhdl::ServiceHandlerGenericControlFaultMemory by deriving it from dia::engine::ISessionListener
   :id: DD_dia_coreplugin_dem_srvhdl_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_dem_srvhdl

   :cpp:class:`dia::dem_srvhdl::ServiceHandlerGenericControlFaultMemory` is used to handle function vOnSessionChanged because it has access to all relevant data
   like e.g. if the service is supported in the new session or if security access is configured.
   If other classes would handle this, it had been more complext to provide the necessary data to them.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
