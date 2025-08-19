..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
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